#pragma once

#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/ui/NineSlice.hpp>
#include "../data/GeometryNode.hpp"
#include "../ui/editor/GeometryNodeLayer.hpp"

using namespace geode::prelude;
using namespace cocos2d;

namespace ub {
    class $modify(UBLevelEditorLayer, LevelEditorLayer) {
        struct Fields {
            geode::NineSlice* m_tempGeoNodeGhost;
        };

        bool init(GJGameLevel* lvl, bool showUI);
    
    public:
        void makeGeoNodeGhost();
        void deleteGeoNodeGhost();
        void moveGeoNodeGhost(const CCPoint& position);
    };
}