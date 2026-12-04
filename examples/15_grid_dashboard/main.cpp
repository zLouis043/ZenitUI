/**
 * \file main.cpp
 * \brief Example 15 — Responsive 2D Grid Dashboard (`LayoutType::Grid`, tracks, spans, @media, RTL).
 *
 * \par What this example demonstrates
 * Native CSS-style 2D Grid layout in ZenitUI: mixed track units (`px`, `fr`,
 * `auto`, `repeat()`), independent `column-gap` / `row-gap`, explicit
 * `grid-column` / `grid-row` line placement and spans, auto-flow around
 * spanning items, nested `Grid` containers, RTL column mirroring (`dir: rtl`),
 * and responsive `@media` breakpoints.
 *
 * \par How it works
 * 1. The root dashboard is a `Grid` styled purely through ZStyle classes
 *    (`.preset-bento`, `.preset-equal`, `.preset-auto`, `.gaps-wide`,
 *    `.gaps-compact`, `.rtl`) so switching presets or resizing the window
 *    re-solves track sizes and item placements declaratively.
 * 2. In `Bento` mode, `.hero-card` spans columns `1 / 4`, `.rail-card` occupies
 *    column `1` across `2 / span 2`, regular KPI cards auto-flow into the open
 *    cells to its right, and `.wide-card` spans 2 columns while hosting a nested
 *    4-column status `Grid`.
 * 3. `@media (max-width: 900px)` adapts the Bento layout to 2 columns, and
 *    `@media (max-width: 620px)` collapses every preset to `1fr` with `auto`
 *    placements.
 *
 * \par Expected behavior
 * Switch between `Bento`, `Equal 4-Col`, and `Auto + Fr` presets, toggle
 * separate `column-gap`/`row-gap` densities, flip `LTR`/`RTL` to mirror column
 * order, click `Simulate Load` to animate the rail gauges, and resize the
 * window across 900px and 620px to watch `@media` reflow the grid cleanly.
 *
 * \par ZenitUI features used
 * - `Grid` tag & `LayoutType::Grid`
 * - `grid-template-columns`, `grid-template-rows`, `column-gap`, `row-gap`, `grid-column`, `grid-row`
 * - `@media (max-width: ...)` responsive grid re-templating
 * - `dir: rtl` column mirroring & nested `Grid` containers
 */

#include "ExampleHost.hpp"

#include <cmath>
#include <cstdio>
#include <memory>
#include <string>

using namespace ZenitUI;

