/**
 * \file main.cpp
 * \brief Example 01 — Minimal declarative ZenitUI application (ZMarkup, ZStyle, `@ref`, unified asset API).
 *
 * \par What this example demonstrates
 * The smallest idiomatic explicit-context setup: hosting a backend-agnostic app via
 * `IBackend` + `UIContext`, loading fonts through the unified `UIContext` asset
 * API, styling a card with ZStyle, and wiring C++ logic to ZMarkup nodes using
 * `@ref` handles instead of `#id` CSS selectors.
 *
 * \par How it works
 * 1. `ZenitExample::runApp()` initializes the active `IBackend` (GLFW, SDL3,
 *    Raylib, or any registered host) and binds it to an isolated `UIContext`.
 * 2. `loadDefaultFonts()` registers the Inter family via `ctx.loadFont()` and
 *    assigns the fallback with `ctx.setDefaultFont()`.
 * 3. `ZMarkup::loadStyleString()` parses the stylesheet into `ctx.theme`, and
 *    `ZMarkup::build(kMarkup, ctx)` instantiates the tree using the context's
 *    private `ZMarkup::Registry`.
 * 4. C++ callbacks (`onClickRef`) hold `std::weak_ptr<UI::Text>` handles to
 *    avoid `shared_ptr` reference cycles with the UI tree.
 *
 * \par Expected behavior
 * A centered dark card displays the active backend name, a live click counter,
 * and two buttons (`+1 Click` and `Reset`). Hovering and pressing buttons
 * smoothly animates background color and scale (`transition-time: 0.12`,
 * `ease: ease-out-quad`), while the pointer switches to `CursorShape::Pointer`.
 * Resizing the window keeps the card centered and wraps text cleanly.
 *
 * \par ZenitUI features used
 * - Per-instance `UIContext` and unified `IBackend` lifecycle (`initAndBind`, `mount`, `runFrame`, `renderFrame`)
 * - Unified asset facade (`ctx.loadFont`, `ctx.setDefaultFont`)
 * - Declarative `ZMarkup` (`VStack`, `HStack`, `Text`, `Button`, `@ref`, `wrap="true"`)
 * - `ZStyle` `:root` inheritance, `:hover` / `:pressed` pseudo-classes, transitions, `scale`, and `cursor: pointer`
 * - `UINode` `@ref` helpers (`setTextRef`, `onClickRef`, `ref<T>`)
 */

#include "ExampleHost.hpp"

#include <memory>
#include <string>

using namespace ZenitUI;

static constexpr const char *kStyle = R"zs(
    :root {
        font: inter;
        font-size: 15px;
        letter-spacing: 0px;
        color: #E6E8F0;
    }

    .page {
        width: 100%;
        height: 100%;
        justify: center;
        align-items: center;
        background: #0F1117;
        padding: 24px;
    }

    .card {
        width: 100%;
        max-width: 480px;
        background: #171A23;
        border-width: 1px;
        border-color: #2A3040;
        radius: 14px;
        padding: 28px;
        gap: 18px;
    }

    .badge {
        background: #1E293B;
        border-width: 1px;
        border-color: #334155;
        radius: 999px;
        padding: 4px 12px;
        font-size: 12px;
        color: #7DD3FC;
    }

    .title {
        font: inter-bold;
        font-size: 26px;
        color: #F8FAFC;
    }

    .subtitle {
        font-size: 14px;
        color: #94A3B8;
    }

    .counter-box {
        width: 100%;
        background: #11141C;
        border-width: 1px;
        border-color: #252B3B;
        radius: 10px;
        padding: 18px;
        gap: 14px;
        wrap: true;
        justify: space-between;
        align-items: center;
    }

    .counter-value {
        font: inter-bold;
        font-size: 32px;
        color: #38BDF8;
    }

    Button.btn {
        padding: 10px 18px;
        radius: 8px;
        background: #2563EB;
        border-width: 1px;
        border-color: #3B82F6;
        color: #FFFFFF;
        cursor: pointer;
        transition-time: 0.12;
        ease: ease-out-quad;
    }
    Button.btn:hover {
        background: #3B82F6;
    }
    Button.btn:pressed {
        background: #1D4ED8;
        scale: 0.98;
    }

    Button.btn-ghost {
        padding: 10px 16px;
        radius: 8px;
        background: #1E2230;
        border-width: 1px;
        border-color: #333B4F;
        color: #CBD5E1;
        cursor: pointer;
        transition-time: 0.12;
    }
    Button.btn-ghost:hover {
        background: #282E40;
        color: #FFFFFF;
    }
)zs";

static constexpr const char *kMarkup = R"zm(
    VStack.page {
        VStack.card {
            HStack width="100%" justify="space-between" align-items="center" wrap="true" gap="8px" {
                Text.badge "ZenitUI 1.0"
                Text.badge@backend ""
            }

            VStack width="100%" gap="6px" {
                Text.title wrap="true" "Hello, ZenitUI"
                Text.subtitle wrap="true" "Declarative ZMarkup + ZStyle with zero global singletons and unified asset API."
            }

            HStack.counter-box {
                VStack gap="2px" {
                    Text.subtitle "Interactive Clicks"
                    Text.counter-value@count "0"
                }
                HStack gap="10px" align-items="center" {
                    Button.btn@inc "+1 Click"
                    Button.btn-ghost@reset "Reset"
                }
            }

            Text.subtitle@status wrap="true" "Ready — click the button or resize the window."
        }
    }
)zm";

int main()
{
    WindowConfig cfg;
    cfg.title = "ZenitUI 01 — Hello Markup";
    cfg.width = 760;
    cfg.height = 520;
    cfg.minWidth = 380;
    cfg.minHeight = 360;

    return ZenitExample::runApp(cfg, [](UIContext &ctx, IBackend &backend) -> std::shared_ptr<Layout> {
        ZenitExample::loadDefaultFonts(ctx);
        ZMarkup::loadStyleString(kStyle, ctx.theme);

        auto ui = ZMarkup::build(kMarkup, ctx);
        ui.setTextRef("backend", std::string("Backend: ") + std::string(backend.name()));

        auto clicks = std::make_shared<int>(0);
        std::weak_ptr<UI::Text> countLbl = ui.ref<UI::Text>("count");
        std::weak_ptr<UI::Text> statusLbl = ui.ref<UI::Text>("status");

        auto refresh = [clicks, countLbl, statusLbl](const std::string &msg) {
            if (auto c = countLbl.lock())
                c->setText(std::to_string(*clicks));
            if (auto s = statusLbl.lock())
                s->setText(msg);
        };

        ui.onClickRef("inc", [clicks, refresh]() {
            ++(*clicks);
            refresh("Button clicked " + std::to_string(*clicks) + " time(s).");
        });

        ui.onClickRef("reset", [clicks, refresh]() {
            *clicks = 0;
            refresh("Counter reset to zero.");
        });

        return ui.root();
    });
}