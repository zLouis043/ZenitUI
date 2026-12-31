// @doc   Vector SVG icons and graphics with HiDPI on-demand rasterization, ObjectFit modes, live tinting, ZMarkup src binding, and SvgCache telemetry.
// @group grp_widgets grp_zmarkup

/**
 * \file main.cpp
 * \brief Example 19 — Vector SVG icons, HiDPI rasterization, ObjectFit, tinting, and `SvgCache`.
 *
 * \par What this example demonstrates
 * Loading inline vector SVG assets via `UIContext::loadSvgFromMemory()`, binding
 * them declaratively in ZMarkup with `ImageContainer src="..."`, switching
 * `ObjectFit` modes (`fill`, `contain`, `cover`, `none`, `scale-down`), scaling
 * smoothly at crisp native HiDPI resolution, applying live ZStyle `tint` colors
 * to monochrome vector icons, and inspecting `UIContext::svgCache` telemetry.
 */

#include "ExampleHost.hpp"

#include <cmath>
#include <iomanip>
#include <memory>
#include <sstream>
#include <string>
#include <string_view>

using namespace ZenitUI;
using ZenitUI::UI::ObjectFit;

// ---- Inline vector SVG assets (zero external files required) ----

static constexpr std::string_view kSvgLogo = R"svg(
<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 128 128">
  <defs>
    <linearGradient id="bg" x1="0" y1="0" x2="1" y2="1">
      <stop offset="0%" stop-color="#38BDF8"/>
      <stop offset="100%" stop-color="#6366F1"/>
    </linearGradient>
    <linearGradient id="bolt" x1="0" y1="0" x2="0" y2="1">
      <stop offset="0%" stop-color="#FFFFFF"/>
      <stop offset="100%" stop-color="#E0F2FE"/>
    </linearGradient>
  </defs>
  <rect x="6" y="6" width="116" height="116" rx="28" fill="url(#bg)"/>
  <circle cx="64" cy="64" r="42" fill="none" stroke="#FFFFFF" stroke-opacity="0.25" stroke-width="4"/>
  <path d="M72 26 L38 70 H62 L56 102 L90 58 H66 Z" fill="url(#bolt)"/>
</svg>
)svg";

// 2:1 wide vector illustration so ObjectFit modes (fill/contain/cover/none/scale-down) are obvious.
static constexpr std::string_view kSvgBanner = R"svg(
<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 240 120">
  <defs>
    <linearGradient id="sky" x1="0" y1="0" x2="1" y2="1">
      <stop offset="0%" stop-color="#0EA5E9"/>
      <stop offset="55%" stop-color="#6366F1"/>
      <stop offset="100%" stop-color="#EC4899"/>
    </linearGradient>
  </defs>
  <rect x="0" y="0" width="240" height="120" rx="14" fill="url(#sky)"/>
  <circle cx="188" cy="36" r="18" fill="#FDE047" fill-opacity="0.92"/>
  <path d="M0 98 L58 46 L108 82 L152 40 L240 104 L240 120 L0 120 Z" fill="#0F172A" fill-opacity="0.45"/>
  <path d="M0 108 L44 68 L94 98 L166 56 L240 112 L240 120 L0 120 Z" fill="#0F172A" fill-opacity="0.72"/>
  <rect x="14" y="14" width="66" height="22" rx="11" fill="#FFFFFF" fill-opacity="0.22"/>
  <circle cx="27" cy="25" r="5" fill="#FFFFFF"/>
  <rect x="38" y="22" width="32" height="6" rx="3" fill="#FFFFFF" fill-opacity="0.88"/>
</svg>
)svg";

// Monochrome white icons designed to be dynamically recolored via ZStyle `tint`.
static constexpr std::string_view kSvgStar = R"svg(
<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24">
  <path fill="#FFFFFF" d="M12 2.2l2.92 5.91 6.53.95-4.72 4.6 1.11 6.5L12 17.1l-5.84 3.06 1.11-6.5-4.72-4.6 6.53-.95L12 2.2z"/>
</svg>
)svg";

static constexpr std::string_view kSvgShield = R"svg(
<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24">
  <path fill="#FFFFFF" d="M12 2L4 5.4v5.3c0 5.1 3.4 9.8 8 11.3 4.6-1.5 8-6.2 8-11.3V5.4L12 2zm-1.2 13.6L7.4 12.2l1.4-1.4 2 2 4.5-4.5 1.4 1.4-5.9 5.9z"/>
</svg>
)svg";

static constexpr std::string_view kSvgSpark = R"svg(
<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24">
  <path fill="#FFFFFF" d="M12 2l2.2 6.8L21 11l-6.8 2.2L12 20l-2.2-6.8L3 11l6.8-2.2L12 2z"/>
