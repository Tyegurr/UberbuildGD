#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/Toggler.hpp>
#include <Geode/ui/NineSlice.hpp>
#include <Geode/ui/ScrollLayer.hpp>
#include <alphalaneous.editortab_api/API.hpp>
#include "../ui/ToolbarCategoriesMenu.hpp"
#include <Geode/ui/Label.hpp>
#include <Geode/ui/Layout.hpp>
#include "../ui/components/NodeSwatchContainer.hpp"
#include "../data/all.h"

using namespace geode::prelude;
using namespace alpha::ui;
using namespace alpha::editor_tabs;
using namespace ub;

class $modify(UBEditorUI, EditorUI) {
    struct Fields {
        CCMenu* m_cachedLegacyCategoryMenu;
        ub::ToolbarCategoriesMenu* m_cachedCategoryMenu;
    };

    bool init(LevelEditorLayer* lel) {
        if (!EditorUI::init(lel)) return false;

        Fields* fields = m_fields.self();

        CCMenu* toolbarCatMenu = typeinfo_cast<CCMenu*>(getChildByID("toolbar-categories-menu"));
        ub::ToolbarCategoriesMenu* neoCatMenu = ub::ToolbarCategoriesMenu::create();
        neoCatMenu->setID("toolbar-categories-menu"_spr);
        neoCatMenu->setZOrder(toolbarCatMenu->getZOrder());
        neoCatMenu->setPosition({ 1.8f, 0.f });
        neoCatMenu->setScale(toolbarCatMenu->getScale());
        addChild(neoCatMenu);

        makeGeoNodesMode();

        neoCatMenu->createNewIconicButton("edit_buildBtn_001.png", true, false, []() {
            alpha::editor_tabs::switchMode(alpha::editor_tabs::Build);
        });
        neoCatMenu->createNewIconicButton("edit_editBtn_001.png", true, false, []() {
            alpha::editor_tabs::switchMode(alpha::editor_tabs::Edit);
        });
        neoCatMenu->createNewIconicButton("edit_deleteBtn_001.png", true, false, []() {
            alpha::editor_tabs::switchMode(alpha::editor_tabs::Delete);
        });
        neoCatMenu->createNewIconicButton("edit_viewBtn_001.png", true, false, []() {
            alpha::editor_tabs::switchMode(alpha::editor_tabs::View);
        });
        neoCatMenu->createNewLabelledButton("Geo Nodes", true, []() {
            alpha::editor_tabs::switchMode("geometry-nodes"_spr);
        });

        toolbarCatMenu->setVisible(false);

        schedule(schedule_selector(UBEditorUI::customUpdate), 0.f, kCCRepeatForever, 0.f);

        fields->m_cachedLegacyCategoryMenu = toolbarCatMenu;
        fields->m_cachedCategoryMenu = neoCatMenu;

        return true;
    }

    alpha::ui::AdvancedScrollLayer* makeScrollLayerForGNTab(alpha::editor_tabs::EditorTab* tabNode) {
        CCSize targetedSize = alpha::editor_tabs::EditorTab::getAvailableSize();

        AdvancedScrollLayer* scrollLayer = AdvancedScrollLayer::create({ targetedSize.width, targetedSize.height - 12.f });
        scrollLayer->setAnchorPoint({ 0.f, 0.f });
        scrollLayer->setPosition({ targetedSize.width / -2.f, -34.f });
        scrollLayer->setHorizontalScroll(true);
        scrollLayer->setVerticalScroll(false);
        scrollLayer->setHorizontalScrollWheel(true);
        tabNode->addChild(scrollLayer);

        alpha::ui::AdvancedScrollBar* scrollBar = alpha::ui::AdvancedScrollBar::create(scrollLayer, alpha::ui::ScrollOrientation::Horizontal);
        scrollBar->setContentHeight(targetedSize.width);
        scrollBar->setPositionX(0.f);
        scrollBar->setPositionY((targetedSize.height / -2.f) + 6.f);
        tabNode->addChild(scrollBar);

        return scrollLayer;
    }
    void makeGeoNodesMode() {
        alpha::editor_tabs::Mode* geoNodesMode = alpha::editor_tabs::createMode("geometry-nodes"_spr);

        alpha::editor_tabs::EditorTab* allTabNode = alpha::editor_tabs::EditorTab::create();
        {
            // dont use scroll layers on drag n drops
            int pagesWeCanMake = 1 + floor(kAllGeometryNodes.size() / 12.f);
            allTabNode->overrideSize(true, 1, 1);
            allTabNode->setItemless(true);

            for (int i = 0; i < pagesWeCanMake; i++) {
                NodeSwatchContainer* nscon = NodeSwatchContainer::create();
                nscon->setPosition({ 0.f, 0.f });
                nscon->setContentSize(EditorTab::getAvailableSize());

                for (int j = 0; j < 12; j++) {
                    int relIdx = (i*12)+j;
                    if (relIdx >= kAllGeometryNodes.size()) break; // no!

                    nscon->addSwatch(kAllGeometryNodes[relIdx]);
                }
                
                nscon->setPosition(EditorTab::getAvailableSize() / -2.f);
                allTabNode->addChild(nscon);
            }
            //alpha::ui::AdvancedScrollLayer* scrollLayer = makeScrollLayerForGNTab(allTabNode);

            /*NodeSwatchContainer* nscon = NodeSwatchContainer::create(scrollLayer);
            nscon->setPosition({ 0.f, 0.f });
            nscon->setContentHeight(scrollLayer->getContentHeight());
            nscon->setContentWidth(0.f);
            
            for (int i = 0; i < kAllGeometryNodes.size(); i++) {
                nscon->addSwatch(kAllGeometryNodes[i]);
            }

            scrollLayer->addChild(nscon);
            scrollLayer->getContentLayer()->setContentWidth(nscon->getContentWidth());*/
        }

        alpha::editor_tabs::EditorTab* presetsTabNode = alpha::editor_tabs::EditorTab::create();
        {
        }

        alpha::editor_tabs::Tab* allTab = geoNodesMode->createTab("all-nodes"_spr, allTabNode, CCSprite::createWithSpriteFrameName("plushies_001.png"));
        alpha::editor_tabs::Tab* presetsTab = geoNodesMode->createTab("user-node-presets"_spr, presetsTabNode, Label::create("C", "bigFont.fnt"));
    }
    void customUpdate(float dt) {
        Fields* fields = m_fields.self();

        fields->m_cachedCategoryMenu->setScale(fields->m_cachedLegacyCategoryMenu->getScale());
    }
};