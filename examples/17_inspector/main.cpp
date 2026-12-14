/**
 * \file main.cpp
 * \brief Example 17 — Runtime Visual Debugger (`ZenitUI::Inspector` / DevTools).
 */

#include "ExampleHost.hpp"
#include "Inspector.hpp"

#include <cstdio>
#include <memory>
#include <string>

using namespace ZenitUI;

static constexpr const char *kAppStyle = R"zs(
    :root {
        font: inter;
        font-size: 13px;
        letter-spacing: 0px;
        color: #E2E8F0;
        --accent: #3B82F6;
        --surface: #151B28;
        --border: #263147;
    }

    .app {
        width: 100%;
        height: 100%;
        padding: 14px;
        gap: 12px;
        background: #0D111A;
    }

    .topbar {
        width: 100%;
        padding: 10px 12px;
        gap: 8px;
        wrap: true;
        align-items: center;
        background: var(--surface);
        border-width: 1px;
        border-color: var(--border);
        radius: 8px;
    }

    .brand {
        font: inter-bold;
        font-size: 15px;
        color: #F8FAFC;
        grow: 1;
        min-width: 210px;
    }

    .topbar-actions {
        gap: 6px;
        wrap: true;
        align-items: center;
    }

    Button.action {
        padding: 6px 11px;
        radius: 6px;
        background: #1E293B;
        border-width: 1px;
        border-color: #334155;
        color: #E2E8F0;
        transition: background 0.14s ease-out;
        shrink: 0;
    }
    Button.action:hover {
        background: #2B3A52;
        border-color: #38BDF8;
    }
    Button.primary {
        background: var(--accent);
        border-color: #60A5FA;
        color: #FFFFFF;
    }
    Button.primary:hover {
        background: #2563EB;
    }

    .app-scroll {
        width: 100%;
        grow: 1;
        min-height: 0;
        overflow-x: hidden;
        overflow-y: auto;
    }

    .dashboard {
        width: 100%;
        grid-template-columns: repeat(2, 1fr);
        column-gap: 12px;
        row-gap: 12px;
    }

    @media (max-width: 780px) {
        .dashboard {
            grid-template-columns: 1fr;
        }
    }

    .card {
        padding: 14px;
        gap: 8px;
        radius: 8px;
        background: var(--surface);
        border-width: 1px;
        border-color: var(--border);
        box-shadow: 0px 6px 16px #00000055;
        min-width: 0;
    }
    .card.accent {
        border-color: var(--accent);
    }

    .card-title {
        font: inter-semibold;
        font-size: 14px;
        color: #F8FAFC;
    }

    .muted {
        font-size: 12px;
        color: #94A3B8;
    }

    .pill {
        padding: 4px 10px;
        radius: 999px;
        background: #1E293B;
        color: #7DD3FC;
        font-size: 11px;
    }

    .dyn-scroll {
        width: 100%;
        height: 190px;
        padding: 6px;
        radius: 6px;
        background: #0E131F;
        border-width: 1px;
        border-color: #202A3F;
        overflow-x: hidden;
        overflow-y: auto;
    }
)zs";

static constexpr const char *kAppMarkup = R"zm(
    VStack.app#app-root {
        HStack.topbar@topbar {
            Text.brand "ZenitUI 17 — DevTools Showcase"
            HStack.topbar-actions {
                Button.action.primary@btn-toggle-devtools "Toggle DevTools"
                Button.action@btn-pick "Pick Element"
                Button.action@btn-emit-diag "Emit Diagnostics"
                Button.action@btn-add-card "+ Item"
            }
        }

        ScrollView.app-scroll {
            Grid.dashboard@grid {
                VStack.card.accent#card-hero@card-hero {
                    Text.card-title "Inspectable Card"
                    Text.muted wrap="true" "Resize DevTools in Push mode to see @media (max-width: 780px) switch this grid to 1 column. Click any Computed row in Styles to edit it, or use element.style 'x' / Reset to undo."
                    HStack gap="8px" align-items="center" wrap="true" {
                        Text.pill#accent-pill@accent-pill "var(--accent)"
                        Toggle@sample-toggle checked="true"
                    }
                }

                VStack.card@card-controls {
                    Text.card-title "Interactive Widgets"
                    TextInput@sample-input placeholder="Type here while DevTools is open..."
                    Slider@sample-slider value="0.65"
                    ProgressBar@sample-progress value="0.65"
                }

                VStack.card@card-dynamic {
                    Text.card-title "Dynamic Subtree (Scrollable)"
                    Text.muted wrap="true" "Click '+ Item' in the header to append nodes at runtime; the list scrolls automatically and syncs live in Elements."
                    ScrollView.dyn-scroll@dynamic-scroll {
                        VStack@dynamic-list width="100%" gap="5px" {}
                    }
                }

                VStack.card@card-hidden-host {
                    Text.card-title "Hidden Node Demo"
                    Text.muted wrap="true" "Contains a hidden child you can inspect and reveal via Visible in Styles or the Hid filter in Elements."
                    Text.pill#hidden-badge@hidden-badge "I start hidden (setVisible(false))"
                }
            }
        }
    }
)zm";

