#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "ZMarkup.hpp"
#include "assets/DefaultAssetProvider.hpp"
#include "components/ImageContainer.hpp"

#include <cmath>
#include <cstdint>
#include <cstring>
#include <string_view>
#include <vector>

using namespace ZenitUI;
using namespace ZenitUI::UI;
using namespace ZenitUI::Test;

namespace
{
    // 100x50 SVG: left half solid red (#FF0000), right half transparent.
    constexpr std::string_view kHalfRedSvg =
        R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 50" width="100" height="50">)"
        R"(<rect x="0" y="0" width="50" height="50" fill="#FF0000"/>)"
        R"(</svg>)";

    // Square 64x64 solid blue SVG.
    constexpr std::string_view kBlueSquareSvg =
        R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 64 64">)"
        R"(<rect x="0" y="0" width="64" height="64" fill="#0066FF"/>)"
        R"(</svg>)";

    struct ScopedDefaultAssets
    {
        Env &env;
        IAssetProvider *prev{nullptr};
        DefaultAssetProvider provider;

        explicit ScopedDefaultAssets(Env &e)
            : env(e), prev(e.ctx.assets), provider(*e.ctx.renderer)
        {
            env.ctx.assets = &provider;
        }

        ~ScopedDefaultAssets()
        {
            if (env.ctx.renderer)
                env.ctx.svgCache.clear(*env.ctx.renderer);
            env.ctx.assets = prev;
        }
    };
} // namespace

TEST(SvgAssets, load_parse_rasterize_and_unload)
{
    Env env;
    ScopedDefaultAssets scoped(env);

    // Invalid inputs always fail cleanly.
    CHECK(!env.ctx.loadSvgFromMemory("", kHalfRedSvg.data(), kHalfRedSvg.size()).valid());
    CHECK(!env.ctx.loadSvgFromMemory("empty", nullptr, 0).valid());
    const std::string_view garbage = "not an svg at all";
    CHECK(!env.ctx.loadSvgFromMemory("bad", garbage.data(), garbage.size()).valid());

    SvgHandle h = env.ctx.loadSvgFromMemory("half_red", kHalfRedSvg.data(), kHalfRedSvg.size());

#if defined(ZENITUI_HAS_SVG) && ZENITUI_HAS_SVG
    CHECK(h.valid());
    CHECK_NEAR(h.width, 100.0f, 1e-3f);
    CHECK_NEAR(h.height, 50.0f, 1e-3f);
    CHECK(env.ctx.getSvg("half_red") == h);

    // Rasterize to 40x20 RGBA8 straight-alpha and verify pixel colors.
    std::vector<uint8_t> rgba;
    CHECK(env.ctx.assets->rasterizeSvg(h, 40, 20, rgba));
    CHECK(rgba.size() == 40u * 20u * 4u);

    // Pixel (10, 10) is inside the red left half.
    const size_t redIdx = (10u * 40u + 10u) * 4u;
    CHECK(rgba[redIdx + 0] == 255);
    CHECK(rgba[redIdx + 1] == 0);
    CHECK(rgba[redIdx + 2] == 0);
    CHECK(rgba[redIdx + 3] == 255);

    // Pixel (30, 10) is inside the transparent right half.
    const size_t emptyIdx = (10u * 40u + 30u) * 4u;
    CHECK(rgba[emptyIdx + 3] == 0);

    // Unload removes lookup and prevents further rasterization.
    env.ctx.unloadSvg("half_red");
    CHECK(!env.ctx.getSvg("half_red").valid());
    CHECK(!env.ctx.assets->rasterizeSvg(h, 40, 20, rgba));
#else
    CHECK(!h.valid());
    CHECK(!env.ctx.getSvg("half_red").valid());
    std::vector<uint8_t> rgba;
    CHECK(!env.ctx.assets->rasterizeSvg(SvgHandle{1, 100.0f, 50.0f}, 40, 20, rgba));
#endif
}

