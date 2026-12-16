#pragma once

#include <Geode/cocos/menu_nodes/CCMenu.h>
#include <Geode/ui/ScrollLayer.hpp>
#include <Geode/ui/Scrollbar.hpp>

using namespace cocos2d;

namespace ub {
    /// @brief Another case of "Oh god i might break some other's mod let's try to work this out together"
    class ToolbarCategoriesMenu : public CCMenu {
    private:
        geode::ScrollLayer* m_scrollLayer;
    public:
        static ToolbarCategoriesMenu* create();
        bool init();
    };
};