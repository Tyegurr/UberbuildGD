#include "UBLevelEditorLayer.hpp"
#include "../management/GeometryNodesManager.hpp"

using namespace ub;

bool UBLevelEditorLayer::init(GJGameLevel* lvl, bool showUI) {
    if (!LevelEditorLayer::init(lvl, showUI)) return false;

    Fields* fields = m_fields.self();

    //CCNode* mainNode = getChildByID("main-node");
    //if (!mainNode) return false;
    //CCLayer* batchLayer = static_cast<CCLayer*>(mainNode->getChildByID("batch-layer"));
    //if (!batchLayer) return false;

    man::GeometryNodesManager::get()->initForEditorSesh(this);

    return true;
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

    fields->m_tempGeoNodeGhost = ghostSprTemp;
}
void UBLevelEditorLayer::deleteGeoNodeGhost() {
    Fields* fields = m_fields.self();
    if (!fields->m_tempGeoNodeGhost) return;
}
void UBLevelEditorLayer::moveGeoNodeGhost(const CCPoint& position) {
    Fields* fields = m_fields.self();
    if (!fields->m_tempGeoNodeGhost) return;

    fields->m_tempGeoNodeGhost->setPosition(position);
}