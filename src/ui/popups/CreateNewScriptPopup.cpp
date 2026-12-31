#include "CreateNewScriptPopup.hpp"
#include "ScriptsMenuPopup.hpp"

using namespace ub;

void CreateNewScriptPopupDelegate::FLAlert_Clicked(FLAlertLayer* layer, bool btn2) {
    if (!btn2) return;

    auto popup = geode::cast::typeinfo_cast<CreateNewScriptPopup*>(layer);
    if (!popup) return;

    //TODO: add a public method to ScriptsMenuPopup to add a new script entry
    //TODO: oh also ScriptsManager class
    // mmmmm fuck that's good
}

CreateNewScriptPopup* CreateNewScriptPopup::create(ScriptsMenuPopup* popup) {
    auto ret = new CreateNewScriptPopup();
    if (ret->init(popup)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}
bool CreateNewScriptPopup::init(ScriptsMenuPopup* popup) {
    if (!FLAlertLayer::init(
        new CreateNewScriptPopupDelegate(),
        "New Script",
        "",
        "Cancel",
        "Create",
        290.f,
        false,
        140.f,
        1.f
    )) return false;

    m_srcPopup = popup;

    CCMenu* inputMenu = CCMenu::create();
    inputMenu->setID("input-menu");
    inputMenu->setZOrder(3);
    inputMenu->setPosition(m_mainLayer->getContentSize()/2.f);
    m_mainLayer->addChild(inputMenu);

    m_input = geode::TextInput::create(244.f, "Name", "bigFont.fnt");
    m_input->setID("name-input");
    m_input->setPositionY(3.f);
    inputMenu->addChild(m_input);

    return true;
}