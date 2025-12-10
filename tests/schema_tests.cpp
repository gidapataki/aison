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

    std::shared_ptr<void> encodedStorage;
    auto encodedValue = aison::backend::makeObject(encodedStorage);
    auto encoded = vs->encodeResult(f, encodedValue, aison::backend::defaultVTable());
    REQUIRE(encoded);
    CHECK(aison::backend::asInt(aison::backend::member(encodedValue, "x")) == 1);
    CHECK(aison::backend::asInt(aison::backend::member(encodedValue, "y")) == 2);
    CHECK(aison::backend::asInt(aison::backend::member(encodedValue, "z")) == 3);

    Foo roundtrip{};
    auto decoded = vs->decodeResult(
        aison::backend::view(encodedValue), roundtrip, aison::backend::defaultVTable());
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

    std::shared_ptr<void> encodedStorage;
    auto encodedValue = aison::backend::makeObject(encodedStorage);
    auto encoded = vs->encodeResult(f, encodedValue, aison::backend::defaultVTable());
    REQUIRE(encoded);
    REQUIRE(aison::backend::isArray(encodedValue));
    REQUIRE(aison::backend::size(encodedValue) == 3);
    CHECK(aison::backend::asInt(aison::backend::element(encodedValue, 0)) == 1);
    CHECK(aison::backend::asInt(aison::backend::element(encodedValue, 1)) == 2);
    CHECK(aison::backend::asInt(aison::backend::element(encodedValue, 2)) == 3);

    Foo roundtrip{};
    auto decoded = vs->decodeResult(
        aison::backend::view(encodedValue), roundtrip, aison::backend::defaultVTable());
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
    std::shared_ptr<void> nodeStorage;
    auto node = aison::backend::makeObject(nodeStorage);
    auto member = aison::backend::emplaceMember(node, "c");
    aison::backend::assignString(member, "green");

    auto result = vs->decodeResult(aison::backend::view(node), h, aison::backend::defaultVTable());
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
    std::shared_ptr<void> encStorage;
    auto encValue = aison::backend::makeObject(encStorage);
    auto enc = vs->encodeResult(f, encValue, aison::backend::defaultVTable());
    REQUIRE(enc);
    CHECK(aison::backend::asInt(aison::backend::member(encValue, "i")) == 7);
    CHECK(aison::backend::isMember(encValue, "kind"));
    CHECK_FALSE(aison::backend::isMember(encValue, "s"));

    Foo round{};
    auto dec =
        vs->decodeResult(aison::backend::view(encValue), round, aison::backend::defaultVTable());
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

    std::shared_ptr<void> nodeStorage;
    auto node = aison::backend::makeObject(nodeStorage);
    aison::backend::assignInt(aison::backend::emplaceMember(node, "kind"), static_cast<int>(Kind::kStr));  // unmapped branch
    aison::backend::assignInt(aison::backend::emplaceMember(node, "i"), 3);

    Foo out{};
    auto res = vs->decodeResult(
        aison::backend::view(node), out, aison::backend::defaultVTable(), "foo");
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
    std::shared_ptr<void> encStorage;
    auto encValue = aison::backend::makeObject(encStorage);
    auto enc = vs->encodeResult(in, encValue, aison::backend::defaultVTable());
    REQUIRE(enc);
    REQUIRE(aison::backend::isArray(encValue));
    CHECK(aison::backend::size(encValue) == 2);
    CHECK(aison::backend::asInt(aison::backend::element(encValue, 1)) == 11);

    Foo round{};
    auto dec =
        vs->decodeResult(aison::backend::view(encValue), round, aison::backend::defaultVTable());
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
