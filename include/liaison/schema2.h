#pragma once
#include <cstdint>
#include <string>
#include <type_traits>
#include <unordered_map>

namespace lsn {

using TypeId = std::uintptr_t;

template<typename T>
struct Type {
    static TypeId id()
    {
        static int anchor = 0x71b31d;
        return reinterpret_cast<TypeId>(&anchor);
    }
};

struct ObjectBase {
    ObjectBase() = default;
    ObjectBase(const std::string& name)
        : name_(name)
    {}

    virtual ~ObjectBase() = default;
    virtual bool isValid() const = 0;
    const std::string& getName() const { return name_; }

protected:
    std::string name_;
};

template<typename Schema, typename T>
struct ObjectDef : ObjectBase {
    ObjectDef() = default;
    ObjectDef(Schema& schema, const std::string& name)
        : ObjectBase(name)
        , schema_(&schema)
    {}

    virtual bool isValid() const override { return schema_ != nullptr; }

private:
    Schema* schema_ = nullptr;
};

template<typename Schema>
struct SchemaBase {
    ObjectDef<Schema, void>& object(const std::string& name)
    {
        if (!name.empty() && objects_.find(name) == objects_.end()) {
            auto* obj = new ObjectDef<Schema, void>(schema(), name);
            objects_.emplace(name, obj);
            return *obj;
        }

        return getDefaultObject();
    }

private:
    friend Schema;
    SchemaBase() = default;

    Schema& schema() { return static_cast<Schema&>(*this); }

    ObjectDef<Schema, void>& getDefaultObject()
    {
        if (!defaultObject_) {
            defaultObject_ = std::unique_ptr<ObjectBase>(new ObjectDef<Schema, void>());
        }

        return *static_cast<ObjectDef<Schema, void>*>(defaultObject_.get());
    }

    std::unordered_map<std::string, std::unique_ptr<ObjectBase>> objects_;
    std::unique_ptr<ObjectBase> defaultObject_;
};

struct Schema : SchemaBase<Schema> {};

}  // namespace lsn