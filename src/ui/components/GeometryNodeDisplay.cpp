#include "GeometryNodeDisplay.hpp"
#include <Geode/loader/Mod.hpp>

using namespace ub;

GeometryNodeDisplay* GeometryNodeDisplay::createWithInstance(GeometryNodeInstance* gNodeInst) {
    auto ret = new GeometryNodeDisplay();
    if (ret->init(gNodeInst)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}
bool GeometryNodeDisplay::init(GeometryNodeInstance* gNodeInst) {
    if (!CCNode::init()) return false;

    m_pInst = gNodeInst;

    setContentSize({ 128.f, 128.f });
    setAnchorPoint({ 0.5f, 0.5f });

    const float bgSpriteScaling = 3.f;

    m_pBgSpr = geode::NineSlice::create("GJ_squareB_01.png");
    m_pBgSpr->setContentSize({ getContentWidth() * bgSpriteScaling, getContentHeight() * bgSpriteScaling });
    m_pBgSpr->setScale(1.f / bgSpriteScaling);
    m_pBgSpr->setColor({ 64, 64, 64 });
    m_pBgSpr->setAnchorPoint({ 0.5f, 0.5f });
    m_pBgSpr->setPosition({ getContentWidth() / 2.f, getContentHeight() / 2.f, });
    addChild(m_pBgSpr);

    m_pTitleBarNode = CCNode::create();
    m_pTitleBarNode->setAnchorPoint({ 0.f, 0.f });
    m_pTitleBarNode->setContentSize({ getContentWidth(), 18.f });
    m_pTitleBarNode->setPosition({ 0.f, getContentHeight() - m_pTitleBarNode->getContentHeight() - 2.f });
    addChild(m_pTitleBarNode);

    m_pTitleBarColorCodeSprite = geode::NineSlice::create("square02d_001.png");
    m_pTitleBarColorCodeSprite->setAnchorPoint({ 0.f, 0.5f });
    m_pTitleBarColorCodeSprite->setPosition({ 6.f, m_pTitleBarNode->getContentHeight() / 2.f });
    m_pTitleBarColorCodeSprite->setContentSize({ (m_pTitleBarNode->getContentHeight() / 4.f) * 4.f, (m_pTitleBarNode->getContentHeight() * 0.66f * 4.f) });
    m_pTitleBarColorCodeSprite->setScale(1.f / 4.f);
    m_pTitleBarNode->addChild(m_pTitleBarColorCodeSprite);

    m_pTitleBarDisplayNameLabel = geode::Label::create("Unknown Node", "bigFont.fnt");
    m_pTitleBarDisplayNameLabel->setLimitLabelWidth(m_pTitleBarNode->getContentWidth() - 30.f, 0.4f, 0.f);
    m_pTitleBarDisplayNameLabel->setAnchorPoint({ 0.f, 0.5f });
    m_pTitleBarDisplayNameLabel->setPosition({ 6.f + (m_pTitleBarNode->getContentHeight() / 4.f) + 4.f, m_pTitleBarNode->getContentHeight() / 2.f });
    m_pTitleBarNode->addChild(m_pTitleBarDisplayNameLabel);

    m_pTitleBarSeparatorSprite = CCSprite::createWithSpriteFrameName("floorLine_02_001.png");
    m_pTitleBarSeparatorSprite->setID("title-bar-separator-sprite"_spr);
    m_pTitleBarSeparatorSprite->setPosition({ getContentWidth() / 2.f, getContentHeight() - m_pTitleBarNode->getContentHeight() - 2.f });
    m_pTitleBarSeparatorSprite->setAnchorPoint({ 0.5f, 0.5f });
    m_pTitleBarSeparatorSprite->setScaleX((getContentWidth() - 12.f) / m_pTitleBarSeparatorSprite->getContentWidth());
    m_pTitleBarSeparatorSprite->setScaleY(0.6f);
    addChild(m_pTitleBarSeparatorSprite);

    return true;
}