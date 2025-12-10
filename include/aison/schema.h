#pragma once

#include <json/json.h>

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <variant>
#include <vector>

namespace aison {

namespace backend {

using ArrayIndex = std::size_t;

struct VTable {
    std::shared_ptr<void> (*makeObject)();
    std::shared_ptr<void> (*makeArray)();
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

    ArrayIndex (*size)(const void*);
    std::vector<std::string> (*memberNames)(const void*);
    bool (*has)(const void*, const std::string&);

    void* (*indexKey)(void*, const std::string&);
    const void* (*indexKeyConst)(const void*, const std::string&);
    void* (*indexIdx)(void*, ArrayIndex);
    const void* (*indexIdxConst)(const void*, ArrayIndex);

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

const VTable* defaultVTable();

inline Value wrap(void* node)
{
    return Value{node};
}

inline ConstValue view(const Value& v)
{
    return ConstValue{v.node};
}

inline Value makeObject(std::shared_ptr<void>& storage, const VTable* vt = defaultVTable())
{
    storage = vt->makeObject();
    return Value{storage.get()};
}

inline Value makeArray(std::shared_ptr<void>& storage, const VTable* vt = defaultVTable())
{
    storage = vt->makeArray();
    return Value{storage.get()};
}

inline bool isObject(const Value& v, const VTable* vt = defaultVTable())
{
    return vt->isObject(v.node);
}

inline bool isObject(const ConstValue& v, const VTable* vt = defaultVTable())
{
    return vt->isObject(v.node);
}

inline bool isArray(const Value& v, const VTable* vt = defaultVTable())
{
    return vt->isArray(v.node);
}

inline bool isArray(const ConstValue& v, const VTable* vt = defaultVTable())
{
    return vt->isArray(v.node);
}

inline bool isString(const Value& v, const VTable* vt = defaultVTable())
{
    return vt->isString(v.node);
}

inline bool isString(const ConstValue& v, const VTable* vt = defaultVTable())
{
    return vt->isString(v.node);
}

inline bool isBool(const Value& v, const VTable* vt = defaultVTable())
{
    return vt->isBool(v.node);
}

inline bool isBool(const ConstValue& v, const VTable* vt = defaultVTable())
{
    return vt->isBool(v.node);
}

inline bool isIntegral(const Value& v, const VTable* vt = defaultVTable())
{
    return vt->isIntegral(v.node);
}

inline bool isIntegral(const ConstValue& v, const VTable* vt = defaultVTable())
{
    return vt->isIntegral(v.node);
}

inline bool isInt(const Value& v, const VTable* vt = defaultVTable())
{
    return vt->isInt(v.node);
}

inline bool isInt(const ConstValue& v, const VTable* vt = defaultVTable())
{
    return vt->isInt(v.node);
}

inline bool isDouble(const Value& v, const VTable* vt = defaultVTable())
{
    return vt->isDouble(v.node);
}

inline bool isDouble(const ConstValue& v, const VTable* vt = defaultVTable())
{
    return vt->isDouble(v.node);
}

inline Value member(Value v, const std::string& key, const VTable* vt = defaultVTable())
{
    return Value{vt->indexKey(v.node, key)};
}

inline ConstValue memberConst(
    const Value& v, const std::string& key, const VTable* vt = defaultVTable())
{
    return ConstValue{vt->indexKeyConst(v.node, key)};
}

inline ConstValue memberConst(
    ConstValue v, const std::string& key, const VTable* vt = defaultVTable())
{
    return ConstValue{vt->indexKeyConst(v.node, key)};
}

inline ConstValue member(ConstValue v, const std::string& key, const VTable* vt = defaultVTable())
{
    return ConstValue{vt->indexKeyConst(v.node, key)};
}

inline Value element(Value v, ArrayIndex idx, const VTable* vt = defaultVTable())
{
    return Value{vt->indexIdx(v.node, idx)};
}

inline ConstValue elementConst(const Value& v, ArrayIndex idx, const VTable* vt = defaultVTable())
{
    return ConstValue{vt->indexIdxConst(v.node, idx)};
}

inline ConstValue elementConst(ConstValue v, ArrayIndex idx, const VTable* vt = defaultVTable())
{
    return ConstValue{vt->indexIdxConst(v.node, idx)};
}

inline ConstValue element(ConstValue v, ArrayIndex idx, const VTable* vt = defaultVTable())
{
    return ConstValue{vt->indexIdxConst(v.node, idx)};
}

inline void append(Value arr, const Value& v, const VTable* vt = defaultVTable())
{
    vt->append(arr.node, v.node);
}

inline void set(
    Value obj, const std::string& key, const Value& v, const VTable* vt = defaultVTable())
{
    vt->set(obj.node, key, v.node);
}

inline Value emplaceMember(Value obj, const std::string& key, const VTable* vt = defaultVTable())
{
    return Value{vt->emplaceMember(obj.node, key)};
}

inline Value emplaceElement(Value arr, const VTable* vt = defaultVTable())
{
    return Value{vt->emplaceElement(arr.node)};
}

inline void setObject(Value v, const VTable* vt = defaultVTable())
{
    vt->setObject(v.node);
}

inline void setArray(Value v, const VTable* vt = defaultVTable())
{
    vt->setArray(v.node);
}

inline bool has(const Value& v, const std::string& key, const VTable* vt = defaultVTable())
{
    return vt->has(v.node, key);
}

inline bool has(const ConstValue& v, const std::string& key, const VTable* vt = defaultVTable())
{
    return vt->has(v.node, key);
}

inline bool isMember(const Value& v, const std::string& key, const VTable* vt = defaultVTable())
{
    return has(v, key, vt);
}

inline bool isMember(
    const ConstValue& v, const std::string& key, const VTable* vt = defaultVTable())
{
    return has(v, key, vt);
}

inline std::vector<std::string> memberNames(const Value& v, const VTable* vt = defaultVTable())
{
    return vt->memberNames(v.node);
}

inline std::vector<std::string> memberNames(const ConstValue& v, const VTable* vt = defaultVTable())
{
    return vt->memberNames(v.node);
}

inline ArrayIndex size(const Value& v, const VTable* vt = defaultVTable())
{
    return vt->size(v.node);
}

inline ArrayIndex size(const ConstValue& v, const VTable* vt = defaultVTable())
{
    return vt->size(v.node);
}

inline std::string asString(const Value& v, const VTable* vt = defaultVTable())
{
    return vt->asString(v.node);
}

inline std::string asString(const ConstValue& v, const VTable* vt = defaultVTable())
{
    return vt->asString(v.node);
}

inline int asInt(const Value& v, const VTable* vt = defaultVTable())
{
    return vt->asInt(v.node);
}

inline int asInt(const ConstValue& v, const VTable* vt = defaultVTable())
{
    return vt->asInt(v.node);
}

inline double asDouble(const Value& v, const VTable* vt = defaultVTable())
{
    return vt->asDouble(v.node);
}

inline double asDouble(const ConstValue& v, const VTable* vt = defaultVTable())
{
    return vt->asDouble(v.node);
}

inline bool asBool(const Value& v, const VTable* vt = defaultVTable())
{
    return vt->asBool(v.node);
}

inline bool asBool(const ConstValue& v, const VTable* vt = defaultVTable())
{
    return vt->asBool(v.node);
}
inline void assignString(Value v, const std::string& s, const VTable* vt = defaultVTable())
{
    vt->assignString(v.node, s);
}

inline void assignBool(Value v, bool b, const VTable* vt = defaultVTable())
{
    vt->assignBool(v.node, b);
}

inline void assignInt(Value v, int i, const VTable* vt = defaultVTable())
{
    vt->assignInt(v.node, i);
}

inline void assignDouble(Value v, double d, const VTable* vt = defaultVTable())
{
    vt->assignDouble(v.node, d);
}

namespace detail {
// JsonCpp backend implementation of VTable
inline std::shared_ptr<void> makeJsonValue(Json::Value v)
{
    return std::shared_ptr<void>(
        new Json::Value(std::move(v)), [](void* p) { delete static_cast<Json::Value*>(p); });
}

inline const VTable* jsoncppVTable()
{
    static const VTable vt = [] {
        VTable v{};
        v.makeObject = []() { return makeJsonValue(Json::Value(Json::objectValue)); };
        v.makeArray = []() { return makeJsonValue(Json::Value(Json::arrayValue)); };
        v.emplaceMember = [](void* parent, const std::string& key) -> void* {
            auto* obj = static_cast<Json::Value*>(parent);
            return &(*obj)[key];
        };
        v.emplaceElement = [](void* parent) -> void* {
            auto* arr = static_cast<Json::Value*>(parent);
            arr->append(Json::Value());
            return &((*arr)[static_cast<Json::ArrayIndex>(arr->size() - 1)]);
        };
        v.setObject = [](void* n) {
            *static_cast<Json::Value*>(n) = Json::Value(Json::objectValue);
        };
        v.setArray = [](void* n) { *static_cast<Json::Value*>(n) = Json::Value(Json::arrayValue); };
        v.isObject = [](const void* n) { return static_cast<const Json::Value*>(n)->isObject(); };
        v.isArray = [](const void* n) { return static_cast<const Json::Value*>(n)->isArray(); };
        v.isString = [](const void* n) { return static_cast<const Json::Value*>(n)->isString(); };
        v.isBool = [](const void* n) { return static_cast<const Json::Value*>(n)->isBool(); };
        v.isIntegral = [](const void* n) {
            return static_cast<const Json::Value*>(n)->isIntegral();
        };
        v.isInt = [](const void* n) { return static_cast<const Json::Value*>(n)->isInt(); };
        v.isDouble = [](const void* n) { return static_cast<const Json::Value*>(n)->isDouble(); };
        v.size = [](const void* n) {
            return static_cast<ArrayIndex>(static_cast<const Json::Value*>(n)->size());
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
        v.indexIdx = [](void* n, ArrayIndex idx) -> void* {
            return &(*static_cast<Json::Value*>(n))[static_cast<Json::ArrayIndex>(idx)];
        };
        v.indexIdxConst = [](const void* n, ArrayIndex idx) -> const void* {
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
        v.assignString = [](void* n, const std::string& vstr) {
            *static_cast<Json::Value*>(n) = vstr;
        };
        v.assignBool = [](void* n, bool vb) { *static_cast<Json::Value*>(n) = vb; };
        v.assignInt = [](void* n, int vi) { *static_cast<Json::Value*>(n) = vi; };
        v.assignDouble = [](void* n, double vd) { *static_cast<Json::Value*>(n) = vd; };

        return v;
    }();
    return &vt;
}

}  // namespace detail

inline const VTable* defaultVTable()
{
    return detail::jsoncppVTable();
}

}  // namespace backend

using TypeId = std::uintptr_t;

template<typename T>
inline TypeId getTypeId()
{
    static int anchor = 0;
    return reinterpret_cast<TypeId>(&anchor);
}

template<typename T>
struct TypeTag {};

template<typename T, typename Derived>
class ObjectDef;

template<typename T, typename Derived>
class ArrayDef;

template<typename T, typename Derived>
struct ArrayAdapter;

template<typename Variant>
struct VariantTag {
    Variant* var{};
};

template<typename Variant>
VariantTag<Variant> discriminator(Variant& v)
{
    return VariantTag<Variant>{&v};
}

template<typename Variant>
VariantTag<Variant> discriminator(const Variant& v)
{
    return VariantTag<Variant>{const_cast<Variant*>(&v)};
}

template<typename Enum>
class EnumDef
{
public:
    using EnumType = Enum;

