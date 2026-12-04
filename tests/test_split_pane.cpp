#include "TestFramework.hpp"
#include "ZenitUI.hpp"

using namespace ZenitUI;

TEST(SplitPane, axis_layout_math_and_min_clamping)
{
    // Standard 50/50 split on 406px with 6px splitter -> 200 | 6 | 200
    {
        auto ax = UI::SplitPane::computeAxisLayout(406.0f, 0.5f, 6.0f, 40.0f, 40.0f);
        CHECK_NEAR(ax.firstSize, 200.0f, 1e-4f);
        CHECK_NEAR(ax.splitterSize, 6.0f, 1e-4f);
        CHECK_NEAR(ax.secondSize, 200.0f, 1e-4f);
    }

    // Clamping to minFirst when ratio is tiny
    {
        auto ax = UI::SplitPane::computeAxisLayout(406.0f, 0.01f, 6.0f, 80.0f, 40.0f);
        CHECK_NEAR(ax.firstSize, 80.0f, 1e-4f);
        CHECK_NEAR(ax.secondSize, 320.0f, 1e-4f);
    }

    // Clamping to minSecond when ratio is huge
    {
        auto ax = UI::SplitPane::computeAxisLayout(406.0f, 0.99f, 6.0f, 40.0f, 100.0f);
        CHECK_NEAR(ax.firstSize, 300.0f, 1e-4f);
        CHECK_NEAR(ax.secondSize, 100.0f, 1e-4f);
    }

    // Tight container smaller than minFirst + minSecond -> proportional scale, no negative sizes
    {
        auto ax = UI::SplitPane::computeAxisLayout(106.0f, 0.5f, 6.0f, 150.0f, 50.0f);
        CHECK_NEAR(ax.firstSize, 75.0f, 1e-4f);
        CHECK_NEAR(ax.secondSize, 25.0f, 1e-4f);
    }
}

TEST(SplitPane, horizontal_and_vertical_arrange_and_ratio_callback)
{
    UIContext ctx;
    ctx.viewport = {406.0f, 200.0f};

    auto split = UI::SplitPane::create(UI::SplitOrientation::Horizontal, 0.25f);
    split->setSplitterSize(6.0f);
    split->setMinPaneSize(40.0f);
    split->setSize(Px(406.0f), Px(200.0f));

    auto left = UI::Box();
    auto right = UI::Box();
    split->setPanes(left, right);

    float lastReported = -1.0f;
    split->onRatioChanged = [&](float r) { lastReported = r; };

    ctx.mount(split);
    ctx.runFrame(0.016f);

    CHECK_NEAR(left->getRect().x, 0.0f, 1e-3f);
    CHECK_NEAR(left->getRect().width, 100.0f, 1e-3f);
    CHECK_NEAR(split->getSplitterRect().x, 100.0f, 1e-3f);
    CHECK_NEAR(split->getSplitterRect().width, 6.0f, 1e-3f);
    CHECK_NEAR(right->getRect().x, 106.0f, 1e-3f);
    CHECK_NEAR(right->getRect().width, 300.0f, 1e-3f);

    // Programmatic ratio update with notify
    split->setRatio(0.75f, true);
    CHECK_NEAR(lastReported, 0.75f, 1e-4f);
    ctx.runFrame(0.016f);

    CHECK_NEAR(left->getRect().width, 300.0f, 1e-3f);
    CHECK_NEAR(right->getRect().width, 100.0f, 1e-3f);

    // Switch to vertical orientation
    ctx.viewport = {300.0f, 206.0f};
    split->setOrientation(UI::SplitOrientation::Vertical);
    split->setSize(Px(300.0f), Px(206.0f));
    split->setRatio(0.5f, false);
    ctx.runFrame(0.016f);

    CHECK_NEAR(left->getRect().height, 100.0f, 1e-3f);
    CHECK_NEAR(split->getSplitterRect().y, 100.0f, 1e-3f);
    CHECK_NEAR(split->getSplitterRect().height, 6.0f, 1e-3f);
    CHECK_NEAR(right->getRect().y, 106.0f, 1e-3f);
    CHECK_NEAR(right->getRect().height, 100.0f, 1e-3f);
}

