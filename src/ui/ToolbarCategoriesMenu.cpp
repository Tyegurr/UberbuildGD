#include "ToolbarCategoriesMenu.hpp"
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/ui/Layout.hpp>
#include <Geode/ui/Label.hpp>

using namespace ub;
using namespace geode::cast;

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

    setTouchEnabled(true);
    
    m_scrollLayer = alpha::ui::AdvancedScrollLayer::create({ 78.f, 90.f });
    m_scrollLayer->setAnchorPoint({ 0.f, 0.f });
    addChild(m_scrollLayer);

    geode::RowLayout* newLayout = geode::RowLayout::create();
    newLayout->setGap(0.f);
    newLayout->setGrowCrossAxis(true);
    newLayout->setAxisAlignment(geode::AxisAlignment::Center);
    newLayout->setCrossAxisAlignment(geode::AxisAlignment::End);
    newLayout->ignoreInvisibleChildren(false);
    newLayout->setPadding({ 0.f, 0.f, 0.f, 0.f });

    m_contentNode = CCMenu::create();
    m_contentNode->setAnchorPoint({ 0.f, 0.f });
    m_contentNode->setLayout(newLayout);
    m_contentNode->setContentSize({ 78.f, 90.f });
    m_contentNode->setPosition({ 0.f, 0.f });
    m_scrollLayer->addChild(m_contentNode);

    m_scrollBar = alpha::ui::AdvancedScrollBar::create(m_scrollLayer, alpha::ui::ScrollOrientation::Vertical);
    m_scrollBar->setPosition({ getContentWidth() - 6.f, m_scrollLayer->getContentHeight()/2.f });
    addChild(m_scrollBar);

    return true;
}

void ToolbarCategoriesMenu::createNewLabelledButton(std::string_view label, bool wideBtn, std::function<void()> callback) {
    SwappableNineSlice* spr = SwappableNineSlice::create("GJ_button_04.png", { wideBtn ? 83.5f : 39.f, 39.f });

    geode::Label* pLbl = geode::Label::create(std::string(label), "bigFont.fnt");
    pLbl->setPosition({ spr->getContentWidth()/2.f, spr->getContentHeight()/2.f });
    pLbl->setZOrder(1);
    pLbl->setLimitLabelWidth(spr->getContentWidth() * 0.88f, 1.f, 0.f);
    spr->addChild(pLbl);

    CCMenuItemSpriteExtra* mise = CCMenuItemSpriteExtra::create(spr, this, menu_selector(ToolbarCategoriesMenu::_onToolbarButton));
    m_contentNode->addChild(mise);
    _totalUpdateLayout();

    m_buttonCallbacks.push_back(callback);

    _updateSelectedButton();
}
void ToolbarCategoriesMenu::createNewIconicButton(std::string_view file, bool withSpriteFrameName, bool wideBtn, std::function<void()> callback) {
    SwappableNineSlice* spr = SwappableNineSlice::create("GJ_button_04.png", { wideBtn ? 83.5f : 39.f, 39.f });

    if (withSpriteFrameName) {
        CCSprite* pSubSpr = CCSprite::createWithSpriteFrameName(file.data());
        pSubSpr->setZOrder(1);
        pSubSpr->setPosition({ spr->getContentWidth()/2.f, spr->getContentHeight()/2.f });
        spr->addChild(pSubSpr);
    }

    CCMenuItemSpriteExtra* mise = CCMenuItemSpriteExtra::create(spr, this, menu_selector(ToolbarCategoriesMenu::_onToolbarButton));
    m_contentNode->addChild(mise);
    _totalUpdateLayout();

    m_buttonCallbacks.push_back(callback);

    _updateSelectedButton();
}

void ToolbarCategoriesMenu::_totalUpdateLayout() {
    m_contentNode->updateLayout();
    m_scrollLayer->getContentLayer()->setContentHeight(m_contentNode->getContentHeight());
}
void ToolbarCategoriesMenu::_updateSelectedButton() {
    int i = 0;
    for (auto* child : m_contentNode->getChildrenExt()) {
        CCMenuItemSpriteExtra* mise = typeinfo_cast<CCMenuItemSpriteExtra*>(child);
        if (!mise) continue;

        if (m_currentModeID == i) {
            if (m_lastModeID != m_currentModeID) {
                CCMenuItemSpriteExtra* preMise = typeinfo_cast<CCMenuItemSpriteExtra*>(m_contentNode->getChildByIndex(m_lastModeID));
                if (!preMise) continue;
                SwappableNineSlice* preSns = typeinfo_cast<SwappableNineSlice*>(preMise->m_pNormalImage);
                if (!preSns) continue;

                preSns->swapNineSlice("GJ_button_04.png");
            }

            SwappableNineSlice* sns = typeinfo_cast<SwappableNineSlice*>(mise->m_pNormalImage);
            if (!sns) continue;

            sns->swapNineSlice("GJ_button_02.png");

            m_lastModeID = i;
            break;
        }
        i++;
    }
}
void ToolbarCategoriesMenu::_onToolbarButton(CCObject* sender) {
    CCMenuItemSpriteExtra* miseSender = typeinfo_cast<CCMenuItemSpriteExtra*>(sender);
    if (!miseSender) return;
    
    for (int i = 0; i < m_contentNode->getChildrenCount(); i++) {
        CCObject* childUncast = m_contentNode->getChildByIndex(i);
        CCMenuItemSpriteExtra* childMise = typeinfo_cast<CCMenuItemSpriteExtra*>(childUncast);
        if (!childMise) continue;

        if (childMise == miseSender) {
            m_currentModeID = i;
            if (i < m_buttonCallbacks.size())
                m_buttonCallbacks[i]();
            _updateSelectedButton();
            break;
        }
    }
}

bool ToolbarCategoriesMenu::ccTouchBegan(CCTouch* pTouch, CCEvent* pEvent) {
    return false;
}