    EnumDef& add(std::string name, Enum value)
    {
        entries_.emplace_back(std::move(name), value);
        return *this;
    }

    std::optional<std::string> nameFor(Enum value) const
    {
        for (const auto& [name, stored] : entries_) {
            if (stored == value) {
                return name;
            }
        }
        return std::nullopt;
    }

    std::optional<Enum> valueFor(const std::string& name) const
    {
        for (const auto& [stored, value] : entries_) {
            if (stored == name) {
                return value;
            }
        }
        return std::nullopt;
    }

    bool empty() const { return entries_.empty(); }

private:
    std::vector<std::pair<std::string, Enum>> entries_;
};

template<typename Variant>
class VariantDef
{
public:
    VariantDef& setName(std::string n)
    {
        name_ = std::move(n);
        return *this;
    }

    template<typename Alt>
    VariantDef& add(std::string tag)
    {
        Entry e;
        e.id = getTypeId<Alt>();
        e.tag = std::move(tag);
        e.assignDefault = [](Variant& v) { v = Alt{}; };
        entries_.push_back(std::move(e));
        return *this;
    }

    std::optional<std::string> tagFor(const Variant& v) const
    {
        std::optional<std::string> result;
        std::visit(
            [this, &result](const auto& alt) {
                using Alt = std::decay_t<decltype(alt)>;
                const auto id = getTypeId<Alt>();
                for (const auto& entry : entries_) {
                    if (entry.id == id) {
                        result = entry.tag;
                        break;
                    }
                }
            },
            v);
        return result;
    }

    template<typename Alt>
    std::optional<std::string> tagForType() const
    {
        const auto id = getTypeId<Alt>();
        for (const auto& entry : entries_) {
            if (entry.id == id) {
                return entry.tag;
            }
        }
        return std::nullopt;
    }

    bool containsTag(const std::string& tag) const
    {
        for (const auto& entry : entries_) {
            if (entry.tag == tag) {
                return true;
            }
        }
        return false;
    }

    bool constructByTag(const std::string& tag, Variant& out) const
    {
        for (const auto& entry : entries_) {
            if (entry.tag == tag) {
                entry.assignDefault(out);
                return true;
            }
        }
        return false;
    }

    bool empty() const { return entries_.empty(); }
    const std::string& name() const { return name_; }

private:
    struct Entry {
        TypeId id{};
        std::string tag;
        std::function<void(Variant&)> assignDefault;
    };

    std::vector<Entry> entries_;
    std::string name_;
};

namespace detail {

template<typename T>
constexpr bool alwaysFalse = false;

template<typename T>
struct IsStdVector : std::false_type {};

template<typename T, typename Alloc>
struct IsStdVector<std::vector<T, Alloc>> : std::true_type {};

struct MemberKey {
    std::string bytes;

    bool operator==(const MemberKey& other) const { return bytes == other.bytes; }
};

struct MemberKeyHash {
    std::size_t operator()(const MemberKey& key) const
    {
        return std::hash<std::string>{}(key.bytes);
    }
};

template<typename Member>
void appendMemberKey(Member member, std::string& out)
{
    const auto typeId = getTypeId<Member>();
    const unsigned char* raw = reinterpret_cast<const unsigned char*>(&member);
    out.append(reinterpret_cast<const char*>(&typeId), sizeof(typeId));
    out.push_back('#');
    out.append(reinterpret_cast<const char*>(raw), sizeof(Member));
    out.push_back(';');
}

template<typename... Members>
MemberKey makeMemberKey(Members... members)
{
    MemberKey key;
    (appendMemberKey(members, key.bytes), ...);
    return key;
}

template<typename Obj, typename Member>
decltype(auto) memberAccess(Obj&& obj, Member member)
{
    if constexpr (std::is_member_object_pointer_v<Member>) {
        return std::forward<Obj>(obj).*member;
    } else {
        return std::invoke(member, std::forward<Obj>(obj));
    }
}

template<typename Obj, typename Member, typename... Rest>
decltype(auto) memberAccess(Obj&& obj, Member member, Rest... rest)
{
    return memberAccess(detail::memberAccess(std::forward<Obj>(obj), member), rest...);
}

template<typename First, typename... Rest>
First firstOf(First first, Rest...)
{
    return first;
}

struct MappingTracker {
    std::unordered_set<std::string> usedKeys;
    std::unordered_map<MemberKey, std::string, MemberKeyHash> memberOwners;
    struct RootInfo {
        int depth = 0;
        std::string fieldName;
    };
    std::unordered_map<MemberKey, RootInfo, MemberKeyHash> rootDepths;
};

template<typename Derived>
struct AdapterConcept {
    virtual ~AdapterConcept() = default;
    virtual bool isPlaceholder() const { return false; }
    virtual void encode(
        const backend::VTable* vt,
        const void* value,
        backend::Value out,
        Derived& schema,
        std::vector<std::string>& errors,
        const std::string& ctx) const = 0;
    virtual bool decode(
        const backend::VTable* vt,
        backend::ConstValue in,
        void* value,
        Derived& schema,
        std::vector<std::string>& errors,
        const std::string& ctx) const = 0;
};

template<typename Derived, typename T, typename Impl>
struct AdapterModel : AdapterConcept<Derived> {
    explicit AdapterModel(Impl impl_in)
        : impl(std::move(impl_in))
    {}

    bool isPlaceholder() const override { return false; }
    void encode(
        const backend::VTable* vt,
        const void* value,
        backend::Value out,
        Derived& schema,
        std::vector<std::string>& errors,
        const std::string& ctx) const override
    {
        impl.encode(vt, *static_cast<const T*>(value), out, schema, errors, ctx);
    }

    bool decode(
        const backend::VTable* vt,
        backend::ConstValue in,
        void* value,
        Derived& schema,
        std::vector<std::string>& errors,
        const std::string& ctx) const override
    {
        return impl.decode(vt, in, *static_cast<T*>(value), schema, errors, ctx);
    }

    Impl impl;
};

template<typename Derived>
struct MissingAdapterModel : AdapterConcept<Derived> {
    std::string message;

    MissingAdapterModel() = default;
    explicit MissingAdapterModel(std::string msg)
        : message(std::move(msg))
    {}

    bool isPlaceholder() const override { return true; }

    void encode(
        const backend::VTable* vt,
        const void*,
        backend::Value,
        Derived&,
        std::vector<std::string>& errors,
        const std::string& ctx) const override
    {
        errors.push_back(ctx + ": " + message);
    }

    bool decode(
        const backend::VTable* vt,
        backend::ConstValue,
        void*,
        Derived&,
        std::vector<std::string>& errors,
        const std::string& ctx) const override
    {
        errors.push_back(ctx + ": " + message);
        return false;
    }
};

template<typename Derived, typename T, typename Enable = void>
struct AdapterResolver {
    static void install(Derived&)
    {
        static_assert(
            alwaysFalse<T>,
            "No adapter registered for type in this schema. Provide one with useAdapter() or "
            "specialize AdapterResolver.");
    }
};

template<typename Derived>
struct ObjectConcept {
    virtual ~ObjectConcept() = default;
    virtual void validate(std::vector<std::string>& errors, Derived& schema) const = 0;
    virtual const std::string& name() const = 0;
};

template<typename Derived>
struct ArrayConcept {
    virtual ~ArrayConcept() = default;
    virtual void validate(std::vector<std::string>& errors, Derived& schema) const = 0;
    virtual const std::string& name() const = 0;
};

struct EnumConcept {
    virtual ~EnumConcept() = default;
    virtual const std::string& name() const = 0;
};

struct VariantConcept {
    virtual ~VariantConcept() = default;
};

template<typename Enum>
struct EnumHolder : EnumConcept {
    EnumDef<Enum> def;
    std::string label;

    const std::string& name() const override { return label; }
};

template<typename Variant>
struct VariantHolder : VariantConcept {
    VariantDef<Variant> def;
    std::string name;
};

template<typename T, typename Derived>
struct ObjectAdapter {
    ::aison::ObjectDef<T, Derived>* def{};

    void encode(
        const backend::VTable* vt,
        const T& value,
        backend::Value out,
        Derived& schema,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        def->encodeInto(vt, value, schema, out, errors, ctx);
    }

