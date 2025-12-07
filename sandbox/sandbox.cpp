#include <cstdint>
#include <unordered_map>
#include <vector>

namespace aison {

using TypeId = std::uintptr_t;

template<typename T>
TypeId getTypeId()
{
    static int id = 0x71be1d;
    return reinterpret_cast<TypeId>(&id);
}

template<typename T>
struct ObjectDef {
    template<typename... Ts>
    void add(const char* name, Ts...)
    {}
};

template<typename T>
struct EnumDef {
    using EnumType = T;

    void add(const char* name, EnumType value) {}
};

struct TypeInfo {
    // todo info about type definitions
};

struct Schema {
    template<typename T>
    auto& object()
    {
        auto* ptr = new ObjectDef<T>();
        // todo register this type
        return *ptr;
    }

    template<typename T>
    auto& enumString()
    {
        auto* ptr = new EnumDef<T>{};
        // todo register this type
        return *ptr;
    }

    template<typename T>
    void introspect(const T& obj)
    {
        // TODO print object tree
    }

private:
    std::unordered_map<TypeId, TypeInfo> defs_;
};

}  // namespace aison

enum class Mode {
    kDark,
    kLight,
};

struct Data {
    int i;
    Mode m;
    std::vector<int> v;

    struct Nested {
        int x;
        int y;
    } n;
};

//

struct MySchema : aison::Schema {};

int main()
{
    auto s = MySchema();
    auto& data = s.object<Data>();

    data.add("i", &Data::i);
    data.add("n", &Data::n);
    data.add("nx", &Data::n, &Data::Nested::x);
    data.add("m", &Data::m);
    data.add("v", &Data::v);

    auto& mode = s.enumString<Mode>();
    mode.add("dark", Mode::kDark);
    mode.add("light", Mode::kLight);

    auto& nested = s.object<Data::Nested>();
    nested.add("x", &Data::Nested::x);
    nested.add("y", &Data::Nested::y);

    return 0;
}