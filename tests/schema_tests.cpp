#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "aison/backends/jsoncpp.h"
#include "aison/schema.h"
#include "doctest/doctest.h"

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

    Json::Value encodedValue(Json::objectValue);
    auto encoded = vs->encodeResult(f, {&encodedValue}, aison::jsoncpp::createBackend());
    REQUIRE(encoded);
    CHECK(encodedValue["x"].asInt() == 1);
    CHECK(encodedValue["y"].asInt() == 2);
    CHECK(encodedValue["z"].asInt() == 3);

    Foo roundtrip{};
    auto decoded = vs->decodeResult({&encodedValue}, roundtrip, aison::jsoncpp::createBackend());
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
        outer.add("in", &Outer::in);                                // flatten Inner via adapter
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

    Json::Value encodedValue(Json::arrayValue);
    auto encoded = vs->encodeResult(f, {&encodedValue}, aison::jsoncpp::createBackend());
    REQUIRE(encoded);
    REQUIRE(encodedValue.isArray());
    REQUIRE(encodedValue.size() == 3);
    CHECK(encodedValue[0].asInt() == 1);
    CHECK(encodedValue[1].asInt() == 2);
    CHECK(encodedValue[2].asInt() == 3);

    Foo roundtrip{};
    auto decoded = vs->decodeResult({&encodedValue}, roundtrip, aison::jsoncpp::createBackend());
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

    auto result = vs->decodeResult({&node}, h, aison::jsoncpp::createBackend());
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

TEST_CASE("enum-based conditional mapping encodes/decodes branches")
{
    enum class Kind { kInt, kStr };
    struct Foo {
        Kind kind{};
        int i = 0;
        std::string s;
    };

    TestSchema schema;
    auto& foo = schema.object<Foo>("Foo");
    foo.add("kind", &Foo::kind);
    foo.on(&Foo::kind).eq(Kind::kInt).add("i", &Foo::i);
    foo.eq(Kind::kStr).add("s", &Foo::s);

    auto vs = schema.validate();
    REQUIRE(vs);

    Foo f{};
    f.kind = Kind::kInt;
    f.i = 7;
    Json::Value encValue(Json::objectValue);
    auto enc = vs->encodeResult(f, {&encValue}, aison::jsoncpp::createBackend());
    REQUIRE(enc);
    CHECK(encValue["i"].asInt() == 7);
    CHECK(encValue.isMember("kind"));
    CHECK_FALSE(encValue.isMember("s"));

    Foo round{};
    auto dec = vs->decodeResult({&encValue}, round, aison::jsoncpp::createBackend());
    CHECK(dec);
    CHECK(round.kind == Kind::kInt);
    CHECK(round.i == 7);
}

TEST_CASE("enum conditional rejects unknown branch at decode")
{
    enum class Kind { kInt, kStr };
    struct Foo {
        Kind kind{};
        int i = 0;
    };

    TestSchema schema;
    auto& foo = schema.object<Foo>("Foo");
    foo.add("kind", &Foo::kind);
    foo.on(&Foo::kind).eq(Kind::kInt).add("i", &Foo::i);  // no branch for kStr

    auto vs = schema.validate();
    REQUIRE(vs);

    Json::Value node(Json::objectValue);
    node["kind"] = static_cast<int>(Kind::kStr);  // unmapped branch
    node["i"] = 3;

    Foo out{};
    auto res = vs->decodeResult({&node}, out, aison::jsoncpp::createBackend());
    CHECK_FALSE(res);
    CHECK_FALSE(res.errors.empty());
}

TEST_CASE("multiple conditionals at same object level are rejected during validation")
{
    enum class Kind { kA, kB };
    struct Inner {
        Kind kind{};
        int a = 0;
    };
    struct Outer {
        Kind kind{};
        Inner inner{};
    };

    TestSchema schema;
    auto& inner = schema.object<Inner>("Inner");
    inner.add("kind", &Inner::kind);
    inner.on(&Inner::kind).eq(Kind::kA).add("a", &Inner::a);

    auto& outer = schema.object<Outer>("Outer");
    outer.add("kind", &Outer::kind);
    outer.on(&Outer::kind).eq(Kind::kB);  // outer has its own conditional
    outer.merge(&Outer::inner);           // merge brings another conditional -> error

    auto vs = schema.validate();
    CHECK_FALSE(vs);
    CHECK_FALSE(vs.errors.empty());
}

TEST_CASE("array enum conditional encodes and decodes branches")
{
    enum class Kind { kA, kB };
    struct Foo {
        Kind kind{};
        int a = 0;
        int b = 0;
    };

    TestSchema schema;
    auto& foo = schema.array<Foo>("FooArr");
    foo.addElement(&Foo::kind);
    foo.on(&Foo::kind).eq(Kind::kA).addElement(&Foo::a);
    foo.eq(Kind::kB).addElement(&Foo::b);

    auto vs = schema.validate();
    REQUIRE(vs);

    Foo in{};
    in.kind = Kind::kA;
    in.a = 11;
    Json::Value encValue(Json::arrayValue);
    auto enc = vs->encodeResult(in, {&encValue}, aison::jsoncpp::createBackend());
    REQUIRE(enc);
    REQUIRE(encValue.isArray());
    CHECK(encValue.size() == 2);
    CHECK(encValue[1].asInt() == 11);

    Foo round{};
    auto dec = vs->decodeResult({&encValue}, round, aison::jsoncpp::createBackend());
    CHECK(dec);
    CHECK(round.kind == Kind::kA);
    CHECK(round.a == 11);
}

TEST_CASE("array conditional requires discriminator mapping")
{
    enum class Kind { kA, kB };
    struct Foo {
        Kind kind{};
        int a = 0;
    };

    TestSchema schema;
    auto& foo = schema.array<Foo>("FooArr");
    foo.on(&Foo::kind).eq(Kind::kA).addElement(&Foo::a);  // discriminator never mapped

    auto vs = schema.validate();
    CHECK_FALSE(vs);
    CHECK_FALSE(vs.errors.empty());
}
