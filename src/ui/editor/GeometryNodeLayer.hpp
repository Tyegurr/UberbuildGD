#pragma once

#include <Geode/cocos/layers_scenes_transitions_nodes/CCLayer.h>

using namespace cocos2d;

namespace ub::ui::editor {
    class GeometryNodeLayer : public CCLayer {
    public:
        static GeometryNodeLayer* create();
        bool init();
    };
}