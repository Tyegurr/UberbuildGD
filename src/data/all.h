#pragma once

#include "GeometryNode.hpp"
#include <vector>

namespace ub {
    const std::vector<GeometryNode> kAllGeometryNodes = {
        {
            "array", // m_id
            "Array", // m_displayName
            GNODE_CAT_TYPE_OBJECTS, // m_category,
            {
                {
                    GNODE_VALUE_TYPE_OBJECT_REFERENCE_OR_GROUP_ID, // m_type
                    "in-objects", // m_id
                    "Object or Group ID" // m_displayName
                }
            }, // m_inputs
            {
                {
                    GNODE_VALUE_TYPE_ARRAY, // m_type
                    "out-objects", // m_id
                    "Objects" // m_displayName
                }
            } // m_outputs
            // Remember that!
        }
    };
}