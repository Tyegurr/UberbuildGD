#pragma once

#include <Geode/cocos/base_nodes/CCNode.h>
#include "../../data/GeometryNode.hpp"
#include <Geode/ui/NineSlice.hpp>
#include <Geode/ui/Label.hpp>

using namespace cocos2d;

namespace ub {
    class GeometryNodeDisplay : public CCNode {
    private:
        GeometryNodeInstance* m_pInst;

        geode::NineSlice* m_pBgSpr;
        CCNode* m_pTitleBarNode;
        geode::NineSlice* m_pTitleBarColorCodeSprite;
        geode::Label* m_pTitleBarDisplayNameLabel;
        CCSprite* m_pTitleBarSeparatorSprite;
    public:
        static GeometryNodeDisplay* createWithInstance(GeometryNodeInstance* gNodeInst);
        bool init(GeometryNodeInstance* gNodeInst);
    };
}