#pragma once
#include <cstdint>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <vector>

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
    virtual bool isBound() const = 0;

    const std::string& getName() const { return name_; }
    void setInvalid() { isValid_ = false; }
    bool isValid() const { return isValid_; }

protected:
    std::string name_;
    bool isValid_ = true;
};

using ObjectStorage = std::unique_ptr<ObjectBase>;

template<typename Schema, typename T>
struct ObjectDef : ObjectBase {
    ObjectDef(Schema& schema, const std::string& name)
        : ObjectBase(name)
        , schema_(&schema)
    {}

    virtual bool isBound() const override { return !std::is_same_v<T, void>; }

    template<
        typename U,
        typename = std::enable_if_t<std::is_same_v<T, void> && !std::is_same_v<U, void>>>
    ObjectDef<Schema, U>& bind()
    {
        auto* obj = new ObjectDef<Schema, U>(*schema_, getName());
        ObjectStorage storage{obj};
        schema_->onBind(this, std::move(storage));
        return *obj;
    }

private:
    Schema* schema_ = nullptr;
};

template<typename Schema>
struct SchemaBase {
    ObjectDef<Schema, void>& object(const std::string& name)
    {
        auto* obj = new ObjectDef<Schema, void>(schema(), name);
        ObjectStorage storage{obj};

        objects_.push_back(std::move(storage));
        if (!name.empty() && isNameAvailable(name)) {
            objectByName_.emplace(name, obj);
        } else {
            obj->setInvalid();
        }
        return *obj;
    }

    void onBind(ObjectBase* parent, ObjectStorage storage)
    {
        auto* obj = storage.get();
        if (parent->isValid()) {
            objectByName_[parent->getName()] = obj;
        } else {
            obj->setInvalid();
        }
        objects_.push_back(std::move(storage));
    }

private:
    friend Schema;
    SchemaBase() = default;

    Schema& schema() { return static_cast<Schema&>(*this); }
    bool isNameAvailable(const std::string& name) const
    {
        return objectByName_.find(name) == objectByName_.end();
    }

    std::unordered_map<std::string, ObjectBase*> objectByName_;
    std::vector<ObjectStorage> objects_;
};

struct Schema : SchemaBase<Schema> {};

}  // namespace lsn
