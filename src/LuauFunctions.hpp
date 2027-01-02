#pragma once

#include <lua.h>

int luau_func_trace(lua_State* state);
int luau_func_debug(lua_State* state);
int luau_func_info(lua_State* state);
int luau_func_warn(lua_State* state);
int luau_func_error(lua_State* state);
int luau_func_addObject(lua_State* state);
int luau_func_alert(lua_State* state);