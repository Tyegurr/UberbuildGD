#include "SwappableNineSlice.hpp"

using namespace ub;

SwappableNineSlice* SwappableNineSlice::create(geode::ZStringView file, const CCSize& size) {
    auto node = new SwappableNineSlice();
    if (node->init(file, size)) {
        node->autorelease();
        return node;
    }
    delete node;
    return nullptr;
}
bool SwappableNineSlice::init(geode::ZStringView file, const CCSize& size) {
    if (!CCNode::init()) return false;

    setContentSize({ size.width, size.height });

    _makeNewNineSlice(file);

    return true;
}

void SwappableNineSlice::swapNineSlice(geode::ZStringView file) {
    _makeNewNineSlice(file);
}

void SwappableNineSlice::_makeNewNineSlice(geode::ZStringView file) {
    if (m_currentNineSlice != nullptr) {
        removeChild(m_currentNineSlice);
    }

    m_currentNineSlice = geode::NineSlice::create(file);
    m_currentNineSlice->setContentSize(getContentSize());
    m_currentNineSlice->setPosition({ getContentWidth() / 2.f, getContentHeight() / 2.f });
    addChild(m_currentNineSlice);
}