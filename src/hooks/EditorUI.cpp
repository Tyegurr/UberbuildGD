#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/Toggler.hpp>
#include <Geode/ui/NineSlice.hpp>
#include <Geode/ui/ScrollLayer.hpp>
#include <alphalaneous.editortab_api/API.hpp>
#include "../ui/ToolbarCategoriesMenu.hpp"
#include <Geode/ui/Label.hpp>
#include <Geode/ui/Layout.hpp>
#include "../ui/components/GeometryNodeDisplaySwatch.hpp"

using namespace geode::prelude;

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
        alpha::ui::AdvancedScrollLayer* scrollLayer = alpha::ui::AdvancedScrollLayer::create({ tabNode->getContentWidth(), tabNode->getContentHeight() - 12.f });
        scrollLayer->setAnchorPoint({ 0.f, 0.f });
        scrollLayer->setPosition({ 0.f, 12.f });
        tabNode->addChild(scrollLayer);

        alpha::ui::AdvancedScrollBar* scrollBar = alpha::ui::AdvancedScrollBar::create(scrollLayer, alpha::ui::ScrollOrientation::Horizontal);
        scrollBar->setPosition({ tabNode->getContentWidth() / 2.f, 6.f });
        scrollBar->setContentWidth(tabNode->getContentWidth());
        tabNode->addChild(scrollBar);

        return scrollLayer;
    }
    CCMenu* makeScrollMenuForGNScrollLayer(alpha::ui::AdvancedScrollLayer* scrollLayer) {
        CCMenu* ret = CCMenu::create();
        ret->setAnchorPoint({ 0.f, 0.f });
        ret->setLayout(
            ColumnLayout::create()
                ->setGap(3.f)
                ->setGrowCrossAxis(true)
                ->setAxisAlignment(AxisAlignment::Start)
                ->setCrossAxisAlignment(AxisAlignment::Start)
                ->ignoreInvisibleChildren(false)
        );
        ret->setPosition({ 0.f, 0.f });
        scrollLayer->getContentLayer()->addChild(ret);

        return ret;
    }
    void makeGeoNodesMode() {
        alpha::editor_tabs::Mode* geoNodesMode = alpha::editor_tabs::createMode("geometry-nodes"_spr);

        alpha::editor_tabs::EditorTab* allTabNode = alpha::editor_tabs::EditorTab::create();
        {
            alpha::ui::AdvancedScrollLayer* scrollLayer = makeScrollLayerForGNTab(allTabNode);
            CCMenu* menu = makeScrollMenuForGNScrollLayer(scrollLayer);

            for (int i = 0; i < 8; i++) {
                ub::GeometryNodeDisplaySwatch* swatch = ub::GeometryNodeDisplaySwatch::create();
                menu->addChild(swatch);
                menu->updateLayout();
                scrollLayer->getContentLayer()->setContentSize(menu->getContentSize());
            }
        }

        alpha::editor_tabs::EditorTab* presetsTabNode = alpha::editor_tabs::EditorTab::create();
        {
            alpha::ui::AdvancedScrollLayer* scrollLayer = makeScrollLayerForGNTab(presetsTabNode);
            CCMenu* menu = makeScrollMenuForGNScrollLayer(scrollLayer);

            for (int i = 0; i < 8; i++) {
                ub::GeometryNodeDisplaySwatch* swatch = ub::GeometryNodeDisplaySwatch::create();
                menu->addChild(swatch);
                menu->updateLayout();
            }
        }

        alpha::editor_tabs::Tab* allTab = geoNodesMode->createTab("all-nodes"_spr, allTabNode, CCSprite::createWithSpriteFrameName("plushies_001.png"));
        alpha::editor_tabs::Tab* presetsTab = geoNodesMode->createTab("user-node-presets"_spr, presetsTabNode, Label::create("C", "bigFont.fnt"));
    }
    void customUpdate(float dt) {
        Fields* fields = m_fields.self();

        fields->m_cachedCategoryMenu->setScale(fields->m_cachedLegacyCategoryMenu->getScale());
    }
};