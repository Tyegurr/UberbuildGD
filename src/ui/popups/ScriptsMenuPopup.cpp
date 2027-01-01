#include "ScriptsMenuPopup.hpp"
#include "CreateNewScriptPopup.hpp"

using namespace ub;

ScriptsMenuPopupScriptEntryItem *ScriptsMenuPopupScriptEntryItem::create(std::string_view label, CCObject* target, SEL_MenuHandler selector) {
    auto ret = new ScriptsMenuPopupScriptEntryItem();
    if (ret->init(label, target, selector)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool ScriptsMenuPopupScriptEntryItem::init(std::string_view label, CCObject* target, SEL_MenuHandler selector) {
    if (!CCMenuItem::init()) return false;

    setTarget(target, selector);

    setContentSize({ 120.f, 20.f });

    m_bg = geode::NineSlice::create("square02b_001.png");
    m_bg->setID("background");
    m_bg->setColor({0, 0, 0});
    m_bg->setOpacity(70);
    m_bg->setContentSize(getContentSize() * 1.5f);
    m_bg->setAnchorPoint({0.f, 0.f});
    m_bg->setScale(1.f / 1.5f);
    addChild(m_bg);

    m_label = geode::Label::create(label.data(), "bigFont.fnt");
    m_label->setAnchorPoint({0.f, 0.5f});
    m_label->setID("label");
    m_label->setPosition({ 3.f, getContentHeight()/2.f });
    m_label->setLimitLabelWidth(getContentWidth() - 23.f, 0.8f);
    addChild(m_label);

    return true;
}

void ScriptsMenuPopupScriptEntryItem::setContentWidth(float width) {
    CCMenuItem::setContentWidth(width);

    m_bg->setContentWidth(width * 1.5f);
    m_label->setLimitLabelWidth(getContentWidth() - 23.f);
}


ScriptsMenuPopup* ScriptsMenuPopup::create() {
    auto ret = new ScriptsMenuPopup();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool ScriptsMenuPopup::init() {
    if (!geode::Popup::init(400.f, 260.f)) return false;

    // remake the title because i am feeling like a stubborn badass
    CCNode* titleBarContainer = CCNode::create();
    titleBarContainer->setID("title-bar-container");
    titleBarContainer->setContentSize({ m_mainLayer->getContentWidth(), 36.f });
    titleBarContainer->setAnchorPoint({0.f, 1.f});
    titleBarContainer->setPosition({0.f, m_mainLayer->getContentHeight() - 4.f});
    m_mainLayer->addChild(titleBarContainer);

    geode::Label* titleLabel = geode::Label::create("Scripts", "goldFont.fnt");
    titleLabel->setID("title-label");
    titleLabel->setLimitLabelHeight(titleBarContainer->getContentHeight());
    titleLabel->setPosition(titleBarContainer->getContentSize() / 2.f);
    titleBarContainer->addChild(titleLabel);

    CCSprite* titleBarSeparator = CCSprite::createWithSpriteFrameName("edit_vLine_001.png");
    titleBarSeparator->setID("title-bar-separator");
    titleBarSeparator->setRotation(90.f);
    titleBarSeparator->setScaleY(4.8f);
    titleBarSeparator->setColor({0, 0, 0});
    titleBarSeparator->setOpacity(50);
    titleBarSeparator->setPosition({
        titleBarContainer->getContentWidth()/2.f,
        0.f
    });
    titleBarContainer->addChild(titleBarSeparator);

    // script lists menu
    m_scriptsListMenu = CCMenu::create();
    m_scriptsListMenu->setID("scripts-list");
    m_scriptsListMenu->setAnchorPoint({0.f, 0.f});
    m_scriptsListMenu->setPosition({10.f, 10.f});
    m_scriptsListMenu->setContentHeight(m_mainLayer->getContentHeight() - titleBarContainer->getContentHeight() - (m_scriptsListMenu->getPositionY()*2.f));
    m_scriptsListMenu->setContentWidth(100.f);
    m_mainLayer->addChild(m_scriptsListMenu);

    geode::NineSlice* macrosListBg = geode::NineSlice::create("square02b_001.png");
    macrosListBg->setID("background");
    macrosListBg->setContentSize(m_scriptsListMenu->getContentSize() * 1.48f);
    macrosListBg->setScale(1.f / 1.48f);
    macrosListBg->setAnchorPoint({0.f, 0.f});
    macrosListBg->setColor({0, 0, 0});
    macrosListBg->setOpacity(50);
    m_scriptsListMenu->addChild(macrosListBg);

    CCMenu* macroListsControlBar = CCMenu::create();
    macroListsControlBar->setID("control-bar");
    macroListsControlBar->setContentSize({ m_scriptsListMenu->getContentWidth() - 5.f, 22.f });
    macroListsControlBar->setAnchorPoint({0.f, 0.f});
    macroListsControlBar->setPosition(2.5f, 0.f);
    macroListsControlBar->setLayout(
        geode::SimpleRowLayout::create()
            ->setMainAxisAlignment(geode::MainAxisAlignment::Even)
            ->setMainAxisScaling(geode::AxisScaling::ScaleDown)
            ->setGap(2.5f)
    );
    m_scriptsListMenu->addChild(macroListsControlBar);

    geode::Label* newBtnLabel = geode::Label::create("New", "goldFont.fnt");
    newBtnLabel->setLimitLabelHeight(18.f);
    geode::NineSlice* newBtnBg = geode::NineSlice::create("GJ_button_01.png");
    newBtnBg->setContentSize({ newBtnLabel->getContentWidth(), 22.f });
    newBtnLabel->setPosition(newBtnBg->getContentSize()/2.f);
    newBtnLabel->setPositionY(newBtnLabel->getPositionY() + 1.35f);
    newBtnBg->addChild(newBtnLabel);
    CCMenuItemSpriteExtra* newBtn = CCMenuItemSpriteExtra::create(newBtnBg, m_scriptsListMenu, menu_selector(ScriptsMenuPopup::onNewScriptBtn));
    newBtn->setID("new-button");
    macroListsControlBar->addChild(newBtn);

    geode::Label* importBtnLabel = geode::Label::create("Import", "goldFont.fnt");
    importBtnLabel->setLimitLabelHeight(18.f);
    geode::NineSlice* importBtnBg = geode::NineSlice::create("GJ_button_01.png");
    importBtnBg->setContentSize({ importBtnLabel->getContentWidth() - 14.f, 22.f });
    importBtnLabel->setPosition(importBtnBg->getContentSize()/2.f);
    importBtnLabel->setPositionY(importBtnLabel->getPositionY() + 1.35f);
    importBtnBg->addChild(importBtnLabel);
    CCMenuItemSpriteExtra* importBtn = CCMenuItemSpriteExtra::create(importBtnBg, m_scriptsListMenu, nullptr);
    importBtn->setID("import-button");
    macroListsControlBar->addChild(importBtn);

    macroListsControlBar->updateLayout();

    m_scriptsListScrollLayer = alpha::ui::AdvancedScrollLayer::create({
        m_scriptsListMenu->getContentWidth() - 10.f,
        m_scriptsListMenu->getContentHeight() - macroListsControlBar->getContentHeight() - 2.f
    });
    m_scriptsListScrollLayer->setHorizontalScroll(false);
    m_scriptsListScrollLayer->setVerticalScroll(true);
    m_scriptsListScrollLayer->setVerticalScrollWheel(true);
    m_scriptsListScrollLayer->setAnchorPoint({0.f, 1.f,});
    m_scriptsListScrollLayer->setPosition({0.f, m_scriptsListMenu->getContentHeight()-2.f});
    m_scriptsListScrollLayer->setID("scroll-layer");
    m_scriptsListMenu->addChild(m_scriptsListScrollLayer);

    m_scriptsListScrollMenu = CCMenu::create();
    m_scriptsListScrollMenu->setContentWidth(m_scriptsListScrollLayer->getContentWidth());
    m_scriptsListScrollMenu->setContentHeight(0.f);
    m_scriptsListScrollMenu->setAnchorPoint({0.f, 1.f});
    m_scriptsListScrollMenu->setPosition({0.f, 0.f});
    m_scriptsListScrollMenu->setID("scroll-menu");
    m_scriptsListScrollMenu->setLayout(
        geode::SimpleColumnLayout::create()
            ->setMainAxisAlignment(geode::MainAxisAlignment::Start)
            ->setCrossAxisAlignment(geode::CrossAxisAlignment::Start)
            ->setMainAxisDirection(geode::AxisDirection::TopToBottom)
            ->setMainAxisScaling(geode::AxisScaling::None)
            ->setGap(4.f)
            ->setPadding({2.f, 0.f, 0.f, 0.f})
    );
    m_scriptsListScrollLayer->getContentLayer()->addChild(m_scriptsListScrollMenu);

    m_scriptsListScrollBar = alpha::ui::AdvancedScrollBar::create(m_scriptsListScrollLayer, alpha::ui::ScrollOrientation::Vertical);
    m_scriptsListScrollBar->setContentHeight(m_scriptsListMenu->getContentHeight()-macroListsControlBar->getContentHeight());
    m_scriptsListScrollBar->setPosition({
        m_scriptsListMenu->getContentWidth() - 5.f,
        m_scriptsListScrollLayer->getPositionY() - m_scriptsListScrollLayer->getContentHeight()/2.f
    });
    m_scriptsListScrollBar->setContentWidth(10.f);
    m_scriptsListScrollBar->setID("scroll-bar");
    m_scriptsListMenu->addChild(m_scriptsListScrollBar);

    // script info menu
    m_scriptInfoMenu = CCMenu::create();
    m_scriptInfoMenu->setID("macro-info");
    m_scriptInfoMenu->setAnchorPoint({0.f, 0.f});
    m_scriptInfoMenu->setPosition({(m_scriptsListMenu->getPositionX() * 1.5f) + m_scriptsListMenu->getContentWidth(), m_scriptsListMenu->getPositionY()});
    m_scriptInfoMenu->setContentSize({
        m_mainLayer->getContentWidth() - (m_scriptsListMenu->getPositionX()*2.5f) - m_scriptsListMenu->getContentWidth(),
        m_mainLayer->getContentHeight() - titleBarContainer->getContentHeight() - (m_scriptsListMenu->getPositionY()*2.f)
    });
    m_mainLayer->addChild(m_scriptInfoMenu);

    geode::NineSlice* macroInfoMenuBg = geode::NineSlice::create("square02b_001.png");
    macroInfoMenuBg->setID("background");
    macroInfoMenuBg->setAnchorPoint({0.f, 0.f});
    macroInfoMenuBg->setContentSize(m_scriptInfoMenu->getContentSize() * 1.48f);
    macroInfoMenuBg->setColor({0, 0, 0});
    macroInfoMenuBg->setOpacity(50);
    macroInfoMenuBg->setScale(1.f / 1.48f);
    m_scriptInfoMenu->addChild(macroInfoMenuBg);

    m_scriptNotSelectedLabel = geode::Label::create("Please select or make\na new script!", "goldFont.fnt");
    m_scriptNotSelectedLabel->setID("macro-not-selected-label");
    m_scriptNotSelectedLabel->setLimitLabelWidth(m_scriptInfoMenu->getContentWidth() - 56.f);
    m_scriptNotSelectedLabel->setAlignment(geode::Label::Alignment::Center);
    m_scriptNotSelectedLabel->setPosition(m_scriptInfoMenu->getContentSize() / 2.f);
    m_scriptInfoMenu->addChild(m_scriptNotSelectedLabel);

    addNewScriptEntry("test entry");

    return true;
}

void ScriptsMenuPopup::onNewScriptBtn(CCObject *sender) {
    CreateNewScriptPopup::create(this)->show();
}

void ScriptsMenuPopup::addNewScriptEntry(std::string_view label) {
    ScriptsMenuPopupScriptEntryItem* item = ScriptsMenuPopupScriptEntryItem::create(label, this, nullptr);
    if (!item) {
        geode::log::error("Something has gone terribly wrong creating a ScriptsMenuPopupScriptEntryItem menu item");
        return;
    }
    if (!m_scriptsListScrollLayer) {
        geode::log::error("You are terrible at this..");
        return;
    }

    item->setContentWidth(m_scriptsListScrollLayer->getContentWidth()-2.f);

    m_scriptsListScrollMenu->addChild(item);
    m_scriptsListScrollMenu->setContentHeight(m_scriptsListScrollMenu->getContentHeight() + item->getContentHeight() + 4.f+2.f);
    m_scriptsListScrollMenu->setPositionY(m_scriptsListScrollMenu->getContentHeight());
    m_scriptsListScrollLayer->getContentLayer()->setContentHeight(m_scriptsListScrollMenu->getContentHeight());
    m_scriptsListScrollMenu->updateLayout();
}