    bool decode(
        const backend::VTable* vt,
        backend::ConstValue in,
        T& value,
        Derived& schema,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        return def->decode(vt, in, value, schema, errors, ctx);
    }
};

template<typename T>
struct ValueAdapter {
    template<typename Schema>
    void encode(
        const backend::VTable* vt,
        const T& value,
        backend::Value out,
        Schema&,
        std::vector<std::string>&,
        const std::string&) const
    {
        backend::assignInt(out, static_cast<int>(value), vt);
    }

    template<typename Schema>
    bool decode(
        const backend::VTable* vt,
        backend::ConstValue in,
        T& value,
        Schema&,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        if (!backend::isIntegral(in, vt)) {
            errors.push_back(ctx + ": expected integer");
            return false;
        }
        value = static_cast<T>(backend::asInt(in, vt));
        return true;
    }
};

template<typename T>
struct FloatingAdapter {
    template<typename Schema>
    void encode(
        const backend::VTable* vt,
        const T& value,
        backend::Value out,
        Schema&,
        std::vector<std::string>&,
        const std::string&) const
    {
        backend::assignDouble(out, static_cast<double>(value), vt);
    }

    template<typename Schema>
    bool decode(
        const backend::VTable* vt,
        backend::ConstValue in,
        T& value,
        Schema&,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        if (!backend::isDouble(in, vt) && !backend::isIntegral(in, vt)) {
            errors.push_back(ctx + ": expected number");
            return false;
        }
        value = static_cast<T>(backend::asDouble(in, vt));
        return true;
    }
};

struct BoolAdapter {
    template<typename Schema>
    void encode(
        const backend::VTable* vt,
        bool value,
        backend::Value out,
        Schema&,
        std::vector<std::string>&,
        const std::string&) const
    {
        backend::assignBool(out, value, vt);
    }

    template<typename Schema>
    bool decode(
        const backend::VTable* vt,
        backend::ConstValue in,
        bool& value,
        Schema&,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        if (!backend::isBool(in, vt)) {
            errors.push_back(ctx + ": expected bool");
            return false;
        }
        value = backend::asBool(in, vt);
        return true;
    }
};

struct StringAdapter {
    template<typename Schema>
    void encode(
        const backend::VTable* vt,
        const std::string& value,
        backend::Value out,
        Schema&,
        std::vector<std::string>&,
        const std::string&) const
    {
        backend::assignString(out, value, vt);
    }

    template<typename Schema>
    bool decode(
        const backend::VTable* vt,
        backend::ConstValue in,
        std::string& value,
        Schema&,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        if (!backend::isString(in, vt)) {
            errors.push_back(ctx + ": expected string");
            return false;
        }
        value = backend::asString(in, vt);
        return true;
    }
};

template<typename Variant>
struct VariantTagAdapter {
    template<typename Schema>
    void encode(
        const backend::VTable* vt,
        const VariantTag<Variant>& tag,
        backend::Value out,
        Schema& schema,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        if (!tag.var) {
            errors.push_back(ctx + ": null variant pointer");
            return;
        }
        auto* holder = schema.template findVariantHolder<Variant>();
        if (!holder || holder->def.empty()) {
            errors.push_back(ctx + ": no variant mapping registered for this type");
            return;
        }
        if (auto mapped = holder->def.tagFor(*tag.var)) {
            backend::assignString(out, *mapped, vt);
        } else {
            errors.push_back(ctx + ": active alternative not registered for this variant");
        }
    }

    template<typename Schema>
    bool decode(
        const backend::VTable* vt,
        backend::ConstValue in,
        VariantTag<Variant> tag,
        Schema& schema,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        if (!tag.var) {
            errors.push_back(ctx + ": null variant pointer");
            return false;
        }
        if (!backend::isString(in, vt)) {
            errors.push_back(ctx + ": expected variant tag as string");
            return false;
        }
        auto* holder = schema.template findVariantHolder<Variant>();
        if (!holder || holder->def.empty()) {
            errors.push_back(ctx + ": no variant mapping registered for this type");
            return false;
        }
        const auto name = backend::asString(in, vt);
        if (!holder->def.constructByTag(name, *tag.var)) {
            errors.push_back(ctx + ": unknown variant tag '" + name + "'");
            return false;
        }
        return true;
    }
};

template<typename Enum>
struct EnumAdapter {
    EnumDef<Enum>* def{};
    const std::string* name{};

    template<typename Schema>
    void encode(
        const backend::VTable* vt,
        Enum value,
        backend::Value out,
        Schema&,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        if (def && !def->empty()) {
            if (auto name = def->nameFor(value)) {
                backend::assignString(out, *name, vt);
                return;
            }
            std::string msg = ctx + ": unmapped enum value";
            if (name && !name->empty()) {
                msg.append(" for enum ").append(*name);
            }
            errors.push_back(std::move(msg));
            return;
        }
        backend::assignInt(out, static_cast<int>(value), vt);
    }

    template<typename Schema>
    bool decode(
        const backend::VTable* vt,
        backend::ConstValue in,
        Enum& value,
        Schema&,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        if (def && !def->empty() && backend::isString(in, vt)) {
            if (auto decoded = def->valueFor(backend::asString(in, vt))) {
                value = *decoded;
                return true;
            }
            std::string msg = ctx + ": unknown enum label '" + backend::asString(in, vt) + "'";
            if (name && !name->empty()) {
                msg.append(" for enum ").append(*name);
            }
            errors.push_back(std::move(msg));
            return false;
        }
        if (!backend::isInt(in, vt)) {
            std::string msg = ctx + ": expected enum as string or integer";
            if (name && !name->empty()) {
                msg.append(" for enum ").append(*name);
            }
            errors.push_back(std::move(msg));
            return false;
        }
        value = static_cast<Enum>(backend::asInt(in, vt));
        return true;
    }
};

template<typename T, typename Allocator>
struct VectorAdapter {
    template<typename Derived>
    void encode(
        const backend::VTable* vt,
        const std::vector<T, Allocator>& value,
        backend::Value out,
        Derived& schema,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        backend::setArray(out, vt);
        for (std::size_t idx = 0; idx < value.size(); ++idx) {
            auto child = backend::emplaceElement(out, vt);
            std::string elementCtx = ctx + "[" + std::to_string(idx) + "]";
            schema.template encodeInto<T>(vt, value[idx], child, errors, elementCtx);
        }
    }

    template<typename Derived>
    bool decode(
        const backend::VTable* vt,
        backend::ConstValue in,
        std::vector<T, Allocator>& value,
        Derived& schema,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        if (!backend::isArray(in, vt)) {
            errors.push_back(ctx + ": expected array");
            return false;
        }

        value.clear();
        value.reserve(backend::size(in, vt));
        for (backend::ArrayIndex idx = 0; idx < backend::size(in, vt); ++idx) {
            const auto entry = backend::elementConst(in, idx, vt);
            T element{};
            std::string elementCtx = ctx + "[" + std::to_string(idx) + "]";
            if (!schema.template decodeInto<T>(vt, entry, element, errors, elementCtx)) {
                return false;
            }
            value.push_back(std::move(element));
        }
        return true;
    }
};

template<typename Derived, typename T>
struct AdapterResolver<
    Derived,
    T,
    std::enable_if_t<std::is_integral_v<T> && !std::is_same_v<T, bool>>> {
    static void install(Derived& schema) { schema.template useAdapter<T>(ValueAdapter<T>{}); }
};

template<typename Derived, typename T>
struct AdapterResolver<Derived, T, std::enable_if_t<std::is_floating_point_v<T>>> {
    static void install(Derived& schema) { schema.template useAdapter<T>(FloatingAdapter<T>{}); }
};

template<typename Derived>
struct AdapterResolver<Derived, bool, void> {
    static void install(Derived& schema) { schema.template useAdapter<bool>(BoolAdapter{}); }
};

template<typename Derived>
struct AdapterResolver<Derived, std::string, void> {
    static void install(Derived& schema)
    {
        schema.template useAdapter<std::string>(StringAdapter{});
    }
};

template<typename Derived, typename T>
struct AdapterResolver<Derived, T, std::enable_if_t<std::is_enum_v<T>>> {
    static void install(Derived& schema)
    {
        auto* holder = schema.template findEnumHolder<T>();
        EnumAdapter<T> adapter{};
        if (holder) {
            adapter.def = &holder->def;
            adapter.name = &holder->label;
        }
        schema.template useAdapter<T>(std::move(adapter));
    }
};

template<typename Derived, typename T>
struct AdapterResolver<
    Derived,
    T,
    std::enable_if_t<(std::is_class_v<T> || std::is_union_v<T>) && !IsStdVector<T>::value>> {
    static void install(Derived& schema)
    {
        if (auto* def = schema.template findObjectDef<T>()) {
            schema.template useAdapter<T>(ObjectAdapter<T, Derived>{def});
            return;
        }

        if (auto* arr = schema.template findArrayDef<T>()) {
            schema.template useAdapter<T>(::aison::ArrayAdapter<T, Derived>{arr});
            return;
        }
        // Leave adapter missing; caller will install a placeholder with an error.
    }
};

template<typename Derived, typename Variant>
struct AdapterResolver<Derived, VariantTag<Variant>, void> {
    static void install(Derived& schema)
    {
        schema.template useAdapter<VariantTag<Variant>>(VariantTagAdapter<Variant>{});
    }
};

template<typename Derived, typename T, typename Alloc>
struct AdapterResolver<Derived, std::vector<T, Alloc>, void> {
    static void install(Derived& schema)
    {
        schema.template useAdapter<std::vector<T, Alloc>>(VectorAdapter<T, Alloc>{});
    }
};

}  // namespace detail

template<typename T, typename Derived>
class ObjectDef
{
public:
    ObjectDef() = default;
    explicit ObjectDef(std::string name)
        : name_(std::move(name))
    {}

