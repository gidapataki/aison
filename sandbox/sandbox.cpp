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

    struct Flat {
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
    data.add("i", &Data::i);
    data.add("m", &Data::m);
    data.add("v", &Data::v);
    // data.add("n", &Data::n);
    data.add("nx", &Data::n, &Data::Nested::x);
    data.add("ny", &Data::n, &Data::Nested::y);
    data.add("nz", &Data::n, &Data::Nested::z, &Data::Nested::Z::b);
    data.add("fa", &Data::f, &Data::Flat::a);
    data.add("fb", &Data::f, &Data::Flat::b);
    data.add("arr", &Data::arr);

    auto& sub = data.subObject("legacy").subObject("l2");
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
    arr.subObject().add("b", &Data::Arr::b).subArray("xx");
    arr.subArray();

    Data payload{};
    payload.i = 42;
    payload.m = Mode::kLight;
    payload.v = {1, 2, 3, 4};
    payload.n.x = -1;
    payload.n.y = 7;
    payload.n.z.b = 34;
    payload.f.a = "hey";

    auto vs = schema.validate();
    if (!vs) {
        for (auto& err : vs.errors) {
            std::cerr << err << "\n";
        }
        return 1;
    }

    auto res = vs->introspect(payload);
    if (!res) {
        for (auto& err : res.errors) {
            std::cerr << err << "\n";
        }
        return 1;
    }

    return 0;
}
