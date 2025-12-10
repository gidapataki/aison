#pragma once

#include <cstddef>
#include <string>

namespace aison::backend {

struct Functions {
    void* (*emplaceMember)(void* parent, const std::string& key);
    void* (*emplaceElement)(void* parent);
    void (*setObject)(void* node);
    void (*setArray)(void* node);

    bool (*isObject)(const void*);
    bool (*isArray)(const void*);
    bool (*isString)(const void*);
    bool (*isBool)(const void*);
    bool (*isIntegral)(const void*);
    bool (*isInt)(const void*);
    bool (*isDouble)(const void*);

    std::size_t (*size)(const void*);
    std::vector<std::string> (*memberNames)(const void*);
    bool (*has)(const void*, const std::string&);

    void* (*indexKey)(void*, const std::string&);
    void* (*indexIdx)(void*, std::size_t);
    const void* (*indexKeyConst)(const void*, const std::string&);
    const void* (*indexIdxConst)(const void*, std::size_t);

    void (*append)(void*, const void*);
    void (*set)(void*, const std::string&, const void*);

    std::string (*asString)(const void*);
    int (*asInt)(const void*);
    double (*asDouble)(const void*);
    bool (*asBool)(const void*);

    void (*assignString)(void*, const std::string&);
    void (*assignBool)(void*, bool);
    void (*assignInt)(void*, int);
    void (*assignDouble)(void*, double);
};

struct Value {
    void* node{};
};

struct ConstValue {
    const void* node{};
};

}  // namespace aison::backend