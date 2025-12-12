#pragma once
#include <cassert>
#include <cstdint>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

namespace lsn {

// Declarations //////////////////////////////////////////////////////////////////////////////////

enum class NodeClass {
    kVoid,
    kObject,
    kArray,
    kString,
    kStringEnum,
    kInt,
    kUInt,
    kDouble,
    kBool,
};

struct ContainerBase;
struct NodeBase;

template<typename T>
struct Type;

template<typename Schema, typename T>
struct ObjectDef;

template<typename Schema, typename T, NodeClass C>
struct NodeDef;

template<typename Schema>
struct SchemaBase;

using TypeId = std::uintptr_t;
using ObjectStorage = std::unique_ptr<ContainerBase>;
using NodeStorage = std::unique_ptr<NodeBase>;

// Definitions ///////////////////////////////////////////////////////////////////////////////////

template<typename Obj, typename Member>
decltype(auto) memberAccess(Obj&& obj, Member member)
{
    static_assert(std::is_member_object_pointer_v<Member>, "Invalid member type");
    return std::forward<Obj>(obj).*member;
}

template<typename Obj, typename Member, typename... Rest>
decltype(auto) memberAccess(Obj&& obj, Member member, Rest... rest)
{
    return memberAccess(memberAccess(std::forward<Obj>(obj), member), rest...);
}

// Type<T>

template<typename T>
struct Type {
    static TypeId id()
    {
        static int anchor = 0x71b31d;
        return reinterpret_cast<TypeId>(&anchor);
    }
};

// ObjectBase

struct ContainerBase {
    ContainerBase() = default;
    ContainerBase(const std::string& profile)
        : profile_(profile)
    {}

    virtual ~ContainerBase() = default;
    virtual bool isBound() const = 0;
    virtual void onClassify(NodeBase* parent, NodeStorage child) = 0;

    const std::string& getProfile() const { return profile_; }
    void setInvalid() { isValid_ = false; }
    bool isValid() const { return isValid_; }

protected:
    std::string profile_;
    bool isValid_ = true;
};

// NodeBase

struct NodeBase {
    virtual ~NodeBase() = default;
    void setInvalid() { isValid_ = false; }
    bool isValid() const { return isValid_; }

private:
    bool isValid_ = true;
};

// NodeDef<Schema, T, C>

template<typename Schema, typename T, NodeClass C>
struct NodeDef : NodeBase {
    NodeDef(ContainerBase& container)
        : container_(container)
    {}

    template<
        typename... Members,
        NodeClass CC = C,
        typename = std::enable_if_t<!std::is_same_v<T, void> && CC != NodeClass::kVoid>>
    NodeDef& bind(Members... members)
    {
        static_assert(sizeof...(Members) >= 1, "Must provide at least one member pointer.");
        static_assert(
            (std::is_member_object_pointer_v<Members> && ...), "Only data members are supported.");

        using Leaf = std::decay_t<decltype(memberAccess(std::declval<T&>(), members...))>;

        if constexpr (C == NodeClass::kObject) {
        } else if constexpr (C == NodeClass::kArray) {
        } else if constexpr (C == NodeClass::kString) {
            static_assert(std::is_same_v<Leaf, std::string>, "Expected std::string");
        } else if constexpr (C == NodeClass::kStringEnum) {
            static_assert(std::is_enum_v<Leaf>, "Expected enum");
        } else if constexpr (C == NodeClass::kInt) {
            static_assert(
                std::is_integral_v<Leaf> && std::is_signed_v<Leaf>, "Expected signed integral");
        } else if constexpr (C == NodeClass::kUInt) {
            static_assert(
                std::is_integral_v<Leaf> && std::is_unsigned_v<Leaf> && !std::is_same_v<Leaf, bool>,
                "Expected unsigned integral");
        } else if constexpr (C == NodeClass::kDouble) {
            static_assert(std::is_floating_point_v<Leaf>, "Expected floating point");
        } else if constexpr (C == NodeClass::kBool) {
            static_assert(std::is_same_v<Leaf, bool>, "Expected bool");
        } else {
            static_assert(std::is_same_v<Leaf, void>, "Unknown node class");
        }

        // TODO
        return *this;
    }

    template<NodeClass CC = C, typename = std::enable_if_t<CC == NodeClass::kVoid>>
    auto& asObject(const std::string& profile)
    {
        return classify<NodeClass::kObject>();
    }

    template<NodeClass CC = C, typename = std::enable_if_t<CC == NodeClass::kVoid>>
    auto& asArray(const std::string& profile)
    {
        return classify<NodeClass::kArray>();
    }

    template<NodeClass CC = C, typename = std::enable_if_t<CC == NodeClass::kVoid>>
    auto& asString()
    {
        return classify<NodeClass::kString>();
    }

    template<NodeClass CC = C, typename = std::enable_if_t<CC == NodeClass::kVoid>>
    auto& asStringEnum(const std::string& profile)
    {
        return classify<NodeClass::kStringEnum>();
    }