static constexpr const char *kStyle = R"zs(
    :root {
        font: inter;
        font-size: 13px;
        letter-spacing: 0px;
        color: #E5E7EB;
    }

    .page {
        width: 100%;
        height: 100%;
        background: #0D1017;
        padding: 18px 22px;
        overflow-x: hidden;
        overflow-y: auto;
    }

    .shell {
        width: 100%;
        max-width: 1160px;
        margin: auto;
        gap: 14px;
    }

    .header-bar {
        width: 100%;
        gap: 10px;
        wrap: true;
        align-items: center;
        justify: space-between;
    }

    .title {
        font: inter-bold;
        font-size: 22px;
        color: #F8FAFC;
    }

    .subtitle {
        font-size: 12px;
        color: #94A3B8;
    }

    .bp-pill {
        padding: 5px 11px;
        radius: 999px;
        background: #162235;
        border-width: 1px;
        border-color: #2A4B7C;
        color: #7DD3FC;
        font: inter-semibold;
        font-size: 12px;
    }

    .controls-bar {
        width: 100%;
        padding: 10px 14px;
        radius: 10px;
        background: #141925;
        border-width: 1px;
        border-color: #252E42;
        gap: 10px;
        wrap: true;
        align-items: center;
    }

    .ctrl-label {
        font: inter-semibold;
        font-size: 12px;
        color: #94A3B8;
    }

    Button.chip {
        padding: 6px 11px;
        radius: 7px;
        background: #1C2334;
        border-width: 1px;
        border-color: #2E3850;
        color: #CBD5E1;
        font-size: 12px;
        cursor: pointer;
        transition: background 0.12s ease-out-quad;
    }
    Button.chip:hover {
        background: #263047;
        border-color: #38BDF8;
    }
    Button.chip:checked {
        background: #2563EB;
        border-color: #60A5FA;
        color: #FFFFFF;
    }

    Button.accent-btn {
        padding: 7px 12px;
        radius: 7px;
        background: #1D4ED8;
        color: #FFFFFF;
        font: inter-semibold;
        font-size: 12px;
        cursor: pointer;
    }
    Button.accent-btn:hover {
        background: #2563EB;
    }

    /* ---- Main 2D Grid & Presets ---- */
    .grid-root {
        width: 100%;
        column-gap: 14px;
        row-gap: 12px;
        align-items: stretch;
    }

    .grid-root.preset-bento {
        grid-template-columns: 230px repeat(2, 1fr);
    }

    .grid-root.preset-equal {
        grid-template-columns: repeat(4, 1fr);
    }

    .grid-root.preset-auto {
        grid-template-columns: auto 1fr 2fr;
    }

    .grid-root.gaps-wide {
        column-gap: 26px;
        row-gap: 6px;
    }

    .grid-root.gaps-compact {
        column-gap: 6px;
        row-gap: 6px;
    }

    .grid-root.rtl {
        dir: rtl;
    }

    /* Explicit placements & spans active in Bento preset */
    .grid-root.preset-bento > .hero-card {
        grid-column: 1 / 4;
    }

    .grid-root.preset-bento > .rail-card {
        grid-column: 1;
        grid-row: 2 / span 2;
    }

    .grid-root.preset-bento > .wide-card {
        grid-column: span 2;
    }

    /* ---- Cards ---- */
    .card {
        background: #141926;
        border-width: 1px;
        border-color: #252E42;
        radius: 11px;
        padding: 14px 16px;
        gap: 8px;
        min-width: 0;
        overflow: hidden;
    }

    .hero-card {
        background: #151E30;
        border-color: #2B4570;
        border-width: 1px 1px 1px 3px;
    }

    .rail-card {
        background: #131824;
    }

    .card-kicker {
        font: inter-semibold;
        font-size: 11px;
        letter-spacing: 0.7px;
        color: #7DD3FC;
    }

    .card-title {
        font: inter-bold;
        font-size: 15px;
        color: #F8FAFC;
    }

    .kpi-num {
        font: inter-bold;
        font-size: 28px;
        color: #F8FAFC;
    }

    .kpi-delta-ok {
        font: inter-semibold;
        font-size: 12px;
        color: #34D399;
    }

    .kpi-delta-warn {
        font: inter-semibold;
        font-size: 12px;
        color: #FBBF24;
    }

    .muted {
        font-size: 12px;
        color: #94A3B8;
    }

    .code-badge {
        padding: 4px 9px;
        radius: 6px;
        background: #0D121D;
        border-width: 1px;
        border-color: #243048;
        color: #93C5FD;
        font-size: 12px;
    }

    ProgressBar {
        height: 8px;
        background: #1E2638;
        color: #38BDF8;
        radius: 4px;
    }

    /* ---- Nested 4-Column Tile Grid ---- */
    .mini-grid {
        width: 100%;
        grid-template-columns: repeat(4, 1fr);
        column-gap: 8px;
        row-gap: 8px;
    }

    .grid-root.preset-equal .mini-grid,
    .grid-root.preset-auto .mini-grid {
        grid-template-columns: repeat(2, 1fr);
    }

    .mini-tile {
        padding: 10px 8px;
        radius: 7px;
        background: #1B2233;
        border-width: 1px;
        border-color: #2A344D;
        align-items: center;
        gap: 3px;
    }

    .mini-tile.ok {
        border-width: 1px 1px 1px 3px;
        border-color: #10B981;
    }

    .mini-tile.warn {
        border-width: 1px 1px 1px 3px;
        border-color: #F59E0B;
    }

    .mini-tile.info {
        border-width: 1px 1px 1px 3px;
        border-color: #38BDF8;
    }

    /* ---- Self-alignment Demo Badges in Bottom Cards ---- */
    .align-stage {
        width: 100%;
        height: 70px;
        radius: 7px;
        background: #0E131E;
        border-width: 1px;
        border-color: #232C40;
        padding: 8px;
    }

    .align-pill {
        padding: 4px 10px;
        radius: 5px;
        background: #1E3A5F;
        color: #E0F2FE;
        font-size: 11px;
    }

    .align-center {
        align-h: center;
        align-v: center;
    }

    .align-end {
        align-h: end;
        align-v: end;
    }

    /* ---- Responsive Breakpoints ---- */
    @media (max-width: 900px) {
        .grid-root.preset-bento {
            grid-template-columns: repeat(2, 1fr);
        }
        .grid-root.preset-equal {
            grid-template-columns: repeat(2, 1fr);
        }
        .grid-root.preset-bento > .hero-card {
            grid-column: 1 / 3;
        }
        .grid-root.preset-bento > .rail-card {
            grid-column: 1 / 3;
            grid-row: auto;
        }
        .grid-root.preset-bento > .wide-card {
            grid-column: span 2;
        }
        .mini-grid {
            grid-template-columns: repeat(2, 1fr);
        }
    }

    @media (max-width: 620px) {
        .grid-root.preset-bento {
            grid-template-columns: 1fr;
        }
        .grid-root.preset-equal {
            grid-template-columns: 1fr;
        }
        .grid-root.preset-auto {
            grid-template-columns: 1fr;
        }
        .grid-root.preset-bento > .hero-card {
            grid-column: auto;
            grid-row: auto;
        }
        .grid-root.preset-bento > .rail-card {
            grid-column: auto;
            grid-row: auto;
        }
        .grid-root.preset-bento > .wide-card {
            grid-column: auto;
            grid-row: auto;
        }
    }
)zs";

