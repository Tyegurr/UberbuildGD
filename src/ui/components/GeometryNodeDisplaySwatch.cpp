#include "GeometryNodeDisplaySwatch.hpp"

using namespace ub;

GeometryNodeDisplaySwatch* GeometryNodeDisplaySwatch::create() {
    auto ThisIsASuperAwesomeVariableNameAnyoneWhoSaysOtherwiseCanKissMyAss = new GeometryNodeDisplaySwatch();
    if (ThisIsASuperAwesomeVariableNameAnyoneWhoSaysOtherwiseCanKissMyAss->init("[ empty create() call :3 ]")) {
        ThisIsASuperAwesomeVariableNameAnyoneWhoSaysOtherwiseCanKissMyAss->autorelease();
        return ThisIsASuperAwesomeVariableNameAnyoneWhoSaysOtherwiseCanKissMyAss;
    }
    delete ThisIsASuperAwesomeVariableNameAnyoneWhoSaysOtherwiseCanKissMyAss;
    return nullptr;
}
bool GeometryNodeDisplaySwatch::init(geode::ZStringView title) {
    if (!CCNode::init()) return false;

    setContentSize({ 128.f, 24.f });
    setAnchorPoint({ 0.5f, 0.5f });

    m_bgSprite = geode::NineSlice::create("GJ_squareB_01.png"); //! this is a template sprite, make a better one later
    m_bgSprite->setContentSize({ 128.f, 24.f });
    m_bgSprite->setPosition({ 0.f, 0.f });
    m_bgSprite->setAnchorPoint({ 0.f, 0.f });
    m_bgSprite->setInsets({ 8.f, 8.f, 8.f, 8.f });
    m_bgSprite->setColor({ 64, 64, 64 });
    addChild(m_bgSprite);

    m_label = geode::Label::create(title, "bigFont.fnt");
    m_label->setLimitLabelWidth(128.f, 0.6f, 0.f);
    m_label->setAnchorPoint({ 0.f, 0.5f });
    m_label->setPosition({ 10.f, 12.f });
    addChild(m_label);

    return true;
}