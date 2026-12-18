#include "GeometryNodesManager.hpp"
#include "../ui/components/GeometryNodeDisplay.hpp"

using namespace ub::man;

GeometryNodesManager* GeometryNodesManager::s_instancePtr = nullptr;
GeometryNodesManager::GeometryNodesManager() { }

GeometryNodesManager* GeometryNodesManager::get() {
    if (!s_instancePtr)
        s_instancePtr = new GeometryNodesManager();
    return s_instancePtr;
}

void GeometryNodesManager::initForEditorSesh(UBLevelEditorLayer* ublel) {
    m_ubLEL = ublel;

    CCNode* mainNode = ublel->getChildByID("main-node");
    if (!mainNode) return;
    CCLayer* batchLayer = static_cast<CCLayer*>(mainNode->getChildByID("batch-layer"));
    if (!batchLayer) return;

    m_geoNodeLayer = ui::editor::GeometryNodeLayer::create();
    m_geoNodeLayer->setPosition({ 0.f, 0.f });
    batchLayer->addChild(m_geoNodeLayer);
}
void GeometryNodesManager::cleanupFromEditorSesh() {
}

ub::ui::editor::GeometryNodeLayer* GeometryNodesManager::getGeometryNodeLayer() {
    return m_geoNodeLayer;
}
void GeometryNodesManager::placeNewGeometryNodeAtPosition(const CCPoint& pos, const GeometryNode& gNode) {
    GeometryNodeInstance* gNodeInstance = new GeometryNodeInstance(gNode);
    GeometryNodeDisplay* gNodeDisp = GeometryNodeDisplay::createWithInstance(gNodeInstance);
    m_geoNodeLayer->addChild(gNodeDisp);
    gNodeDisp->setPosition(m_geoNodeLayer->getParent()->convertToNodeSpace(pos));
}