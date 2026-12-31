#pragma once
#include "../hooks/UBLevelEditorLayer.hpp"
#include "../data/GeometryNode.hpp"
#include "../ui/editor/GeometryNodeLayer.hpp"
#include <matjson.hpp>

namespace ub::man {
    class GeometryNodesManager {
    private:
        static GeometryNodesManager* s_instancePtr;
        GeometryNodesManager();

        UBLevelEditorLayer* m_ubLEL;
        ui::editor::GeometryNodeLayer* m_geoNodeLayer;
        std::vector<GeometryNode> m_loadedNodes{};

        void _loadNodeFromJSON(matjson::Value& val);
        GeometryNodeCategoryType _categoryStringToNum(const std::string& str);
        GeometryNodeValueType _valueStringToNum(const std::string& str);
    public:
        static GeometryNodesManager* get();

        void loadAllNodes();
        size_t getTotalCountOfLoadedNodes();
        const GeometryNode& getLoadedNodeByIndex(size_t idx);

        void initForEditorSesh(UBLevelEditorLayer* ublel);
        void cleanupFromEditorSesh();

        ui::editor::GeometryNodeLayer* getGeometryNodeLayer();
        void placeNewGeometryNodeAtPosition(const CCPoint& pos, const GeometryNode& gNode);
    };
}