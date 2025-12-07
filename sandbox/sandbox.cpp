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
    Mode m = {};
    std::vector<int> v{};

    struct Bar {
        int x = 0;
        int y = 0;
    } bar{};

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
    data.add("arr", &Data::arr);
    data.merge(&Data::bar);  // merge Bar mapping into Data's top-level keys

    auto& bar = schema.object<Data::Bar>("Bar");
    bar.add("x", &Data::Bar::x);
    bar.add("y", &Data::Bar::y);

    // Enums can be mapped to strings; falls back to integer encoding when no mapping is present.
    auto& mode = schema.enumString<Mode>("Mode");
    mode.add("dark", Mode::kDark);
    mode.add("light", Mode::kLight);

    auto& arrN = schema.array<Data::Arr::N>("N");
    arrN.addElement(&Data::Arr::N::x);

    // Array mapping with nested object and array elements.
    auto& arr = schema.array<Data::Arr>("Arr");
    arr.merge(&Data::Arr::n);
    arr.addElement(&Data::Arr::a);
    arr.addElement(&Data::Arr::b);

    // arr.subObject().add("nx", &Data::Arr::n, &Data::Arr::N::x);
    // arr.subArray().addElement(&Data::Arr::n, &Data::Arr::N::x);

    Data payload{};
    payload.i = 42;
    payload.m = Mode::kLight;
    payload.v = {2, 5};
    payload.bar.x = -1;
    payload.bar.y = 7;
    payload.arr.a = 1;
    payload.arr.b = 4;
    payload.arr.n.x = 9;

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
