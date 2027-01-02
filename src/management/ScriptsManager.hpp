#pragma once

#include "../data/ScriptEntry.hpp"
#include <Geode/Result.hpp>
#include <vector>
#include <lua.h>

using geode::Result;
using geode::Ok;
using geode::Err;

namespace ub::man {
    class ScriptsManager {
    protected:
        ScriptsManager();
        static ScriptsManager* s_pInstance;
        std::vector<ScriptEntry> m_scripts{};
        lua_State* m_luaVMState;
    public:
        enum CreateNewScriptError {
            CNSERR_NAME_TAKEN = 0
        };

        static ScriptsManager* get();
        void init();
        void pushLuauFunctions();
        void checkTestLuauProgram();
        void runLuauProgramFromPath(asp::fs::PathView path);

        std::string sanitizeScriptNameForFile(std::string_view name);
        Result<ScriptEntry&, CreateNewScriptError> createNewScriptEntryFromName(std::string_view name);
        const std::vector<ScriptEntry>& getAllScriptEntries();
    };
}