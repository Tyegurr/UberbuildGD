#pragma once

#include <Geode/binding/FLAlertLayer.hpp>
#include <Geode/ui/TextInput.hpp>

using namespace cocos2d;

namespace ub {
    class ScriptsMenuPopup;

    class CreateNewScriptPopupDelegate : public FLAlertLayerProtocol {
    public:
        void FLAlert_Clicked(FLAlertLayer* layer, bool btn2) override;
    };
    class CreateNewScriptPopup : public FLAlertLayer {
        friend class CreateNewScriptPopupDelegate;
    private:
        ScriptsMenuPopup* m_srcPopup;
        geode::TextInput* m_input;
    public:
        static CreateNewScriptPopup* create(ScriptsMenuPopup* popup);
        bool init(ScriptsMenuPopup* popup);
    };
}