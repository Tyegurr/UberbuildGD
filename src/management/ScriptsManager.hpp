#pragma once

namespace ub::man {
    class ScriptsManager {
    protected:
        ScriptsManager();
        static ScriptsManager* s_pInstance;
    public:
        static ScriptsManager* get();
        void init();
    };
}