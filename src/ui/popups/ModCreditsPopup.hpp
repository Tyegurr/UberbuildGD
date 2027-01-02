#pragma once

#include <Geode/ui/Popup.hpp>

using namespace cocos2d;

namespace ub {
    // reject me once shame on me reject me twice.. crap.
    class ModCreditsPopup : public geode::Popup {
    private:
        CCNode* m_specialThanksListNode;
    public:
        static ModCreditsPopup* create();

        bool init() override;

        void onKofiBtn(CCObject* sender);
        void onPatreonBtn(CCObject* sender);
    };
}