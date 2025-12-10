#pragma once
#include <aison/backend.h>
#include <json/json.h>

namespace aison::jsoncpp {

inline backend::Functions createBackend()
{
    backend::Functions v{};
    v.emplaceMember = [](void* parent, const std::string& key) -> void* {
        auto* obj = static_cast<Json::Value*>(parent);
        return &(*obj)[key];
    };
    v.emplaceElement = [](void* parent) -> void* {
        auto* arr = static_cast<Json::Value*>(parent);
        arr->append(Json::Value());
        return &((*arr)[static_cast<Json::ArrayIndex>(arr->size() - 1)]);
    };
    v.setObject = [](void* n) { *static_cast<Json::Value*>(n) = Json::Value(Json::objectValue); };
    v.setArray = [](void* n) { *static_cast<Json::Value*>(n) = Json::Value(Json::arrayValue); };
    v.isObject = [](const void* n) { return static_cast<const Json::Value*>(n)->isObject(); };
    v.isArray = [](const void* n) { return static_cast<const Json::Value*>(n)->isArray(); };
    v.isString = [](const void* n) { return static_cast<const Json::Value*>(n)->isString(); };
    v.isBool = [](const void* n) { return static_cast<const Json::Value*>(n)->isBool(); };
    v.isIntegral = [](const void* n) { return static_cast<const Json::Value*>(n)->isIntegral(); };
    v.isInt = [](const void* n) { return static_cast<const Json::Value*>(n)->isInt(); };
    v.isDouble = [](const void* n) { return static_cast<const Json::Value*>(n)->isDouble(); };
    v.size = [](const void* n) {
        return static_cast<std::size_t>(static_cast<const Json::Value*>(n)->size());
    };
    v.memberNames = [](const void* n) {
        return static_cast<const Json::Value*>(n)->getMemberNames();
    };
    v.has = [](const void* n, const std::string& key) {
        return static_cast<const Json::Value*>(n)->isMember(key);
    };
    v.indexKey = [](void* n, const std::string& key) -> void* {
        return &(*static_cast<Json::Value*>(n))[key];
    };
    v.indexKeyConst = [](const void* n, const std::string& key) -> const void* {
        return &(*static_cast<const Json::Value*>(n))[key];
    };
    v.indexIdx = [](void* n, std::size_t idx) -> void* {
        return &(*static_cast<Json::Value*>(n))[static_cast<Json::ArrayIndex>(idx)];
    };
    v.indexIdxConst = [](const void* n, std::size_t idx) -> const void* {
        return &(*static_cast<const Json::Value*>(n))[static_cast<Json::ArrayIndex>(idx)];
    };
    v.append = [](void* n, const void* vptr) {
        static_cast<Json::Value*>(n)->append(*static_cast<const Json::Value*>(vptr));
    };
    v.set = [](void* n, const std::string& key, const void* vptr) {
        (*static_cast<Json::Value*>(n))[key] = *static_cast<const Json::Value*>(vptr);
    };
    v.asString = [](const void* n) { return static_cast<const Json::Value*>(n)->asString(); };
    v.asInt = [](const void* n) { return static_cast<const Json::Value*>(n)->asInt(); };
    v.asDouble = [](const void* n) { return static_cast<const Json::Value*>(n)->asDouble(); };
    v.asBool = [](const void* n) { return static_cast<const Json::Value*>(n)->asBool(); };
    v.assignString = [](void* n, const std::string& vstr) { *static_cast<Json::Value*>(n) = vstr; };
    v.assignBool = [](void* n, bool vb) { *static_cast<Json::Value*>(n) = vb; };
    v.assignInt = [](void* n, int vi) { *static_cast<Json::Value*>(n) = vi; };
    v.assignDouble = [](void* n, double vd) { *static_cast<Json::Value*>(n) = vd; };

    return v;
}

}  // namespace aison::jsoncpp