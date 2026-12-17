#include "NodeSwatchContainer.hpp"
#include "GeometryNodeDisplaySwatch.hpp"

using namespace ub;

NodeSwatchContainer* NodeSwatchContainer::create() {
    auto ret = new NodeSwatchContainer();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}
bool NodeSwatchContainer::init() {
    if (!CCMenu::init()) return false;

    return true;
}

void NodeSwatchContainer::addDummySwatch() {
    GeometryNodeDisplaySwatch* dSwatch = GeometryNodeDisplaySwatch::create();
    float dSwatchEndBoundY = m_lastYPutPos + dSwatch->getContentHeight();

    if (dSwatchEndBoundY > getContentHeight()) {
        m_lastYPutPos = 0.f;
        m_lastXPutPos += dSwatch->getContentWidth();
        setContentWidth(getContentWidth() + dSwatch->getContentWidth());
    }

    dSwatch->setPositionY(getContentHeight() - m_lastYPutPos - dSwatch->getContentHeight()/2.f);
    dSwatch->setPositionX(m_lastXPutPos + dSwatch->getContentWidth() / 2.f);

    m_lastYPutPos += dSwatch->getContentHeight();

    if (m_justCreated) {
        setContentWidth(dSwatch->getContentWidth());
        m_justCreated = false;
    }
    addChild(dSwatch);
}
void NodeSwatchContainer::addSwatch(const GeometryNode& gNode) {
    GeometryNodeDisplaySwatch* dSwatch = GeometryNodeDisplaySwatch::create(gNode);
    float dSwatchEndBoundY = m_lastYPutPos + dSwatch->getContentHeight();

    if (dSwatchEndBoundY > getContentHeight()) {
        m_lastYPutPos = 0.f;
        m_lastXPutPos += dSwatch->getContentWidth();
        setContentWidth(getContentWidth() + dSwatch->getContentWidth());
    }

    dSwatch->setPositionY(getContentHeight() - m_lastYPutPos - dSwatch->getContentHeight()/2.f);
    dSwatch->setPositionX(m_lastXPutPos + dSwatch->getContentWidth() / 2.f);

    m_lastYPutPos += dSwatch->getContentHeight();

    if (m_justCreated) {
        setContentWidth(dSwatch->getContentWidth());
        m_justCreated = false;
    }
    addChild(dSwatch);
}