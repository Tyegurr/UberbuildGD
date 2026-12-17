#pragma once

#include <Geode/cocos/menu_nodes/CCMenu.h>
#include "../../data/GeometryNode.hpp"

using namespace cocos2d;

namespace ub {
    class NodeSwatchContainer : public CCMenu {
    private:
        const float m_kPadding = 0.f;
        bool m_justCreated = true;
        float m_lastXPutPos = 0.f;
        float m_lastYPutPos = 0.f;
    public:
        static NodeSwatchContainer* create();
        bool init();

        void addDummySwatch();
        void addSwatch(const GeometryNode& gNode);
    };
}