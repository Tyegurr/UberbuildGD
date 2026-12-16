#pragma once

#include <Geode/cocos/base_nodes/CCNode.h>
#include <Geode/ui/NineSlice.hpp>
#include <Geode/utils/ZStringView.hpp>

using namespace cocos2d;

namespace ub {
    class SwappableNineSlice : public CCNode {
    private:
        geode::NineSlice* m_currentNineSlice = nullptr;

        void _makeNewNineSlice(geode::ZStringView file);
    public:
        static SwappableNineSlice* create(geode::ZStringView file, const CCSize& size);
        bool init(geode::ZStringView file, const CCSize& size);

        void swapNineSlice(geode::ZStringView file);
    };
}