TEST(SvgCache, hit_miss_hidpi_eviction_and_invalidation)
{
    Env env;
    ScopedDefaultAssets scoped(env);

    SvgHandle h = env.ctx.loadSvgFromMemory("sq", kBlueSquareSvg.data(), kBlueSquareSvg.size());

#if defined(ZENITUI_HAS_SVG) && ZENITUI_HAS_SVG
    CHECK(h.valid());
    auto &cache = env.ctx.svgCache;
    cache.resetStats();
    cache.setMaxUnusedFrames(2);
    cache.setMaxEntries(2);

    // 1) First acquire at 1x -> miss.
    TextureHandle t1 = cache.acquire(*env.ctx.assets, *env.ctx.renderer, h, 32, 32);
    CHECK(t1.valid());
    CHECK(t1.width == 32 && t1.height == 32);
    CHECK(cache.size() == 1);
    CHECK(cache.stats().misses == 1);
    CHECK(cache.stats().hits == 0);

    // 2) Second acquire at same size -> hit, identical texture handle.
    TextureHandle t1Again = cache.acquire(*env.ctx.assets, *env.ctx.renderer, h, 32, 32);
    CHECK(t1Again.id == t1.id);
    CHECK(cache.stats().hits == 1);
    CHECK(cache.stats().misses == 1);

    // 3) HiDPI 2x acquire -> separate entry.
    TextureHandle t2 = cache.acquire(*env.ctx.assets, *env.ctx.renderer, h, 64, 64);
    CHECK(t2.valid());
    CHECK(t2.id != t1.id);
    CHECK(t2.width == 64 && t2.height == 64);
    CHECK(cache.size() == 2);
    CHECK(cache.stats().misses == 2);

    // 4) Exceeding maxEntries (2) evicts oldest entry.
    cache.trim(*env.ctx.renderer); // frame 1
    // Refresh t2 so t1 stays oldest.
    CHECK(cache.acquire(*env.ctx.assets, *env.ctx.renderer, h, 64, 64).id == t2.id);
    TextureHandle t3 = cache.acquire(*env.ctx.assets, *env.ctx.renderer, h, 96, 96);
    CHECK(t3.valid());
    CHECK(cache.size() == 2);
    CHECK(cache.stats().evictions >= 1);

    // 5) Unused entries are evicted after maxUnusedFrames (2).
    cache.trim(*env.ctx.renderer); // age 1
    cache.trim(*env.ctx.renderer); // age 2
    CHECK(cache.size() == 2);
    cache.trim(*env.ctx.renderer); // age 3 > 2 -> evict both
    CHECK(cache.size() == 0);

    // 6) unloadSvg immediately invalidates cached textures for that handle.
    CHECK(cache.acquire(*env.ctx.assets, *env.ctx.renderer, h, 48, 48).valid());
    CHECK(cache.size() == 1);
    env.ctx.unloadSvg("sq");
    CHECK(cache.size() == 0);
#else
    CHECK(!h.valid());
    CHECK(!env.ctx.svgCache.acquire(*env.ctx.assets, *env.ctx.renderer, h, 32, 32).valid());
#endif
}

TEST(SvgImageContainer, zmarkup_src_and_hidpi_caching)
{
    Env env;
    ScopedDefaultAssets scoped(env);

    SvgHandle h = env.ctx.loadSvgFromMemory("banner", kHalfRedSvg.data(), kHalfRedSvg.size());

    auto ui = ZMarkup::build(
        R"(VStack width="200px" height="200px" {
               ImageContainer@img src="banner" fit="contain" width="100px" height="100px"
           })",
        env.ctx);

    auto img = ui.ref<ImageContainer>("img");
    CHECK(img != nullptr);
    CHECK(img->getAsset() == "banner");
    CHECK(img->getObjectFit() == ObjectFit::Contain);

    env.ctx.svgCache.resetStats();
    env.frame(ui.root());

#if defined(ZENITUI_HAS_SVG) && ZENITUI_HAS_SVG
    CHECK(h.valid());
    CHECK(env.ctx.svgCache.size() == 1);
    CHECK(env.ctx.svgCache.stats().misses == 1);

    // Rendering a second frame at the same size must hit the cache (no re-rasterization).
    env.frame(ui.root());
    CHECK(env.ctx.svgCache.stats().misses == 1);
    CHECK(env.ctx.svgCache.stats().hits >= 1);

    // Direct setSvg() clears asset name and switches handle cleanly.
    SvgHandle sq = env.ctx.loadSvgFromMemory("sq", kBlueSquareSvg.data(), kBlueSquareSvg.size());
    img->setSvg(sq);
    CHECK(img->getSvg() == sq);
    CHECK(img->getAsset().empty());
    env.frame(ui.root());
    CHECK(env.ctx.svgCache.size() == 2);
#else
    CHECK(!h.valid());
    CHECK(env.ctx.svgCache.size() == 0);
#endif
}