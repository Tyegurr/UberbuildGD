#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/Toggler.hpp>
#include <Geode/ui/NineSlice.hpp>
#include <Geode/ui/ScrollLayer.hpp>
#include <alphalaneous.editortab_api/API.hpp>
#include "../ui/ToolbarCategoriesMenu.hpp"

using namespace geode::prelude;

class $modify(UBEditorUI, EditorUI) {
    bool init(LevelEditorLayer* lel) {
        if (!EditorUI::init(lel)) return false;

        CCMenu* toolbarCatMenu = typeinfo_cast<CCMenu*>(getChildByID("toolbar-categories-menu"));
        ub::ToolbarCategoriesMenu* neoCatMenu = ub::ToolbarCategoriesMenu::create();
        neoCatMenu->setID("toolbar-categories-menu");
        neoCatMenu->setZOrder(toolbarCatMenu->getZOrder());
        neoCatMenu->setPosition({ 1.8f, 0.f });
        addChild(neoCatMenu);

        toolbarCatMenu->setVisible(false);

        return true;

        //TODO: refactor/abstract this

        /*
        CCMenu* toolbarCategoriesMenu = typeinfo_cast<CCMenu*>(getChildByID("toolbar-categories-menu"));
        NineSlice* geoNodesOffBtnSprite = NineSlice::create("GJ_button_04.png");
        geoNodesOffBtnSprite->setContentSize({ 83.5f, 40.f });
        NineSlice* geoNodesOnBtnSprite = NineSlice::create("GJ_button_02.png");
        geoNodesOnBtnSprite->setContentSize({ 83.5f, 40.f });
        Toggler* geoNodesModeBtn = Toggler::create(
            geoNodesOffBtnSprite,
            geoNodesOnBtnSprite,
            nullptr
        );
        toolbarCategoriesMenu->addChild(geoNodesModeBtn);
        geoNodesModeBtn->setPositionX(toolbarCategoriesMenu->getContentWidth() / 2.f);
        geoNodesModeBtn->setPositionY(geoNodesModeBtn->getPositionY() - 23.5f);

        ScrollLayer* newCatMenu = ScrollLayer::create({ 90.f, 90.f }, true, true);
        newCatMenu->setAnchorPoint({ 0.f, 0.f });
        newCatMenu->setPositionX(1.8f);
        newCatMenu->setScale(0.9f);
        newCatMenu->setID("toolbar-categories-menu"_spr);
        newCatMenu->setZOrder(toolbarCategoriesMenu->getZOrder());
        this->addChild(newCatMenu);

        // move all of those children to the content layer
        while (toolbarCategoriesMenu->getChildrenCount() > 0) {
            CCNode* actualNode = toolbarCategoriesMenu->getChildByIndex(0);
            Ref<CCNode> keepMeAlivePlease = toolbarCategoriesMenu->getChildByIndex(0);

            toolbarCategoriesMenu->removeChild(actualNode, false);
            newCatMenu->m_contentLayer->addChild(actualNode);
        }

        // does a layout even have an option for max width? idk but i cant recall
        const float fPad = 3.5f;
        float newHeight = fPad * 2.f;
        log::debug("{}", newHeight);
        bool skippedTooSmall = false;
        for (CCNode* child : newCatMenu->m_contentLayer->getChildrenExt()) {
            if (child->getContentWidth() <= 43.5f) {
                if (skippedTooSmall) {
                    skippedTooSmall = false;
                    continue;
                }

                newHeight += (child->getContentHeight() + fPad);
                skippedTooSmall = true;

                continue;
            }
            skippedTooSmall = false;
            newHeight += (child->getContentHeight() + fPad);

            log::debug("{}", newHeight);
        }
        newCatMenu->m_contentLayer->setContentHeight(newHeight);

        // everything needs to be moved up
        float heightDiff = newCatMenu->m_contentLayer->getContentHeight() - toolbarCategoriesMenu->getContentHeight();
        for (CCNode* child : newCatMenu->m_contentLayer->getChildrenExt()) {
            child->setPositionY(child->getPositionY() + heightDiff);
        }

        return true;*/
    }
};