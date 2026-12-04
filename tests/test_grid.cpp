#include "TestFramework.hpp"
#include "ZenitUI.hpp"

using namespace ZenitUI;

TEST(Grid, fixed_fr_auto_repeat_and_separate_gaps)
{
    UIContext ctx;
    ctx.viewport = {440.0f, 300.0f};

    CollectingDiagnosticSink sink;
    CHECK(ZMarkup::loadStyleString(R"zs(
        Grid {
            width: 440px;
            height: 220px;
            grid-template-columns: 100px repeat(2, 1fr) auto;
            grid-template-rows: 40px 1fr;
            column-gap: 10px;
            row-gap: 20px;
        }
        .auto-item { width: 50px; }
    )zs", ctx.theme, "grid.zstyle", &sink));
    CHECK(sink.diagnostics().empty());

    auto grid = UI::Grid();
    std::vector<std::shared_ptr<Layout>> cells;
    for (int i = 0; i < 8; ++i)
    {
        auto b = UI::Box();
        if (i == 3 || i == 7)
            b->addClass("auto-item");
        grid->addChild(b);
        cells.push_back(b);
    }

    auto root = UI::VStack({grid});
    ctx.mount(root);
    ctx.runFrame(0.016f);
    
    // Total width 440, 3 column gaps = 30 -> usable 410.
    // Col 0 = 100, Col 3 = 50 (auto) -> remaining 260 split equally across 2 x 1fr -> 130 each.
    // Col X: 0, 110, 250, 390
    CHECK_NEAR(cells[0]->getRect().x, 0.0f, 1e-3f);
    CHECK_NEAR(cells[0]->getRect().width, 100.0f, 1e-3f);
    CHECK_NEAR(cells[1]->getRect().x, 110.0f, 1e-3f);
    CHECK_NEAR(cells[1]->getRect().width, 130.0f, 1e-3f);
    CHECK_NEAR(cells[2]->getRect().x, 250.0f, 1e-3f);
    CHECK_NEAR(cells[2]->getRect().width, 130.0f, 1e-3f);
    CHECK_NEAR(cells[3]->getRect().x, 390.0f, 1e-3f);
    CHECK_NEAR(cells[3]->getRect().width, 50.0f, 1e-3f);

    // Total height 220, row gap = 20 -> Row 0 = 40, Row 1 = 160
    CHECK_NEAR(cells[0]->getRect().y, 0.0f, 1e-3f);
    CHECK_NEAR(cells[0]->getRect().height, 40.0f, 1e-3f);
    CHECK_NEAR(cells[4]->getRect().y, 60.0f, 1e-3f);
    CHECK_NEAR(cells[4]->getRect().height, 160.0f, 1e-3f);
}

TEST(Grid, explicit_placement_spans_and_auto_flow)
{
    UIContext ctx;
    ctx.viewport = {320.0f, 300.0f};

    CollectingDiagnosticSink sink;
    CHECK(ZMarkup::loadStyleString(R"zs(
        Grid {
            width: 320px;
            grid-template-columns: repeat(3, 1fr);
            gap: 10px;
        }
        .header {
            grid-column: 1 / 4;
            height: 40px;
        }
        .sidebar {
            grid-column: 1;
            grid-row: 2 / span 2;
            height: 100px;
        }
        .card {
            height: 50px;
        }
        .wide {
            grid-column: span 2;
            height: 50px;
        }
    )zs", ctx.theme, "grid2.zstyle", &sink));
    CHECK(sink.diagnostics().empty());

    auto ui = ZMarkup::build(R"zm(
        Grid {
            Box.header@hdr {}
            Box.sidebar@side {}
            Box.card@c1 {}
            Box.card@c2 {}
            Box.wide@wide {}
        }
    )zm", ctx);

    ctx.mount(ui.root());
    ctx.runFrame(0.016f);

    // 320px with 2 gaps of 10px -> each col = 100px (x = 0, 110, 220)
    auto hdr = ui.ref("hdr");
    auto side = ui.ref("side");
    auto c1 = ui.ref("c1");
    auto c2 = ui.ref("c2");
    auto wide = ui.ref("wide");

    CHECK_NEAR(hdr->getRect().x, 0.0f, 1e-3f);
    CHECK_NEAR(hdr->getRect().width, 320.0f, 1e-3f);
    CHECK_NEAR(hdr->getRect().height, 40.0f, 1e-3f);

    // Sidebar occupies col 0, rows 1..2 (y = 50, height = 50 + 10 + 50 = 110, stretched to 100 or explicit 100)
    CHECK_NEAR(side->getRect().x, 0.0f, 1e-3f);
    CHECK_NEAR(side->getRect().y, 50.0f, 1e-3f);
    CHECK_NEAR(side->getRect().width, 100.0f, 1e-3f);

    // Auto-placed c1 and c2 flow around sidebar into row 1, cols 1 and 2
    CHECK_NEAR(c1->getRect().x, 110.0f, 1e-3f);
    CHECK_NEAR(c1->getRect().y, 50.0f, 1e-3f);
    CHECK_NEAR(c2->getRect().x, 220.0f, 1e-3f);
    CHECK_NEAR(c2->getRect().y, 50.0f, 1e-3f);

    // Wide (span 2) flows into row 2, cols 1..2 (x = 110, width = 210)
    CHECK_NEAR(wide->getRect().x, 110.0f, 1e-3f);
    CHECK_NEAR(wide->getRect().y, 110.0f, 1e-3f);
    CHECK_NEAR(wide->getRect().width, 210.0f, 1e-3f);
}

TEST(Grid, responsive_media_query_and_rtl_mirroring)
{
    UIContext ctx;
    ctx.viewport = {900.0f, 400.0f};

    CollectingDiagnosticSink sink;
    CHECK(ZMarkup::loadStyleString(R"zs(
        .dash {
            width: 100%;
            grid-template-columns: repeat(3, 1fr);
            gap: 0px;
        }
        @media (max-width: 600px) {
            .dash {
                grid-template-columns: 1fr;
            }
        }
        .tile { height: 50px; }
    )zs", ctx.theme, "resp.zstyle", &sink));
    CHECK(sink.diagnostics().empty());

    // Any Box becomes a Grid when grid-template-columns is applied via ZStyle
    auto dash = UI::Box()->cls("dash");
    auto a = UI::Box()->cls("tile");
    auto b = UI::Box()->cls("tile");
    auto c = UI::Box()->cls("tile");
    dash->addChild(a);
    dash->addChild(b);
    dash->addChild(c);

    ctx.mount(dash);
    ctx.runFrame(0.016f);

    CHECK_NEAR(a->getRect().x, 0.0f, 1e-3f);
    CHECK_NEAR(a->getRect().width, 300.0f, 1e-3f);
    CHECK_NEAR(b->getRect().x, 300.0f, 1e-3f);
    CHECK_NEAR(c->getRect().x, 600.0f, 1e-3f);

    // RTL reverses column order (col 0 on the right)
    dash->getInlineBase().dir = TextDirection::RTL;
    ctx.runFrame(0.016f);
    CHECK_NEAR(a->getRect().x, 600.0f, 1e-3f);
    CHECK_NEAR(b->getRect().x, 300.0f, 1e-3f);
    CHECK_NEAR(c->getRect().x, 0.0f, 1e-3f);

    // Narrow viewport triggers @media (max-width: 600px) -> 1 column stacked vertically
    dash->getInlineBase().dir = TextDirection::LTR;
    ctx.viewport = {500.0f, 400.0f};
    ++ctx.viewportGeneration;
    ctx.runFrame(0.016f);

    CHECK_NEAR(a->getRect().width, 500.0f, 1e-3f);
    CHECK_NEAR(a->getRect().y, 0.0f, 1e-3f);
    CHECK_NEAR(b->getRect().y, 50.0f, 1e-3f);
    CHECK_NEAR(c->getRect().y, 100.0f, 1e-3f);
}

TEST(Grid, invalid_zstyle_values_emit_diagnostics)
{
    CollectingDiagnosticSink sink;
    Theme t;
    ZMarkup::loadStyleString(R"zs(
        Grid {
            grid-template-columns: repeat(0, 1fr);
            grid-template-rows: -2fr;
            grid-column: 3 / 1;
            grid-row: span 0;
        }
    )zs", t, "bad_grid.zstyle", &sink, false);

    CHECK(sink.diagnostics().size() == 4);
    for (const auto &d : sink.diagnostics())
        CHECK(d.code == DiagnosticCode::InvalidValue);
}

TEST(Grid, auto_column_with_percent_children_does_not_starve_fr_columns)
{
    UIContext ctx;
    ctx.viewport = {620.0f, 300.0f};

    CollectingDiagnosticSink sink;
    CHECK(ZMarkup::loadStyleString(R"zs(
        Grid {
            width: 620px;
            grid-template-columns: auto 1fr 2fr;
            column-gap: 10px;
        }
        .card { padding: 10px; }
        .bar { width: 100%; height: 20px; }
        .fixed { width: 100px; height: 20px; }
    )zs", ctx.theme, "auto_fr.zstyle", &sink));
    CHECK(sink.diagnostics().empty());

    auto ui = ZMarkup::build(R"zm(
        Grid {
            VStack.card@c0 {
                HStack.bar {
                    Box.fixed {}
                }
            }
            Box@c1 height="40px" {}
            Box@c2 height="40px" {}
        }
    )zm", ctx);

    auto root = UI::VStack({ui.root()});
    ctx.mount(root);
    ctx.runFrame(0.016f);

    auto c0 = ui.ref("c0");
    auto c1 = ui.ref("c1");
    auto c2 = ui.ref("c2");

    // c0 shrinks to its intrinsic content (100px + 20px padding = 120px),
    // leaving 620 - 20 (gaps) - 120 = 480px -> 1fr = 160px, 2fr = 320px.
    CHECK_NEAR(c0->getRect().width, 120.0f, 1e-2f);
    CHECK_NEAR(c1->getRect().width, 160.0f, 1e-2f);
    CHECK_NEAR(c2->getRect().width, 320.0f, 1e-2f);
}

TEST(Grid, wrapped_text_is_idempotent_at_measured_width)
{
    TextEngine engine;
    engine.setFallbackCharWidth(8.0f);

    TextMeasureSpec spec;
    spec.fontSize = 12.0f;
    spec.letterSpacing = 0.0f;

    TextLayoutOptions opts;
    opts.wrap = true;
    opts.preserveSpaces = false;
    opts.maxWidth = 80.0f;

    // Pass 1 (maxWidth=80): "aaaa bbbb" (72px) + " " (8px) = 80px -> 2 lines, width=72px
    TextLayout first = engine.layout("aaaa bbbb ccccc", spec, opts);
    CHECK(first.lines.size() == 2);
    CHECK_NEAR(first.size.x, 72.0f, 1e-3f);

    // Pass 2 (maxWidth=72, as in Text::renderContent): trailing space must not kick "bbbb" to line 2
    opts.maxWidth = std::ceil(first.size.x);
    TextLayout second = engine.layout("aaaa bbbb ccccc", spec, opts);
    CHECK(second.lines.size() == 2);
}