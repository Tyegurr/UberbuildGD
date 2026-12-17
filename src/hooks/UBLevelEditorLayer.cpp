#include "UBLevelEditorLayer.hpp"

using namespace ub;

bool UBLevelEditorLayer::init(GJGameLevel* lvl, bool showUI) {
    if (!LevelEditorLayer::init(lvl, showUI)) return false;

    Fields* fields = m_fields.self();

    CCNode* mainNode = getChildByID("main-node");
    if (!mainNode) return false;
    CCLayer* batchLayer = static_cast<CCLayer*>(mainNode->getChildByID("batch-layer"));
    if (!batchLayer) return false;

    CCNode* geoNodesContainer = CCNode::create();
    geoNodesContainer->setID("geo-nodes-container"_spr);
    geoNodesContainer->setPosition({ 0.f, 0.f });
    batchLayer->addChild(geoNodesContainer);
    fields->m_geoNodesContainer = geoNodesContainer;

    return true;
}

CCNode* UBLevelEditorLayer::getGeoNodesContainer() {
    return m_fields->m_geoNodesContainer;
}
void UBLevelEditorLayer::makeGeoNodeGhost() {
    Fields* fields = m_fields.self();

    NineSlice* ghostSprTemp = NineSlice::create("GJ_square02.png");
    ghostSprTemp->setOpacity(180);
    ghostSprTemp->setColor({ 0, 255, 255 });
    //ghostSprTemp->setBlendFunc({ GL_DST_COLOR, GL_ZERO });
    ghostSprTemp->setAnchorPoint({ 0.5f, 0.5f });
    ghostSprTemp->setContentSize({ 80.f, 120.f });

    // 4 corners
    CCSprite* topLeftCorner = CCSprite::createWithSpriteFrameName("edit_eDamageCircle_001.png");
    topLeftCorner->setPosition({ 3.f, ghostSprTemp->getContentHeight() - 3.f });
    topLeftCorner->setScale(0.5f);
    ghostSprTemp->addChild(topLeftCorner);

    CCSprite* bottomRightCorner = CCSprite::createWithSpriteFrameName("edit_eDamageCircle_001.png");
    bottomRightCorner->setPosition({ ghostSprTemp->getContentWidth() - 3.f, 3.f });
    bottomRightCorner->setScale(0.5f);
    ghostSprTemp->addChild(bottomRightCorner);

    fields->m_geoNodesContainer->addChild(ghostSprTemp);
    fields->m_tempGeoNodeGhost = ghostSprTemp;
}
void UBLevelEditorLayer::deleteGeoNodeGhost() {
    Fields* fields = m_fields.self();
    if (!fields->m_tempGeoNodeGhost) return;
    fields->m_geoNodesContainer->removeChild(fields->m_tempGeoNodeGhost, true);
}
void UBLevelEditorLayer::moveGeoNodeGhost(const CCPoint& position) {
    Fields* fields = m_fields.self();
    if (!fields->m_tempGeoNodeGhost) return;

    fields->m_tempGeoNodeGhost->setPosition(position);
}

void UBLevelEditorLayer::placeDownGeometryNode(const CCPoint& position, const GeometryNode& gNode) {
}