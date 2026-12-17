#include "NodeSwatchContainer.hpp"
#include "GeometryNodeDisplaySwatch.hpp"
#include <Geode/loader/Log.hpp>
#include <Geode/cocos/layers_scenes_transitions_nodes/CCScene.h>
#include "../../hooks/UBLevelEditorLayer.hpp"
#include <alphalaneous.editortab_api/API.hpp>

using namespace ub;

NSCDragNDropTouchCatcher* NSCDragNDropTouchCatcher::create(NodeSwatchContainer* pNsc) {
    auto ret = new NSCDragNDropTouchCatcher();
    if (ret->init(pNsc)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}
bool NSCDragNDropTouchCatcher::init(NodeSwatchContainer* pNsc) {
    if (!CCMenu::init()) return false;

    m_pNsc = pNsc;

    return true;
}
bool NSCDragNDropTouchCatcher::ccTouchBegan(CCTouch* pTouch, CCEvent* pEvent) {
    return true;
}
void NSCDragNDropTouchCatcher::ccTouchMoved(CCTouch* pTouch, CCEvent* pEvent) {
    m_pNsc->ccTouchMoved(pTouch, pEvent);
}
void NSCDragNDropTouchCatcher::ccTouchEnded(CCTouch* pTouch, CCEvent* pEvent) {
    m_pNsc->ccTouchEnded(pTouch, pEvent);
}

std::vector<CCNode*> NodeSwatchContainer::_getAllVisibleNodes() {
    std::vector<CCNode*> ret{};

    for (CCNode* child : getChildrenExt()) {
        ret.push_back(child);
        // who cares lets just get the children.
        //m_parentScrolllayer->getlocal
    }

    return ret;
}
bool NodeSwatchContainer::_isActuallyVisible() {
    CCNode* currentParent = getParent();
    
    while (currentParent != nullptr) {
        if (!currentParent->isVisible()) return false;
        currentParent = currentParent->getParent();
    }

    return true;
}

NodeSwatchContainer* NodeSwatchContainer::create(alpha::ui::AdvancedScrollLayer* parentScrollLayer) {
    auto ret = new NodeSwatchContainer();
    if (ret->init(parentScrollLayer)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}
bool NodeSwatchContainer::init(alpha::ui::AdvancedScrollLayer* parentScrollLayer) {
    if (!CCMenu::init()) return false;

    setTouchEnabled(true);
    m_parentScrolllayer = parentScrollLayer;

    scheduleUpdate();
    return true;
}

void NodeSwatchContainer::addDummySwatch() {
    GeometryNodeDisplaySwatch* dSwatch = GeometryNodeDisplaySwatch::create();
    float dSwatchEndBoundY = m_lastYPutPos + dSwatch->getContentHeight();

    if (dSwatchEndBoundY > getContentHeight()) {
        m_lastYPutPos = m_kPadding;
        m_lastXPutPos += dSwatch->getContentWidth();
        setContentWidth(getContentWidth() + dSwatch->getContentWidth());
    }

    dSwatch->setPositionY(getContentHeight() - m_lastYPutPos - dSwatch->getContentHeight()/2.f);
    dSwatch->setPositionX(m_lastXPutPos + dSwatch->getContentWidth() / 2.f);

    m_lastYPutPos += dSwatch->getContentHeight() + m_kPadding;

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

void NodeSwatchContainer::update(float dt) {
    int tempIdx = 0;
    for (GeometryNodeDisplaySwatch* swatch : m_swatchesReturningToNormal) {
        swatch->setScale(std::lerp(1.05f, 1.f, m_swatchesNormalTimes[tempIdx] / 0.08f));
        m_swatchesNormalTimes[tempIdx] += dt;
        if (m_swatchesNormalTimes[tempIdx] >= 0.08f) {
            m_swatchesReturningToNormal.erase(m_swatchesReturningToNormal.begin() + tempIdx);
            m_swatchesNormalTimes.erase(m_swatchesNormalTimes.begin() + tempIdx);
            break; // yeah im lazy.. do something about it.
        }
        tempIdx++;
    }

    if (m_bDraggingSwatch) {
        if (m_pCurrentSwatchDragging == nullptr) return;
        CCPoint dist = CCPoint{ m_currentSwatchTargetPos.x - m_pCurrentSwatchDragging->getPositionX(), m_currentSwatchTargetPos.y - m_pCurrentSwatchDragging->getPositionY() };
        
        // Basic spring mass model fun
        m_currentSwatchVelocity += (dist * 4.8f) * dt;
        m_currentSwatchVelocity *= 0.785f; // dampen
        m_pCurrentSwatchDragging->setPosition(m_pCurrentSwatchDragging->getPosition() + m_currentSwatchVelocity);

        //m_pCurrentSwatchDragging->setPosition(m_pCurrentSwatchDragging->getPosition().lerp(m_currentSwatchTargetPos, dt * 16.f));
        //m_ghostDragPos = m_ghostDragPos.lerp(m_currentSwatchTargetPos, dt * 8.f);
        
        UBLevelEditorLayer* ublel = modify_cast<UBLevelEditorLayer*>(LevelEditorLayer::get());
        CCSize tSize = alpha::editor_tabs::EditorTab::getAvailableSize();
        if (m_currentSwatchTargetPos.y > tSize.height) {
            if (!m_bFingeringLEL) {
                // TODO: have a ghost or some kind of placement visual here.
                m_bFingeringLEL = true;
            }

            m_pCurrentSwatchDragging->setOpacity(std::lerp(m_pCurrentSwatchDragging->getOpacity(), 140, 8.f * dt));
            m_pCurrentSwatchDragging->setScale(std::lerp(m_pCurrentSwatchDragging->getScale(), 1.17f, 14.f * dt));
        } else {
            if (m_bFingeringLEL) {
                m_bFingeringLEL = false;
            }

            m_pCurrentSwatchDragging->setScale(std::lerp(m_pCurrentSwatchDragging->getScale(), 1.05f, 14.f * dt));
            m_pCurrentSwatchDragging->setOpacity(std::lerp(m_pCurrentSwatchDragging->getOpacity(), 240, 8.f * dt));
        }
    }
}

bool NodeSwatchContainer::ccTouchBegan(CCTouch* pTouch, CCEvent* pEvent) {
    if (!_isActuallyVisible()) return false;

    std::vector<CCNode*> nodes = _getAllVisibleNodes();

    CCPoint worldSpacePos = getParent()->convertToWorldSpace(getPosition());
    CCPoint touchLocation = pTouch->getLocation();

    for (CCNode* node : nodes) {
        float left = worldSpacePos.x + (node->getPositionX() - (node->getContentWidth() * node->getAnchorPoint().x));
        float right = worldSpacePos.x + (node->getPositionX() + (node->getContentWidth() * node->getAnchorPoint().x));
        float bottom = worldSpacePos.y + (node->getPositionY() - (node->getContentHeight() * node->getAnchorPoint().y));
        float top = worldSpacePos.y + (node->getPositionY() + (node->getContentHeight() * node->getAnchorPoint().y));

        if (touchLocation.x >= left && touchLocation.x <= right && touchLocation.y >= bottom && touchLocation.y <= top) {
            m_pCurrentSwatchDragging = static_cast<GeometryNodeDisplaySwatch*>(node);
            if (!m_pCurrentSwatchDragging) return false;
            m_bDraggingSwatch = true;
            m_fSwatchRotationAcceleration = 0.f;
            m_currentSwatchOGPos = node->getPosition();
            m_ghostDragPos = node->getPosition();
            m_currentSwatchVelocity = CCPoint{ 0.f, 0.f };

            CCScene* pCurScene = CCScene::get();

            // OK now this obviously looks bad but i keep having my drag and drops mysteriously cancelled
            // by other menus, i need to forcefully take over for this. It'll be deleted when the touch ends.
            m_pCurrentTouchCatcher = NSCDragNDropTouchCatcher::create(this);
            m_pCurrentTouchCatcher->setPosition({ 0.f, 0.f });
            m_pCurrentTouchCatcher->setAnchorPoint({ 0.f, 0.f });
            m_pCurrentTouchCatcher->setContentSize(pCurScene->getContentSize()); // "just in case" headass
            m_pCurrentTouchCatcher->setZOrder(3621);
            pCurScene->addChild(m_pCurrentTouchCatcher);
            m_pCurrentTouchCatcher->ccTouchBegan(pTouch, pEvent);
            m_parentScrolllayer->ccTouchEnded(pTouch, pEvent);
            m_parentScrolllayer->ccTouchCancelled(pTouch, pEvent);

            m_bFingeringLEL = false;

            // quick swap parents to scene
            geode::Ref<CCNode> nodeRef = node;
            removeChild(node, false);
            CCScene::get()->addChild(node);
            m_currentSwatchTargetPos = touchLocation;

            return false;
        }
    }

    return false;
}
void NodeSwatchContainer::ccTouchMoved(CCTouch* pTouch, CCEvent* pEvent) {
    m_currentSwatchTargetPos = pTouch->getLocation();
}
void NodeSwatchContainer::ccTouchEnded(CCTouch* pTouch, CCEvent* pEvent) {
    if (m_pCurrentTouchCatcher != nullptr)
        CCScene::get()->removeChild(m_pCurrentTouchCatcher, true);
    // move it back
    geode::Ref<CCNode> nodeRef = m_pCurrentSwatchDragging;
    CCScene::get()->removeChild(m_pCurrentSwatchDragging, false);
    addChild(m_pCurrentSwatchDragging);

    // constant relocation for now, add a little scaling animation later.
    m_pCurrentSwatchDragging->setPosition(m_currentSwatchOGPos);
    m_pCurrentSwatchDragging->setRotation(0.f);
    m_pCurrentSwatchDragging->setOpacity(255);
    m_pCurrentSwatchDragging->setScale(0.f);
    m_bDraggingSwatch = false;
    m_swatchesReturningToNormal.push_back(m_pCurrentSwatchDragging);
    m_swatchesNormalTimes.push_back(0.f);

    if (!m_bFingeringLEL) return;

    UBLevelEditorLayer* ublel = modify_cast<UBLevelEditorLayer*>(LevelEditorLayer::get());
    if (!m_pCurrentSwatchDragging->isDummy())
        ublel->placeDownGeometryNode(ublel->getGeoNodesContainer()->convertToNodeSpace(pTouch->getLocation()), m_pCurrentSwatchDragging->getGeometryNode());
    //ublel->deleteGeoNodeGhost();

    m_pCurrentSwatchDragging = nullptr;
}