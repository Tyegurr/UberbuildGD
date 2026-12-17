#pragma once

#include <Geode/cocos/menu_nodes/CCMenu.h>
#include "../../data/GeometryNode.hpp"
#include "GeometryNodeDisplaySwatch.hpp"
#include <alphalaneous.alphas-ui-pack/API.hpp>

using namespace cocos2d;

namespace ub {
    class NodeSwatchContainer;

    class NSCDragNDropTouchCatcher : public CCMenu {
    private:
        NodeSwatchContainer* m_pNsc;
    public:
        static NSCDragNDropTouchCatcher* create(NodeSwatchContainer* pNsc);
        bool init(NodeSwatchContainer* pNsc);
        bool ccTouchBegan(CCTouch* pTouch, CCEvent* pEvent) override;
        void ccTouchMoved(CCTouch* pTouch, CCEvent* pEvent) override;
        void ccTouchEnded(CCTouch* pTouch, CCEvent* pEvent) override;
    };

    class NodeSwatchContainer : public CCMenu {
    private:
        const float m_kPadding = 0.75f;
        bool m_justCreated = true;
        float m_lastXPutPos = m_kPadding;
        float m_lastYPutPos = m_kPadding;
        alpha::ui::AdvancedScrollLayer* m_parentScrolllayer;
        bool m_bDraggingSwatch = false;
        GeometryNodeDisplaySwatch* m_pCurrentSwatchDragging = nullptr;
        CCPoint m_currentSwatchOGPos;
        CCPoint m_currentSwatchTargetPos;
        CCPoint m_ghostDragPos;
        CCPoint m_currentSwatchVelocity;
        std::vector<float> m_swatchesNormalTimes{};
        std::vector<GeometryNodeDisplaySwatch*> m_swatchesReturningToNormal{};
        NSCDragNDropTouchCatcher* m_pCurrentTouchCatcher;
        bool m_bFingeringLEL;

        // swatch drag physics
        float m_fSwatchRotationAcceleration = 0.f;

        std::vector<CCNode*> _getAllVisibleNodes();
        bool _isActuallyVisible();
    public:
        static NodeSwatchContainer* create(alpha::ui::AdvancedScrollLayer* parentScrollLayer);
        bool init(alpha::ui::AdvancedScrollLayer* parentScrollLayer);

        void addDummySwatch();
        void addSwatch(const GeometryNode& gNode);

        void update(float dt) override;

        bool ccTouchBegan(CCTouch* pTouch, CCEvent* pEvent) override;
        void ccTouchMoved(CCTouch* pTouch, CCEvent* pEvent) override;
        void ccTouchEnded(CCTouch* pTouch, CCEvent* pEvent) override;
    };
}