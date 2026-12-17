#pragma once

#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/ui/NineSlice.hpp>

using namespace geode::prelude;
using namespace cocos2d;

namespace ub {
    class $modify(UBLevelEditorLayer, LevelEditorLayer) {
        struct Fields {
            CCNode* m_geoNodesContainer;
            geode::NineSlice* m_tempGeoNodeGhost;
        };

        bool init(GJGameLevel* lvl, bool showUI);
    
    public:
        CCNode* getGeoNodesContainer();
        void makeGeoNodeGhost();
        void deleteGeoNodeGhost();
        void moveGeoNodeGhost(const CCPoint& position);
    };
}