static constexpr const char *kMarkup = R"zm(
    ScrollView.page {
        VStack.shell {
            HStack.header-bar {
                VStack gap="3px" {
                    Text.title "2D CSS-Style Grid Dashboard"
                    Text.subtitle wrap="true" "Resize the window (< 900px, < 620px) or switch presets, gaps, and LTR/RTL mirroring."
                }
                Text.bp-pill@bp-label "1120x740 — Desktop"
            }

            HStack.controls-bar {
                Text.ctrl-label "Preset:"
                Button.chip@btn-bento "Bento (230px + 2x1fr)"
                Button.chip@btn-equal "Equal (repeat 4, 1fr)"
                Button.chip@btn-auto "Mixed (auto 1fr 2fr)"

                Spacer grow="1"

                Text.ctrl-label "Gaps:"
                Button.chip@btn-gap-normal "14 / 12"
                Button.chip@btn-gap-wide "26 / 6"
                Button.chip@btn-gap-compact "6 / 6"

                Button.chip@btn-rtl "Dir: LTR"
            }

            Grid.grid-root.preset-bento@dashboard {
                VStack.card.hero-card {
                    HStack width="100%" justify="space-between" align-items="center" wrap="true" gap="8px" {
                        VStack gap="3px" grow="1" min-width="0" {
                            Text.card-kicker wrap="true" "EXPLICIT PLACEMENT (grid-column: 1 / 4)"
                            Text.card-title wrap="true" "Active Grid Template & Track Resolution"
                        }
                        Text.code-badge@template-readout wrap="true" "grid-template-columns: 230px repeat(2, 1fr) | col-gap: 14px | row-gap: 12px"
                    }
                    Text.muted wrap="true" "In Bento mode this banner spans all 3 columns, while the left rail spans rows 2..3 and the remaining cards auto-flow into open tracks around it."
                }

                VStack.card.rail-card {
                    Text.card-kicker "ROW SPAN (1 / 2..span 2)"
                    Text.card-title "Engine Budgets"
                    Text.muted wrap="true" "Pinned to column 1, spanning 2 rows on desktop; reflows above cards below 900px."

                    VStack width="100%" gap="4px" {
                        HStack width="100%" justify="space-between" {
                            Text.muted "Layout Pass"
                            Text.muted@lbl-cpu "42%"
                        }
                        ProgressBar@bar-cpu width="100%" value="0.42"
                    }
                    VStack width="100%" gap="4px" {
                        HStack width="100%" justify="space-between" {
                            Text.muted "Style Resolve"
                            Text.muted@lbl-style "28%"
                        }
                        ProgressBar@bar-style width="100%" value="0.28"
                    }
                    VStack width="100%" gap="4px" {
                        HStack width="100%" justify="space-between" {
                            Text.muted "GPU Atlas"
                            Text.muted@lbl-gpu "64%"
                        }
                        ProgressBar@bar-gpu width="100%" value="0.64"
                    }

                    Spacer grow="1"
                    Button.accent-btn@btn-sim "Simulate Load Step"
                }

                VStack.card {
                    Text.card-kicker "AUTO-FLOW CELL"
                    Text.card-title "Frame Time"
                    Text.kpi-num@kpi-frame "1.4 ms"
                    Text.kpi-delta-ok "-12% vs baseline"
                    Text.muted wrap="true" "Auto-placed into row 2, column 2 around the spanning sidebar."
                }

                VStack.card {
                    Text.card-kicker "AUTO-FLOW CELL"
                    Text.card-title "Active Nodes"
                    Text.kpi-num@kpi-nodes "1,284"
                    Text.kpi-delta-warn "96% style cache hit"
                    Text.muted wrap="true" "Auto-placed into row 2, column 3. Try flipping Dir: RTL to mirror columns."
                }

                VStack.card.wide-card {
                    Text.card-kicker wrap="true" "SPAN + NESTED GRID (grid-column: span 2)"
                    Text.card-title wrap="true" "Subsystem Matrix (Nested repeat(4, 1fr))"
                    Grid.mini-grid {
                        VStack.mini-tile.ok   { Text.card-title "Flex"   Text.muted "1D pass" }
                        VStack.mini-tile.ok   { Text.card-title "Grid"   Text.muted "2D tracks" }
                        VStack.mini-tile.info { Text.card-title "ZStyle" Text.muted "@media" }
                        VStack.mini-tile.warn { Text.card-title "RTL"    Text.muted "Mirrored" }
                    }
                }

                VStack.card {
                    Text.card-kicker "WRAPPED CONTENT"
                    Text.card-title "Intrinsic Height"
                    Text.muted wrap="true" "Grid measures each item constrained to its resolved column width, so wrapped paragraphs accurately drive auto row track heights even as columns shrink."
                }

                VStack.card {
                    Text.card-kicker "CELL SELF-ALIGNMENT"
                    Text.card-title "align-h / align-v: center"
                    Grid.align-stage grid-template-columns="1fr" grid-template-rows="1fr" {
                        Text.align-pill.align-center "Centered in 1fr x 1fr cell"
                    }
                }

                VStack.card {
                    Text.card-kicker "CELL SELF-ALIGNMENT"
                    Text.card-title "align-h / align-v: end"
                    Grid.align-stage grid-template-columns="1fr" grid-template-rows="1fr" {
                        Text.align-pill.align-end "Bottom-Right (mirrors in RTL)"
                    }
                }
            }
        }
    }
)zm";

