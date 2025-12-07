#include <iostream>
#include <string>
#include <vector>

#include "aison/schema.h"

enum class Mode {
    kDark,
    kLight,
};

struct Data {
    int i{};
    int j = 5;
    Mode m{};
    std::vector<int> v{};

    struct Nested {
        int x{};
        int y{};
    } n{};

    struct Flat {
        std::string a;
        int b;
    } f{};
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
    data.add("n", &Data::n);
    data.add("nx", &Data::n, &Data::Nested::x);
    data.add("fa", &Data::f, &Data::Flat::a);
    data.add("fb", &Data::f, &Data::Flat::b);

    auto& sub = data.subObject("legacy");
    sub.add("j", &Data::j);

    auto& nested = schema.object<Data::Nested>("Nested");
    nested.add("x", &Data::Nested::x);
    nested.add("y", &Data::Nested::y);

    // Enums can be mapped to strings; falls back to integer encoding when no mapping is present.
    auto& mode = schema.enumStrings<Mode>("Mode");
    mode.add("dark", Mode::kDark);
    mode.add("light", Mode::kLight);

    Data payload{};
    payload.i = 42;
    payload.m = Mode::kLight;
    payload.v = {1, 2, 3, 4};
    payload.n.x = -1;
    payload.n.y = 7;
    payload.f.a = "hey";

    auto vs = schema.validate();

    if (!vs) {
        for (auto& err : vs.errors) {
            std::cerr << err << "\n";
        }
    } else {
        vs->introspect(payload);
    }

    return 0;
}