    template<typename... Members>
    ObjectDef& add(const char* name, Members... members)
    {
        static_assert(sizeof...(Members) >= 1, "Must provide at least one member pointer.");
        static_assert(
            (std::is_member_object_pointer_v<Members> && ...), "Only data members are supported.");

        using Leaf = std::decay_t<decltype(detail::memberAccess(std::declval<T&>(), members...))>;

        Field f{};
        f.name = name;
        f.rootKey = detail::makeMemberKey(detail::firstOf(members...));
        f.depth = static_cast<int>(sizeof...(Members));
        f.key = detail::makeMemberKey(members...);
        f.encode = [members...](
                       const backend::VTable* vt, const T& value, Derived& schema,
                       backend::Value out, std::vector<std::string>& errors,
                       const std::string& ctx) {
            auto&& ref = detail::memberAccess(value, members...);
            schema.template encodeInto<Leaf>(vt, ref, out, errors, ctx);
        };
        f.decode = [members...](
                       const backend::VTable* vt, backend::ConstValue in, T& value, Derived& schema,
                       std::vector<std::string>& errors, const std::string& ctx) {
            auto&& ref = detail::memberAccess(value, members...);
            return schema.template decodeInto<Leaf>(vt, in, ref, errors, ctx);
        };
        f.validateAdapter = [](Derived& schema, std::vector<std::string>& errors,
                               const std::string& ctx) {
            schema.template ensureAdapterAvailable<Leaf>(errors, ctx);
        };
        fields_.push_back(std::move(f));
        return *this;
    }

    template<typename Member>
    ObjectDef& on(Member member)
    {
        static_assert(
            std::is_member_object_pointer_v<Member>, "Discriminator must be a data member.");
        using Disc = std::decay_t<decltype(detail::memberAccess(std::declval<T&>(), member))>;
        static_assert(std::is_enum_v<Disc>, "Only enum discriminators are supported.");
        auto key = detail::makeMemberKey(member);
        if (condition_) {
            if (condition_->kind != Condition::Kind::Enum || condition_->discKey.bytes != key.bytes)
            {
                condition_->schemaError =
                    "Only one conditional discriminator allowed per object level.";
            }
            return *this;
        }

        condition_ = std::make_unique<Condition>();
        condition_->kind = Condition::Kind::Enum;
        condition_->discKey = std::move(key);
        condition_->depth = 1;
        condition_->getEnum = [member](const T& v) {
            return static_cast<int64_t>(detail::memberAccess(v, member));
        };
        condition_->validateDiscriminator = [](Derived& schema, std::vector<std::string>& errors,
                                               const std::string& ctx) {
            schema.template ensureAdapterAvailable<Disc>(errors, ctx);
        };
        return *this;
    }

    template<typename EnumValue>
    ObjectDef& eq(EnumValue value)
    {
        static_assert(std::is_enum_v<EnumValue>, "eq(Enum) requires enum value");
        if (!condition_ || condition_->kind != Condition::Kind::Enum) {
            throw std::runtime_error("eq() must follow on(enum) in the same object");
        }
        typename Condition::Branch br;
        br.label = std::to_string(static_cast<int64_t>(value));
        br.predicate = [value, getter = condition_->getEnum](const T& v) {
            return getter(v) == static_cast<int64_t>(value);
        };
        condition_->branches.push_back(std::move(br));
        return condition_->branches.back().def;
    }

    ObjectDef& subObject(const char* name)
    {
        nested_.push_back(Nested{});
        auto& entry = nested_.back();
        entry.name = name;
        return entry.def;
    }

    ArrayDef<T, Derived>& subArray(const char* name)
    {
        nestedArrays_.push_back(NestedArray{});
        auto& entry = nestedArrays_.back();
        entry.name = name;
        return entry.def;
    }

    template<typename Member>
    ObjectDef& merge(Member member)
    {
        static_assert(std::is_member_object_pointer_v<Member>, "Only data members are supported.");
        using MergeType = std::decay_t<decltype(detail::memberAccess(std::declval<T&>(), member))>;

        Merge m{};
        m.rootKey = detail::makeMemberKey(member);
        m.depth = 1;
        m.encode = [member](
                       const backend::VTable* vt, const T& value, Derived& schema,
                       backend::Value out, std::vector<std::string>& errors,
                       const std::string& ctx) {
            auto* def = schema.template findObjectDef<MergeType>();
            if (!def) {
                errors.push_back(ctx + ": no object mapping registered for merged type");
                return;
            }
            def->encodeIntoObject(
                vt, detail::memberAccess(value, member), schema, out, errors, ctx);
        };
        m.decode = [member](
                       const backend::VTable* vt, backend::ConstValue in, T& value, Derived& schema,
                       std::vector<std::string>& errors, const std::string& ctx) {
            auto* def = schema.template findObjectDef<MergeType>();
            if (!def) {
                errors.push_back(ctx + ": no object mapping registered for merged type");
                return false;
            }
            return def->decodeFromObject(
                vt, in, detail::memberAccess(value, member), schema, errors, ctx);
        };
        m.validate = [member](
                         detail::MappingTracker& tracker, std::vector<std::string>& errors,
                         Derived& schema, const std::string& ctx) {
            auto* def = schema.template findObjectDef<MergeType>();
            if (!def) {
                errors.push_back(ctx + ": no object mapping registered for merged type");
                return;
            }
            // guard against mixing merge with direct mapping of the same member
            def->validateInto(tracker, errors, schema, ctx);
        };
        m.hasCondition = [](Derived& schema) {
            if (auto* def = schema.template findObjectDef<MergeType>()) {
                return def->hasCondition();
            }
            return false;
        };
        merges_.push_back(std::move(m));
        return *this;
    }

    void encodeInto(
        const backend::VTable* vt,
        const T& value,
        Derived& schema,
        backend::Value out,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        backend::setObject(out, vt);
        for (const auto& f : fields_) {
            auto child = backend::emplaceMember(out, f.name, vt);
            const std::string fieldCtx = ctx.empty() ? f.name : ctx + "." + f.name;
            f.encode(vt, value, schema, child, errors, fieldCtx);
        }
        for (const auto& n : nested_) {
            const std::string nestedCtx = ctx.empty() ? n.name : ctx + "." + n.name;
            auto child = backend::emplaceMember(out, n.name, vt);
            n.def.encodeInto(vt, value, schema, child, errors, nestedCtx);
        }
        for (const auto& n : nestedArrays_) {
            const std::string nestedCtx = ctx.empty() ? n.name : ctx + "." + n.name;
            auto child = backend::emplaceMember(out, n.name, vt);
            n.def.encode(vt, value, schema, child, errors, nestedCtx);
        }
        for (const auto& m : merges_) {
            m.encode(vt, value, schema, out, errors, ctx);
        }
        if (condition_) {
            const typename Condition::Branch* matched = nullptr;
            for (const auto& br : condition_->branches) {
                if (br.predicate(value)) {
                    matched = &br;
                    break;
                }
            }
            if (!matched) {
                errors.push_back(ctx + ": no conditional branch matched discriminator");
            } else {
                matched->def.encodeIntoObject(vt, value, schema, out, errors, ctx);
            }
        }
    }
    bool decode(
        const backend::VTable* vt,
        backend::ConstValue in,
        T& value,
        Derived& schema,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        if (!backend::isObject(in, vt)) {
            errors.push_back(ctx + ": expected object");
            return false;
        }

        for (const auto& f : fields_) {
            if (!backend::has(in, f.name, vt)) {
                continue;
            }
            const auto memberNode = backend::memberConst(in, f.name, vt);
            if (!f.decode(vt, memberNode, value, schema, errors, ctx + "." + f.name)) {
                return false;
            }
        }
        for (const auto& n : nested_) {
            if (!backend::has(in, n.name)) {
                continue;
            }
            const auto nestedNode = backend::memberConst(in, n.name, vt);
            if (!n.def.decode(vt, nestedNode, value, schema, errors, ctx + "." + n.name)) {
                return false;
            }
        }
        for (const auto& n : nestedArrays_) {
            if (!backend::has(in, n.name)) {
                continue;
            }
            const auto nestedNode = backend::memberConst(in, n.name, vt);
            if (!n.def.decode(vt, nestedNode, value, schema, errors, ctx + "." + n.name)) {
                return false;
            }
        }
        for (const auto& m : merges_) {
            if (!m.decode(vt, in, value, schema, errors, ctx)) {
                return false;
            }
        }
        if (condition_) {
            const typename Condition::Branch* matched = nullptr;
            for (const auto& br : condition_->branches) {
                if (br.predicate(value)) {
                    matched = &br;
                    break;
                }
            }
            if (!matched) {
                errors.push_back(ctx + ": no conditional branch matched discriminator");
                return false;
            }
            if (!matched->def.decode(vt, in, value, schema, errors, ctx)) {
                return false;
            }
        }
        return true;
    }

    void validate(std::vector<std::string>& errors, Derived& schema, const std::string& ctx) const
    {
        detail::MappingTracker tracker;
        validateInto(tracker, errors, schema, ctx);
    }

    const std::string& name() const { return name_; }
    void setName(std::string name) { name_ = std::move(name); }

    bool hasCondition() const { return static_cast<bool>(condition_); }

