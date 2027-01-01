#pragma once
#include <Geode/ui/Popup.hpp>
#include <alphalaneous.alphas-ui-pack/API.hpp>

using namespace cocos2d;

namespace ub {
    class ScriptsMenuPopupScriptEntryItem : public CCMenuItem {
    private:
        geode::NineSlice* m_bg;
        geode::Label* m_label;
    public:
        static ScriptsMenuPopupScriptEntryItem* create(std::string_view label, CCObject* target, SEL_MenuHandler selector);
        bool init(std::string_view label, CCObject* target, SEL_MenuHandler selector);

        void setContentWidth(float width);
    };

    class ScriptsMenuPopup : public geode::Popup {
    protected:
        bool init();
    private:
        CCMenu* m_scriptsListMenu;
        CCMenu* m_scriptInfoMenu;
        geode::Label* m_scriptNotSelectedLabel;
        alpha::ui::AdvancedScrollLayer* m_scriptsListScrollLayer;
        CCMenu* m_scriptsListScrollMenu;
        alpha::ui::AdvancedScrollBar* m_scriptsListScrollBar;
    public:
        static ScriptsMenuPopup* create();

        void onNewScriptBtn(CCObject* sender);

        void addNewScriptEntry(std::string_view label);
    };
}