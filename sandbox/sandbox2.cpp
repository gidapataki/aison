#include <liaison/schema.h>

#include <iostream>

enum class Mode {
    kDark,
    kLight,
};

struct Data {
    struct {
        int x = 0;
    } legacy;
    Mode m1 = {};
    Mode m2 = {};
};

struct Foo {
    int y = 0;
};

int main()
{
    auto s = lsn::Schema();

    // auto& e = s.stringEnum("Mode").bind<Mode>();
    // e.value("dark").bind(Mode::kDark);
    // e.value("light").bind(Mode::kLight);

    if (auto& def = s.object("Data").bind<Data>()) {
        def.key("x").asInt().bind(&Data::legacy, &decltype(Data::legacy)::x);
        def.key("m").asStringEnum("Mode").bind(&Data::m1);

        // auto& def = s.object("Data").bind<Data>();
        // def.key("x").asNumber().bind(&Data::x);
        // def.key("m1").asEnum("Mode").bind(&Data::m1;
        // def.key("m2").asEnum("Mode2").bind(&Data::m2);
    }

    return 0;
}
