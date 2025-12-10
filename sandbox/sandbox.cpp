#include <iostream>
#include <string>
#include <vector>

#include "aison/schema.h"

enum class Mode {
    kDark,
    kLight,
};

enum class Time {
    kDay,
    kNight,
};

enum class Cmd {
    kMove,
    kLine,
};

struct Data {
    int i = 0;
    Mode m = {};
    Time t = {};
    std::vector<int> v{};

    struct Bar {
        int x = 0;
        int y = 0;
    } bar;

    struct Arr {
        Cmd cmd = {};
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
    data.add("t", &Data::t);
    data.add("v", &Data::v);
    data.on(&Data::m).eq(Mode::kDark).add("arr", &Data::arr);
    data.on(&Data::m).eq(Mode::kLight).merge(&Data::bar);

    auto& bar = schema.object<Data::Bar>("Bar");
    bar.add("x", &Data::Bar::x);
    bar.add("y", &Data::Bar::y);

    auto& mode = schema.enumString<Mode>("Mode");
    mode.add("dark", Mode::kDark);
    mode.add("light", Mode::kLight);

    auto& tm = schema.enumString<Time>("Time");
    tm.add("day", Time::kDay);
    tm.add("night", Time::kNight);

    auto& cmd = schema.enumString<Cmd>("Cmd");
    cmd.add("move", Cmd::kMove);
    cmd.add("line", Cmd::kLine);

    auto& arrN = schema.array<Data::Arr::N>("N");
    arrN.addElement(&Data::Arr::N::x);

    // Array mapping with nested object and array elements.
    auto& arr = schema.array<Data::Arr>("Arr");
    arr.merge(&Data::Arr::n);
    arr.addElement(&Data::Arr::cmd);
    arr.on(&Data::Arr::cmd).eq(Cmd::kMove).addElement(&Data::Arr::a);
    arr.on(&Data::Arr::cmd).eq(Cmd::kLine).addElement(&Data::Arr::b);

    // arr.subObject().add("nx", &Data::Arr::n, &Data::Arr::N::x);
    // arr.subArray().addElement(&Data::Arr::n);

    Data payload{};
    payload.i = 42;
    payload.m = Mode::kLight;
    payload.v = {2, 5};
    payload.bar.x = -1;
    payload.bar.y = 7;
    payload.arr.a = 1;
    payload.arr.b = 4;
    payload.arr.n.x = 9;
    payload.arr.cmd = Cmd::kLine;

    auto vs = schema.validate();
    if (!vs) {
        for (auto& err : vs.errors) {
            std::cerr << err << "\n";
        }
        return 1;
    }

    // std::shared_ptr<void> rootStorage;
    // auto root = aison::backend::makeObject(rootStorage);
    Json::Value root;
    auto bkRoot = aison::backend::Value{&root};
    auto res = vs->encodeResult(payload, bkRoot, aison::backend::defaultVTable());
    if (!res) {
        for (auto& err : res.errors) {
            std::cerr << err << "\n";
        }
        return 1;
    }

    std::cout << root.toStyledString() << "\n";

    return 0;
}