TEST(SplitPane, keyboard_step_resizes_when_focused)
{
    UIContext ctx;
    ctx.viewport = {406.0f, 200.0f};

    auto split = UI::SplitPane::create(UI::SplitOrientation::Horizontal, 0.5f);
    split->setSize(Px(406.0f), Px(200.0f));
    split->setPanes(UI::Box(), UI::Box());

    ctx.mount(split);
    ctx.runFrame(0.016f);

    ctx.requestFocus(split);
    ctx.inputEvents.keys.push_back(Key::Right);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();

    CHECK_NEAR(split->getRatio(), 0.55f, 1e-3f);

    ctx.modifiers.shift = true;
    ctx.inputEvents.keys.push_back(Key::Left);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    ctx.modifiers.shift = false;

    CHECK_NEAR(split->getRatio(), 0.54f, 1e-3f);
}

TEST(SplitPane, zmarkup_and_part_diagnostics)
{
    CollectingDiagnosticSink sink;
    auto ui = ZMarkup::build(
        "SplitPane@sp orientation=\"vertical\" ratio=\"0.3\" splitter-size=\"8\" min-pane-size=\"60\" {\n"
        "  VStack@top {}\n"
        "  VStack@bottom {}\n"
        "}",
        &sink);
    CHECK(sink.diagnostics().empty());

    auto sp = ui.ref<UI::SplitPane>("sp");
    CHECK(sp != nullptr);
    CHECK(sp->getOrientation() == UI::SplitOrientation::Vertical);
    CHECK_NEAR(sp->getRatio(), 0.3f, 1e-4f);
    CHECK_NEAR(sp->getSplitterSize(), 8.0f, 1e-4f);
    CHECK_NEAR(sp->getMinFirstSize(), 60.0f, 1e-4f);
    CHECK(sp->firstPane().get() == ui.ref<Layout>("top").get());
    CHECK(sp->secondPane().get() == ui.ref<Layout>("bottom").get());

    // Valid ::splitter part passes; typo emits UnknownPart with hint
    {
        CollectingDiagnosticSink s1;
        Theme t;
        ZMarkup::loadStyleString("SplitPane::splitter { background: #444; }", t, "sp.zstyle", &s1, false);
        CHECK(s1.diagnostics().empty());
    }
    {
        CollectingDiagnosticSink s2;
        Theme t;
        ZMarkup::loadStyleString("SplitPane::splittr { background: #444; }", t, "sp.zstyle", &s2, false);
        CHECK(s2.diagnostics().size() == 1);
        CHECK(s2.diagnostics()[0].code == DiagnosticCode::UnknownPart);
        CHECK(s2.diagnostics()[0].hint.find("splitter") != std::string::npos);
    }
}

TEST(SplitPane, cursor_updates_on_hover_and_resets_while_focused)
{
    UIContext ctx;
    ctx.viewport = {406.0f, 200.0f};

    auto split = UI::SplitPane::create(UI::SplitOrientation::Horizontal, 0.5f);
    split->setSplitterSize(6.0f);
    split->setSize(Px(406.0f), Px(200.0f));
    split->setPanes(UI::Box(), UI::Box());

    ctx.mount(split);
    ctx.runFrame(0.016f);

    const auto defaultCursor = ComputedStyle{}.cursor;
    CHECK(split->getStyle().cursor == defaultCursor);

    // Hovering over the splitter (x in [200, 206]) switches cursor immediately without clicking
    ctx.pointer.pos = {203.0f, 100.0f};
    ctx.runFrame(0.016f);
    CHECK(split->getStyle().cursor != defaultCursor);

    // Even if SplitPane acquires focus, leaving the splitter resets the cursor cleanly
    ctx.requestFocus(split);
    ctx.runFrame(0.016f);
    CHECK(split->getStyle().cursor != defaultCursor);

    ctx.pointer.pos = {50.0f, 100.0f};
    ctx.runFrame(0.016f);
    ctx.runFrame(0.016f);
    CHECK(split->getStyle().cursor == defaultCursor);
}