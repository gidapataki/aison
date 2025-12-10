#include <json/json.h>

#include "aison/backends/jsoncpp.h"
#include "aison/schema.h"

struct HeavySchema : aison::SchemaBase<HeavySchema> {};

// Diverse helper types to stress template instantiations.
struct A {
    int v{};
};
struct B {
    double v{};
};
struct C {
    bool v{};
};
struct D {
    std::string v;
};
struct Leaf {
    int a{};
    double b{};
    bool c{};
    std::string d;
};
struct Nested {
    int id{};
    Leaf leaf{};
    std::vector<int> nums;
};
struct E {
    Leaf v{};
};
struct F {
    Nested v{};
};
struct G {
    std::vector<int> v;
};
struct H {
    std::vector<Leaf> v;
};
struct I {
    std::vector<Nested> v;
};
struct J {
    std::vector<std::string> v;
};

struct Big {
    A a{};
    B b{};
    C c{};
    D d{};
    E e{};
    F f{};
    G g{};
    H h{};
    I i{};
    J j{};
    Nested n0{};
    Nested n1{};
    Nested n2{};
    Nested n3{};
    Nested n4{};
    std::vector<Nested> list;
};

static HeavySchema makeSchema()
{
    HeavySchema s;

    auto& leaf = s.object<Leaf>("Leaf");
    leaf.add("a", &Leaf::a);
    leaf.add("b", &Leaf::b);
    leaf.add("c", &Leaf::c);
    leaf.add("d", &Leaf::d);

    auto& nested = s.object<Nested>("Nested");
    nested.add("id", &Nested::id);
    nested.add("leaf", &Nested::leaf);
    nested.add("nums", &Nested::nums);

    auto& nestedArr = s.array<Nested>("NestedArr");
    nestedArr.addElement(&Nested::id);
    nestedArr.addElement(&Nested::leaf);
    nestedArr.addElement(&Nested::nums);

    // Register helper wrappers.
    s.object<A>("A").add("v", &A::v);
    s.object<B>("B").add("v", &B::v);
    s.object<C>("C").add("v", &C::v);
    s.object<D>("D").add("v", &D::v);
    s.object<E>("E").add("v", &E::v);
    s.object<F>("F").add("v", &F::v);
    s.object<G>("G").add("v", &G::v);
    s.object<H>("H").add("v", &H::v);
    s.object<I>("I").add("v", &I::v);
    s.object<J>("J").add("v", &J::v);

    auto& big = s.object<Big>("Big");
    big.add("a", &Big::a);
    big.add("b", &Big::b);
    big.add("c", &Big::c);
    big.add("d", &Big::d);
    big.add("e", &Big::e);
    big.add("f", &Big::f);
    big.add("g", &Big::g);
    big.add("h", &Big::h);
    big.add("i", &Big::i);
    big.add("j", &Big::j);
    big.add("n0", &Big::n0);
    big.add("n1", &Big::n1);
    big.add("n2", &Big::n2);
    big.add("n3", &Big::n3);
    big.add("n4", &Big::n4);
    big.add("list", &Big::list);

    return s;
}

int main()
{
    auto vs = makeSchema().validate();
    if (!vs) return 1;

    Big b{};
    Json::Value out(Json::objectValue);
    auto vt = aison::jsoncpp::createBackend();
    auto res = vs->encodeResult(b, {&out}, vt);
    return res ? 0 : 1;
}
