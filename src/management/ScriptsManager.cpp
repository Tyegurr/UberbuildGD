#include "ScriptsManager.hpp"

using namespace ub::man;

ScriptsManager::ScriptsManager() { }
ScriptsManager* ScriptsManager::s_pInstance = nullptr;

ScriptsManager* ScriptsManager::get() {
    if (!s_pInstance)
        s_pInstance = new ScriptsManager();
    return s_pInstance;
}
void ScriptsManager::init() {
}