    void validateInto(
        detail::MappingTracker& tracker,
        std::vector<std::string>& errors,
        Derived& schema,
        const std::string& ctx) const
    {
        bool conditionalSeen = hasCondition();
        for (const auto& f : fields_) {
            if (!tracker.usedKeys.insert(f.name).second) {
                errors.push_back(ctx + ": duplicate key '" + f.name + "'");
            }

            auto [it, inserted] = tracker.memberOwners.emplace(f.key, f.name);
            if (!inserted) {
                errors.push_back(
                    ctx + ": member mapped multiple times ('" + f.name + "' and '" + it->second +
                    "')");
            }

            const std::string nestedCtx = ctx.empty() ? f.name : ctx + "." + f.name;
            if (f.validateAdapter) {
                f.validateAdapter(schema, errors, nestedCtx);
            }

            auto rootIt = tracker.rootDepths.find(f.rootKey);
            if (rootIt == tracker.rootDepths.end()) {
                typename detail::MappingTracker::RootInfo info;
                info.depth = f.depth;
                info.fieldName = f.name;
                tracker.rootDepths.emplace(f.rootKey, std::move(info));
            } else {
                auto& info = rootIt->second;
                if ((info.depth == 1 && f.depth > 1) || (info.depth > 1 && f.depth == 1)) {
                    errors.push_back(
                        ctx + ": conflicting flattening for member used in '" + f.name + "' and '" +
                        info.fieldName + "'");
                }
            }
        }

        for (const auto& n : nested_) {
            if (!tracker.usedKeys.insert(n.name).second) {
                errors.push_back(ctx + ": duplicate key '" + n.name + "'");
            }
            const std::string nestedCtx = ctx.empty() ? n.name : ctx + "." + n.name;
            n.def.validateInto(tracker, errors, schema, nestedCtx);
        }
        for (const auto& n : nestedArrays_) {
            if (!tracker.usedKeys.insert(n.name).second) {
                errors.push_back(ctx + ": duplicate key '" + n.name + "'");
            }
            const std::string nestedCtx = ctx.empty() ? n.name : ctx + "." + n.name;
            n.def.validate(errors, schema, nestedCtx);
        }
        for (const auto& m : merges_) {
            if (m.hasCondition && m.hasCondition(schema)) {
                if (conditionalSeen) {
                    errors.push_back(ctx + ": multiple conditionals at same level");
                } else {
                    conditionalSeen = true;
                }
            }
            m.validate(tracker, errors, schema, ctx);
        }
        if (condition_) {
            if (!condition_->schemaError.empty()) {
                errors.push_back(ctx + ": " + condition_->schemaError);
            }
            if (condition_->branches.empty()) {
                errors.push_back(ctx + ": conditional discriminator has no branches");
            }
            if (condition_->validateDiscriminator) {
                condition_->validateDiscriminator(schema, errors, ctx);
            }
            if (tracker.memberOwners.find(condition_->discKey) == tracker.memberOwners.end()) {
                errors.push_back(ctx + ": conditional discriminator is not mapped in this object");
            }

            auto baseTracker = tracker;
            for (const auto& br : condition_->branches) {
                auto branchTracker = baseTracker;
                const std::string branchCtx = ctx + "[branch:" + br.label + "]";
                br.def.validateInto(branchTracker, errors, schema, branchCtx);
            }
        }
    }

    void encodeIntoObject(
        const backend::VTable* vt,
        const T& value,
        Derived& schema,
        backend::Value out,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        for (const auto& f : fields_) {
            auto child = backend::emplaceMember(out, f.name, vt);
            const std::string fieldCtx = ctx.empty() ? f.name : ctx + "." + f.name;
            f.encode(vt, value, schema, child, errors, fieldCtx);
        }
        for (const auto& n : nested_) {
            const std::string nestedCtx = ctx.empty() ? n.name : ctx + "." + n.name;
            auto child = backend::emplaceMember(out, n.name, vt);
            n.def.encodeInto(vt, value, schema, child, errors, nestedCtx);
        }
        for (const auto& n : nestedArrays_) {
            const std::string nestedCtx = ctx.empty() ? n.name : ctx + "." + n.name;
            auto child = backend::emplaceMember(out, n.name, vt);
            n.def.encode(vt, value, schema, child, errors, nestedCtx);
        }
        for (const auto& m : merges_) {
            m.encode(vt, value, schema, out, errors, ctx);
        }
    }

    bool decodeFromObject(
        const backend::VTable* vt,
        backend::ConstValue in,
        T& value,
        Derived& schema,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        if (!backend::isObject(in, vt)) {
            errors.push_back(ctx + ": expected object");
            return false;
        }
        for (const auto& f : fields_) {
            if (!backend::has(in, f.name, vt)) {
                continue;
            }
            const auto memberNode = backend::memberConst(in, f.name, vt);
            if (!f.decode(vt, memberNode, value, schema, errors, ctx + "." + f.name)) {
                return false;
            }
        }
        for (const auto& n : nested_) {
            if (!backend::has(in, n.name, vt)) {
                continue;
            }
            const auto nestedNode = backend::memberConst(in, n.name, vt);
            if (!n.def.decode(vt, nestedNode, value, schema, errors, ctx + "." + n.name)) {
                return false;
            }
        }
        for (const auto& n : nestedArrays_) {
            if (!backend::has(in, n.name, vt)) {
                continue;
            }
            const auto nestedNode = backend::memberConst(in, n.name, vt);
            if (!n.def.decode(vt, nestedNode, value, schema, errors, ctx + "." + n.name)) {
                return false;
            }
        }
        for (const auto& m : merges_) {
            if (!m.decode(vt, in, value, schema, errors, ctx)) {
                return false;
            }
        }
        return true;
    }

private:
    struct Field {
        std::string name;
        detail::MemberKey rootKey;
        int depth = 1;
        detail::MemberKey key;
        std::function<void(
            const backend::VTable* vt,
            const T&,
            Derived&,
            backend::Value,
            std::vector<std::string>&,
            const std::string&)>
            encode;
        std::function<bool(
            const backend::VTable* vt,
            backend::ConstValue,
            T&,
            Derived&,
            std::vector<std::string>&,
            const std::string&)>
            decode;
        std::function<void(Derived&, std::vector<std::string>&, const std::string&)>
            validateAdapter;
    };
    struct Condition {
        enum class Kind { Enum };
        Kind kind{};
        detail::MemberKey discKey;
        int depth = 1;
        std::function<int64_t(const T&)> getEnum;
        std::function<void(Derived&, std::vector<std::string>&, const std::string&)>
            validateDiscriminator;
        std::string schemaError;

        struct Branch {
            std::string label;
            std::function<bool(const T&)> predicate;
            ObjectDef def;
        };

        std::vector<Branch> branches;
    };
    std::string name_;
    std::vector<Field> fields_;
    struct Nested {
        std::string name;
        ObjectDef def;
    };
    std::vector<Nested> nested_;
    struct NestedArray {
        std::string name;
        ArrayDef<T, Derived> def;
    };
    std::vector<NestedArray> nestedArrays_;
    struct Merge {
        detail::MemberKey rootKey;
        int depth = 1;
        std::function<void(
            const backend::VTable* vt,
            const T&,
            Derived&,
            backend::Value,
            std::vector<std::string>&,
            const std::string&)>
            encode;
        std::function<bool(
            const backend::VTable* vt,
            backend::ConstValue,
            T&,
            Derived&,
            std::vector<std::string>&,
            const std::string&)>
            decode;
        std::function<void(
            detail::MappingTracker&, std::vector<std::string>&, Derived&, const std::string&)>
            validate;
        std::function<bool(Derived&)> hasCondition;
    };
    std::vector<Merge> merges_;
    std::unique_ptr<Condition> condition_;
};

template<typename T, typename Derived>
class ArrayDef
{
public:
    ArrayDef() = default;
    explicit ArrayDef(std::string name)
        : name_(std::move(name))
    {}

    enum class ItemKind { Element, Object, Array, Merge };

    struct Item {
        ItemKind kind;
        std::size_t index;
    };

    template<typename... Members>
    ArrayDef& addElement(Members... members)
    {
        static_assert(
            sizeof...(Members) >= 1, "Must provide at least one member pointer or accessor.");
        if constexpr (sizeof...(Members) == 1) {
            static_assert(
                ((std::is_member_object_pointer_v<Members> || std::is_invocable_v<Members, T&> ||
                  std::is_invocable_v<Members, const T&>) &&
                 ...),
                "Member must be a data member or invocable accessor.");
        } else {
            static_assert(
                (std::is_member_object_pointer_v<Members> && ...),
                "Only data members are supported.");
        }

        using Leaf = std::decay_t<decltype(detail::memberAccess(std::declval<T&>(), members...))>;

        Element el{};
        el.rootKey = detail::makeMemberKey(detail::firstOf(members...));
        el.depth = static_cast<int>(sizeof...(Members));
        el.key = detail::makeMemberKey(members...);
        el.encode = [members...](
                        const backend::VTable* vt, const T& value, Derived& schema,
                        backend::Value out, std::vector<std::string>& errors,
                        const std::string& ctx) {
            auto&& ref = detail::memberAccess(value, members...);
            schema.template encodeInto<Leaf>(vt, ref, out, errors, ctx);
        };
        el.decode = [members...](
                        const backend::VTable* vt, backend::ConstValue in, T& value,
                        Derived& schema, std::vector<std::string>& errors, const std::string& ctx) {
            auto&& ref = detail::memberAccess(value, members...);
            return schema.template decodeInto<Leaf>(vt, in, ref, errors, ctx);
        };
        el.validateAdapter = [](Derived& schema, std::vector<std::string>& errors,
                                const std::string& ctx) {
            schema.template ensureAdapterAvailable<Leaf>(errors, ctx);
        };
        elements_.push_back(std::move(el));
        items_.push_back(Item{ItemKind::Element, elements_.size() - 1});
        return *this;
    }

