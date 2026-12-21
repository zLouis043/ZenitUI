#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "ZenitUIComponents.hpp"

using namespace ZenitUI;
using namespace ZenitUI::Test;



TEST(Widget_classes, addClass_appends)
{
    Env env;
    auto node = std::make_shared<Layout>(LayoutType::Stack);

    node->addClass("a");
    node->addClass("b");

    const auto& classes = node->getStyleClasses();
    CHECK((int)classes.size() == 2);
    CHECK(classes[0] == "a");
    CHECK(classes[1] == "b");
}

TEST(Widget_classes, addClass_avoids_duplicates)
{
    Env env;
    auto node = std::make_shared<Layout>(LayoutType::Stack);

    node->addClass("a");
    node->addClass("a");
    node->addClass("a");

    CHECK((int)node->getStyleClasses().size() == 1);
    CHECK(node->getStyleClasses()[0] == "a");
}


TEST(Widget_classes, hasClass_true_when_present)
{
    Env env;
    auto node = std::make_shared<Layout>(LayoutType::Stack);
    node->addClass("card");
    node->addClass("elevated");

    CHECK(node->hasClass("card"));
    CHECK(node->hasClass("elevated"));
}

TEST(Widget_classes, hasClass_false_when_absent)
{
    Env env;
    auto node = std::make_shared<Layout>(LayoutType::Stack);
    node->addClass("card");

    CHECK(!node->hasClass("elevated"));
    CHECK(!node->hasClass(""));
}


TEST(Widget_classes, removeClass_removes_present)
{
    Env env;
    auto node = std::make_shared<Layout>(LayoutType::Stack);
    node->addClass("a");
    node->addClass("b");
    node->addClass("c");

    node->removeClass("b");

    CHECK(!node->hasClass("b"));
    CHECK(node->hasClass("a"));
    CHECK(node->hasClass("c"));
    CHECK((int)node->getStyleClasses().size() == 2);
}

TEST(Widget_classes, removeClass_noop_when_absent)
{
    Env env;
    auto node = std::make_shared<Layout>(LayoutType::Stack);
    node->addClass("a");

    node->removeClass("missing");

    CHECK((int)node->getStyleClasses().size() == 1);
    CHECK(node->hasClass("a"));
}

TEST(Widget_classes, removeClass_removes_all_occurrences)
{
    Env env;
    auto node = std::make_shared<Layout>(LayoutType::Stack);

    node->addClass("dup");
    node->addClass("other");
    node->addClass("dup");

    CHECK((int)node->getStyleClasses().size() == 2);

    node->removeClass("dup");
    CHECK(!node->hasClass("dup"));
    CHECK(node->hasClass("other"));
    CHECK((int)node->getStyleClasses().size() == 1);
}


TEST(Widget_classes, clearStyleClasses_empties_vector)
{
    Env env;
    auto node = std::make_shared<Layout>(LayoutType::Stack);
    node->addClass("a");
    node->addClass("b");

    node->clearStyleClasses();

    CHECK(node->getStyleClasses().empty());
    CHECK(!node->hasClass("a"));
    CHECK(!node->hasClass("b"));
}

TEST(Widget_classes, clearStyleClasses_on_empty_is_noop)
{
    Env env;
    auto node = std::make_shared<Layout>(LayoutType::Stack);
    node->clearStyleClasses();
    CHECK(node->getStyleClasses().empty());
}


TEST(Widget_classes, removeClass_triggers_style_recompute)
{
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        .highlight { background: #ff0000ff; }
    )", env.ctx.theme);

    auto node = std::make_shared<Layout>(LayoutType::Stack);
    node->size(Px(100), Px(100));
    node->addClass("highlight");

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->addChild(node);

    for (int i = 0; i < 15; ++i) env.frame(root);
    CHECK(node->getStyle().background == (Color{0xff, 0x00, 0x00, 0xff}));

    node->removeClass("highlight");
    for (int i = 0; i < 15; ++i) env.frame(root);
    CHECK(node->getStyle().background == Colors::Blank);
}

TEST(Widget_classes, addClass_triggers_style_recompute)
{
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        .highlight { background: #00ff00ff; }
    )", env.ctx.theme);

    auto node = std::make_shared<Layout>(LayoutType::Stack);
    node->size(Px(100), Px(100));

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->addChild(node);

    for (int i = 0; i < 15; ++i) env.frame(root);
    CHECK(node->getStyle().background == Colors::Blank);

    node->addClass("highlight");
    for (int i = 0; i < 15; ++i) env.frame(root);
    CHECK(node->getStyle().background == (Color{0x00, 0xff, 0x00, 0xff}));
}

TEST(Widget_classes, per_corner_radius_shorthand_and_longhands)
{
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        .shorthand { radius: 12px 8px 4px 0px; }
        .alias { border-radius: 10px 2px; }
        .longhand {
            border-radius: 8px;
            border-top-right-radius: 0px;
            border-bottom-left-radius: 16px;
        }
    )", env.ctx.theme);

    auto a = std::make_shared<Layout>(LayoutType::Stack);
    a->size(Px(100), Px(100));
    a->addClass("shorthand");

    auto b = std::make_shared<Layout>(LayoutType::Stack);
    b->size(Px(100), Px(100));
    b->addClass("alias");

    auto c = std::make_shared<Layout>(LayoutType::Stack);
    c->size(Px(100), Px(100));
    c->addClass("longhand");

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->addChild(a);
    root->addChild(b);
    root->addChild(c);

    for (int i = 0; i < 15; ++i) env.frame(root);

    const Vec2 vp{800.0f, 600.0f};
    const CornerRadii ra = a->getStyle().radius.resolve(100.0f, 100.0f, vp);
    CHECK_NEAR(ra.topLeft, 12.0f, 1e-4f);
    CHECK_NEAR(ra.topRight, 8.0f, 1e-4f);
    CHECK_NEAR(ra.bottomRight, 4.0f, 1e-4f);
    CHECK_NEAR(ra.bottomLeft, 0.0f, 1e-4f);

    const CornerRadii rb = b->getStyle().radius.resolve(100.0f, 100.0f, vp);
    CHECK_NEAR(rb.topLeft, 10.0f, 1e-4f);
    CHECK_NEAR(rb.topRight, 2.0f, 1e-4f);
    CHECK_NEAR(rb.bottomRight, 10.0f, 1e-4f);
    CHECK_NEAR(rb.bottomLeft, 2.0f, 1e-4f);

    const CornerRadii rc = c->getStyle().radius.resolve(100.0f, 100.0f, vp);
    CHECK_NEAR(rc.topLeft, 8.0f, 1e-4f);
    CHECK_NEAR(rc.topRight, 0.0f, 1e-4f);
    CHECK_NEAR(rc.bottomRight, 8.0f, 1e-4f);
    CHECK_NEAR(rc.bottomLeft, 16.0f, 1e-4f);
}