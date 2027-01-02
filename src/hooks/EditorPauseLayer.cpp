#include <Geode/Geode.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/ui/NineSlice.hpp>
#include <Geode/ui/Layout.hpp>
#include <Geode/ui/Label.hpp>

#include "../management/ScriptsManager.hpp"
#include "../ui/popups/ScriptsMenuPopup.hpp"

#include "../ui/components/AlertLayer.hpp"

using namespace geode::prelude;

class $modify(UBEditorPauseLayer, EditorPauseLayer) {
    void makeSettingsMenuBtn(std::string_view label, SEL_MenuHandler callback = nullptr) {
        CCMenu* settingsMenu = typeinfo_cast<CCMenu*>(getChildByID("settings-menu"));
        if (!settingsMenu) return;

        float offFromTop = getContentHeight() - settingsMenu->getContentHeight();
        float newSettingsMenuHeight = settingsMenu->getContentHeight() + 32.f;
        if (newSettingsMenuHeight < getContentHeight() - offFromTop*2.f) {
            settingsMenu->setContentHeight(newSettingsMenuHeight);
        }

        NineSlice* nsBg = NineSlice::create("GJ_button_05.png");
        nsBg->setContentSize({ 82.f, 26.f });

        // tinker method
        nsBg->setLayout(
            SimpleRowLayout::create()
                ->setMainAxisScaling(AxisScaling::Scale)
                ->setCrossAxisScaling(AxisScaling::Scale)
                ->setMainAxisAlignment(MainAxisAlignment::Center)
                ->setCrossAxisAlignment(CrossAxisAlignment::Center)
                ->setCrossAxisDirection(AxisDirection::TopToBottom)
                ->setGap(4.f)
                ->setPadding({ 8.f, 4.f, 8.f, 6.f })
                ->ignoreInvisibleChildren(true)
                ->setMinRelativeScale(0.5f)
                ->setMaxRelativeScale(2.f)
        );

        Label* labelNode = Label::create(label.data(), "bigFont.fnt");
        labelNode->setLimitLabelWidth(nsBg->getContentWidth() - 16.f);
        nsBg->addChild(labelNode);
        nsBg->updateLayout();

        CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(nsBg, this, callback);
        settingsMenu->addChild(btn);

        settingsMenu->updateLayout();
    }
    bool init(LevelEditorLayer* lel) {
        if (!EditorPauseLayer::init(lel)) return false;

        makeSettingsMenuBtn("Scripts", menu_selector(UBEditorPauseLayer::onMacrosBtn));

        return true;
    }

    void onMacrosBtn(CCObject* sender) {
        ub::ScriptsMenuPopup::create()->show();
    }
};