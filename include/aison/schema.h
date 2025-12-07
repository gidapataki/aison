#pragma once

#include <json/json.h>

#include <cstdint>
#include <functional>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

namespace aison {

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

namespace detail {

template<typename T>
constexpr bool alwaysFalse = false;

template<typename T>
struct is_std_vector : std::false_type {};

template<typename T, typename Alloc>
struct is_std_vector<std::vector<T, Alloc>> : std::true_type {};

template<typename Obj, typename Member>
decltype(auto) memberAccess(Obj&& obj, Member member)
{
    return std::forward<Obj>(obj).*member;
}

template<typename Obj, typename Member, typename... Rest>
decltype(auto) memberAccess(Obj&& obj, Member member, Rest... rest)
{
    return memberAccess(std::forward<Obj>(obj).*member, rest...);
}

template<typename Derived>
struct AdapterConcept {
    virtual ~AdapterConcept() = default;
    virtual void encode(const void* value, Json::Value& out, Derived& schema) const = 0;
    virtual bool decode(const Json::Value& in, void* value, Derived& schema) const = 0;
};

template<typename Derived, typename T, typename Impl>
struct AdapterModel : AdapterConcept<Derived> {
    explicit AdapterModel(Impl impl_in)
        : impl(std::move(impl_in))
    {}

    void encode(const void* value, Json::Value& out, Derived& schema) const override
    {
        impl.encode(*static_cast<const T*>(value), out, schema);
    }

    bool decode(const Json::Value& in, void* value, Derived& schema) const override
    {
        return impl.decode(in, *static_cast<T*>(value), schema);
    }

    Impl impl;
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
};

struct EnumConcept {
    virtual ~EnumConcept() = default;
};

template<typename Enum>
struct EnumHolder : EnumConcept {
    EnumDef<Enum> def;
};

template<typename T, typename Derived>
struct ObjectAdapter {
    ::aison::ObjectDef<T, Derived>* def{};

    void encode(const T& value, Json::Value& out, Derived& schema) const
    {
        out = def->encode(value, schema);
    }

    bool decode(const Json::Value& in, T& value, Derived& schema) const
    {
        return def->decode(in, value, schema);
    }
};

template<typename T>
struct ValueAdapter {
    template<typename Schema>
    void encode(const T& value, Json::Value& out, Schema&) const
    {
        out = value;
    }

    template<typename Schema>
    bool decode(const Json::Value& in, T& value, Schema&) const
    {
        value = static_cast<T>(in.asLargestInt());
        return true;
    }
};

template<typename T>
struct FloatingAdapter {
    template<typename Schema>
    void encode(const T& value, Json::Value& out, Schema&) const
    {
        out = value;
    }

    template<typename Schema>
    bool decode(const Json::Value& in, T& value, Schema&) const
    {
        value = static_cast<T>(in.asDouble());
        return true;
    }
};

struct BoolAdapter {
    template<typename Schema>
    void encode(bool value, Json::Value& out, Schema&) const
    {
        out = value;
    }

    template<typename Schema>
    bool decode(const Json::Value& in, bool& value, Schema&) const
    {
        value = in.asBool();
        return true;
    }
};

struct StringAdapter {
    template<typename Schema>
    void encode(const std::string& value, Json::Value& out, Schema&) const
    {
        out = value;
    }

    template<typename Schema>
    bool decode(const Json::Value& in, std::string& value, Schema&) const
    {
        value = in.asString();
        return true;
    }
};

template<typename Enum>
struct EnumAdapter {
    EnumDef<Enum>* def{};

    template<typename Schema>
    void encode(Enum value, Json::Value& out, Schema&) const
    {
        if (def && !def->empty()) {
            if (auto name = def->nameFor(value)) {
                out = *name;
                return;
            }
        }
        out = static_cast<int>(value);
    }

    template<typename Schema>
    bool decode(const Json::Value& in, Enum& value, Schema&) const
    {
        if (def && !def->empty() && in.isString()) {
            if (auto decoded = def->valueFor(in.asString())) {
                value = *decoded;
                return true;
            }
            return false;
        }
        value = static_cast<Enum>(in.asInt());
        return true;
    }
};

template<typename T, typename Allocator>
struct VectorAdapter {
    template<typename Derived>
    void encode(const std::vector<T, Allocator>& value, Json::Value& out, Derived& schema) const
    {
        out = Json::arrayValue;
        for (const auto& element : value) {
            Json::Value encoded;
            schema.template encodeInto<T>(element, encoded);
            out.append(std::move(encoded));
        }
    }

