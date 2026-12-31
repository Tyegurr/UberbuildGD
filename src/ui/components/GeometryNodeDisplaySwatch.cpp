#include "GeometryNodeDisplaySwatch.hpp"
#include <Geode/utils/random.hpp>

using namespace ub;

std::vector<std::string> testNames = {
    "kumquat",
    "squash",
    "lemon",
    "lime",
    "beachball",
    "kitty",
    "apple",
    "fish",
    "salmon",
    "watermelon",
    "tiger",
    "tyegal",
    "fone",
    "banana",
    "cucumber",
    "guava",
    "coconut",
    "grapes",
    "whoopsies",
    "apple juice",
    "liquid",
    "water",
    "beans",
    "pawbs",
    "segfault",
    "alpha",
    "template",
    "rock",
    "magic rock",
    "photo",
    "penis.."
};

GeometryNodeDisplaySwatch* GeometryNodeDisplaySwatch::create(float width) {
    auto ret = new GeometryNodeDisplaySwatch();
    std::string titleToSet = "a random";
    titleToSet += testNames[geode::utils::random::generate<size_t>(0, testNames.size())];
    if (ret->init(width, titleToSet.c_str())) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}
GeometryNodeDisplaySwatch* GeometryNodeDisplaySwatch::create(float width, const GeometryNode& gNode) {
    auto ret = new GeometryNodeDisplaySwatch();
    if (ret->init(width, gNode)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}
bool GeometryNodeDisplaySwatch::init(float width, geode::ZStringView title) {
    if (!CCNodeRGBA::init()) return false;

    setCascadeOpacityEnabled(true);
    setContentSize({ width, 18.f });
    setAnchorPoint({ 0.5f, 0.5f });

    const float bgSpriteScaling = 4.f;

    m_bgSprite = geode::NineSlice::create("GJ_squareB_01.png"); //! this is a template sprite, make a better one later
    m_bgSprite->setContentSize({ getContentWidth() * bgSpriteScaling, getContentHeight() * bgSpriteScaling });
    m_bgSprite->setPosition({ 0.f, 0.f });
    m_bgSprite->setAnchorPoint({ 0.f, 0.f });
    m_bgSprite->setScale(1.f / bgSpriteScaling);
    m_bgSprite->setColor({ 64, 64, 64 });
    addChild(m_bgSprite);

    m_categoryColorCode = geode::NineSlice::create("square02d_001.png");
    m_categoryColorCode->setAnchorPoint({ 0.f, 0.5f });
    m_categoryColorCode->setPosition({ 4.f, getContentHeight() / 2.f });
    m_categoryColorCode->setContentSize({ (getContentHeight() / 4.f) * 4.f, (getContentHeight() * 0.66f * 4.f) });
    m_categoryColorCode->setScale(1.f / 4.f);
    m_categoryColorCode->setZOrder(1);
    m_categoryColorCode->setColor({ 255, 255, 255 });
    addChild(m_categoryColorCode);

    m_label = geode::Label::create(title, "bigFont.fnt");
    m_label->setLimitLabelWidth(getContentWidth() - 20.f, 0.4f, 0.f);
    m_label->setAnchorPoint({ 0.f, 0.5f });
    m_label->setPosition({ 4 + (getContentHeight() / 4.f) + 4.f, getContentHeight() / 2.f });
    addChild(m_label);

    return true;
}
bool GeometryNodeDisplaySwatch::init(float width, const GeometryNode& gNode) {
    if (!CCNodeRGBA::init()) return false;

    setCascadeOpacityEnabled(true);
    setContentSize({ width, 18.f });
    setAnchorPoint({ 0.5f, 0.5f });
    m_isDummy = false;
    m_geoNode = gNode;

    const float bgSpriteScaling = 4.f;

    m_bgSprite = geode::NineSlice::create("GJ_squareB_01.png"); //! this is a template sprite, make a better one later
    m_bgSprite->setContentSize({ getContentWidth() * bgSpriteScaling, getContentHeight() * bgSpriteScaling });
    m_bgSprite->setPosition({ 0.f, 0.f });
    m_bgSprite->setAnchorPoint({ 0.f, 0.f });
    m_bgSprite->setScale(1.f / bgSpriteScaling);
    m_bgSprite->setColor({ 64, 64, 64 });
    addChild(m_bgSprite);

    m_categoryColorCode = geode::NineSlice::create("square02d_001.png");
    m_categoryColorCode->setAnchorPoint({ 0.f, 0.5f });
    m_categoryColorCode->setPosition({ 4.f, getContentHeight() / 2.f });
    m_categoryColorCode->setContentSize({ (getContentHeight() / 4.f) * 4.f, (getContentHeight() * 0.66f * 4.f) });
    m_categoryColorCode->setScale(1.f / 4.f);
    m_categoryColorCode->setZOrder(1);
    addChild(m_categoryColorCode);

    switch (gNode.m_category) {
    case GNODE_CAT_TYPE_NULL:
        { m_categoryColorCode->setColor({ 255, 255, 255 }); }
        break;
    case GNODE_CAT_TYPE_OBJECTS:
        { m_categoryColorCode->setColor({ 68, 255, 158 }); }
        break;
    case GNODE_CAT_TYPE_MATH:
        { m_categoryColorCode->setColor({ 158, 51, 234 }); }
        break;
    case GNODE_CAT_TYPE_SIMULATION:
        { m_categoryColorCode->setColor({ 70, 33, 255 }); }
        break;
    }

    m_label = geode::Label::create(gNode.m_displayName, "bigFont.fnt");
    m_label->setLimitLabelWidth(100.f, 0.4f, 0.f);
    m_label->setAnchorPoint({ 0.f, 0.5f });
    m_label->setPosition({ 4 + (getContentHeight() / 4.f) + 4.f, getContentHeight() / 2.f });
    addChild(m_label);

    return true;
}
bool GeometryNodeDisplaySwatch::isDummy() {
    return m_isDummy;
}
GeometryNode GeometryNodeDisplaySwatch::getGeometryNode() {
    return m_geoNode;
}