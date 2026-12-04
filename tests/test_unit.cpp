#include "TestFramework.hpp"
#include "Unit.hpp"
#include "StyleAttr.hpp"

using namespace ZenitUI;

TEST(Unit, default_is_auto)
{
    Value v;
    CHECK(v.isAuto());
    CHECK(v.termCount() == 0);
    CHECK_NEAR(v.resolveH(100, 100, {1280.0f, 720.0f}), 0.0f, 1e-6);
}

TEST(Unit, px_is_simple)
{
    Value v = Px(10.0f);
    CHECK(!v.isAuto());
    CHECK(v.isSimple());
    CHECK(v.termCount() == 1);
    CHECK(v.termAt(0).unit == Unit::Pixel);
    CHECK_NEAR(v.termAt(0).coeff, 10.0f, 1e-6);
}

TEST(Unit, resolve_px)
{
    Value v = Px(42.0f);
    CHECK_NEAR(v.resolveH(200, 100, {1280.0f, 720.0f}), 42.0f, 1e-6);
    CHECK_NEAR(v.resolveV(200, 100, {1280.0f, 720.0f}), 42.0f, 1e-6);
}

TEST(Unit, resolve_percent_is_axis_dependent)
{
    Value v = Percent(50.0f);
    CHECK_NEAR(v.resolveH(200, 100, {1280.0f, 720.0f}), 100.0f, 1e-6);
    CHECK_NEAR(v.resolveV(200, 100, {1280.0f, 720.0f}), 50.0f, 1e-6);
}

TEST(Unit, resolve_pw_always_width)
{
    Value v = PW(25.0f);
    CHECK_NEAR(v.resolveH(200, 100, {1280.0f, 720.0f}), 50.0f, 1e-6);
    CHECK_NEAR(v.resolveV(200, 100, {1280.0f, 720.0f}), 50.0f, 1e-6);
}

TEST(Unit, resolve_ph_always_height)
{
    Value v = PH(25.0f);
    CHECK_NEAR(v.resolveH(200, 100, {1280.0f, 720.0f}), 25.0f, 1e-6);
    CHECK_NEAR(v.resolveV(200, 100, {1280.0f, 720.0f}), 25.0f, 1e-6);
}

TEST(Unit, resolve_vw_against_viewport)
{
    Value v = VW(50.0f);
    CHECK_NEAR(v.resolveH(100, 100, {1920.0f, 1080.0f}), 960.0f, 1e-4);
    CHECK_NEAR(v.resolveV(100, 100, {1920.0f, 1080.0f}), 960.0f, 1e-4);
}

TEST(Unit, resolve_vh_against_viewport)
{
    Value v = VH(10.0f);
    CHECK_NEAR(v.resolveH(100, 100, {1920.0f, 1080.0f}), 108.0f, 1e-4);
    CHECK_NEAR(v.resolveV(100, 100, {1920.0f, 1080.0f}), 108.0f, 1e-4);
}

TEST(Unit, resolveSelf_percent_uses_self)
{
    Value v = Percent(50.0f);
    CHECK_NEAR(v.resolveSelfH(200.0f, 100.0f, {1280.0f, 720.0f}), 100.0f, 1e-6);
    CHECK_NEAR(v.resolveSelfV(200.0f, 100.0f, {1280.0f, 720.0f}), 50.0f, 1e-6);
}

TEST(Unit, add_same_unit_collapses)
{
    Value c = Px(10.0f) + Px(5.0f);
    CHECK(c.termCount() == 1);
    CHECK_NEAR(c.termAt(0).coeff, 15.0f, 1e-6);
}

TEST(Unit, add_mixed_units_keeps_both_terms)
{
    Value c = Px(10.0f) + Percent(50.0f);
    CHECK(c.termCount() == 2);
    CHECK_NEAR(c.resolveH(200, 100, {1280.0f, 720.0f}), 110.0f, 1e-6);
}

TEST(Unit, sub_two_units)
{
    Value c = PW(100.0f) - PH(80.0f);
    CHECK_NEAR(c.resolveH(100, 50, {1280.0f, 720.0f}), 60.0f, 1e-4);
}

TEST(Unit, negate)
{
    Value v = Px(10.0f);
    Value n = -v;
    CHECK(n.termCount() == 1);
    CHECK_NEAR(n.termAt(0).coeff, -10.0f, 1e-6);
}

TEST(Unit, mul_by_scalar)
{
    Value v = Percent(50.0f) * 2.0f;
    CHECK_NEAR(v.resolveH(100, 100, {1280.0f, 720.0f}), 100.0f, 1e-6);
}

TEST(Unit, div_by_scalar)
{
    Value v = Px(10.0f) / 2.0f;
    CHECK_NEAR(v.resolveH(0, 0, {1280.0f, 720.0f}), 5.0f, 1e-6);
}

TEST(Unit, normalize_combines_same_units)
{
    Value sum = Px(10.0f) + Px(5.0f) + Px(3.0f);
    CHECK(sum.termCount() == 1);
    CHECK_NEAR(sum.termAt(0).coeff, 18.0f, 1e-6);
}

TEST(Unit, eq_simple)
{
    CHECK(Px(10.0f) == Px(10.0f));
    CHECK(Px(10.0f) != Px(11.0f));
}

TEST(Unit, eq_after_normalize)
{
    Value a = Px(5.0f) + Px(5.0f);
    Value b = Px(10.0f);
    CHECK(a == b);
}

TEST(Unit, eq_mixed)
{
    Value a = PW(100.0f) - PH(80.0f);
    Value b = PW(100.0f) - PH(80.0f);
    CHECK(a == b);
    CHECK(a != (PW(100.0f) - PH(79.0f)));
}

TEST(Unit, mulWith_number_on_right)
{
    Value a = Percent(50.0f);
    Value b = Value::number(2.0f);
    Value c = a.mulWith(b);
    CHECK_NEAR(c.resolveH(100, 100, {1280.0f, 720.0f}), 100.0f, 1e-6);
}

TEST(Unit, mulWith_number_on_left)
{
    Value a = Value::number(2.0f);
    Value b = Percent(50.0f);
    Value c = a.mulWith(b);
    CHECK_NEAR(c.resolveH(100, 100, {1280.0f, 720.0f}), 100.0f, 1e-6);
}

TEST(Unit, divWith_number)
{
    Value a = Percent(100.0f);
    Value b = Value::number(4.0f);
    Value c = a.divWith(b);
    CHECK_NEAR(c.resolveH(100, 100, {1280.0f, 720.0f}), 25.0f, 1e-6);
}

TEST(Unit_ast, ast_value_is_not_auto_and_compares_args)
{
    auto v1 = parseValueToken("min(50%, 400px)");
    auto v2 = parseValueToken("min(50%, 400px)");
    auto v3 = parseValueToken("min(50%, 300px)");
    auto v4 = parseValueToken("max(50%, 400px)");
    CHECK(v1.has_value() && v2.has_value() && v3.has_value() && v4.has_value());
    CHECK(!v1->isAuto());
    CHECK(*v1 == *v2);
    CHECK(*v1 != *v3);
    CHECK(*v1 != *v4);
}