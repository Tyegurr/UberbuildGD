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
        static GeometryNodeDisplaySwatch* create();
        static GeometryNodeDisplaySwatch* create(const GeometryNode& gNode);
        bool init(geode::ZStringView title);
        bool init(const GeometryNode& gNode);
        bool isDummy();
        GeometryNode getGeometryNode();
    };
}