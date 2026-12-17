#include "GeometryNodeDisplaySwatch.hpp"

using namespace ub;

GeometryNodeDisplaySwatch* GeometryNodeDisplaySwatch::create() {
    auto ret = new GeometryNodeDisplaySwatch();
    if (ret->init("Fill me..")) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}
GeometryNodeDisplaySwatch* GeometryNodeDisplaySwatch::create(const GeometryNode& gNode) {
    auto ret = new GeometryNodeDisplaySwatch();
    if (ret->init(gNode)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}
bool GeometryNodeDisplaySwatch::init(geode::ZStringView title) {
    if (!CCNode::init()) return false;

    setContentSize({ 128.f, 24.f });
    setAnchorPoint({ 0.5f, 0.5f });

    const float bgSpriteScaling = 3.f;

    m_bgSprite = geode::NineSlice::create("GJ_squareB_01.png"); //! this is a template sprite, make a better one later
    m_bgSprite->setContentSize({ 128.f * bgSpriteScaling, 24.f * bgSpriteScaling });
    m_bgSprite->setPosition({ 0.f, 0.f });
    m_bgSprite->setAnchorPoint({ 0.f, 0.f });
    m_bgSprite->setScale(1.f / bgSpriteScaling);
    m_bgSprite->setColor({ 64, 64, 64 });
    addChild(m_bgSprite);

    m_label = geode::Label::create(title, "bigFont.fnt");
    m_label->setLimitLabelWidth(116.f, 0.5f, 0.f);
    m_label->setAnchorPoint({ 0.f, 0.5f });
    m_label->setPosition({ 5.f, 12.f });
    addChild(m_label);

    return true;
}
bool GeometryNodeDisplaySwatch::init(const GeometryNode& gNode) {
    if (!CCNode::init()) return false;

    setContentSize({ 128.f, 24.f });
    setAnchorPoint({ 0.5f, 0.5f });

    const float bgSpriteScaling = 3.f;

    m_bgSprite = geode::NineSlice::create("GJ_squareB_01.png"); //! this is a template sprite, make a better one later
    m_bgSprite->setContentSize({ 128.f * bgSpriteScaling, 24.f * bgSpriteScaling });
    m_bgSprite->setPosition({ 0.f, 0.f });
    m_bgSprite->setAnchorPoint({ 0.f, 0.f });
    m_bgSprite->setScale(1.f / bgSpriteScaling);
    m_bgSprite->setColor({ 64, 64, 64 });
    addChild(m_bgSprite);

    m_label = geode::Label::create(gNode.m_displayName, "bigFont.fnt");
    m_label->setLimitLabelWidth(116.f, 0.5f, 0.f);
    m_label->setAnchorPoint({ 0.f, 0.5f });
    m_label->setPosition({ 5.f, 12.f });
    addChild(m_label);

    return true;
}

void GeometryNodeDisplaySwatch::setOpacity(GLubyte val) {
    m_bgSprite->setOpacity(val);
    m_label->setOpacity(val);
}
GLubyte GeometryNodeDisplaySwatch::getOpacity() {
    return (m_bgSprite->getOpacity() + m_label->getOpacity()) / 2.f;
}