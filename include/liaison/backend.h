#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

namespace lsn {

struct Value {
    void* node{};
};

struct ConstValue {
    ConstValue() = default;
    ConstValue(Value other)
        : node(other.node)
    {}

    const void* node{};
};

struct Backend {
    // Queries

    bool (*hasMember)(ConstValue node, const std::string& key);
    std::size_t (*size)(ConstValue node);
    bool (*isObject)(ConstValue node);
    bool (*isArray)(ConstValue node);
    bool (*isString)(ConstValue node);
    bool (*isInt)(ConstValue);
    bool (*isUInt)(ConstValue);
    bool (*isDouble)(ConstValue);
    bool (*isBool)(ConstValue node);
    bool (*isNull)(ConstValue node);

    // Accessors

    ConstValue (*getMember)(ConstValue node, const std::string& key);
    ConstValue (*getIndex)(ConstValue node, std::size_t index);
    std::string (*asString)(ConstValue node);
    int64_t (*asInt)(ConstValue);
    uint64_t (*asUInt)(ConstValue);
    double (*asDouble)(ConstValue);
    bool (*asBool)(ConstValue node);

    // Mutators

    Value (*emplaceMember)(Value node, const std::string& key);
    Value (*emplaceElement)(Value node);
    void (*assignObject)(Value node);
    void (*assignArray)(Value node);
    void (*assignString)(Value node, const std::string&);
    void (*assignInt)(Value, int64_t);
    void (*assignUInt)(Value, uint64_t);
    void (*assignDouble)(Value, double);
    void (*assignBool)(Value node, bool);
    void (*assignNull)(Value node);
};

}  // namespace lsn
