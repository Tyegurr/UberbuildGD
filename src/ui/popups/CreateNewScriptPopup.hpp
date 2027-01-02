#pragma once

#include <Geode/binding/FLAlertLayer.hpp>
#include <Geode/ui/TextInput.hpp>
#include "../components/AlertLayer.hpp"

using namespace cocos2d;

namespace ub {
    class ScriptsMenuPopup;

    class CreateNewScriptPopup : public AlertLayer {
        friend class CreateNewScriptPopupDelegate;
    private:
        ScriptsMenuPopup* m_srcPopup;
        geode::TextInput* m_input;
    public:
        static CreateNewScriptPopup* create(ScriptsMenuPopup* popup);
        bool init(ScriptsMenuPopup* popup);

        void onCreateBtn(CCObject* sender);
    };
}