    template<typename Member>
    ArrayDef& on(Member member)
    {
        static_assert(
            std::is_member_object_pointer_v<Member>, "Discriminator must be a data member.");
        using Disc = std::decay_t<decltype(detail::memberAccess(std::declval<T&>(), member))>;
        static_assert(std::is_enum_v<Disc>, "Only enum discriminators are supported.");
        auto key = detail::makeMemberKey(member);
        if (condition_) {
            if (condition_->kind != Condition::Kind::Enum || condition_->discKey.bytes != key.bytes)
            {
                condition_->schemaError =
                    "Only one conditional discriminator allowed per array level.";
            }
            return *this;
        }

        condition_ = std::make_unique<Condition>();
        condition_->kind = Condition::Kind::Enum;
        condition_->discKey = std::move(key);
        condition_->depth = 1;
        condition_->getEnum = [member](const T& v) {
            return static_cast<int64_t>(detail::memberAccess(v, member));
        };
        condition_->validateDiscriminator = [](Derived& schema, std::vector<std::string>& errors,
                                               const std::string& ctx) {
            schema.template ensureAdapterAvailable<Disc>(errors, ctx);
        };
        return *this;
    }

    template<typename EnumValue>
    ArrayDef& eq(EnumValue value)
    {
        static_assert(std::is_enum_v<EnumValue>, "eq(Enum) requires enum value");
        if (!condition_ || condition_->kind != Condition::Kind::Enum) {
            throw std::runtime_error("eq() must follow on(enum) in the same array");
        }
        typename Condition::Branch br;
        br.label = std::to_string(static_cast<int64_t>(value));
        br.predicate = [value, getter = condition_->getEnum](const T& v) {
            return getter(v) == static_cast<int64_t>(value);
        };
        condition_->branches.push_back(std::move(br));
        return condition_->branches.back().def;
    }

    ObjectDef<T, Derived>& subObject()
    {
        objectElements_.emplace_back();
        items_.push_back(Item{ItemKind::Object, objectElements_.size() - 1});
        return objectElements_.back();
    }

    ArrayDef<T, Derived>& subArray()
    {
        arrayElements_.emplace_back();
        items_.push_back(Item{ItemKind::Array, arrayElements_.size() - 1});
        return arrayElements_.back();
    }

    template<typename Member>
    ArrayDef& merge(Member member)
    {
        static_assert(std::is_member_object_pointer_v<Member>, "Only data members are supported.");
        using MergeType = std::decay_t<decltype(detail::memberAccess(std::declval<T&>(), member))>;

        Merge m{};
        m.parentKey = detail::makeMemberKey(member);
        m.depth = 1;
        m.encode = [member](
                       const backend::VTable* vt, const T& value, Derived& schema,
                       backend::Value out, std::vector<std::string>& errors, const std::string& ctx,
                       backend::ArrayIndex& pos) {
            auto* def = schema.template findArrayDef<MergeType>();
            if (!def) {
                errors.push_back(ctx + ": no array mapping registered for merged type");
                return;
            }
            def->encodeAppend(
                vt, detail::memberAccess(value, member), schema, out, errors, ctx, pos);
        };
        m.decode = [member](
                       const backend::VTable* vt, backend::ConstValue in, backend::ArrayIndex start,
                       T& value, Derived& schema, std::vector<std::string>& errors,
                       const std::string& ctx) -> backend::ArrayIndex {
            auto* def = schema.template findArrayDef<MergeType>();
            if (!def) {
                errors.push_back(ctx + ": no array mapping registered for merged type");
                return 0;
            }
            const auto span = def->slotCount(schema);
            if (backend::size(in, vt) < start + span) {
                errors.push_back(ctx + ": array too small for merged value");
                return 0;
            }
            if (!def->decodeRange(
                    vt, in, start, detail::memberAccess(value, member), schema, errors,
                    ctx + "[" + std::to_string(start) + "]"))
            {
                return 0;
            }
            return span;
        };
        m.validate = [member, parentKey = m.parentKey, depth = m.depth](
                         detail::MappingTracker& tracker, std::vector<std::string>& errors,
                         Derived& schema, const std::string& ctx) {
            auto* def = schema.template findArrayDef<MergeType>();
            if (!def) {
                errors.push_back(ctx + ": no array mapping registered for merged type");
                return;
            }
            auto [itParent, insertedParent] = tracker.memberOwners.emplace(parentKey, "merge");
            if (!insertedParent) {
                errors.push_back(ctx + ": member merged and mapped elsewhere");
            }
            auto rootIt = tracker.rootDepths.find(parentKey);
            if (rootIt == tracker.rootDepths.end()) {
                typename detail::MappingTracker::RootInfo info;
                info.depth = depth;
                info.fieldName = "merge";
                tracker.rootDepths.emplace(parentKey, std::move(info));
            } else {
                auto& info = rootIt->second;
                if ((info.depth == 1 && depth > 1) || (info.depth > 1 && depth == 1)) {
                    errors.push_back(
                        ctx + ": conflicting flattening for merged member and '" + info.fieldName +
                        "'");
                }
            }
            def->validateInto(tracker, errors, schema, ctx);
        };
        m.slotCount = [](Derived& schema) -> backend::ArrayIndex {
            auto* def = schema.template findArrayDef<MergeType>();
            if (!def) {
                return 0;
            }
            return def->slotCount(schema);
        };
        m.hasCondition = [](Derived& schema) {
            if (auto* def = schema.template findArrayDef<MergeType>()) {
                return def->hasCondition();
            }
            return false;
        };
        merges_.push_back(std::move(m));
        items_.push_back(Item{ItemKind::Merge, merges_.size() - 1});
        return *this;
    }

    backend::ArrayIndex baseSlotCount(Derived& schema) const
    {
        backend::ArrayIndex total = 0;
        for (const auto& item : items_) {
            switch (item.kind) {
                case ItemKind::Element:
                case ItemKind::Object:
                case ItemKind::Array:
                    ++total;
                    break;
                case ItemKind::Merge: {
                    const auto span = merges_[item.index].slotCount(schema);
                    total += span;
                    break;
                }
            }
        }
        return total;
    }

    backend::ArrayIndex slotCount(Derived& schema) const
    {
        backend::ArrayIndex total = baseSlotCount(schema);
        if (condition_) {
            backend::ArrayIndex maxBranch = 0;
            for (const auto& br : condition_->branches) {
                maxBranch = std::max(maxBranch, br.def.slotCount(schema));
            }
            total += maxBranch;
        }
        return total;
    }

    void encode(
        const backend::VTable* vt,
        const T& value,
        Derived& schema,
        backend::Value out,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        backend::setArray(out, vt);
        backend::ArrayIndex pos = 0;
        encodeAppend(vt, value, schema, out, errors, ctx, pos);
    }

    void encodeAppend(
        const backend::VTable* vt,
        const T& value,
        Derived& schema,
        backend::Value out,
        std::vector<std::string>& errors,
        const std::string& ctx,
        backend::ArrayIndex& pos) const
    {
        for (const auto& item : items_) {
            switch (item.kind) {
                case ItemKind::Element: {
                    auto encoded = backend::emplaceElement(out, vt);
                    const std::string elementCtx = ctx + "[" + std::to_string(pos) + "]";
                    elements_[item.index].encode(vt, value, schema, encoded, errors, elementCtx);
                    ++pos;
                    break;
                }
                case ItemKind::Object: {
                    auto encoded = backend::emplaceElement(out, vt);
                    const std::string elementCtx = ctx + "[" + std::to_string(pos) + "]";
                    objectElements_[item.index].encodeInto(
                        vt, value, schema, encoded, errors, elementCtx);
                    ++pos;
                    break;
                }
                case ItemKind::Array: {
                    auto encoded = backend::emplaceElement(out, vt);
                    const std::string elementCtx = ctx + "[" + std::to_string(pos) + "]";
                    arrayElements_[item.index].encode(
                        vt, value, schema, encoded, errors, elementCtx);
                    ++pos;
                    break;
                }
                case ItemKind::Merge: {
                    merges_[item.index].encode(vt, value, schema, out, errors, ctx, pos);
                    break;
                }
            }
        }
        if (condition_) {
            const typename Condition::Branch* matched = nullptr;
            for (const auto& br : condition_->branches) {
                if (br.predicate(value)) {
                    matched = &br;
                    break;
                }
            }
            if (!matched) {
                errors.push_back(ctx + ": no conditional branch matched discriminator");
            } else {
                matched->def.encodeAppend(vt, value, schema, out, errors, ctx, pos);
            }
        }
    }

    bool decode(
        const backend::VTable* vt,
        backend::ConstValue in,
        T& value,
        Derived& schema,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        return decodeRange(vt, in, 0, value, schema, errors, ctx);
    }

    bool decodeRange(
        const backend::VTable* vt,
        backend::ConstValue in,
        backend::ArrayIndex start,
        T& value,
        Derived& schema,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        if (!backend::isArray(in, vt)) {
            errors.push_back(ctx + ": expected array");
            return false;
        }
        const auto required = slotCount(schema);
        if (backend::size(in, vt) < start + required) {
            errors.push_back(ctx + ": array too small");
            return false;
        }
        backend::ArrayIndex pos = start;
        for (const auto& item : items_) {
            switch (item.kind) {
                case ItemKind::Element: {
                    const auto node = backend::elementConst(in, pos, vt);
                    const std::string elementCtx = ctx + "[" + std::to_string(pos) + "]";
                    if (!elements_[item.index].decode(vt, node, value, schema, errors, elementCtx))
                    {
                        return false;
                    }
                    ++pos;
                    break;
                }
                case ItemKind::Object: {
                    const auto node = backend::elementConst(in, pos, vt);
                    const std::string elementCtx = ctx + "[" + std::to_string(pos) + "]";
                    std::vector<std::string> nestedErrors;
                    if (!objectElements_[item.index].decode(
                            vt, node, value, schema, nestedErrors, elementCtx))
                    {
                        errors.insert(errors.end(), nestedErrors.begin(), nestedErrors.end());
                        return false;
                    }
                    ++pos;
                    break;
                }
                case ItemKind::Array: {
                    const auto node = backend::elementConst(in, pos, vt);
                    const std::string elementCtx = ctx + "[" + std::to_string(pos) + "]";
                    if (!arrayElements_[item.index].decode(
                            vt, node, value, schema, errors, elementCtx))
                    {
                        return false;
                    }
                    ++pos;
                    break;
                }
                case ItemKind::Merge: {
                    const auto consumed = merges_[item.index].decode(
                        vt, in, pos, value, schema, errors, ctx + "[" + std::to_string(pos) + "]");
                    if (consumed == 0) {
                        return false;
                    }
                    pos += consumed;
                    break;
                }
            }
        }
        if (condition_) {
            const typename Condition::Branch* matched = nullptr;
            for (const auto& br : condition_->branches) {
                if (br.predicate(value)) {
                    matched = &br;
                    break;
                }
            }
            if (!matched) {
                errors.push_back(ctx + ": no conditional branch matched discriminator");
                return false;
            }
            const auto branchSlots = matched->def.slotCount(schema);
            if (backend::size(in, vt) < pos + branchSlots) {
                errors.push_back(ctx + ": array too small for conditional branch");
                return false;
            }
            if (!matched->def.decodeRange(vt, in, pos, value, schema, errors, ctx)) {
                return false;
            }
            pos += branchSlots;
        }
        return true;
    }