    template<NodeClass CC = C, typename = std::enable_if_t<CC == NodeClass::kVoid>>
    auto& asInt()
    {
        return classify<NodeClass::kInt>();
    }

    template<NodeClass CC = C, typename = std::enable_if_t<CC == NodeClass::kVoid>>
    auto& asUInt()
    {
        return classify<NodeClass::kUInt>();
    }

    template<NodeClass CC = C, typename = std::enable_if_t<CC == NodeClass::kVoid>>
    auto& asDouble()
    {
        return classify<NodeClass::kDouble>();
    }

    template<NodeClass CC = C, typename = std::enable_if_t<CC == NodeClass::kVoid>>
    auto& asBool()
    {
        return classify<NodeClass::kBool>();
    }

private:
    template<NodeClass Cls>
    auto& classify()
    {
        auto* node = new NodeDef<Schema, T, Cls>(container_);
        auto storage = NodeStorage{node};
        container_.onClassify(this, std::move(storage));
        return *node;
    }

    ContainerBase& container_;
};

// ObjectDef<Schema, T>

template<typename Schema, typename T>
struct ObjectDef : ContainerBase {
    ObjectDef(Schema& schema, const std::string& profile)
        : ContainerBase(profile)
        , schema_(schema)
    {}

    virtual bool isBound() const override { return !std::is_same_v<T, void>; }

    operator bool() const { return isValid(); }

    template<
        typename U,
        typename = std::enable_if_t<std::is_same_v<T, void> && !std::is_same_v<U, void>>>
    ObjectDef<Schema, U>& bind()
    {
        auto* obj = new ObjectDef<Schema, U>(schema_, getProfile());
        auto storage = ObjectStorage{obj};
        schema_.onBind(this, std::move(storage));
        return *obj;
    }

    NodeDef<Schema, T, NodeClass::kVoid>& key(const std::string& name)
    {
        auto* node = new NodeDef<Schema, T, NodeClass::kVoid>(*this);
        auto storage = NodeStorage{node};
        nodes_.push_back(std::move(storage));
        if (!name.empty() && isNameAvailable(name)) {
            nodesByKey_.emplace(name, node);
            keysByNode_.emplace(node, name);
        } else {
            node->setInvalid();
        }
        return *node;
    }

protected:
    virtual void onClassify(NodeBase* parent, NodeStorage child) override
    {
        assert(parent != nullptr);
        assert(child.get() != nullptr);

        auto* node = child.get();
        auto it = keysByNode_.find(parent);
        if (parent->isValid() && it != keysByNode_.end()) {
            auto key = it->second;
            keysByNode_.erase(parent);
            keysByNode_[node] = key;
            nodesByKey_[key] = node;
        } else {
            node->setInvalid();
        }
        nodes_.push_back(std::move(child));
    }

private:
    bool isNameAvailable(const std::string& name) const
    {
        return nodesByKey_.find(name) == nodesByKey_.end();
    }

    Schema& schema_;

    // Note: these only contain valid nodes only, and
    // classified nodes replace their unclassified counterpart
    std::unordered_map<std::string, void*> nodesByKey_;
    std::unordered_map<void*, std::string> keysByNode_;

    // Note: this contains all valid/invalid nodes
    std::vector<NodeStorage> nodes_;
};

// SchemaBase<T>

template<typename Schema>
struct SchemaBase {
    ObjectDef<Schema, void>& object(const std::string& profile)
    {
        auto* obj = new ObjectDef<Schema, void>(schema(), profile);
        auto storage = ObjectStorage{obj};

        objects_.push_back(std::move(storage));
        if (!profile.empty() && isProfileAvailable(profile)) {
            objectsByProfile_.emplace(profile, obj);
            profilesByObject_.emplace(obj, profile);
        } else {
            obj->setInvalid();
        }
        return *obj;
    }

    void onBind(ContainerBase* parent, ObjectStorage child)
    {
        assert(parent != nullptr);
        assert(child.get() != nullptr);

        auto* obj = child.get();
        auto it = profilesByObject_.find(parent);
        if (parent->isValid() && it != profilesByObject_.end()) {
            auto profile = it->second;
            profilesByObject_.erase(parent);
            profilesByObject_[obj] = profile;
            objectsByProfile_[profile] = obj;
        } else {
            obj->setInvalid();
        }
        objects_.push_back(std::move(child));
    }

private:
    friend Schema;
    SchemaBase() = default;

    Schema& schema() { return static_cast<Schema&>(*this); }

    bool isProfileAvailable(const std::string& profile) const
    {
        return objectsByProfile_.find(profile) == objectsByProfile_.end();
    }

    // Note: these only contain valid objects only, and
    // bound objects replace their unbound counterpart
    std::unordered_map<std::string, void*> objectsByProfile_;
    std::unordered_map<void*, std::string> profilesByObject_;

    // Note: this contains all valid/invalid objects
    std::vector<ObjectStorage> objects_;
};

// Default schema

struct Schema : SchemaBase<Schema> {};

}  // namespace lsn
