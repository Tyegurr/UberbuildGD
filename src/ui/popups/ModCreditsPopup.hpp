#pragma once

#include <Geode/binding/FLAlertLayer.hpp>

using namespace cocos2d;

namespace ub {
    class ModCreditsPopup : public FLAlertLayer {
    public:
        static ModCreditsPopup* create();

        bool init() override;

        void onKofiBtn(CCObject* sender);
    };
}