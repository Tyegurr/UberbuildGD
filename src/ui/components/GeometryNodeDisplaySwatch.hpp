#pragma once

#include <Geode/cocos/base_nodes/CCNode.h>
#include <Geode/ui/NineSlice.hpp>
#include <Geode/ui/Label.hpp>
#include <Geode/cocos/layers_scenes_transitions_nodes/CCLayer.h>
#include "../../data/GeometryNode.hpp"

using namespace cocos2d;

namespace ub {
    class GeometryNodeDisplaySwatch : public CCNodeRGBA {
    private:
        geode::NineSlice* m_bgSprite;
        geode::Label* m_label;
        geode::NineSlice* m_categoryColorCode;
        bool m_isDummy = true;
        GeometryNode m_geoNode;
    public:
        static GeometryNodeDisplaySwatch* create(float width);
        static GeometryNodeDisplaySwatch* create(float width, const GeometryNode& gNode);
        bool init(float width, geode::ZStringView title);
        bool init(float width, const GeometryNode& gNode);
        bool isDummy();
        GeometryNode getGeometryNode();
    };
}