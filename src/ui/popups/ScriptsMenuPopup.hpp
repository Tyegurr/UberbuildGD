#pragma once
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/NineSlice.hpp>

using namespace cocos2d;

namespace ub {
    class ScriptsMenuPopup : public geode::Popup {
    protected:
        bool init();
    private:
        CCMenu* m_scriptsListsMenu;
        CCMenu* m_scriptInfoMenu;
        geode::Label* m_scriptNotSelectedLabel;
    public:
        static ScriptsMenuPopup* create();

        void onNewScriptBtn(CCObject* sender);
    };
}