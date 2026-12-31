#include "GeometryNodesManager.hpp"
#include "../ui/components/GeometryNodeDisplay.hpp"
#include <matjson.hpp>
#include <asp/fs.hpp>
#include <Geode/loader/Dirs.hpp>
#include <Geode/loader/Mod.hpp>

using namespace ub::man;

GeometryNodesManager* GeometryNodesManager::s_instancePtr = nullptr;
GeometryNodesManager::GeometryNodesManager() { }

void GeometryNodesManager::_loadNodeFromJSON(matjson::Value &val) {
    GeometryNode gNode{};
    if (val.contains("dont_include") && val["dont_include"].isBool()) {
        if (val["dont_include"].asBool().unwrapOr(false) == true) return;
    }

    if (val.contains("id") && val["id"].isString()) {
        gNode.m_id = val["id"].asString().unwrapOr("error");
    } else { gNode.m_id = "error"; }

    if (val.contains("name") && val["name"].isString()) {
        gNode.m_displayName = val["name"].asString().unwrapOr("Error");
    } else { gNode.m_displayName = "Error"; }

    if (val.contains("category") && val["category"].isString()) {
        std::string category = val["category"].asString().unwrapOr("");
        gNode.m_category = _categoryStringToNum(category);
    }

    if (val.contains("inputs") && val["inputs"].isArray()) {
        gNode.m_inputs = {};
        for (matjson::Value& subval : val["inputs"]) {
            GeometryNodeInput gNodeInput{};

            gNodeInput.m_type = GNODE_VALUE_TYPE_INTEGER; //FIXME: placeholder
            //TODO: type
            //TODO: flags (handle both this and type with a subcall)
            if (subval.contains("id") && subval["id"].isString()) {
                gNodeInput.m_id = subval["id"].asString().unwrapOr("error");
            } else { gNodeInput.m_id = "error"; }
            if (subval.contains("name") && subval["name"].isString()) {
                gNodeInput.m_displayName = subval["name"].asString().unwrapOr("Error");
            } else { gNodeInput.m_displayName = "Error"; }

            gNode.m_inputs.push_back(gNodeInput);
        }
    }
    if (val.contains("outputs") && val["outputs"].isArray()) {
        gNode.m_outputs = {};
        for (matjson::Value& subval : val["outputs"]) {
            GeometryNodeOutput gNodeOutput{};

            gNodeOutput.m_type = GNODE_VALUE_TYPE_INTEGER; //FIXME: placeholder
            //TODO: type
            //TODO: flags (handle both this and type with a subcall)
            if (subval.contains("id") && subval["id"].isString()) {
                gNodeOutput.m_id = subval["id"].asString().unwrapOr("error");
            } else { gNodeOutput.m_id = "error"; }
            if (subval.contains("name") && subval["name"].isString()) {
                gNodeOutput.m_displayName = subval["name"].asString().unwrapOr("Error");
            } else { gNodeOutput.m_displayName = "Error"; }

            gNode.m_outputs.push_back(gNodeOutput);
        }
    }

    m_loadedNodes.push_back(gNode);
}

ub::GeometryNodeCategoryType GeometryNodesManager::_categoryStringToNum(const std::string &str) {
    if (str == "objects") return GNODE_CAT_TYPE_OBJECTS;
    return GNODE_CAT_TYPE_NULL;
}

ub::GeometryNodeValueType GeometryNodesManager::_valueStringToNum(const std::string &str) {
    return GNODE_VALUE_TYPE_INTEGER;
}

GeometryNodesManager* GeometryNodesManager::get() {
    if (!s_instancePtr)
        s_instancePtr = new GeometryNodesManager();
    return s_instancePtr;
}

void GeometryNodesManager::loadAllNodes() {
    asp::fs::Path searchPath = geode::dirs::getGeodeResourcesDir() / Mod::get()->getID();

    // Believe it or not this is C++. what the hell.

    auto iter = asp::fs::iterDirRecursive(searchPath);
    if (iter.isErr()) {
        geode::log::error("For some ungodly reason, the crucial path \"{}\" does not exist. You good?", searchPath);
        return;
    }
    for (auto res : iter.unwrap()) {
        if (res.isErr()) continue;
        auto entry = res.unwrap();
        if (entry.isDir()) continue;

        asp::fs::Path entryPath = entry.path;
        if (!entryPath.filename().has_value()) continue;
        std::string filenameStr = entryPath.filename()->string();
        if (!filenameStr.starts_with("node_") || !filenameStr.ends_with(".json")) continue;

        auto readFileRes = geode::utils::file::readJson(entryPath);
        if (readFileRes.isErr()) continue;
        _loadNodeFromJSON(readFileRes.unwrap());
    }
}
size_t GeometryNodesManager::getTotalCountOfLoadedNodes() {
    return m_loadedNodes.size();
}

const ub::GeometryNode &GeometryNodesManager::getLoadedNodeByIndex(size_t idx) {
    return m_loadedNodes[idx];
}

void GeometryNodesManager::initForEditorSesh(UBLevelEditorLayer* ublel) {
    m_ubLEL = ublel;

    CCNode* mainNode = ublel->getChildByID("main-node");
    if (!mainNode) return;
    CCLayer* batchLayer = static_cast<CCLayer*>(mainNode->getChildByID("batch-layer"));
    if (!batchLayer) return;

    m_geoNodeLayer = ui::editor::GeometryNodeLayer::create();
    m_geoNodeLayer->setPosition({ 0.f, 0.f });
    batchLayer->addChild(m_geoNodeLayer);
}
void GeometryNodesManager::cleanupFromEditorSesh() {
}

ub::ui::editor::GeometryNodeLayer* GeometryNodesManager::getGeometryNodeLayer() {
    return m_geoNodeLayer;
}
void GeometryNodesManager::placeNewGeometryNodeAtPosition(const CCPoint& pos, const GeometryNode& gNode) {
    GeometryNodeInstance* gNodeInstance = new GeometryNodeInstance(gNode);
    GeometryNodeDisplay* gNodeDisp = GeometryNodeDisplay::createWithInstance(gNodeInstance);
    m_geoNodeLayer->addChild(gNodeDisp);
    gNodeDisp->setPosition(m_geoNodeLayer->getParent()->convertToNodeSpace(pos));
}