    void validate(std::vector<std::string>& errors, Derived& schema, const std::string& ctx) const
    {
        detail::MappingTracker tracker;
        validateInto(tracker, errors, schema, ctx);
    }

    void validateInto(
        detail::MappingTracker& tracker,
        std::vector<std::string>& errors,
        Derived& schema,
        const std::string& ctx) const
    {
        bool conditionalSeen = hasCondition();
        backend::ArrayIndex position = 0;
        for (const auto& item : items_) {
            switch (item.kind) {
                case ItemKind::Element: {
                    const auto& el = elements_[item.index];
                    auto [it, inserted] =
                        tracker.memberOwners.emplace(el.key, "#" + std::to_string(position));
                    if (!inserted) {
                        errors.push_back(
                            ctx + ": member mapped multiple times (indexes " +
                            std::to_string(position) + " and " + it->second + ")");
                    }

                    if (el.validateAdapter) {
                        const std::string elementCtx = ctx + "[" + std::to_string(position) + "]";
                        el.validateAdapter(schema, errors, elementCtx);
                    }

                    auto rootIt = tracker.rootDepths.find(el.rootKey);
                    if (rootIt == tracker.rootDepths.end()) {
                        typename detail::MappingTracker::RootInfo info;
                        info.depth = el.depth;
                        info.fieldName = "#" + std::to_string(position);
                        tracker.rootDepths.emplace(el.rootKey, std::move(info));
                    } else {
                        auto& info = rootIt->second;
                        if ((info.depth == 1 && el.depth > 1) || (info.depth > 1 && el.depth == 1))
                        {
                            errors.push_back(
                                ctx + ": conflicting flattening for member used at indexes " +
                                info.fieldName + " and #" + std::to_string(position));
                        }
                    }
                    ++position;
                    break;
                }
                case ItemKind::Object: {
                    const std::string nestedCtx = ctx + "[" + std::to_string(position) + "]";
                    objectElements_[item.index].validateInto(tracker, errors, schema, nestedCtx);
                    ++position;
                    break;
                }
                case ItemKind::Array: {
                    const std::string nestedCtx = ctx + "[" + std::to_string(position) + "]";
                    arrayElements_[item.index].validateInto(tracker, errors, schema, nestedCtx);
                    ++position;
                    break;
                }
                case ItemKind::Merge: {
                    const auto span = merges_[item.index].slotCount(schema);
                    if (merges_[item.index].hasCondition &&
                        merges_[item.index].hasCondition(schema))
                    {
                        if (conditionalSeen) {
                            errors.push_back(ctx + ": multiple conditionals at same level");
                        } else {
                            conditionalSeen = true;
                        }
                    }
                    merges_[item.index].validate(
                        tracker, errors, schema, ctx + "[" + std::to_string(position) + "]");
                    position += span;
                    break;
                }
            }
        }
        if (condition_) {
            if (!condition_->schemaError.empty()) {
                errors.push_back(ctx + ": " + condition_->schemaError);
            }
            if (condition_->branches.empty()) {
                errors.push_back(ctx + ": conditional discriminator has no branches");
            }
            if (condition_->validateDiscriminator) {
                condition_->validateDiscriminator(schema, errors, ctx);
            }
            if (tracker.memberOwners.find(condition_->discKey) == tracker.memberOwners.end()) {
                errors.push_back(ctx + ": conditional discriminator is not mapped in this array");
            }
            auto baseTracker = tracker;
            backend::ArrayIndex branchSlots = 0;
            for (const auto& br : condition_->branches) {
                auto branchTracker = baseTracker;
                const std::string branchCtx = ctx + "[branch:" + br.label + "]";
                br.def.validateInto(branchTracker, errors, schema, branchCtx);
                branchSlots = std::max<backend::ArrayIndex>(branchSlots, br.def.slotCount(schema));
            }
            position += branchSlots;
        }
    }

    void setName(std::string name) { name_ = std::move(name); }
    const std::string& name() const { return name_; }
    bool hasCondition() const { return static_cast<bool>(condition_); }

private:
    struct Element {
        detail::MemberKey rootKey;
        int depth = 1;
        detail::MemberKey key;
        std::function<void(
            const backend::VTable*,
            const T&,
            Derived&,
            backend::Value,
            std::vector<std::string>&,
            const std::string&)>
            encode;
        std::function<bool(
            const backend::VTable*,
            backend::ConstValue,
            T&,
            Derived&,
            std::vector<std::string>&,
            const std::string&)>
            decode;
        std::function<void(Derived&, std::vector<std::string>&, const std::string&)>
            validateAdapter;
    };
    struct Condition {
        enum class Kind { Enum };
        Kind kind{};
        detail::MemberKey discKey;
        int depth = 1;
        std::function<int64_t(const T&)> getEnum;
        std::function<void(Derived&, std::vector<std::string>&, const std::string&)>
            validateDiscriminator;
        std::string schemaError;

        struct Branch {
            std::string label;
            std::function<bool(const T&)> predicate;
            ArrayDef def;
        };

        std::vector<Branch> branches;
    };

    std::string name_;
    std::vector<Item> items_;
    std::vector<Element> elements_;
    std::vector<ObjectDef<T, Derived>> objectElements_;
    std::vector<ArrayDef<T, Derived>> arrayElements_;
    struct Merge {
        detail::MemberKey parentKey;
        int depth = 1;
        std::function<void(
            const backend::VTable*,
            const T&,
            Derived&,
            backend::Value,
            std::vector<std::string>&,
            const std::string&,
            backend::ArrayIndex&)>
            encode;
        std::function<backend::ArrayIndex(
            const backend::VTable*,
            backend::ConstValue,
            backend::ArrayIndex,
            T&,
            Derived&,
            std::vector<std::string>&,
            const std::string&)>
            decode;
        std::function<void(
            detail::MappingTracker&, std::vector<std::string>&, Derived&, const std::string&)>
            validate;
        std::function<backend::ArrayIndex(Derived&)> slotCount;
        std::function<bool(Derived&)> hasCondition;
    };
    std::vector<Merge> merges_;
    std::unique_ptr<Condition> condition_;
};

template<typename T, typename Derived>
struct ArrayAdapter {
    ::aison::ArrayDef<T, Derived>* def{};

    void encode(
        const backend::VTable* vt,
        const T& value,
        backend::Value out,
        Derived& schema,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        def->encode(vt, value, schema, out, errors, ctx);
    }

    bool decode(
        const backend::VTable* vt,
        backend::ConstValue in,
        T& value,
        Derived& schema,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        return def->decode(vt, in, value, schema, errors, ctx);
    }
};

namespace detail {

template<typename T, typename Derived>
struct ObjectHolder : ObjectConcept<Derived> {
    ::aison::ObjectDef<T, Derived> def;
    std::string label;

    void validate(std::vector<std::string>& errors, Derived& schema) const override
    {
        std::string ctx = label.empty() ? std::string{"<object>"} : label;
        def.validate(errors, schema, ctx);
    }

    const std::string& name() const override { return label; }

    bool decode(
        const backend::VTable* vt,
        backend::ConstValue in,
        void* value,
        Derived& schema,
        std::vector<std::string>& errors,
        const std::string& ctx) const
    {
        return def.decode(vt, in, *static_cast<T*>(value), schema, errors, ctx);
    }
};

template<typename T, typename Derived>
struct ArrayHolder : ArrayConcept<Derived> {
    ::aison::ArrayDef<T, Derived> def;
    std::string label;

    void validate(std::vector<std::string>& errors, Derived& schema) const override
    {
        std::string ctx = label.empty() ? std::string{"<array>"} : label;
        def.validate(errors, schema, ctx);
    }

    const std::string& name() const override { return label; }
};

}  // namespace detail

template<typename Derived>
class SchemaBase
{
public:
    struct ValidationResult {
        Derived* schema{};
        std::vector<std::string> errors;

        bool ok() const { return errors.empty(); }
        explicit operator bool() const { return ok(); }

        Derived* operator->() { return schema; }
        const Derived* operator->() const { return schema; }
    };

    struct Result {
        std::vector<std::string> errors;

        bool ok() const { return errors.empty(); }
        explicit operator bool() const { return ok(); }
    };

    template<typename T, typename Adapter>
    void useAdapter(Adapter adapter)
    {
        adapters_[getTypeId<T>()] =
            std::make_unique<detail::AdapterModel<Derived, T, Adapter>>(std::move(adapter));
    }

