#include <Geode/Geode.hpp>
#include "management/GeometryNodesManager.hpp"
#include <Geode/ui/GeodeUI.hpp>
#include "ui/popups/ModCreditsPopup.hpp"
#include "management/ScriptsManager.hpp"

using namespace geode::prelude;

CCNode* searchRecursivelyForNodeWithID(CCNode* node, ZStringView id) {
    CCNode* ret = nullptr;
    for (CCNode* child : node->getChildrenExt()) {
        if (child->getID() == id) return child;
        ret = searchRecursivelyForNodeWithID(child, id);
        if (ret != nullptr) return ret;
    }
    return ret;
}

$on_mod(Loaded) {
    ub::man::GeometryNodesManager::get()->loadAllNodes();

    ModPopupUIEvent().listen([](FLAlertLayer* layer, std::string_view name, std::optional<Mod*> mod) {
        if (name != "tyegurr.uberbuild") return ListenerResult::Propagate;

        // ModPopup class does not expose it's members.
        // we'll have to violate this obvious safety feature
        // to hijack the support butotn, to show our custom
        // popup
        CCMenu* linksContainer = typeinfo_cast<CCMenu*>(layer->getChildByIDRecursive("links-container"));
        if (!linksContainer) return ListenerResult::Propagate;

        // for some reason this event can be called multiple times at once. I don't want that so
        // i'm doing this as a precaution
        if (linksContainer->getChildByID("modify-check"_spr)) return ListenerResult::Propagate;
        CCNode* modifyCheck = CCNode::create();
        modifyCheck->setID("modify-check"_spr);
        linksContainer->addChild(modifyCheck);

        CCMenuItemSpriteExtra* supportBtn = typeinfo_cast<CCMenuItemSpriteExtra*>(linksContainer->getChildByID("support"));
        if (!supportBtn) return ListenerResult::Propagate;
        supportBtn->m_pfnSelector = nullptr; // bye
        supportBtn->addActivateCallback([](CCMenuItem* sender) {
            ub::ModCreditsPopup::create()->show();
            return ListenerResult::Stop;
        });

        return ListenerResult::Propagate;
    }).leak();

    //MaybeTodo: dynamically initialize and deinitialize when entering the editor
    ub::man::ScriptsManager::get()->init();
}