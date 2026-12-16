// @doc   Flagship ZenitUI showcase: live Dark/Light theming, ZMarkup prefabs & keyed Each, Bindable<T>, UTF-8 TextArea, 10k-row VirtualView, portals, filters, and CanvasLayout.
// @group grp_core grp_widgets grp_zmarkup grp_zstyle grp_anim grp_backends

#include "ExampleHost.hpp"
#include "ShowcaseApp.hpp"

#include <cmath>
#include <cstdio>
#include <string>

using namespace ZenitUI;

int main()
{
    auto backend = ZenitExample::createBackend();
    UIContext ctx;

    WindowConfig cfg;
    cfg.title = "ZenitUI — Showcase (" + std::string(backend->name()) + ")";
    cfg.width = 1180;
    cfg.height = 740;
    cfg.minWidth = 640;
    cfg.minHeight = 480;
    cfg.targetFps = 60;
    cfg.resizable = true;
    cfg.vsync = true;
    cfg.msaa = true;

    if (!backend->initAndBind(cfg, ctx))
    {
        std::fprintf(stderr, "[00_demo] Failed to initialize backend '%.*s'\n",
                     static_cast<int>(backend->name().size()), backend->name().data());
        return 1;
    }

    // 1. Load SIL OFL Inter font weights into the context's TextEngine.
    ZenitExample::loadDefaultFonts(ctx);

    auto &assets = backend->assets();

    // 2. Load shared nine-slice texture and post-processing shaders.
    const std::string shaderDir = ZenitExample::assetPath("assets/shaders");
    assets.loadTexture("npatches", ZenitExample::assetPath("assets/images/npatches_y.png"));
    ctx.loadEffectAsset("blur", shaderDir, "blur");
    ctx.loadEffectAsset("dropShadow", shaderDir, "drop_shadow");
    ctx.loadEffectAsset("hueShift", shaderDir, "hue_shift");
    ctx.loadEffectAsset("sepia", shaderDir, "sepia");;

    // 3. Register the custom `sepia` filter in FilterRegistry.
    ctx.filters.add(FilterDef{
        .name = "sepia",
        .shader = "sepia",
        .pattern = FilterPattern::SinglePass,
        .params = {{"amount", FilterParamType::Float, 0, 0.85f}},
    });

    // 4. Load the showcase stylesheet (co-located with the example).
    const std::string themePath = ZenitExample::assetPath("examples/00_demo/theme.zstyle");
    if (!ZMarkup::loadStyleFile(themePath, ctx.theme))
    {
        std::fprintf(stderr, "[00_demo] Failed to load %s\n", themePath.c_str());
        backend->shutdown();
        return 1;
    }

    // 5. Build the multi-view showcase app and run the backend-agnostic loop.
    ShowcaseApp app(ctx);
    auto root = app.root();
    ctx.mount(root);

    constexpr ZenitUI::Color kClearColor{0x11, 0x12, 0x17, 0xFF};
    float smoothedDt = 1.0f / 60.0f;

    ZenitExample::runLoop(
        [&]() -> bool
        {
            if (!backend->pollFrame())
                return false;

            const float dt = backend->deltaTime();
            smoothedDt = smoothedDt * 0.9f + dt * 0.1f;
            const int fps = (smoothedDt > 0.0001f) ? static_cast<int>(std::lround(1.0f / smoothedDt)) : 0;

            ctx.runFrame(dt);

            backend->beginDraw(kClearColor);
            ctx.renderFrame();
            backend->endDraw();

            app.tickStats(fps, dt * 1000.0f);
            return true;
        },
        [&]()
        {
            ctx.unmount();
            backend->shutdown();
        });

    return 0;
}