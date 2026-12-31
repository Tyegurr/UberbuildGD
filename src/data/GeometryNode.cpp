#include "GeometryNode.hpp"

using namespace ub;

GeometryNodeInstanceInput::GeometryNodeInstanceInput(const GeometryNodeInput& from) {
    m_iType = from.m_type;
    m_sId = from.m_id;
    m_sDisplayName = from.m_displayName;
}

GeometryNodeValueType GeometryNodeInstanceInput::getType() { return m_iType; }
const std::string& GeometryNodeInstanceInput::getId() { return m_sId; }
const std::string& GeometryNodeInstanceInput::getDisplayName() { return m_sDisplayName; }
GeometryNodeInstance* GeometryNodeInstanceInput::getAttachedInstance() { return m_pAttachedInstance; }

GeometryNodeInstanceOutput::GeometryNodeInstanceOutput(const GeometryNodeOutput &from) {
    m_iType = from.m_type;
    m_sId = from.m_id;
    m_sDisplayName = from.m_displayName;
}

GeometryNodeValueType GeometryNodeInstanceOutput::getType() { return m_iType; }
const std::string& GeometryNodeInstanceOutput::getId() { return m_sId; }
const std::string& GeometryNodeInstanceOutput::getDisplayName() { return m_sDisplayName; }
GeometryNodeInstance* GeometryNodeInstanceOutput::getAttachedInstance() { return m_pAttachedInstance; }

GeometryNodeInstance::GeometryNodeInstance(const GeometryNode& from) {
    m_id = from.m_id;
    m_displayName = from.m_displayName;
    m_category = from.m_category;
    m_aInputs = {};
    for (int i = 0; i < from.m_inputs.size(); i++) {
        auto pInstInput = new GeometryNodeInstanceInput(from.m_inputs[i]);
        m_aInputs.push_back(pInstInput);
    }
    m_aOutputs = {};
    for (int i = 0; i < from.m_outputs.size(); i++) {
        auto pInstOutput = new GeometryNodeInstanceOutput(from.m_outputs[i]);
        m_aOutputs.push_back(pInstOutput);
    }
}

const std::string& GeometryNodeInstance::getId() { return m_id; }
const std::string& GeometryNodeInstance::getDisplayName() { return m_displayName; }
GeometryNodeCategoryType GeometryNodeInstance::getCategory() { return m_category; }
const std::vector<GeometryNodeInstanceInput*>& GeometryNodeInstance::getInputs() { return m_aInputs; }
const std::vector<GeometryNodeInstanceOutput*>& GeometryNodeInstance::getOutputs() { return m_aOutputs; }