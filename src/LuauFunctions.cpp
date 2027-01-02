#include "LuauFunctions.hpp"
#include <Geode/loader/Log.hpp>

using namespace geode;

// luau stuff
int luau_func_trace(lua_State* state) {
    std::string outputMsg = "";
    int totalArgs = lua_gettop(state);
    for (int i = 1; i <= totalArgs; i++) {
        if (!lua_isstring(state, i) && !lua_isnumber(state, i)) continue;
        if (lua_isstring(state, i) || lua_isnumber(state, i)) {
            size_t szStr;
            const char* str = lua_tolstring(state, i, &szStr);
            outputMsg += str;
            if (i < totalArgs)
                outputMsg += " ";
        }
    }
    log::trace("[Scripting] {}", outputMsg);
    return 0;
}
int luau_func_debug(lua_State* state) {
    std::string outputMsg = "";
    int totalArgs = lua_gettop(state);
    for (int i = 1; i <= totalArgs; i++) {
        if (!lua_isstring(state, i) && !lua_isnumber(state, i)) continue;
        if (lua_isstring(state, i) || lua_isnumber(state, i)) {
            size_t szStr;
            const char* str = lua_tolstring(state, i, &szStr);
            outputMsg += str;
            if (i < totalArgs)
                outputMsg += " ";
        }
    }
    log::debug("[Scripting] {}", outputMsg);
    return 0;
}
int luau_func_info(lua_State* state) {
    std::string outputMsg = "";
    int totalArgs = lua_gettop(state);
    for (int i = 1; i <= totalArgs; i++) {
        if (!lua_isstring(state, i) && !lua_isnumber(state, i)) continue;
        if (lua_isstring(state, i) || lua_isnumber(state, i)) {
            size_t szStr;
            const char* str = lua_tolstring(state, i, &szStr);
            outputMsg += str;
            if (i < totalArgs)
                outputMsg += " ";
        }
    }
    log::info("[Scripting] {}", outputMsg);
    return 0;
}
int luau_func_warn(lua_State* state) {
    std::string outputMsg = "";
    int totalArgs = lua_gettop(state);
    for (int i = 1; i <= totalArgs; i++) {
        if (!lua_isstring(state, i) && !lua_isnumber(state, i)) continue;
        if (lua_isstring(state, i) || lua_isnumber(state, i)) {
            size_t szStr;
            const char* str = lua_tolstring(state, i, &szStr);
            outputMsg += str;
            if (i < totalArgs)
                outputMsg += " ";
        }
    }
    log::warn("[Scripting] {}", outputMsg);
    return 0;
}
int luau_func_error(lua_State* state) {
    std::string outputMsg = "";
    int totalArgs = lua_gettop(state);
    for (int i = 1; i <= totalArgs; i++) {
        if (!lua_isstring(state, i) && !lua_isnumber(state, i)) continue;
        if (lua_isstring(state, i) || lua_isnumber(state, i)) {
            size_t szStr;
            const char* str = lua_tolstring(state, i, &szStr);
            outputMsg += str;
            if (i < totalArgs)
                outputMsg += " ";
        }
    }
    log::error("[Scripting] {}", outputMsg);
    return 0;
}
int luau_func_addObject(lua_State* state) {
    int totalArgs = lua_gettop(state);
    if (totalArgs < 3) return 1;

    int objectId = lua_tointeger(state, 1);
    double xPos = lua_tonumber(state, 2);
    double yPos = lua_tonumber(state, 3);

    LevelEditorLayer::get()->createObject(objectId, { static_cast<float>(xPos), static_cast<float>(yPos) }, false);
    return 0;
}
int luau_func_alert(lua_State* state) {
    int totalArgs = lua_gettop(state);
    if (totalArgs == 2) {
        const char* title = lua_tostring(state, 1);
        std::string desc = lua_tostring(state, 2);
        FLAlertLayer::create(title, desc, "Ok")->show();
    }
    return 1;
}