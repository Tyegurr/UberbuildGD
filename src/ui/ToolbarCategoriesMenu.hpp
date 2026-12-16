#pragma once

#include <Geode/cocos/menu_nodes/CCMenu.h>
#include <Geode/ui/NineSlice.hpp>
#include <alphalaneous.alphas-ui-pack/API.hpp>
#include "components/SwappableNineSlice.hpp"

using namespace cocos2d;

namespace ub {
    /// @brief Another case of "Oh god i might break some other's mod let's try to work this out together"
    class ToolbarCategoriesMenu : public CCMenu {
    private:
        alpha::ui::AdvancedScrollLayer* m_scrollLayer;
        alpha::ui::AdvancedScrollBar* m_scrollBar;
        CCNode* m_contentNode;
        int m_lastModeID = 0;
        int m_currentModeID = 0;
        const float m_padding = 3.5f;
        std::vector<std::function<void()>> m_buttonCallbacks{};

        void _totalUpdateLayout();
        void _updateSelectedButton();
        void _onToolbarButton(CCObject* sender);
    public:
        static ToolbarCategoriesMenu* create();
        bool init();

        void createNewLabelledButton(std::string_view label, bool wideBtn, std::function<void()> callback);
        void createNewIconicButton(std::string_view file, bool withSpriteFrameName, bool wideBtn, std::function<void()> callback);

        bool ccTouchBegan(CCTouch* pTouch, CCEvent* pEvent);
    };
};