#include "GeometryNodeDisplay.hpp"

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

    setContentSize({ 128.f, 26.f });
    setAnchorPoint({ 0.5f, 0.5f });

    // calc height (temp)
    setContentHeight(getContentHeight() + (gNodeInst->getInputs().size() * 14.f) + (gNodeInst->getOutputs().size() * 14.f));

    const float bgSpriteScaling = 3.f;

    m_pBgSpr = geode::NineSlice::create("GJ_squareB_01.png");
    m_pBgSpr->setID("backgound-nineslice");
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

    switch (gNodeInst->getCategory()) {
        case GNODE_CAT_TYPE_OBJECTS: {
            m_pTitleBarColorCodeSprite->setColor({ 68, 255, 158 });
            break;
        }
        case GNODE_CAT_TYPE_MATH: {
            m_pTitleBarColorCodeSprite->setColor({ 158, 51, 234 });
            break;
        }
        case GNODE_CAT_TYPE_SIMULATION: {
            m_pTitleBarColorCodeSprite->setColor({ 70, 33, 255 });
            break;
        }
        default: {
            // already white dont color this
            break;
        }
    }

    m_pTitleBarDisplayNameLabel = geode::Label::create(gNodeInst->getDisplayName(), "bigFont.fnt");
    m_pTitleBarDisplayNameLabel->setLimitLabelWidth(m_pTitleBarNode->getContentWidth() - 30.f, 0.4f, 0.f);
    m_pTitleBarDisplayNameLabel->setAnchorPoint({ 0.f, 0.5f });
    m_pTitleBarDisplayNameLabel->setPosition({ 6.f + (m_pTitleBarNode->getContentHeight() / 4.f) + 4.f, m_pTitleBarNode->getContentHeight() / 2.f });
    m_pTitleBarNode->addChild(m_pTitleBarDisplayNameLabel);

    m_pTitleBarSeparatorSprite = CCSprite::createWithSpriteFrameName("floorLine_02_001.png");
    m_pTitleBarSeparatorSprite->setID("title-bar-separator-sprite");
    m_pTitleBarSeparatorSprite->setPosition({ getContentWidth() / 2.f, getContentHeight() - m_pTitleBarNode->getContentHeight() - 2.f });
    m_pTitleBarSeparatorSprite->setAnchorPoint({ 0.5f, 0.5f });
    m_pTitleBarSeparatorSprite->setScaleX((getContentWidth() - 12.f) / m_pTitleBarSeparatorSprite->getContentWidth());
    m_pTitleBarSeparatorSprite->setScaleY(0.6f);
    addChild(m_pTitleBarSeparatorSprite);

    float yoff = getContentHeight() - m_pTitleBarNode->getContentHeight() - 4.f;

    // outputs go first because i think its blender
    for (GeometryNodeInstanceOutput* out : gNodeInst->getOutputs()) {
        CCNode* thisPropContainer = CCNode::create();
        thisPropContainer->setID(out->getId());
        thisPropContainer->setContentSize({ getContentWidth(), 14.f });
        thisPropContainer->setAnchorPoint({ 0.f, 1.f });
        thisPropContainer->setPosition({ 0.f, yoff });
        yoff -= thisPropContainer->getContentHeight();

        geode::Label* nameLabel = geode::Label::create(out->getDisplayName(), "chatFont.fnt");
        nameLabel->setAlignment(geode::Label::Alignment::Right);
        nameLabel->setLimitLabelWidth(50.f, 0.6f, 0.f);
        nameLabel->setContentSize({ thisPropContainer->getContentWidth() - 11.5f, thisPropContainer->getContentHeight() });
        nameLabel->setAnchorPoint({ 1.f, 0.5f });
        nameLabel->setPosition({ thisPropContainer->getContentWidth() - 11.5f, thisPropContainer->getContentHeight() / 2.f });
        thisPropContainer->addChild(nameLabel);

        geode::NineSlice* propOutBoxSpr = geode::NineSlice::create("square02d_001.png");
        propOutBoxSpr->setScale(1.f / 4.f);
        propOutBoxSpr->setAnchorPoint({ 0.5f, 0.5f });
        propOutBoxSpr->setContentSize({ 7.f * 4.f, 7.f * 4.f });
        propOutBoxSpr->setPosition({ thisPropContainer->getContentWidth() - 2.75f, thisPropContainer->getContentHeight() / 2.f });
        propOutBoxSpr->setRotation(45.f);
        thisPropContainer->addChild(propOutBoxSpr);

        addChild(thisPropContainer);
    }

    // inputs
    for (GeometryNodeInstanceInput* out : gNodeInst->getInputs()) {
        CCNode* thisPropContainer = CCNode::create();
        thisPropContainer->setID(out->getId());
        thisPropContainer->setContentSize({ getContentWidth(), 14.f });
        thisPropContainer->setAnchorPoint({ 0.f, 1.f });
        thisPropContainer->setPosition({ 0.f, yoff });
        yoff += thisPropContainer->getContentHeight();

        geode::Label* nameLabel = geode::Label::create(out->getDisplayName(), "chatFont.fnt");
        nameLabel->setAlignment(geode::Label::Alignment::Left);
        nameLabel->setLimitLabelWidth(50.f, 0.6f, 0.f);
        nameLabel->setContentSize({ thisPropContainer->getContentWidth() - 11.5f, thisPropContainer->getContentHeight() });
        nameLabel->setAnchorPoint({ 0.f, 0.5f });
        nameLabel->setPosition({ 11.5f, thisPropContainer->getContentHeight() / 2.f });
        thisPropContainer->addChild(nameLabel);

        geode::NineSlice* propOutBoxSpr = geode::NineSlice::create("square02d_001.png");
        propOutBoxSpr->setScale(1.f / 4.f);
        propOutBoxSpr->setAnchorPoint({ 0.5f, 0.5f });
        propOutBoxSpr->setContentSize({ 7.f * 4.f, 7.f * 4.f });
        propOutBoxSpr->setPosition({ 2.4f, thisPropContainer->getContentHeight() / 2.f });
        propOutBoxSpr->setRotation(45.f);
        thisPropContainer->addChild(propOutBoxSpr);

        addChild(thisPropContainer);
    }

    return true;
}