    template<typename Derived>
    bool decode(const Json::Value& in, std::vector<T, Allocator>& value, Derived& schema) const
    {
        if (!in.isArray()) {
            return false;
        }

        value.clear();
        value.reserve(in.size());
        for (const auto& entry : in) {
            T element{};
            if (!schema.template decodeInto<T>(entry, element)) {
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
        auto* def = schema.template findEnumDef<T>();
        schema.template useAdapter<T>(EnumAdapter<T>{def});
    }
};

template<typename Derived, typename T>
struct AdapterResolver<
    Derived,
    T,
    std::enable_if_t<(std::is_class_v<T> || std::is_union_v<T>) && !is_std_vector<T>::value>> {
    static void install(Derived& schema)
    {
        if (auto* def = schema.template findObjectDef<T>()) {
            schema.template useAdapter<T>(ObjectAdapter<T, Derived>{def});
            return;
        }

        throw std::runtime_error("No object mapping registered for this type.");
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
    template<typename... Members>
    ObjectDef& add(const char* name, Members... members)
    {
        static_assert(sizeof...(Members) >= 1, "Must provide at least one member pointer.");
        static_assert(
            (std::is_member_object_pointer_v<Members> && ...), "Only data members are supported.");

        Field f{};
        f.name = name;
        f.encode = [members...](const T& value, Derived& schema, Json::Value& out) {
            auto&& ref = detail::memberAccess(value, members...);
            using Leaf = std::decay_t<decltype(ref)>;
            schema.template encodeInto<Leaf>(ref, out);
        };
        f.decode = [members...](const Json::Value& in, T& value, Derived& schema) {
            auto&& ref = detail::memberAccess(value, members...);
            using Leaf = std::decay_t<decltype(ref)>;
            return schema.template decodeInto<Leaf>(in, ref);
        };
        fields_.push_back(std::move(f));
        return *this;
    }

    ObjectDef& addObject(const char* name)
    {
        nested_.push_back(Nested{});
        auto& entry = nested_.back();
        entry.name = name;
        return entry.def;
    }

    Json::Value encode(const T& value, Derived& schema) const
    {
        Json::Value out(Json::objectValue);
        for (const auto& f : fields_) {
            Json::Value encoded;
            f.encode(value, schema, encoded);
            out[f.name] = std::move(encoded);
        }
        for (const auto& n : nested_) {
            Json::Value encoded = n.def.encode(value, schema);
            out[n.name] = std::move(encoded);
        }
        return out;
    }

    bool decode(const Json::Value& in, T& value, Derived& schema) const
    {
        if (!in.isObject()) {
            return false;
        }

        for (const auto& f : fields_) {
            if (!in.isMember(f.name)) {
                continue;
            }
            const auto& memberNode = in[f.name];
            if (!f.decode(memberNode, value, schema)) {
                return false;
            }
        }
        for (const auto& n : nested_) {
            if (!in.isMember(n.name)) {
                continue;
            }
            const auto& nestedNode = in[n.name];
            if (!n.def.decode(nestedNode, value, schema)) {
                return false;
            }
        }
        return true;
    }

private:
    struct Field {
        std::string name;
        std::function<void(const T&, Derived&, Json::Value&)> encode;
        std::function<bool(const Json::Value&, T&, Derived&)> decode;
    };

    std::vector<Field> fields_;
    struct Nested {
        std::string name;
        ObjectDef def;
    };
    std::vector<Nested> nested_;
};

namespace detail {

template<typename T, typename Derived>
struct ObjectHolder : ObjectConcept<Derived> {
    ::aison::ObjectDef<T, Derived> def;
};

}  // namespace detail

template<typename Derived>
class SchemaBase
{
public:
    template<typename T, typename Adapter>
    void useAdapter(Adapter adapter)
    {
        adapters_[getTypeId<T>()] =
            std::make_unique<detail::AdapterModel<Derived, T, Adapter>>(std::move(adapter));
    }

    template<typename T>
    ObjectDef<T, Derived>& object()
    {
        const auto id = getTypeId<T>();
        auto it = objects_.find(id);
        if (it == objects_.end()) {
            auto holder = std::make_unique<detail::ObjectHolder<T, Derived>>();
            auto* def = &holder->def;
            objects_.emplace(id, std::move(holder));
            installObjectAdapterIfMissing<T>(def);
            return *def;
        }

        return static_cast<detail::ObjectHolder<T, Derived>*>(it->second.get())->def;
    }

    template<typename T>
    EnumDef<T>& enumStrings()
    {
        const auto id = getTypeId<T>();
        auto it = enums_.find(id);
        if (it == enums_.end()) {
            auto holder = std::make_unique<detail::EnumHolder<T>>();
            auto* ptr = &holder->def;
            enums_.emplace(id, std::move(holder));
            return *ptr;
        }
        return static_cast<detail::EnumHolder<T>*>(it->second.get())->def;
    }

    template<typename T>
    Json::Value encode(const T& value)
    {
        Json::Value out;
        encodeInto<T>(value, out);
        return out;
    }

    template<typename T>
    bool decode(const Json::Value& in, T& value)
    {
        return decodeInto<T>(in, value);
    }

    template<typename T>
    void encodeInto(const T& value, Json::Value& out)
    {
        if (auto* def = findObjectDef<T>()) {
            out = def->encode(value, self());
            return;
        }

        auto& adapter = this->template adapter<T>();
        adapter.encode(&value, out, self());
    }

    template<typename T>
    bool decodeInto(const Json::Value& in, T& value)
    {
        if (auto* def = findObjectDef<T>()) {
            return def->decode(in, value, self());
        }

        auto& adapter = this->template adapter<T>();
        return adapter.decode(in, &value, self());
    }

    template<typename T>
    void introspect(const T& value)
    {
        Json::Value tree = encode(value);
        Json::StreamWriterBuilder builder;
        builder["indentation"] = "  ";
        auto writer = std::unique_ptr<Json::StreamWriter>(builder.newStreamWriter());
        writer->write(tree, &std::cout);
        std::cout << std::endl;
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
            throw std::runtime_error("Adapter resolution failed for requested type.");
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

public:
    template<typename T>
    ObjectDef<T, Derived>* findObjectDef()
    {
        const auto id = getTypeId<T>();
        auto it = objects_.find(id);
        if (it == objects_.end()) {
            return nullptr;
        }
        return &static_cast<detail::ObjectHolder<T, Derived>*>(it->second.get())->def;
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

    std::unordered_map<TypeId, std::unique_ptr<detail::AdapterConcept<Derived>>> adapters_;
    std::unordered_map<TypeId, std::unique_ptr<detail::ObjectConcept<Derived>>> objects_;
    std::unordered_map<TypeId, std::unique_ptr<detail::EnumConcept>> enums_;
};

}  // namespace aison
