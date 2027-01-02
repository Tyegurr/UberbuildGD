#include "CreateNewScriptPopup.hpp"
#include "ScriptsMenuPopup.hpp"
#include "../../management/ScriptsManager.hpp"

using namespace ub;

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
    if (!AlertLayer::init("New Script", "", 290.f, 140.f)) return false;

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

    createNewButton("Cancel");
    createNewButton("Create", [this](Button* sender){ onCreateBtn(sender); });

    return true;
}

void CreateNewScriptPopup::onCreateBtn(CCObject *sender) {
    auto entryRes = man::ScriptsManager::get()->createNewScriptEntryFromName(m_input->getString());
    if (entryRes.isErr()) {
        auto err = entryRes.err();
        if (!err.has_value()) {
            geode::createQuickPopup("Error", "Unknown Error", "Cancel", "Try again", [this](FLAlertLayer*, bool btn2) {
                if (!btn2) return;
                CreateNewScriptPopup::create(m_srcPopup)->show();
            });
            return;
        }

        auto eVal = err.value();
        if (eVal == man::ScriptsManager::CNSERR_NAME_TAKEN) {
            geode::createQuickPopup(
                "Error",
                "Sorry, this name has already been used.",
                "Cancel",
                "Try again", [this](FLAlertLayer*, bool btn2) {
                if (!btn2) return;
                CreateNewScriptPopup::create(m_srcPopup)->show();
            });
            return;
        }
    }
    m_srcPopup->addNewScriptEntry(entryRes.unwrap());
}
