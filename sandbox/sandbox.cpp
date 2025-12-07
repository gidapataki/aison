#include <iostream>
#include <string>
#include <vector>

#include "aison/schema.h"

enum class Mode {
    kDark,
    kLight,
};

struct Data {
    int i = 0;
    int j = 5;
    Mode m = {};
    std::vector<int> v{};

    struct Nested {
        int x = 0;
        int y = 0;
        struct Z {
            int b = 0;
        } z;
    } n{};

    struct {
        std::string a;
        int b = 0;
    } f;

    struct Arr {
        int a = 1;
        int b = 7;
        struct N {
            int x = 4;
        } n;
    } arr;
};

// Schema is the user-owned aggregator for adapters and type definitions.
struct MySchema : aison::SchemaBase<MySchema> {};

int main()
{
    MySchema schema;

    // Object mappings are registered explicitly and also install an adapter for the type.
    auto& data = schema.object<Data>("Data");
    data.add("m", &Data::m);
    data.add("n", &Data::n);
    data.add("fa", &Data::f, &decltype(Data::f)::a);
    data.add("fb", &Data::f, &decltype(Data::f)::b);
    data.add("arr", &Data::arr);
    data.add("v", &Data::v);

#if 0
    T as Variant:
        T <-> (which, V)
        which <-> string
        V mapped


    - enum-based (union too)

    struct Foo {
        enum class Type { kInt, kString } type = {};
        int i = 0;
        std::string str;
        int bar = 0;
    };


    auto& var = schema.object<Foo>();
    var.add("type", &Foo::type);
    var.add("bar", &Foo::bar);

    auto& fooInt = var.on(&Foo::type).eq(Foo::Type::kInt);
    fooInt.add("i", &Foo::i);

    auto& fooStr = var.on(&Foo::type).eq(Foo::Type::kString);
    fooStr.add("s", &Foo::str)


    - variant

    using Shape = std::variant<Circle, Shape>();

    auto& var = schema.object<Shape>();
    var.add("kind", &aison::discriminator<Shape>);
    auto& varCirc = var.on(&aison::discriminator<Shape>).eq<Circle>();
    varCirc

    - unique_ptr

    {
        shape: {
            "kind": "circle",
            ...
        }
    }

#endif

    auto& sub = data.subObject("legacy");
    sub.add("j", &Data::j);

    auto& nested = schema.object<Data::Nested>("Nested");
    nested.add("x", &Data::Nested::x);
    nested.add("y", &Data::Nested::y);

    // Enums can be mapped to strings; falls back to integer encoding when no mapping is present.
    auto& mode = schema.enumString<Mode>("Mode");
    mode.add("dark", Mode::kDark);
    mode.add("light", Mode::kLight);

    auto& arr = schema.array<Data::Arr>("Arr");
    arr.add(&Data::Arr::a);
    arr.add(&Data::Arr::n, &Data::Arr::N::x);

    //

    auto vs = schema.validate();
    if (!vs) {
        for (auto& err : vs.errors) {
            std::cerr << err << "\n";
        }
        return 1;
    }

    // data

    Data payload{};
    payload.i = 42;
    payload.m = Mode::kLight;
    payload.v = {2, 5};
    payload.n.x = -1;
    payload.n.y = 7;
    payload.n.z.b = 34;
    payload.f.a = "hey";

    auto res = vs->introspect(payload);
    if (!res) {
        for (auto& err : res.errors) {
            std::cerr << err << "\n";
        }
        return 1;
    }

    return 0;
}
