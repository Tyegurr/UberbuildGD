#pragma once

#include <string>
#include <Geode/ui/Popup.hpp>

using namespace geode;

namespace ub {
    // FLAlertLayer reimpl thats goon worthy
    class AlertLayer : public Popup {
    protected:
        CCNode* m_buttonsContainer;
        Label* m_contentTextArea;

        virtual bool init(std::string_view title, std::string_view content, float width, float height);
    public:
        static AlertLayer* create(std::string_view title, std::string_view content);

        void setInternalContentWidth(float width);

        void createNewButton(std::string_view label, Button::ButtonCallback callback = nullptr, bool closePopup = true);
    };
}