int main()
{
    WindowConfig cfg;
    cfg.title = "ZenitUI 17 — DevTools Inspector";
    cfg.width = 1280;
    cfg.height = 760;
    cfg.minWidth = 680;
    cfg.minHeight = 460;

    auto backend = ZenitExample::createBackend();
    UIContext ctx;
    if (!backend->initAndBind(cfg, ctx))
        return 1;

    ZenitExample::loadDefaultFonts(ctx);

    InspectorConfig inspCfg;
    inspCfg.dock = InspectorDock::Right;
    inspCfg.initialSize = 400.0f;
    inspCfg.openOnAttach = true;
    inspCfg.shrinkAppViewport = true;
    Inspector inspector(inspCfg);
    inspector.loadFont(
        ZenitExample::assetPath("assets/fonts/Inter/Inter_18pt-Regular.ttf"),
        ZenitExample::assetPath("assets/fonts/Inter/Inter_18pt-SemiBold.ttf"));

    ZMarkup::loadStyleString(kAppStyle, ctx.theme, "17_inspector.zstyle",
                             &inspector.diagnosticSink(), false, &ctx.markupRegistry());
    auto ui = ZMarkup::build(kAppMarkup, ctx, &inspector.diagnosticSink());
    if (!ui.root())
    {
        backend->shutdown();
        return 1;
    }

    if (auto hidden = ui.ref("hidden-badge"))
        hidden->setVisible(false);

    if (auto slider = ui.ref<UI::Slider>("sample-slider"))
    {
        auto prog = ui.ref<UI::ProgressBar>("sample-progress");
        slider->onValueChanged = [prog](float v)
        {
            if (prog)
                prog->setValue(v);
        };
    }

    int dynamicCount = 0;
    ui.onClickRef("btn-toggle-devtools", [&inspector]() { inspector.toggle(); });
    ui.onClickRef("btn-pick", [&inspector]() { inspector.startPicking(); });
    ui.onClickRef("btn-emit-diag", [&inspector]()
    {
        Theme scratch;
        ZMarkup::loadStyleString("Button { colr: #FF0000; }", scratch,
                                 "demo_typo.zstyle", &inspector.diagnosticSink());
        ZMarkup::loadStyleString(".broken { padding: 12px;", scratch,
                                 "demo_syntax.zstyle", &inspector.diagnosticSink());
        inspector.addDiagnostic(makeDiagnostic(
            DiagnosticCode::UnusedVariable,
            DiagnosticSeverity::Info,
            {"17_inspector.zstyle", 8, 9, 8},
            "Sample info diagnostic logged from application"));
    });
    ui.onClickRef("btn-add-card", [&ui, &dynamicCount]()
    {
        if (auto list = ui.ref("dynamic-list"))
        {
            ++dynamicCount;
            auto item = UI::Text::create("Dynamic item #" + std::to_string(dynamicCount));
            item->addClass("pill");
            item->setRef("dyn-" + std::to_string(dynamicCount));
            list->addChild(item);
            if (auto scroll = ui.ref<UI::ScrollView>("dynamic-scroll"))
                scroll->scrollToBottom();
        }
    });

    ctx.mount(ui.root());
    inspector.attach(ctx);
    inspector.selectNode(ui.ref("accent-pill"));

    ZenitExample::runLoop(
        [&]() -> bool
        {
            if (!backend->pollFrame())
                return false;

            const float dt = backend->deltaTime();
            inspector.update(dt);
            ctx.runFrame(dt);

            backend->beginDraw(Color{13, 17, 26, 255});
            ctx.renderFrame();
            inspector.render();
            backend->endDraw();
            return true;
        },
        [&]()
        {
            inspector.detach();
            ctx.unmount();
            backend->shutdown();
        });

    return 0;
}