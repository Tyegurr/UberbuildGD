#include "ToolbarCategoriesMenu.hpp"

using namespace ub;

ToolbarCategoriesMenu* ToolbarCategoriesMenu::create() {
    auto menu = new ToolbarCategoriesMenu();
    if (menu->init()) {
        menu->autorelease();
        return menu;
    }
    delete menu;
    return nullptr;
}
bool ToolbarCategoriesMenu::init() {
    if (!CCMenu::init()) return false;

    setAnchorPoint({ 0.f, 0.f });
    setContentSize({ 90.f, 90.f });
    setScale(0.9f);

    return true;
}