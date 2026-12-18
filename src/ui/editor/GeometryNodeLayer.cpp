#include "GeometryNodeLayer.hpp"

using namespace ub::ui::editor;

GeometryNodeLayer* GeometryNodeLayer::create() {
    auto ret = new GeometryNodeLayer();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}
bool GeometryNodeLayer::init() {
    if (!CCLayer::init()) return false;

    return true;
}