    template<typename T>
    ArrayDef<T, Derived>& array(std::string name)
    {
        const auto id = getTypeId<T>();
        auto it = arrays_.find(id);
        if (it == arrays_.end()) {
            auto holder = std::make_unique<detail::ArrayHolder<T, Derived>>();
            holder->label = std::move(name);
            holder->def.setName(holder->label);
            auto* def = &holder->def;
            arrays_.emplace(id, std::move(holder));
            return *def;
        }
        auto* holder = static_cast<detail::ArrayHolder<T, Derived>*>(it->second.get());
        if (!name.empty()) {
            holder->label = std::move(name);
            holder->def.setName(holder->label);
        }
        return holder->def;
    }

    template<typename T>
    ObjectDef<T, Derived>& object(std::string name)
    {
        const auto id = getTypeId<T>();
        auto it = objects_.find(id);
        if (it == objects_.end()) {
            auto holder = std::make_unique<detail::ObjectHolder<T, Derived>>();
            holder->label = std::move(name);
            holder->def.setName(holder->label);
            auto* def = &holder->def;
            objects_.emplace(id, std::move(holder));
            return *def;
        }

        auto* holder = static_cast<detail::ObjectHolder<T, Derived>*>(it->second.get());
        if (!name.empty()) {
            holder->label = std::move(name);
            holder->def.setName(holder->label);
        }
        return holder->def;
    }

    template<typename T>
    EnumDef<T>& enumString(std::string name)
    {
        const auto id = getTypeId<T>();
        auto it = enums_.find(id);
        if (it == enums_.end()) {
            auto holder = std::make_unique<detail::EnumHolder<T>>();
            holder->label = std::move(name);
            auto* ptr = &holder->def;
            enums_.emplace(id, std::move(holder));
            return *ptr;
        }
        auto* holderPtr = static_cast<detail::EnumHolder<T>*>(it->second.get());
        if (!name.empty()) {
            holderPtr->label = std::move(name);
        }
        return holderPtr->def;
    }

    template<typename T>
    VariantDef<T>& variant(std::string name)
    {
        const auto id = getTypeId<T>();
        auto it = variants_.find(id);
        if (it == variants_.end()) {
            auto holder = std::make_unique<detail::VariantHolder<T>>();
            holder->name = std::move(name);
            auto* ptr = &holder->def;
            variants_.emplace(id, std::move(holder));
            return *ptr;
        }
        auto* holderPtr = static_cast<detail::VariantHolder<T>*>(it->second.get());
        if (!name.empty()) {
            holderPtr->name = std::move(name);
        }
        return holderPtr->def;
    }

    ValidationResult validate()
    {
        ValidationResult result;
        result.schema = &self();

        std::unordered_map<std::string, std::string> rootNames;
        auto checkName = [&result, &rootNames](const std::string& name, const std::string& kind) {
            if (name.empty()) {
                return;
            }
            auto [it, inserted] = rootNames.emplace(name, kind);
            if (!inserted) {
                result.errors.push_back(
                    "duplicate root name '" + name + "' for " + kind + ", also used by " +
                    it->second);
            }
        };

        for (auto& [_, obj] : objects_) {
            checkName(obj->name(), "object");
            obj->validate(result.errors, self());
        }
        for (auto& [_, arr] : arrays_) {
            checkName(arr->name(), "array");
            arr->validate(result.errors, self());
        }
        for (auto& [_, en] : enums_) {
            checkName(en->name(), "enum");
        }

        return result;
    }

    template<typename T>
    Result encodeResult(const T& value, backend::Value out, const backend::VTable* vt)
    {
        Result result;
        encodeInto<T>(vt, value, out, result.errors, contextName<T>());
        return result;
    }

    template<typename T>
    Result decodeResult(
        backend::ConstValue in, T& value, const backend::VTable* vt, const std::string& ctx = {})
    {
        Result result;
        const std::string& effective = ctx.empty() ? contextName<T>() : ctx;
        if (!decodeInto<T>(vt, in, value, result.errors, effective)) {
            if (result.errors.empty()) {
                result.errors.push_back("decode failed");
            }
        }
        return result;
    }

    template<typename T>
    void encodeInto(
        const backend::VTable* vt,
        const T& value,
        backend::Value out,
        std::vector<std::string>& errors,
        const std::string& ctx)
    {
        if (!out.node) {
            errors.push_back(ctx + ": output value is null");
            return;
        }
        if (auto* def = findObjectDef<T>()) {
            def->encodeInto(vt, value, self(), out, errors, ctx);
            return;
        }

        if (auto* arr = findArrayDef<T>()) {
            arr->encode(vt, value, self(), out, errors, ctx);
            return;
        }

        auto& adapter = this->template adapter<T>();
        adapter.encode(vt, &value, out, self(), errors, ctx);
    }

    template<typename T>
    bool decodeInto(
        const backend::VTable* vt,
        backend::ConstValue in,
        T& value,
        std::vector<std::string>& errors,
        const std::string& ctx)
    {
        if (!in.node) {
            errors.push_back(ctx + ": input value is null");
            return false;
        }
        if (auto* def = findObjectDef<T>()) {
            return def->decode(vt, in, value, self(), errors, ctx);
        }

        if (auto* arr = findArrayDef<T>()) {
            return arr->decode(vt, in, value, self(), errors, ctx);
        }

        auto& adapter = this->template adapter<T>();
        return adapter.decode(vt, in, &value, self(), errors, ctx);
    }

    template<typename T>
    bool ensureAdapterAvailable(std::vector<std::string>& errors, const std::string& ctx)
    {
        const auto id = getTypeId<T>();
        if (adapters_.find(id) == adapters_.end()) {
            detail::AdapterResolver<Derived, T>::install(self());
        }
        auto it = adapters_.find(id);
        if (it == adapters_.end()) {
            adapters_[id] = std::make_unique<detail::MissingAdapterModel<Derived>>(
                "no adapter registered for this type");
            errors.push_back(ctx + ": no adapter registered for type");
            return false;
        }
        if (it->second->isPlaceholder()) {
            errors.push_back(ctx + ": no adapter registered for type");
            return false;
        }
        return true;
    }

    template<typename T>
    detail::AdapterConcept<Derived>& adapter()
    {
        const auto id = getTypeId<T>();
        auto it = adapters_.find(id);
        if (it == adapters_.end()) {
            detail::AdapterResolver<Derived, T>::install(self());
            it = adapters_.find(id);
        }
        if (it == adapters_.end()) {
            adapters_[id] = std::make_unique<detail::MissingAdapterModel<Derived>>(
                "no adapter registered for this type");
            it = adapters_.find(id);
        }
        return *it->second;
    }

    template<typename T>
    EnumDef<T>* findEnumDef()
    {
        const auto id = getTypeId<T>();
        auto it = enums_.find(id);
        if (it == enums_.end()) {
            return nullptr;
        }
        return &static_cast<detail::EnumHolder<T>*>(it->second.get())->def;
    }

    template<typename T>
    detail::EnumHolder<T>* findEnumHolder()
    {
        const auto id = getTypeId<T>();
        auto it = enums_.find(id);
        if (it == enums_.end()) {
            return nullptr;
        }
        return static_cast<detail::EnumHolder<T>*>(it->second.get());
    }

    template<typename T>
    detail::VariantHolder<T>* findVariantHolder()
    {
        const auto id = getTypeId<T>();
        auto it = variants_.find(id);
        if (it == variants_.end()) {
            return nullptr;
        }
        return static_cast<detail::VariantHolder<T>*>(it->second.get());
    }

    template<typename T>
    detail::ArrayHolder<T, Derived>* findArrayHolder()
    {
        const auto id = getTypeId<T>();
        auto it = arrays_.find(id);
        if (it == arrays_.end()) {
            return nullptr;
        }
        return static_cast<detail::ArrayHolder<T, Derived>*>(it->second.get());
    }

    template<typename T>
    ArrayDef<T, Derived>* findArrayDef()
    {
        if (auto* holder = findArrayHolder<T>()) {
            return &holder->def;
        }
        return nullptr;
    }

public:
    template<typename T>
    ObjectDef<T, Derived>* findObjectDef()
    {
        if (auto* holder = findObjectHolder<T>()) {
            return &holder->def;
        }
        return nullptr;
    }

private:
    Derived& self() { return static_cast<Derived&>(*this); }

    template<typename T>
    void installObjectAdapterIfMissing(ObjectDef<T, Derived>* def)
    {
        const auto id = getTypeId<T>();
        if (adapters_.find(id) != adapters_.end()) {
            return;
        }
        useAdapter<T>(detail::ObjectAdapter<T, Derived>{def});
    }

    template<typename T>
    detail::ObjectHolder<T, Derived>* findObjectHolder()
    {
        const auto id = getTypeId<T>();
        auto it = objects_.find(id);
        if (it == objects_.end()) {
            return nullptr;
        }
        return static_cast<detail::ObjectHolder<T, Derived>*>(it->second.get());
    }

    template<typename T>
    std::string contextName()
    {
        const auto id = getTypeId<T>();
        auto it = objects_.find(id);
        if (it != objects_.end()) {
            auto* holder = static_cast<detail::ObjectHolder<T, Derived>*>(it->second.get());
            if (!holder->label.empty()) {
                return holder->label;
            }
        }
        auto arrayIt = arrays_.find(id);
        if (arrayIt != arrays_.end()) {
            auto* holder = static_cast<detail::ArrayHolder<T, Derived>*>(arrayIt->second.get());
            if (!holder->label.empty()) {
                return holder->label;
            }
        }
        return std::string{"<value>"};
    }

    std::unordered_map<TypeId, std::unique_ptr<detail::AdapterConcept<Derived>>> adapters_;
    std::unordered_map<TypeId, std::unique_ptr<detail::ObjectConcept<Derived>>> objects_;
    std::unordered_map<TypeId, std::unique_ptr<detail::ArrayConcept<Derived>>> arrays_;
    std::unordered_map<TypeId, std::unique_ptr<detail::EnumConcept>> enums_;
    std::unordered_map<TypeId, std::unique_ptr<detail::VariantConcept>> variants_;
};

}  // namespace aison
