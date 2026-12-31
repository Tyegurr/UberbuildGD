#include "ModCreditsPopup.hpp"
#include <Geode/loader/Mod.hpp>
#include <Geode/ui/NineSlice.hpp>
#include <Geode/ui/Label.hpp>

using namespace ub;
using namespace geode::cast;
using namespace cocos2d::extension;

ModCreditsPopup* ModCreditsPopup::create() {
    auto ret = new ModCreditsPopup();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool ModCreditsPopup::init() {
    if (!FLAlertLayer::init(nullptr, "", "", "Back", "", 300.f, false, 240.f, 1.f)) return false;

    CCScale9Sprite* background = typeinfo_cast<CCScale9Sprite*>(m_mainLayer->getChildByID("background"));
    if (!background) return false;
    background->setContentSize({ 400.f, 260.f });

    m_button2->getParent()->setVisible(false);
    m_button2->getParent()->setPositionX(3621.f); // move it away GET IT OUT OF HERE

    m_button1->getParent()->setPositionX(142.f);
    m_button1->getParent()->setPositionY(-58.f);

    CCSprite* logoFullShadowSpr = CCSprite::createWithSpriteFrameName("logo-full.png"_spr);
    logoFullShadowSpr->setColor({0, 0, 0});
    logoFullShadowSpr->setOpacity(100);
    logoFullShadowSpr->setID("logo-full-shadow");
    logoFullShadowSpr->setZOrder(2);
    logoFullShadowSpr->setAnchorPoint({1.f, 1.f});
    logoFullShadowSpr->setPosition({
        (background->getPositionX() + background->getContentWidth()/2.f) - 16.f,
        (background->getPositionY() + background->getContentHeight()/2.f) - 24.f
    });
    logoFullShadowSpr->setScale(0.55f);
    m_mainLayer->addChild(logoFullShadowSpr);
    CCSprite* logoFullSpr = CCSprite::createWithSpriteFrameName("logo-full.png"_spr);
    logoFullSpr->setID("logo-full");
    logoFullSpr->setZOrder(2);
    logoFullSpr->setAnchorPoint({1.f, 1.f});
    logoFullSpr->setPosition({
        (background->getPositionX() + background->getContentWidth()/2.f) - 16.f,
        (background->getPositionY() + background->getContentHeight()/2.f) - 20.f
    });
    logoFullSpr->setScale(0.55f);
    m_mainLayer->addChild(logoFullSpr);

    // supporters panel
    CCNode* supportersPanel = CCNode::create();
    supportersPanel->setZOrder(2);
    supportersPanel->setAnchorPoint({0.f, 1.f});
    supportersPanel->setPosition({
        (background->getPositionX() - background->getContentWidth()/2.f) + 16.f,
        (background->getPositionY() + background->getContentHeight()/2.f) - 16.f,
    });
    supportersPanel->setContentWidth(128.f);
    supportersPanel->setContentHeight(background->getContentHeight() - 32.f);
    supportersPanel->setID("supporters-and-special-thanks-panel");
    m_mainLayer->addChild(supportersPanel);

    geode::NineSlice* mySupportersPanelBg = geode::NineSlice::create("square02b_001.png");
    mySupportersPanelBg->setColor({0, 0, 0});
    mySupportersPanelBg->setOpacity(70);
    mySupportersPanelBg->setID("supporters-bg");
    mySupportersPanelBg->setAnchorPoint({0.f, 1.f});
    mySupportersPanelBg->setContentSize({
        supportersPanel->getContentWidth(),
        144.f
    });
    mySupportersPanelBg->setPosition({0.f, supportersPanel->getContentHeight()});
    supportersPanel->addChild(mySupportersPanelBg);

    geode::NineSlice* specialThanksPanelBg = geode::NineSlice::create("square02b_001.png");
    specialThanksPanelBg->setColor({0, 0, 0});
    specialThanksPanelBg->setOpacity(70);
    specialThanksPanelBg->setID("special-thanks-bg");
    specialThanksPanelBg->setAnchorPoint({0.f, 0.f});
    specialThanksPanelBg->setContentSize({
        supportersPanel->getContentWidth(),
        80.f
    });
    specialThanksPanelBg->setPosition({0.f, 0.f});
    supportersPanel->addChild(specialThanksPanelBg);

    geode::Label* mySupportersLbl = geode::Label::create("My Patrons :heart:", "bigFont.fnt");
    mySupportersLbl->setPosition({
        supportersPanel->getContentWidth()/2.f,
        supportersPanel->getContentHeight() - 14.f
    });
    mySupportersLbl->setLimitLabelWidth(supportersPanel->getContentWidth() - 18.f);
    mySupportersLbl->setID("my-supporters-label");
    mySupportersLbl->setScale(0.37f);
    supportersPanel->addChild(mySupportersLbl);

    geode::Label* specialThanksLbl = geode::Label::create("Special Thanks", "goldFont.fnt");
    specialThanksLbl->setPosition({
        supportersPanel->getContentWidth()/2.f,
        70.f
    });
    specialThanksLbl->setID("special-thanks-label");
    specialThanksLbl->setLimitLabelWidth(supportersPanel->getContentWidth() - 18.f);
    supportersPanel->addChild(specialThanksLbl);

    CCSprite* separatorLineSupporters = CCSprite::createWithSpriteFrameName("edit_vLine_001.png");
    separatorLineSupporters->setPosition({
        supportersPanel->getContentWidth()/2.f,
        supportersPanel->getContentHeight() - 25.f
    });
    separatorLineSupporters->setScaleY(1.5f);
    separatorLineSupporters->setID("separator-supporters");
    separatorLineSupporters->setRotation(90.f);
    supportersPanel->addChild(separatorLineSupporters);

    CCSprite* separatorLineSpecialThanks = CCSprite::createWithSpriteFrameName("edit_vLine_001.png");
    separatorLineSpecialThanks->setPosition({
        supportersPanel->getContentWidth()/2.f,
        58.f
    });
    separatorLineSpecialThanks->setScaleY(1.5f);
    separatorLineSpecialThanks->setID("separator-special-thanks");
    separatorLineSpecialThanks->setRotation(90.f);
    supportersPanel->addChild(separatorLineSpecialThanks);

    geode::Label* brontueByLbl = geode::Label::create("Uberbuild was brought to you by all my lovely Patreon + Ko-fi supporters.. And you!!! ty ty ty!!", "chatFont.fnt");
    brontueByLbl->setZOrder(2);
    brontueByLbl->setID("brontue-by-label");
    brontueByLbl->setBreakWords(true);
    brontueByLbl->setMaxWidth(316.f);
    brontueByLbl->setPosition({
        logoFullSpr->getPositionX() - (logoFullSpr->getContentWidth()/2.f)*logoFullSpr->getScale(),
        204.f
    });
    brontueByLbl->setScale(0.7f);
    m_mainLayer->addChild(brontueByLbl);

    CCSprite* tyegurrShadowSpr = CCSprite::createWithSpriteFrameName("tyegurr.png"_spr);
    tyegurrShadowSpr->setAnchorPoint({ 0.5f, 0.f });
    tyegurrShadowSpr->setScale(0.52f);
    tyegurrShadowSpr->setID("tyegurr-shadow");
    tyegurrShadowSpr->setZOrder(2);
    tyegurrShadowSpr->setPosition({ 331.f, 38.f });
    tyegurrShadowSpr->setOpacity(100);
    tyegurrShadowSpr->setColor({0, 0, 0});
    m_mainLayer->addChild(tyegurrShadowSpr);
    CCSprite* tyegurrSpr = CCSprite::createWithSpriteFrameName("tyegurr.png"_spr);
    tyegurrSpr->setAnchorPoint({ 0.5f, 0.f });
    tyegurrSpr->setScale(0.52f);
    tyegurrSpr->setZOrder(2);
    tyegurrSpr->setID("tyegurr");
    tyegurrSpr->setPosition({ 327.f, 38.f });
    m_mainLayer->addChild(tyegurrSpr);

    // socials
    CCMenu* socialsMenu = CCMenu::create();
    socialsMenu->setID("socials-menu");
    socialsMenu->setZOrder(2);
    socialsMenu->setPosition({236.f, 44.f});
    socialsMenu->setAnchorPoint({0.f, 0.f});
    socialsMenu->setLayout(
        geode::SimpleColumnLayout::create()
            ->setMainAxisAlignment(geode::MainAxisAlignment::Start)
            ->setMainAxisDirection(geode::AxisDirection::BottomToTop)
            ->setGap(4.f)
    );
    socialsMenu->setContentSize({36.f, 150.f});
    m_mainLayer->addChild(socialsMenu);

    CCSprite* youtubeBtnSpr = CCSprite::createWithSpriteFrameName("gj_ytIcon_001.png");
    CCMenuItemSpriteExtra* youtubeBtn = CCMenuItemSpriteExtra::create(youtubeBtnSpr, this, nullptr);
    youtubeBtn->setID("youtube-btn");
    socialsMenu->addChild(youtubeBtn);

    CCSprite* twitterBtnSpr = CCSprite::createWithSpriteFrameName("gj_twIcon_001.png");
    CCMenuItemSpriteExtra* twitterBtn = CCMenuItemSpriteExtra::create(twitterBtnSpr, this, nullptr);
    twitterBtn->setID("twitter-btn");
    socialsMenu->addChild(twitterBtn);

    CCSprite* patreonBtnSpr = CCSprite::createWithSpriteFrameName("patreon.png"_spr);
    CCMenuItemSpriteExtra* patreonBtn = CCMenuItemSpriteExtra::create(patreonBtnSpr, this, nullptr);
    patreonBtn->setID("patreon-btn");
    socialsMenu->addChild(patreonBtn);

    CCSprite* kofiBtnSpr = CCSprite::createWithSpriteFrameName("kofi.png"_spr);
    CCMenuItemSpriteExtra* kofiBtn = CCMenuItemSpriteExtra::create(kofiBtnSpr, this, menu_selector(ModCreditsPopup::onKofiBtn));
    kofiBtn->setID("kofi-btn");
    socialsMenu->addChild(kofiBtn);

    socialsMenu->updateLayout();

    // final message label
    geode::Label* finalMsgLbl = geode::Label::create("Thanks for using my mods, means a lot.\nUh... Why not go create something with the tools I gave you, eh?\nBut seriously, thank you.", "chatFont.fnt");
    finalMsgLbl->setOpacity(200);
    finalMsgLbl->setAnchorPoint({0.f, 0.f});
    finalMsgLbl->setBreakWords(true);
    finalMsgLbl->setScale(0.64f);
    finalMsgLbl->setID("final-message-one-last-thing");
    finalMsgLbl->setMaxWidth(m_button1->getContentWidth() / finalMsgLbl->getScale());
    finalMsgLbl->setPosition({386.f, 86.f});
    finalMsgLbl->setZOrder(2);
    m_mainLayer->addChild(finalMsgLbl);

    return true;
}

void ModCreditsPopup::onKofiBtn(CCObject* sender) {
    geode::utils::web::openLinkInBrowser("https://ko-fi.com/tyegurr");
}
