#pragma once

#include <string>
#include <vector>

namespace ub {
    enum GeometryNodeValueType {
        GNODE_VALUE_TYPE_INTEGER = 0,
        GNODE_VALUE_TYPE_FLOAT,
        GNODE_VALUE_TYPE_VECTOR_2D
    };
    enum GeometryNodeCategoryType {
        GNODE_CAT_TYPE_NULL = 0,
        GNODE_CAT_TYPE_OBJECTS,
        GNODE_CAT_TYPE_MATH,
        GNODE_CAT_TYPE_SIMULATION
    };
    enum GeometryNodeInputFlag {
        /* Default, null flag */
        GNODE_INPUT_FLAG_NONE = 1
    };
    inline GeometryNodeInputFlag operator|(const GeometryNodeInputFlag a, const GeometryNodeInputFlag b) {
        return static_cast<GeometryNodeInputFlag>(static_cast<int>(a) | static_cast<int>(b));
    }
    enum GeometryNodeOutputFlag {
        /* Default, null flag */
        GNODE_OUTPUT_FLAG_NONE = 1,
        /* Specifically for the GameObject type, this makes the UI visual a picker button for a GameObject */
        GNODE_OUTPUT_FLAG_PICK = 2
    };
    inline GeometryNodeOutputFlag operator|(const GeometryNodeOutputFlag a, const GeometryNodeOutputFlag b) {
        return static_cast<GeometryNodeOutputFlag>(static_cast<int>(a) | static_cast<int>(b));
    }

    struct GeometryNodeInput {
        GeometryNodeValueType m_type;
        GeometryNodeInputFlag m_flags;
        std::string m_id;
        std::string m_displayName;
    };
    struct GeometryNodeOutput {
        GeometryNodeValueType m_type;
        GeometryNodeOutputFlag m_flags;
        std::string m_id;
        std::string m_displayName;
    };

    struct GeometryNode {
        std::string m_id;
        std::string m_displayName;
        GeometryNodeCategoryType m_category;
        std::vector<GeometryNodeInput> m_inputs;
        std::vector<GeometryNodeOutput> m_outputs;
    };

    class GeometryNodeInstance;

    class GeometryNodeInstanceInput {
    private:
        GeometryNodeValueType m_iType;
        std::string m_sId;
        std::string m_sDisplayName;
        GeometryNodeInstance* m_pAttachedInstance = nullptr;

        GeometryNodeInstanceInput(const GeometryNodeInput& from);

        friend class GeometryNodeInstance;
    public:
        GeometryNodeValueType getType();
        const std::string& getId();
        const std::string& getDisplayName();
        GeometryNodeInstance* getAttachedInstance();
    };

    class GeometryNodeInstanceOutput {
    private:
        GeometryNodeValueType m_iType;
        std::string m_sId;
        std::string m_sDisplayName;
        GeometryNodeInstance* m_pAttachedInstance = nullptr;

        GeometryNodeInstanceOutput(const GeometryNodeOutput& from);

        friend class GeometryNodeInstance;
    public:
        GeometryNodeValueType getType();
        const std::string& getId();
        const std::string& getDisplayName();
        GeometryNodeInstance* getAttachedInstance();
    };
    /*
     * I can assure you there's a good reason for having the same members in
     * a different non-derived class.
     * 
     * But i can't tell you.
     */
    class GeometryNodeInstance {
    private:
        std::string m_id;
        std::string m_displayName;
        GeometryNodeCategoryType m_category;
        std::vector<GeometryNodeInstanceInput*> m_aInputs;
        std::vector<GeometryNodeInstanceOutput*> m_aOutputs;
    public:
        GeometryNodeInstance(const GeometryNode& from);

        const std::string& getId();
        const std::string& getDisplayName();
        GeometryNodeCategoryType getCategory();
        const std::vector<GeometryNodeInstanceInput*>& getInputs();
        const std::vector<GeometryNodeInstanceOutput*>& getOutputs();
    };
}