#pragma once

#include <string>
#include <vector>

namespace ub {
    enum GeometryNodeValueType {
        GNODE_VALUE_TYPE_INTEGER = 0,
        GNODE_VALUE_TYPE_FLOAT,
        GNODE_VALUE_TYPE_VECTOR_2D,
        GNODE_VALUE_TYPE_OBJECT_REFERENCE,
        GNODE_VALUE_TYPE_OBJECT_REFERENCE_OR_GROUP_ID,
        GNODE_VALUE_TYPE_ARRAY
    };

    struct GeometryNodeInput {
        GeometryNodeValueType m_type;
        std::string m_id;
        std::string m_displayName;
    };
    struct GeometryNodeOutput {
        GeometryNodeValueType m_type;
        std::string m_id;
        std::string m_displayName;
    };

    struct GeometryNode {
        std::string m_id;
        std::string m_displayName;
        std::string m_category;
        std::vector<GeometryNodeInput> m_inputs;
        std::vector<GeometryNodeOutput> m_outputs;
    };
}