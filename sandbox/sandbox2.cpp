#include <liaison/schema2.h>

#include <iostream>

enum class Mode {
    kDark,
    kLight,
};

struct Data {
    int x = 0;
    Mode m1 = {};
    Mode m2 = {};
};

int main()
{
    auto s = lsn::Schema();
    {
        auto& def = s.object("Data").bind<Data>();

        // auto& def = s.object("Data").bind<Data>();
        // def.key("x").asNumber().bind(&Data::x);
        // def.key("m1").asEnum("Mode").bind(&Data::m1;
        // def.key("m2").asEnum("Mode2").bind(&Data::m2);
    }

    return 0;
}
