#include "ScriptsManager.hpp"
#include <algorithm>
#include <Geode/utils/string.hpp>
#include <Geode/loader/Mod.hpp>
#include <asp/fs.hpp>
#include <matjson.hpp>
#include <lualib.h>
#include <luacode.h>
#include "../LuauFunctions.hpp"

using namespace ub::man;
namespace strtils = geode::utils::string;
using namespace geode;

ScriptsManager::ScriptsManager() { }
ScriptsManager* ScriptsManager::s_pInstance = nullptr;

ScriptsManager* ScriptsManager::get() {
    if (!s_pInstance)
        s_pInstance = new ScriptsManager();
    return s_pInstance;
}
void ScriptsManager::init() {
    auto modSaveDir = Mod::get()->getSaveDir();
    // create scripts dir if not already
    if (!asp::fs::exists(modSaveDir / "scripts")) {
        if (asp::fs::createDir(modSaveDir / "scripts").isErr()) {
            // Well shit
        }
    }

    //Reading all script metadata n' shit
    auto scriptsPath = modSaveDir / "scripts";
    std::vector<std::string> alreadyIteratedLuas{};
    auto iterator = asp::fs::iterDir(scriptsPath);
    if (iterator.isErr()) return;
    for (auto entry : iterator.unwrap()) {
        if (entry.isErr()) continue;
        auto unwrappedEntry = entry.unwrap();
        if (unwrappedEntry.isDir()) continue;
        if (std::find(alreadyIteratedLuas.begin(), alreadyIteratedLuas.end(), unwrappedEntry.path.string()) != alreadyIteratedLuas.end()) {
            continue; // we already confirmed that lua file, dont bother
        }
        auto path = unwrappedEntry.path;
        auto extension = path.extension();
        auto parent = path.parent().value();

        auto filename = path.filename().value();
        auto filenameSplit = strtils::split(filename, '.');
        auto extensionlessFilename = filenameSplit.front();

        // more checks
        if (!extension.has_value()) continue;
        if (extension.value() != "json") continue;
        if (!asp::fs::exists(parent / extensionlessFilename + ".luau")) continue; // make sure a connecting lua file is there

        alreadyIteratedLuas.push_back((parent / extensionlessFilename + ".luau").string());

        auto readResult = asp::fs::readToString(path);
        if (readResult.isErr()) continue;

        auto metadataFileData = readResult.unwrap();
        auto parseResult = matjson::parse(metadataFileData);
        if (parseResult.isErr()) continue;

        auto json = parseResult.unwrap();

        ScriptEntry scriptEntry{};
        scriptEntry.name = json["name"].asString().unwrapOr("Error");
        scriptEntry.bondingLuaFilePath = (parent / extensionlessFilename + ".luau").string();

        m_scripts.push_back(scriptEntry);
    }

    // LUAU init stuff!
    m_luaVMState = luaL_newstate();
    if (m_luaVMState == nullptr) {
        log::error("Something has went terribly wrong and a Luau VM state could not be made.");
        return;
    }
    pushLuauFunctions();

}

#define luau_push_and_set_func(state, func, name) lua_pushcfunction(state, func, name); lua_setglobal(state, name);
#define luau_push_and_set_number(state, name, value) lua_pushnumber(state, value); lua_setglobal(state, name);

void ScriptsManager::pushLuauFunctions() {
    luau_push_and_set_func(m_luaVMState, luau_func_trace, "trace");
    luau_push_and_set_func(m_luaVMState, luau_func_debug, "debug");
    luau_push_and_set_func(m_luaVMState, luau_func_info, "info");
    luau_push_and_set_func(m_luaVMState, luau_func_warn, "warn");
    luau_push_and_set_func(m_luaVMState, luau_func_error, "error");
    luau_push_and_set_func(m_luaVMState, luau_func_addObject, "addObject");
    luau_push_and_set_func(m_luaVMState, luau_func_alert, "alert");

    // object ids
    luau_push_and_set_number(m_luaVMState, "OBJECT_ID_BLACK_GRADIENT_SQUARE", 1);
    luau_push_and_set_number(m_luaVMState, "OBJECT_ID_GRID_PATTERNED_TOP_SQUARE", 2);
}
void ScriptsManager::checkTestLuauProgram() {
    const char* prog = R"(

-- wassup brah
trace("Trace")
debug("Debug")
info("Info")
warn("Warning")
error("Error")

)";
    size_t szBytecode = 0;
    char* bytecode = luau_compile(prog, strlen(prog), 0, &szBytecode);
    int progRes = luau_load(m_luaVMState, "chunkname", bytecode, szBytecode, 0);
    free(bytecode);

    if (progRes != 0) {
        log::error("Could not compile a simple test program: ", progRes);
    }

    queueInMainThread([this]() {
        int pcallRes = lua_pcall(m_luaVMState, 0, 0, 0);
        if (pcallRes != 0) {
            log::error("Could not pcall");
        }
    });
}

void ScriptsManager::runLuauProgramFromPath(asp::fs::PathView path) {
    if (!asp::fs::exists(path)) return;

    auto readResult = asp::fs::readToString(path);
    if (readResult.isErr()) return;

    auto readStr = readResult.unwrap();
    size_t szBytecode = 0;
    char* bytecode = luau_compile(readStr.data(), readStr.size(), 0, &szBytecode);
    int progRes = luau_load(m_luaVMState, "i dont need a chunk name goddamnit", bytecode, szBytecode, 0);
    free(bytecode);

    if (progRes != 0) {
        log::error("Could not compile \"{}\": ", path, progRes);
    }

    queueInMainThread([this]() {
        int pcallRes = lua_pcall(m_luaVMState, 0, 0, 0);
        if (pcallRes != 0) {
            log::error("Could not pcall");
        }
    });
}

const std::string kValidCharacters = "qwertyuiopasdfghjklzxcvbnmQWERTYUIOPASDFGHJKLZXCVBNM12346567890 ";
std::string ScriptsManager::sanitizeScriptNameForFile(std::string_view name) {
    std::string ret = name.data();
    return ret;
}
Result<ub::ScriptEntry&, ScriptsManager::CreateNewScriptError> ScriptsManager::createNewScriptEntryFromName(std::string_view name) {
    // make sure we don't already have a script with the same name
    if (std::find_if(
        m_scripts.begin(),
        m_scripts.end(),
        [name](const auto& script) {
            return strtils::toLower(script.name) == strtils::toLower(name.data());
        }) != m_scripts.end()) {
        return Err(CNSERR_NAME_TAKEN);
    }

    ub::ScriptEntry scriptEntry{};
    scriptEntry.name = name;
    scriptEntry.bondingLuaFilePath = (Mod::get()->getSaveDir() / "scripts" / sanitizeScriptNameForFile(name) + ".luau").string();

    matjson::Value metadata{};
    metadata["name"] = name;

    std::string metadataStr = metadata.dump();
    auto writeJsonRes = utils::file::writeString(Mod::get()->getSaveDir() / "scripts" / sanitizeScriptNameForFile(name) + ".json", metadataStr);
    auto writeLuaRes = utils::file::writeString(Mod::get()->getSaveDir() / "scripts" / sanitizeScriptNameForFile(name) + ".luau", "-- Start writing your script!");

    m_scripts.push_back(scriptEntry);
    return Ok(m_scripts.back());
}
const std::vector<ub::ScriptEntry>& ScriptsManager::getAllScriptEntries() {
    return m_scripts;
}