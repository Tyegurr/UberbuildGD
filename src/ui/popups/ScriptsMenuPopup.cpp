#include "ScriptsMenuPopup.hpp"
#include "CreateNewScriptPopup.hpp"

using namespace ub;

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

    // macro lists menu
    m_scriptsListsMenu = CCMenu::create();
    m_scriptsListsMenu->setID("macro-lists");
    m_scriptsListsMenu->setAnchorPoint({0.f, 0.f});
    m_scriptsListsMenu->setPosition({10.f, 10.f});
    m_scriptsListsMenu->setContentHeight(m_mainLayer->getContentHeight() - titleBarContainer->getContentHeight() - (m_scriptsListsMenu->getPositionY()*2.f));
    m_scriptsListsMenu->setContentWidth(100.f);
    m_mainLayer->addChild(m_scriptsListsMenu);

    geode::NineSlice* macrosListBg = geode::NineSlice::create("square02b_001.png");
    macrosListBg->setID("background");
    macrosListBg->setContentSize(m_scriptsListsMenu->getContentSize() * 1.48f);
    macrosListBg->setScale(1.f / 1.48f);
    macrosListBg->setAnchorPoint({0.f, 0.f});
    macrosListBg->setColor({0, 0, 0});
    macrosListBg->setOpacity(50);
    m_scriptsListsMenu->addChild(macrosListBg);

    CCMenu* macroListsControlBar = CCMenu::create();
    macroListsControlBar->setID("control-bar");
    macroListsControlBar->setContentSize({ m_scriptsListsMenu->getContentWidth() - 5.f, 22.f });
    macroListsControlBar->setAnchorPoint({0.f, 0.f});
    macroListsControlBar->setPosition(2.5f, 0.f);
    macroListsControlBar->setLayout(
        geode::SimpleRowLayout::create()
            ->setMainAxisAlignment(geode::MainAxisAlignment::Even)
            ->setMainAxisScaling(geode::AxisScaling::ScaleDown)
            ->setGap(2.5f)
    );
    m_scriptsListsMenu->addChild(macroListsControlBar);

    geode::Label* newBtnLabel = geode::Label::create("New", "goldFont.fnt");
    newBtnLabel->setLimitLabelHeight(18.f);
    geode::NineSlice* newBtnBg = geode::NineSlice::create("GJ_button_01.png");
    newBtnBg->setContentSize({ newBtnLabel->getContentWidth(), 22.f });
    newBtnLabel->setPosition(newBtnBg->getContentSize()/2.f);
    newBtnLabel->setPositionY(newBtnLabel->getPositionY() + 1.35f);
    newBtnBg->addChild(newBtnLabel);
    CCMenuItemSpriteExtra* newBtn = CCMenuItemSpriteExtra::create(newBtnBg, m_scriptsListsMenu, menu_selector(ScriptsMenuPopup::onNewScriptBtn));
    newBtn->setID("new-button");
    macroListsControlBar->addChild(newBtn);

    geode::Label* importBtnLabel = geode::Label::create("Import", "goldFont.fnt");
    importBtnLabel->setLimitLabelHeight(18.f);
    geode::NineSlice* importBtnBg = geode::NineSlice::create("GJ_button_01.png");
    importBtnBg->setContentSize({ importBtnLabel->getContentWidth() - 14.f, 22.f });
    importBtnLabel->setPosition(importBtnBg->getContentSize()/2.f);
    importBtnLabel->setPositionY(importBtnLabel->getPositionY() + 1.35f);
    importBtnBg->addChild(importBtnLabel);
    CCMenuItemSpriteExtra* importBtn = CCMenuItemSpriteExtra::create(importBtnBg, m_scriptsListsMenu, nullptr);
    importBtn->setID("import-button");
    macroListsControlBar->addChild(importBtn);

    macroListsControlBar->updateLayout();

    // macro info menu
    m_scriptInfoMenu = CCMenu::create();
    m_scriptInfoMenu->setID("macro-info");
    m_scriptInfoMenu->setAnchorPoint({0.f, 0.f});
    m_scriptInfoMenu->setPosition({(m_scriptsListsMenu->getPositionX() * 1.5f) + m_scriptsListsMenu->getContentWidth(), m_scriptsListsMenu->getPositionY()});
    m_scriptInfoMenu->setContentSize({
        m_mainLayer->getContentWidth() - (m_scriptsListsMenu->getPositionX()*2.5f) - m_scriptsListsMenu->getContentWidth(),
        m_mainLayer->getContentHeight() - titleBarContainer->getContentHeight() - (m_scriptsListsMenu->getPositionY()*2.f)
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

    return true;
}

void ScriptsMenuPopup::onNewScriptBtn(CCObject *sender) {
    CreateNewScriptPopup::create(this)->show();
}
