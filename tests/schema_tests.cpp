#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"

#include "aison/schema.h"

struct TestSchema : aison::SchemaBase<TestSchema> {};

TEST_CASE("object merge encodes and decodes at top level")
{
    struct Bar {
        int x = 0;
        int y = 0;
    };
    struct Foo {
        int z = 0;
        Bar bar{};
    };

    TestSchema schema;
    auto& bar = schema.object<Bar>("Bar");
    bar.add("x", &Bar::x);
    bar.add("y", &Bar::y);

    auto& foo = schema.object<Foo>("Foo");
    foo.merge(&Foo::bar);
    foo.add("z", &Foo::z);

    auto vs = schema.validate();
    REQUIRE(vs);

    Foo f{};
    f.z = 3;
    f.bar = Bar{1, 2};

    auto encoded = vs->encodeResult(f);
    REQUIRE(encoded);
    CHECK(encoded.value["x"].asInt() == 1);
    CHECK(encoded.value["y"].asInt() == 2);
    CHECK(encoded.value["z"].asInt() == 3);

    Foo roundtrip{};
    auto decoded = vs->decodeResult(encoded.value, roundtrip);
    CHECK(decoded);
    CHECK(roundtrip.z == 3);
    CHECK(roundtrip.bar.x == 1);
    CHECK(roundtrip.bar.y == 2);
}

TEST_CASE("object validation catches duplicate keys and flatten conflicts")
{
    SUBCASE("duplicate key in same object")
    {
        struct Dup {
            int a = 0;
            int b = 0;
        };
        TestSchema schema;
        auto& def = schema.object<Dup>("Dup");
        def.add("a", &Dup::a);
        def.add("a", &Dup::b);  // duplicate key

        auto vs = schema.validate();
        CHECK_FALSE(vs);
        CHECK_FALSE(vs.errors.empty());
    }

    SUBCASE("flatten conflict between direct and nested mapping")
    {
        struct Inner {
            int x = 0;
        };
        struct Outer {
            Inner in{};
        };
        TestSchema schema;
        auto& inner = schema.object<Inner>("Inner");
        inner.add("x", &Inner::x);

        auto& outer = schema.object<Outer>("Outer");
        outer.add("in", &Outer::in);  // flatten Inner via adapter
        outer.subObject("nested").add("x", &Outer::in, &Inner::x);  // nested mapping conflicts

        auto vs = schema.validate();
        CHECK_FALSE(vs);
        CHECK_FALSE(vs.errors.empty());
    }
}

TEST_CASE("array merges compose positional slots")
{
    struct Bar {
        int x = 0;
        int y = 0;
    };
    struct Foo {
        int z = 0;
        Bar bar{};
    };

    TestSchema schema;
    auto& barArr = schema.array<Bar>("BarArr");
    barArr.addElement(&Bar::x);
    barArr.addElement(&Bar::y);

    auto& fooArr = schema.array<Foo>("FooArr");
    fooArr.merge(&Foo::bar);
    fooArr.addElement(&Foo::z);

    auto vs = schema.validate();
    REQUIRE(vs);

    Foo f{};
    f.z = 3;
    f.bar = Bar{1, 2};

    auto encoded = vs->encodeResult(f);
    REQUIRE(encoded);
    REQUIRE(encoded.value.isArray());
    REQUIRE(encoded.value.size() == 3);
    CHECK(encoded.value[0].asInt() == 1);
    CHECK(encoded.value[1].asInt() == 2);
    CHECK(encoded.value[2].asInt() == 3);

    Foo roundtrip{};
    auto decoded = vs->decodeResult(encoded.value, roundtrip);
    CHECK(decoded);
    CHECK(roundtrip.bar.x == 1);
    CHECK(roundtrip.bar.y == 2);
    CHECK(roundtrip.z == 3);
}

TEST_CASE("array validation catches overlapping merge")
{
    struct Bar {
        int x = 0;
        int y = 0;
    };
    struct Foo {
        int z = 0;
        Bar bar{};
    };

    TestSchema schema;
    auto& barArr = schema.array<Bar>("BarArr");
    barArr.addElement(&Bar::x);
    barArr.addElement(&Bar::y);

    auto& fooArr = schema.array<Foo>("FooArr");
    fooArr.merge(&Foo::bar);
    // Duplicate mapping of bar.x should be reported
    fooArr.addElement(&Foo::bar, &Bar::x);

    auto vs = schema.validate();
    CHECK_FALSE(vs);
    CHECK_FALSE(vs.errors.empty());
}

TEST_CASE("unknown enum values report decode errors")
{
    enum class Color { kRed, kBlue };
    struct Holder {
        Color c = Color::kRed;
    };

    TestSchema schema;
    auto& colors = schema.enumString<Color>("Color");
    colors.add("red", Color::kRed);

    auto& holder = schema.object<Holder>("Holder");
    holder.add("c", &Holder::c);

    auto vs = schema.validate();
    REQUIRE(vs);

    Holder h{};
    Json::Value node(Json::objectValue);
    node["c"] = "green";

    auto result = vs->decodeResult(node, h);
    CHECK_FALSE(result);
    CHECK_FALSE(result.errors.empty());
    CHECK(!result.errors[0].empty());
}

TEST_CASE("validate fails when adapter for nested type is missing")
{
    struct Unmapped {
        int val = 0;
    };
    struct Wrapper {
        Unmapped u{};
    };

    TestSchema schema;
    auto& wrapper = schema.object<Wrapper>("Wrapper");
    wrapper.add("u", &Wrapper::u);  // Unmapped has no object mapping or adapter

    auto vs = schema.validate();
    CHECK_FALSE(vs);
    CHECK_FALSE(vs.errors.empty());
}
