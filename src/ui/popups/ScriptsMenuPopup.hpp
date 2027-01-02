#pragma once
#include <Geode/ui/Popup.hpp>
#include "../../data/ScriptEntry.hpp"
#include <alphalaneous.alphas-ui-pack/API.hpp>

using namespace cocos2d;

namespace ub {
    class ScriptsMenuPopup;

    class ScriptsMenuPopupScriptEntryItem : public CCNode {
    private:
        ScriptsMenuPopup* m_popupTarget;
        geode::NineSlice* m_bg;
        geode::Label* m_label;
    public:
        static ScriptsMenuPopupScriptEntryItem* create(ScriptsMenuPopup* target, const ScriptEntry& entry, float width);
        bool init(ScriptsMenuPopup* target, const ScriptEntry& entry, float width);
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

        CCNode* m_scriptInfoContainer;
        ScriptEntry m_currentViewingScriptEntry;
        geode::Label* m_containerScriptNameLabel;
    public:
        static ScriptsMenuPopup* create();

        void onNewScriptBtn(CCObject* sender);
        void onRunScriptBtn(CCObject* sender);

        void addNewScriptEntry(const ScriptEntry& entry);
        void selectScriptEntry(const ScriptEntry& entry);
    };
}