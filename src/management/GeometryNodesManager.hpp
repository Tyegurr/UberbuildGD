#pragma once
#include "../hooks/UBLevelEditorLayer.hpp"
#include "../data/GeometryNode.hpp"
#include "../ui/editor/GeometryNodeLayer.hpp"

namespace ub::man {
    class GeometryNodesManager {
    private:
        static GeometryNodesManager* s_instancePtr;
        GeometryNodesManager();

        UBLevelEditorLayer* m_ubLEL;
        ui::editor::GeometryNodeLayer* m_geoNodeLayer;
    public:
        static GeometryNodesManager* get();

        void initForEditorSesh(UBLevelEditorLayer* ublel);
        void cleanupFromEditorSesh();

        ui::editor::GeometryNodeLayer* getGeometryNodeLayer();
        void placeNewGeometryNodeAtPosition(const CCPoint& pos, const GeometryNode& gNode);
    };
}