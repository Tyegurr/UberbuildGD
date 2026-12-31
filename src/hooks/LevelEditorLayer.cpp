#include <Geode/modify/LevelEditorLayer.hpp>

using namespace geode::prelude;

class $modify(UBLevelEditorLayer, LevelEditorLayer) {
    bool init(GJGameLevel* level, bool noUI) {
        if (!LevelEditorLayer::init(level, noUI)) return false;

        Mod::get()->setSavedValue<unsigned int>("last-edited-level-uid", level->m_uID);

        return true;
    }
};