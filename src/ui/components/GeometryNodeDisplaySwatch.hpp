#pragma once

#include <Geode/cocos/base_nodes/CCNode.h>
#include <Geode/ui/NineSlice.hpp>
#include <Geode/ui/Label.hpp>
#include "../../data/GeometryNode.hpp"

using namespace cocos2d;

namespace ub {
    class GeometryNodeDisplaySwatch : public CCNode {
    private:
        geode::NineSlice* m_bgSprite;
        geode::Label* m_label;
    public:
        static GeometryNodeDisplaySwatch* create();
        static GeometryNodeDisplaySwatch* create(const GeometryNode& gNode);
        bool init(geode::ZStringView title);
        bool init(const GeometryNode& gNode);

        void setOpacity(GLubyte val);
        GLubyte getOpacity();
    };
}