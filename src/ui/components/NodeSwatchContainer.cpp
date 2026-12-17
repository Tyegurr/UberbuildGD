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

void NodeSwatchContainer::update(float dt) {
    if (m_bDraggingSwatch) {
        if (m_pCurrentSwatchDragging == nullptr) return;
        m_pCurrentSwatchDragging->setPosition(m_pCurrentSwatchDragging->getPosition().lerp(m_currentSwatchTargetPos, dt * 16.f));
        m_ghostDragPos = m_ghostDragPos.lerp(m_currentSwatchTargetPos, dt * 8.f);
        
        UBLevelEditorLayer* ublel = modify_cast<UBLevelEditorLayer*>(LevelEditorLayer::get());
        CCSize tSize = alpha::editor_tabs::EditorTab::getAvailableSize();
        if (m_currentSwatchTargetPos.y > tSize.height) {
            if (!m_bFingeringLEL) {
                ublel->makeGeoNodeGhost();
                m_bFingeringLEL = true;
            }

            m_pCurrentSwatchDragging->setOpacity(std::lerp(m_pCurrentSwatchDragging->getOpacity(), 100, 8.f * dt));

            CCNode* gnc = ublel->getGeoNodesContainer();
            if (!gnc) return;
            ublel->moveGeoNodeGhost(gnc->convertToNodeSpace(m_ghostDragPos));
        } else {
            if (m_bFingeringLEL) {
                ublel->deleteGeoNodeGhost();
                m_bFingeringLEL = false;
            }

            m_pCurrentSwatchDragging->setOpacity(std::lerp(m_pCurrentSwatchDragging->getOpacity(), 255, 8.f * dt));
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

        if (touchLocation.x >= left && touchLocation.x <= right) {
            m_pCurrentSwatchDragging = static_cast<GeometryNodeDisplaySwatch*>(node);
            if (!m_pCurrentSwatchDragging) return false;
            m_bDraggingSwatch = true;
            m_fSwatchRotationAcceleration = 0.f;
            m_currentSwatchOGPos = node->getPosition();
            m_ghostDragPos = node->getPosition();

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

            return true;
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
    m_bDraggingSwatch = false;
    m_pCurrentSwatchDragging = nullptr;

    UBLevelEditorLayer* ublel = modify_cast<UBLevelEditorLayer*>(LevelEditorLayer::get());
    ublel->deleteGeoNodeGhost();
}