</svg>
)svg";

static constexpr const char *kStyle = R"zs(
    :root {
        font: inter;
        font-size: 14px;
        color: #E2E8F0;
    }

    .page {
        width: 100%;
        height: 100%;
        background: #0D1117;
        padding: 24px;
        overflow-x: hidden;
        overflow-y: auto;
    }

    .shell {
        width: 100%;
        max-width: 900px;
        margin: auto;
        gap: 16px;
    }

    .card {
        width: 100%;
        background: #151B26;
        border-width: 1px;
        border-color: #263145;
        radius: 14px;
        padding: 20px;
        gap: 14px;
    }

    .title {
        font: inter-bold;
        font-size: 24px;
        color: #F8FAFC;
    }

    .section-title {
        font: inter-semibold;
        font-size: 15px;
        color: #F1F5F9;
    }

    .muted {
        font-size: 13px;
        color: #94A3B8;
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

    .warn-box {
        width: 100%;
        background: #3B1F16;
        border-width: 1px;
        border-color: #B45309;
        radius: 10px;
        padding: 12px 16px;
        color: #FDE68A;
    }

    .preview-stage {
        width: 100%;
        min-height: 220px;
        background: #0B0F17;
        border-width: 1px;
        border-color: #263145;
        radius: 12px;
        padding: 16px;
        justify: center;
        align-items: center;
    }

    .preview-frame {
        background: #111827;
        border-width: 1px;
        border-color: #38BDF8;
        overflow: hidden;
    }

    .icon-tile {
        background: #111622;
        border-width: 1px;
        border-color: #253046;
        radius: 12px;
        padding: 14px 18px;
        gap: 8px;
        align-items: center;
    }

    .tint-white   { tint: #F8FAFC; }
    .tint-sky     { tint: #38BDF8; }
    .tint-emerald { tint: #34D399; }
    .tint-amber   { tint: #FBBF24; }
    .tint-rose    { tint: #FB7185; }

    Button.chip {
        padding: 7px 13px;
        radius: 8px;
        background: #1B2333;
        border-width: 1px;
        border-color: #2E3B55;
        color: #CBD5E1;
        cursor: pointer;
        transition-time: 0.12;
    }
    Button.chip:hover {
        border-color: #4B6088;
        color: #FFFFFF;
    }
    Button.chip.active {
        background: #1E3A5F;
        border-color: #38BDF8;
        color: #7DD3FC;
    }

    .stats-bar {
        width: 100%;
        background: #101520;
        border-width: 1px;
        border-color: #232E42;
        radius: 10px;
        padding: 10px 14px;
        justify: space-between;
        align-items: center;
        wrap: true;
        gap: 10px;
    }
)zs";

static constexpr const char *kMarkup = R"zm(
    ScrollView.page {
        VStack.shell {
            HStack width="100%" justify="space-between" align-items="center" wrap="true" gap="12px" {
                HStack flex="1" min-width="220px" gap="14px" align-items="center" {
                    ImageContainer src="logo" fit="contain" width="52px" height="52px"
                    VStack flex="1" min-width="0px" gap="2px" {
                        Text.title wrap="true" "Vector SVG & HiDPI Cache"
                        Text.muted wrap="true" "Crisp LunaSVG rasterization on demand with ObjectFit and live tinting."
                    }
                }
                HStack gap="8px" wrap="true" {
                    Text.badge@backend ""
                    Text.badge@svgSupport ""
                }
            }

            If@svgDisabled {
                VStack.warn-box {
                    Text wrap="true" "This binary was built with ZENITUI_ENABLE_SVG=0 (e.g. lite profile). Rebuild with -DZENITUI_ENABLE_SVG=ON to render SVG vector assets."
                }
            }

            VStack.card {
                HStack width="100%" justify="space-between" align-items="center" wrap="true" gap="8px" {
                    Text.section-title wrap="true" flex="1" min-width="180px" "1. ObjectFit & Dynamic Resolution (240x120 vector banner)"
                    Text.muted@boxLabel wrap="true" "Box: 240x180 px | Fit: contain"
                }

                HStack width="100%" gap="8px" wrap="true" align-items="center" {
                    Text.muted "Fit:"
                    Button.chip@fitFill "fill"
                    Button.chip.active@fitContain "contain"
                    Button.chip@fitCover "cover"
                    Button.chip@fitNone "none"
                    Button.chip@fitScaleDown "scale-down"
                }

                HStack width="100%" gap="8px" wrap="true" align-items="center" {
                    Text.muted "Box size:"
                    Button.chip@szSmall "120x90"
                    Button.chip.active@szMed "240x180"
                    Button.chip@szLarge "360x220"
                    Button.chip@szTall "180x220"
                }

                VStack.preview-stage {
                    VStack.preview-frame@previewFrame width="240px" height="180px" {
                        ImageContainer@bannerImg src="banner" fit="contain" width="100%" height="100%"
                    }
                }
            }

            VStack.card {
                HStack width="100%" justify="space-between" align-items="center" wrap="true" gap="8px" {
                    Text.section-title wrap="true" flex="1" min-width="180px" "2. Monochrome Vector Icons + Live ZStyle Tint"
                    HStack gap="8px" wrap="true" {
                        Button.chip.active@tSky "Sky"
                        Button.chip@tEmerald "Emerald"
                        Button.chip@tAmber "Amber"
                        Button.chip@tRose "Rose"
                        Button.chip@tWhite "White"
                    }
                }

                HStack width="100%" gap="14px" wrap="true" align-items="center" {
                    VStack.icon-tile {
                        ImageContainer.tint-sky@iconStar src="star" fit="contain" width="32px" height="32px"
                        Text.muted "32px"
                    }
                    VStack.icon-tile {
                        ImageContainer.tint-sky@iconShield src="shield" fit="contain" width="48px" height="48px"
                        Text.muted "48px"
                    }
                    VStack.icon-tile {
                        ImageContainer.tint-sky@iconSpark src="spark" fit="contain" width="64px" height="64px"
                        Text.muted "64px"
                    }
                    VStack.icon-tile {
                        ImageContainer src="logo" fit="contain" width="64px" height="64px"
                        Text.muted "Full-color 64px"
                    }
                }
            }

            HStack.stats-bar {
                Text.muted@cacheStats wrap="true" flex="1" min-width="180px" "SvgCache: waiting..."
                Button.chip@clearCache "Clear SvgCache"
            }
        }
    }
)zm";

namespace
{
    struct DemoState
    {
        ObjectFit fit{ObjectFit::Contain};
        int boxW{240};
        int boxH{180};
        std::string tintClass{"tint-sky"};
        Bindable<bool> svgDisabled{false};
        std::weak_ptr<UI::Text> statsText;
        std::string lastStats;
    };

    const char *fitLabel(ObjectFit f)
    {
        switch (f)
        {
        case ObjectFit::Fill:      return "fill";
        case ObjectFit::Contain:   return "contain";
        case ObjectFit::Cover:     return "cover";
        case ObjectFit::None:      return "none";
        case ObjectFit::ScaleDown: return "scale-down";
        }
        return "contain";
    }
} // namespace

int main()
{
    WindowConfig cfg;
    cfg.title = "ZenitUI 19 — Vector SVG & HiDPI Cache";
    cfg.width = 980;
    cfg.height = 760;
    cfg.minWidth = 460;
    cfg.minHeight = 480;

    auto state = std::make_shared<DemoState>();

    return ZenitExample::runApp(
        cfg,
        [state](UIContext &ctx, IBackend &backend) -> std::shared_ptr<Layout>
        {
            ZenitExample::loadDefaultFonts(ctx);
            ZMarkup::loadStyleString(kStyle, ctx.theme);

            ctx.loadSvgFromMemory("logo", kSvgLogo.data(), kSvgLogo.size());
            ctx.loadSvgFromMemory("banner", kSvgBanner.data(), kSvgBanner.size());
            ctx.loadSvgFromMemory("star", kSvgStar.data(), kSvgStar.size());
            ctx.loadSvgFromMemory("shield", kSvgShield.data(), kSvgShield.size());
            ctx.loadSvgFromMemory("spark", kSvgSpark.data(), kSvgSpark.size());

            auto ui = ZMarkup::build(kMarkup, ctx);
            ui.root()->retainObject(state);

#if defined(ZENITUI_HAS_SVG) && ZENITUI_HAS_SVG
            state->svgDisabled.set(false);
            ui.setTextRef("svgSupport", "SVG: LunaSVG");
#else
            state->svgDisabled.set(true);
            ui.setTextRef("svgSupport", "SVG: Disabled");
#endif
            ui.bindCondition("svgDisabled", state->svgDisabled, true);
            ui.setTextRef("backend", std::string("Backend: ") + std::string(backend.name()));
            state->statsText = ui.ref<UI::Text>("cacheStats");

            ZMarkup::WeakUINode uiWeak = ui.weak();

            auto syncPreview = [state, uiWeak]()
            {
                auto locked = uiWeak.lock();
                if (!locked)
                    return;

                if (auto img = locked->ref<UI::ImageContainer>("bannerImg"))
                    img->setObjectFit(state->fit);
                if (auto frame = locked->ref<Layout>("previewFrame"))
                    frame->size(Px(static_cast<float>(state->boxW)), Px(static_cast<float>(state->boxH)));

                locked->setTextRef("boxLabel",
                                   "Box: " + std::to_string(state->boxW) + "x" + std::to_string(state->boxH) +
                                       " px | Fit: " + fitLabel(state->fit));

                locked->toggleClassRef("fitFill", "active", state->fit == ObjectFit::Fill);
                locked->toggleClassRef("fitContain", "active", state->fit == ObjectFit::Contain);
                locked->toggleClassRef("fitCover", "active", state->fit == ObjectFit::Cover);
                locked->toggleClassRef("fitNone", "active", state->fit == ObjectFit::None);
                locked->toggleClassRef("fitScaleDown", "active", state->fit == ObjectFit::ScaleDown);

                locked->toggleClassRef("szSmall", "active", state->boxW == 120 && state->boxH == 90);
                locked->toggleClassRef("szMed", "active", state->boxW == 240 && state->boxH == 180);
                locked->toggleClassRef("szLarge", "active", state->boxW == 360 && state->boxH == 220);
                locked->toggleClassRef("szTall", "active", state->boxW == 180 && state->boxH == 220);
            };

            auto setTint = [state, uiWeak](const std::string &cls)
            {
                state->tintClass = cls;
                auto locked = uiWeak.lock();
                if (!locked)
                    return;

                static constexpr const char *kTintClasses[] = {
                    "tint-white", "tint-sky", "tint-emerald", "tint-amber", "tint-rose"};
                static constexpr const char *kIconRefs[] = {
                    "iconStar", "iconShield", "iconSpark"};

                for (const char *refName : kIconRefs)
                {
                    if (auto icon = locked->ref<UI::ImageContainer>(refName))
                    {
                        for (const char *c : kTintClasses)
                            icon->removeClass(c);
                        icon->addClass(cls);
                    }
                }

                locked->toggleClassRef("tWhite", "active", cls == "tint-white");
                locked->toggleClassRef("tSky", "active", cls == "tint-sky");
                locked->toggleClassRef("tEmerald", "active", cls == "tint-emerald");
                locked->toggleClassRef("tAmber", "active", cls == "tint-amber");
                locked->toggleClassRef("tRose", "active", cls == "tint-rose");
            };

            ui.onClickRef("fitFill", [state, syncPreview]() { state->fit = ObjectFit::Fill; syncPreview(); });
            ui.onClickRef("fitContain", [state, syncPreview]() { state->fit = ObjectFit::Contain; syncPreview(); });
            ui.onClickRef("fitCover", [state, syncPreview]() { state->fit = ObjectFit::Cover; syncPreview(); });
            ui.onClickRef("fitNone", [state, syncPreview]() { state->fit = ObjectFit::None; syncPreview(); });
            ui.onClickRef("fitScaleDown", [state, syncPreview]() { state->fit = ObjectFit::ScaleDown; syncPreview(); });

            ui.onClickRef("szSmall", [state, syncPreview]() { state->boxW = 120; state->boxH = 90; syncPreview(); });
            ui.onClickRef("szMed", [state, syncPreview]() { state->boxW = 240; state->boxH = 180; syncPreview(); });
            ui.onClickRef("szLarge", [state, syncPreview]() { state->boxW = 360; state->boxH = 220; syncPreview(); });
            ui.onClickRef("szTall", [state, syncPreview]() { state->boxW = 180; state->boxH = 220; syncPreview(); });

            ui.onClickRef("tWhite", [setTint]() { setTint("tint-white"); });
            ui.onClickRef("tSky", [setTint]() { setTint("tint-sky"); });
            ui.onClickRef("tEmerald", [setTint]() { setTint("tint-emerald"); });
            ui.onClickRef("tAmber", [setTint]() { setTint("tint-amber"); });
            ui.onClickRef("tRose", [setTint]() { setTint("tint-rose"); });

            ui.onClickRef("clearCache", [&ctx]()
            {
                if (ctx.renderer)
                {
                    ctx.svgCache.clear(*ctx.renderer);
                    ctx.svgCache.resetStats();
                }
            });

            syncPreview();
            return ui.root();
        },
        [state](UIContext &ctx, float)
        {
            const auto &st = ctx.svgCache.stats();
            std::ostringstream oss;
            oss << "SvgCache: " << ctx.svgCache.size() << " cached textures | "
                << st.hits << " hits | "
                << st.misses << " misses | "
                << st.evictions << " evictions | "
                << "DPI: " << std::fixed << std::setprecision(2) << ctx.effectivePixelScale() << "x";
            const std::string line = oss.str();
            if (line != state->lastStats)
            {
                state->lastStats = line;
                if (auto lbl = state->statsText.lock())
                    lbl->setText(line);
            }
        });
}