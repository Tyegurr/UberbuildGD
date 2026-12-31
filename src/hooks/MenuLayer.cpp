#include <Geode/modify/Menulayer.hpp>

using namespace geode::prelude;

bool alreadyCheckedFirstLaunchArgs = false;

class $modify(MenulayerHooks, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        if (alreadyCheckedFirstLaunchArgs) return true;
        alreadyCheckedFirstLaunchArgs = true;

        Mod* mod = Mod::get();
        // i am having WAY too much trouble with geode's launch flag stuff. i
        // dont care anymoreeee
#ifdef _WIN32
        LPCSTR cmdlineArgsRaw = GetCommandLineA();
        auto argsSplit = utils::string::split(cmdlineArgsRaw, ' ');
        if (std::find(argsSplit.begin(), argsSplit.end(), "--tyegurr.uberbuild/edit-last-level-immediate") != argsSplit.end()) {
            if (!mod->hasSavedValue("last-edited-level-uid")) return true;
            unsigned int lastEditedLevelUid = mod->getSavedValue<unsigned int>("last-edited-level-uid");
            log::debug("saved value has: {}", lastEditedLevelUid);
            queueInMainThread([lastEditedLevelUid]() {
                GJGameLevel* lvl = nullptr;
                for (GJGameLevel* lvlIter : LocalLevelManager::sharedState()->m_localLevels->asExt<GJGameLevel*>()) {
                    if (lvlIter == nullptr) continue;
                    if (lvlIter->m_uID == lastEditedLevelUid) {
                        lvl = lvlIter;
                        break;
                    }
                }
                if (lvl == nullptr) return;

                CCScene* scene = CCScene::create();

                LevelEditorLayer* lel = LevelEditorLayer::create(lvl, false);
                scene->addChild(lel);

                CCDirector::get()->replaceScene(scene);
            });
        }
#endif

        return true;
    }
};