namespace
{
    enum class GridPreset
    {
        Bento,
        Equal,
        AutoMixed
    };

    enum class GapMode
    {
        Normal,
        WideCol,
        Compact
    };

    struct DashboardState
    {
        GridPreset preset{GridPreset::Bento};
        GapMode gapMode{GapMode::Normal};
        bool rtl{false};
        int simStep{0};
        int lastVpW{-1};
        int lastVpH{-1};
    };
} // namespace

int main()
{
    WindowConfig cfg;
    cfg.title = "ZenitUI 15 — Responsive 2D Grid Dashboard";
    cfg.width = 1120;
    cfg.height = 740;
    cfg.minWidth = 420;
    cfg.minHeight = 460;

    auto state = std::make_shared<DashboardState>();
    std::weak_ptr<UI::Text> bpLabelWeak;

    return ZenitExample::runApp(
        cfg,
        [state, &bpLabelWeak](UIContext &ctx, IBackend &) -> std::shared_ptr<Layout>
        {
            ZenitExample::loadDefaultFonts(ctx);

            CollectingDiagnosticSink styleSink;
            ZMarkup::loadStyleString(kStyle, ctx.theme, "15_grid_dashboard.zstyle",
                                     &styleSink, false, &ctx.markupRegistry());
            for (const auto &d : styleSink.diagnostics())
                std::fprintf(stderr, "[15_grid_dashboard][zstyle] %s\n", d.message.c_str());

            CollectingDiagnosticSink markupSink;
            auto ui = ZMarkup::build(kMarkup, ctx, &markupSink);
            for (const auto &d : markupSink.diagnostics())
                std::fprintf(stderr, "[15_grid_dashboard][zmarkup] %s\n", d.message.c_str());

            ui.root()->retainObject(state);
            bpLabelWeak = ui.ref<UI::Text>("bp-label");
            ZMarkup::WeakUINode uiWeak = ui.weak();

            auto syncControls = [uiWeak, state]()
            {
                auto locked = uiWeak.lock();
                if (!locked)
                    return;

                auto dash = locked->ref("dashboard");
                if (dash)
                {
                    dash->removeClass("preset-bento");
                    dash->removeClass("preset-equal");
                    dash->removeClass("preset-auto");
                    dash->removeClass("gaps-wide");
                    dash->removeClass("gaps-compact");

                    switch (state->preset)
                    {
                    case GridPreset::Bento:
                        dash->addClass("preset-bento");
                        break;
                    case GridPreset::Equal:
                        dash->addClass("preset-equal");
                        break;
                    case GridPreset::AutoMixed:
                        dash->addClass("preset-auto");
                        break;
                    }

                    if (state->gapMode == GapMode::WideCol)
                        dash->addClass("gaps-wide");
                    else if (state->gapMode == GapMode::Compact)
                        dash->addClass("gaps-compact");

                    if (state->rtl)
                        dash->addClass("rtl");
                    else
                        dash->removeClass("rtl");
                }

                if (auto b = locked->ref<UI::Button>("btn-bento"))
                    b->setChecked(state->preset == GridPreset::Bento);
                if (auto b = locked->ref<UI::Button>("btn-equal"))
                    b->setChecked(state->preset == GridPreset::Equal);
                if (auto b = locked->ref<UI::Button>("btn-auto"))
                    b->setChecked(state->preset == GridPreset::AutoMixed);

                if (auto b = locked->ref<UI::Button>("btn-gap-normal"))
                    b->setChecked(state->gapMode == GapMode::Normal);
                if (auto b = locked->ref<UI::Button>("btn-gap-wide"))
                    b->setChecked(state->gapMode == GapMode::WideCol);
                if (auto b = locked->ref<UI::Button>("btn-gap-compact"))
                    b->setChecked(state->gapMode == GapMode::Compact);

                if (auto b = locked->ref<UI::Button>("btn-rtl"))
                {
                    b->setChecked(state->rtl);
                    b->setText(state->rtl ? "Dir: RTL" : "Dir: LTR");
                }

                const char *tplStr = "230px repeat(2, 1fr)";
                if (state->preset == GridPreset::Equal)
                    tplStr = "repeat(4, 1fr)";
                else if (state->preset == GridPreset::AutoMixed)
                    tplStr = "auto 1fr 2fr";

                const char *gapStr = "col-gap: 14px | row-gap: 12px";
                if (state->gapMode == GapMode::WideCol)
                    gapStr = "col-gap: 26px | row-gap: 6px";
                else if (state->gapMode == GapMode::Compact)
                    gapStr = "col-gap: 6px | row-gap: 6px";

                locked->setTextRef(
                    "template-readout",
                    std::string("columns: ") + tplStr + " | " + gapStr + (state->rtl ? " | RTL" : " | LTR"));
            };

            ui.onClickRef("btn-bento", [state, syncControls]() {
                state->preset = GridPreset::Bento;
                syncControls();
            });
            ui.onClickRef("btn-equal", [state, syncControls]() {
                state->preset = GridPreset::Equal;
                syncControls();
            });
            ui.onClickRef("btn-auto", [state, syncControls]() {
                state->preset = GridPreset::AutoMixed;
                syncControls();
            });

            ui.onClickRef("btn-gap-normal", [state, syncControls]() {
                state->gapMode = GapMode::Normal;
                syncControls();
            });
            ui.onClickRef("btn-gap-wide", [state, syncControls]() {
                state->gapMode = GapMode::WideCol;
                syncControls();
            });
            ui.onClickRef("btn-gap-compact", [state, syncControls]() {
                state->gapMode = GapMode::Compact;
                syncControls();
            });

            ui.onClickRef("btn-rtl", [state, syncControls]() {
                state->rtl = !state->rtl;
                syncControls();
            });

            ui.onClickRef("btn-sim", [uiWeak, state]() {
                static constexpr float kCpu[4] = {0.42f, 0.78f, 0.55f, 0.24f};
                static constexpr float kSty[4] = {0.28f, 0.61f, 0.37f, 0.19f};
                static constexpr float kGpu[4] = {0.64f, 0.89f, 0.48f, 0.72f};
                static constexpr const char *kFrame[4] = {"1.4 ms", "2.8 ms", "1.9 ms", "1.1 ms"};
                static constexpr const char *kNodes[4] = {"1,284", "4,920", "2,410", "860"};

                state->simStep = (state->simStep + 1) % 4;
                const int s = state->simStep;
                if (auto locked = uiWeak.lock())
                {
                    if (auto bar = locked->ref<UI::ProgressBar>("bar-cpu"))
                        bar->setValue(kCpu[s]);
                    if (auto bar = locked->ref<UI::ProgressBar>("bar-style"))
                        bar->setValue(kSty[s]);
                    if (auto bar = locked->ref<UI::ProgressBar>("bar-gpu"))
                        bar->setValue(kGpu[s]);

                    locked->setTextRef("lbl-cpu", std::to_string(static_cast<int>(std::lround(kCpu[s] * 100.0f))) + "%");
                    locked->setTextRef("lbl-style", std::to_string(static_cast<int>(std::lround(kSty[s] * 100.0f))) + "%");
                    locked->setTextRef("lbl-gpu", std::to_string(static_cast<int>(std::lround(kGpu[s] * 100.0f))) + "%");
                    locked->setTextRef("kpi-frame", kFrame[s]);
                    locked->setTextRef("kpi-nodes", kNodes[s]);
                }
            });

            syncControls();
            return ui.root();
        },
        [state, &bpLabelWeak](UIContext &ctx, float)
        {
            const int w = static_cast<int>(std::lround(ctx.viewport.x));
            const int h = static_cast<int>(std::lround(ctx.viewport.y));
            if (w != state->lastVpW || h != state->lastVpH)
            {
                state->lastVpW = w;
                state->lastVpH = h;
                const char *bp = (w <= 620) ? "Compact (<= 620px: 1 col)"
                                            : ((w <= 900) ? "Medium (<= 900px: 2 cols)"
                                                          : "Desktop (> 900px)");
                if (auto lbl = bpLabelWeak.lock())
                    lbl->setText(std::to_string(w) + "x" + std::to_string(h) + " — " + bp);
            }
        });
}