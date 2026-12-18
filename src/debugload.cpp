#ifndef WHAT

#include <Geode/Geode.hpp>
#include <Geode/loader/Hook.hpp>
#include <Geode/utils/random.hpp>
#include <Windows.h>
#include <Geode/modify/CCNode.hpp>

using namespace geode::prelude;

#define quickMakeHook(func, det) { auto ret = Mod::get()->hook(reinterpret_cast<void*>(&func), &det, "anonymous", tulip::hook::TulipConvention::Default); }

void DTOUR_glClear(GLbitfield mask) { }

$on_mod(Loaded) {
    //quickMakeHook(glClear, DTOUR_glClear);
}

#endif