#include "TestFramework.hpp"
#include "ZenitUI.hpp"
#include <cstdio>

using namespace ZenitUI;

TEST(MemoryFootprint, report_sizes)
{
    std::printf("sizeof(Value)         = %zu B\n", sizeof(Value));
    std::printf("sizeof(Spacing)       = %zu B\n", sizeof(Spacing));
    std::printf("sizeof(SharedPropMap) = %zu B\n", sizeof(SharedPropMap));
    std::printf("sizeof(Style)         = %zu B\n", sizeof(Style));
    std::printf("sizeof(ComputedStyle) = %zu B\n", sizeof(ComputedStyle));
    std::printf("sizeof(StyleResolver) = %zu B\n", sizeof(StyleResolver));
    std::printf("sizeof(FontStack)     = %zu B\n", sizeof(FontStack));
    std::printf("sizeof(Layout)        = %zu B\n", sizeof(Layout));
    std::printf("sizeof(AnimationPlayer) = %zu B\n", sizeof(AnimationPlayer));

    CHECK(sizeof(Value) == 8);
    CHECK(sizeof(Spacing) == 32);
    CHECK(sizeof(AnimationPlayer) == sizeof(void *));
    CHECK(sizeof(ComputedStyle) <= 520);
    CHECK(sizeof(Style) <= 840);
    const size_t layoutBudget =
        sizeof(StyleResolver) +
        10 * sizeof(std::function<void()>) +
        3 * sizeof(std::string) +
        3 * sizeof(std::vector<void *>) +
        304;
    CHECK(sizeof(Layout) <= layoutBudget);
    CHECK(sizeof(SharedPropMap) == sizeof(void *));
    CHECK(sizeof(FontStack) == sizeof(void *));
    CHECK(sizeof(SharedVector<TransitionSpec>) == sizeof(void *));
    CHECK(sizeof(SharedVector<AnimationRef>) == sizeof(void *));
}

TEST(MemoryFootprint, shared_prop_map_cow_and_root_inheritance)
{
    SharedPropMap a;
    CHECK(a.empty());
    CHECK(a.versionId() == 0);

    a["--accent"] = "#38BDF8";
    const uint64_t v1 = a.versionId();
    CHECK(v1 != 0);

    SharedPropMap b = a;
    CHECK(a.sharesStorageWith(b));
    CHECK(a == b);

    // Mutating b detaches without affecting a
    b["--accent"] = "#F43F5E";
    CHECK(!a.sharesStorageWith(b));
    CHECK(a.at("--accent") == "#38BDF8");
    CHECK(b.at("--accent") == "#F43F5E");
    CHECK(b.versionId() != v1);

    // Theme inheritance shares :root customProps storage across nodes without cloning
    UIContext ctx;
    ctx.viewport = {400.0f, 300.0f};
    ZMarkup::loadStyleString(R"zs(
        :root { --accent: #10B981; }
        .box  { background: var(--accent); width: 100px; height: 40px; }
    )zs", ctx.theme);

    auto root = UI::VStack();
    auto child = UI::Box()->cls("box");
    root->addChild(child);
    ctx.mount(root);
    ctx.runFrame(0.016f);

    CHECK(root->getStyle().customProps.sharesStorageWith(ctx.theme.root.customProps));
    CHECK(child->getStyle().customProps.sharesStorageWith(ctx.theme.root.customProps));
    CHECK((child->getStyle().background == Color{0x10, 0xB9, 0x81, 0xFF}));

    // Updating :root token bumps versionId and invalidates ThemeCache cleanly
    ctx.theme.root.customProps["--accent"] = "#EF4444";
    ctx.theme.version++;
    root->snapStyleImmediate();
    ctx.runFrame(0.016f);
    CHECK((child->getStyle().background == Color{0xEF, 0x44, 0x44, 0xFF}));
}

TEST(MemoryFootprint, shared_vector_cow)
{
    SharedVector<TransitionSpec> v1;
    CHECK(v1.empty());
    v1.push_back(TransitionSpec{"opacity", 0.2f, TransitionFunction::Linear, 0.0f});

    SharedVector<TransitionSpec> v2 = v1;
    CHECK(v1.sharesStorageWith(v2));

    v2.back().duration = 0.5f;
    CHECK(!v1.sharesStorageWith(v2));
    CHECK_NEAR(v1[0].duration, 0.2f, 1e-6f);
    CHECK_NEAR(v2[0].duration, 0.5f, 1e-6f);
}

TEST(MemoryFootprint, font_stack_cow_and_inheritance)
{
    FontStack a{"inter", "fallback"};
    FontStack b = a;
    CHECK(a.sharesStorageWith(b));
    CHECK(a == b);

    b.push_back("emoji");
    CHECK(!a.sharesStorageWith(b));
    CHECK(a.size() == 2);
    CHECK(b.size() == 3);

    UIContext ctx;
    ctx.viewport = {400.0f, 300.0f};
    ZMarkup::loadStyleString(":root { font: inter, fallback; }", ctx.theme);

    auto root = UI::VStack();
    auto child = UI::Text::create("hello");
    root->addChild(child);
    ctx.mount(root);
    ctx.runFrame(0.016f);

    CHECK(root->getStyle().font.sharesStorageWith(ctx.theme.root.font.value));
    CHECK(child->getStyle().font.sharesStorageWith(root->getStyle().font));
}