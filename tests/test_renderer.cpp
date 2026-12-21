#include "TestFramework.hpp"
#include "render/Renderer.hpp"
#include "assets/DefaultAssetProvider.hpp"

#include <cstring>
#include <unordered_map>

using namespace ZenitUI;

namespace
{
	class MockGpuBackend final : public IGpuBackend
	{
	public:
		GpuCapabilities caps{};
		bool originBottomLeft{false};
		uint32_t nextId{1};
		int submitCount{0};
		void *lastNativeCtx{nullptr};
		RenderFrameData lastSubmitted{};
		std::unordered_map<uint32_t, TextureHandle> targetTexMap;
		UniformLayout nextReflectedLayout{};
		bool lastCreatedBinary{false};

		MockGpuBackend()
		{
			caps.shaderLanguage = ShaderLanguage::GLSL330;
			caps.supportsEffects = true;
			caps.supportsNestedTargets = true;
			caps.supportsTargetSubRect = true;
			caps.supportsNativeReflection = true;
			caps.supportsGpuSdf = true;
			caps.uniformAlignment = 256;
		}

		std::string_view name() const override { return "MockGpuBackend"; }
		GpuCapabilities capabilities() const override { return caps; }

		TextureHandle createTexture(int w, int h, const uint8_t * /*rgba*/) override
		{
			if (w <= 0 || h <= 0)
				return {};
			return {nextId++, w, h};
		}
		void destroyTexture(TextureHandle /*t*/) override {}

		TargetHandle createTarget(int w, int h) override
		{
			if (w <= 0 || h <= 0)
				return {};
			const uint32_t id = nextId++;
			targetTexMap[id] = TextureHandle{nextId++, w, h};
			return {id, w, h};
		}
		void destroyTarget(TargetHandle t) override { targetTexMap.erase(t.id); }
		TextureHandle targetTexture(TargetHandle t) const override
		{
			if (auto it = targetTexMap.find(t.id); it != targetTexMap.end())
				return it->second;
			return {};
		}
		bool targetsOriginBottomLeft() const noexcept override { return originBottomLeft; }

		EffectHandle createEffect(const EffectDesc &desc, UniformLayout *outReflected) override
		{
			lastCreatedBinary = desc.isBinary();
			if (outReflected && desc.layout.fields.empty())
				*outReflected = nextReflectedLayout;
			return {nextId++};
		}
		void destroyEffect(EffectHandle /*e*/) override {}

		void submit(const RenderFrameData &frame, void *nativeCtx) override
		{
			++submitCount;
			lastNativeCtx = nativeCtx;
			lastSubmitted = frame;
		}
	};
} // namespace

TEST(Renderer, batches_sdf_shapes_shadows_and_text_in_single_draw_call)
{
	MockGpuBackend gpu;
	Renderer r(gpu);
	r.setFramebufferSize(1280, 720);
	r.setDpiScale(1.0f);

	TextureHandle glyphAtlas = r.createTexture(256, 256);

	int dummyNativeCtx = 42;
	r.setNativeFrameContext(&dummyNativeCtx);
	r.beginFrame();

	// Shadow -> Rounded Card -> Border -> Glyph Quad (atlasTex) -> Circle -> Glyph Quad (atlasTex)
	r.drawBoxShadow({10, 10, 120, 60}, 8.0f, {0, 4}, 12.0f, Color{0, 0, 0, 120});
	r.fillRoundedRect({10, 10, 120, 60}, 8.0f, Colors::White);
	r.strokeRoundedRect({10, 10, 120, 60}, 8.0f, 2.0f, Colors::Black);
	r.drawTexture(glyphAtlas, {0, 0, 16, 16}, {20, 20, 16, 16}, Colors::Black);
	r.fillCircle({100, 40}, 8.0f, Colors::Red);
	r.drawTexture(glyphAtlas, {16, 0, 16, 16}, {36, 20, 16, 16}, Colors::Black);

	r.endFrame();

	CHECK(gpu.submitCount == 1);
	CHECK(gpu.lastNativeCtx == &dummyNativeCtx);
	CHECK(gpu.lastSubmitted.passes.size() == 1);
	CHECK(gpu.lastSubmitted.draws.size() == 1);
	CHECK(gpu.lastSubmitted.draws[0].texture.id == glyphAtlas.id);
	CHECK(gpu.lastSubmitted.draws[0].indexCount == 36); // 6 quads * 6 indices
}

TEST(Renderer, orders_offscreen_passes_before_parent_and_splits_on_target_reuse)
{
	MockGpuBackend gpu;
	Renderer r(gpu);
	r.setFramebufferSize(800, 600);

	TargetHandle targetA = r.createTarget(200, 100);
	CHECK(targetA.valid());

	r.beginFrame();

	// 1) Draw into off-screen targetA -> sample it into Main
	r.pushTarget(targetA);
	r.fillRoundedRect({0, 0, 200, 100}, 6.0f, Colors::Blue);
	r.popTarget();
	r.drawTarget(targetA, {10, 10, 200, 100}, Colors::White);

	// 2) Reuse the SAME targetA in the same frame (write-after-read hazard)
	r.pushTarget(targetA);
	r.fillRect({0, 0, 200, 100}, Colors::Red);
	r.popTarget();
	r.drawTarget(targetA, {250, 10, 200, 100}, Colors::White);

	r.endFrame();

	// Expected topological pass order:
	// [0] targetA (clear=true)
	// [1] Main segment 1 (reads first targetA, clear=false)
	// [2] targetA reused (clear=true)
	// [3] Main segment 2 (reads second targetA, clear=false)
	const auto &passes = gpu.lastSubmitted.passes;
	CHECK(passes.size() == 4);
	CHECK(passes[0].target.id == targetA.id && passes[0].clear);
	CHECK(!passes[1].target.valid() && !passes[1].clear);
	CHECK(passes[2].target.id == targetA.id && passes[2].clear);
	CHECK(!passes[3].target.valid() && !passes[3].clear);
}

TEST(Renderer, snapshots_aligned_uniforms_and_extra_textures_per_draw)
{
	MockGpuBackend gpu;
	gpu.nextReflectedLayout.blockSize = 16;
	gpu.nextReflectedLayout.fields.push_back({"intensity", 0, 4, UniformFieldType::Float});
	gpu.nextReflectedLayout.fields.push_back({"center", 8, 8, UniformFieldType::Vec2});
	gpu.nextReflectedLayout.extraTextures.push_back({"u_Noise", 0});

	Renderer r(gpu);
	r.setFramebufferSize(640, 480);

	EffectHandle fx = r.createEffect("/* dummy fs */");
	TextureHandle noiseTex = r.createTexture(64, 64);
	r.setEffectTexture(fx, "u_Noise", noiseTex);

	r.beginFrame();
	r.pushEffect(fx);

	r.setEffectFloat(fx, "intensity", 0.25f);
	r.setEffectVec2(fx, "center", {0.5f, 0.75f});
	r.fillRect({0, 0, 50, 50}, Colors::White);

	r.setEffectFloat(fx, "intensity", 0.90f);
	r.fillRect({60, 0, 50, 50}, Colors::White);

	r.popEffect();
	r.endFrame();

	const auto &draws = gpu.lastSubmitted.draws;
	CHECK(draws.size() == 2);
	CHECK(draws[0].uniformOffset == 0);
	CHECK(draws[1].uniformOffset == 256); // aligned to GpuCapabilities::uniformAlignment
	CHECK(draws[0].extraTextures[0].id == noiseTex.id);

	float v0 = 0.0f, v1 = 0.0f;
	std::memcpy(&v0, gpu.lastSubmitted.uniformData.data() + draws[0].uniformOffset, sizeof(float));
	std::memcpy(&v1, gpu.lastSubmitted.uniformData.data() + draws[1].uniformOffset, sizeof(float));
	CHECK_NEAR(v0, 0.25f, 1e-4f);
	CHECK_NEAR(v1, 0.90f, 1e-4f);
}

TEST(Renderer, queues_texture_uploads_before_render_passes)
{
	MockGpuBackend gpu;
	Renderer r(gpu);
	r.setFramebufferSize(400, 300);

	TextureHandle atlas = r.createTexture(64, 64);
	const uint8_t pixels[4 * 4] = {
		255, 0, 0, 255, 0, 255, 0, 255,
		0, 0, 255, 255, 255, 255, 255, 255};

	r.beginFrame();
	r.updateTexture(atlas, {4, 8, 2, 2}, pixels);
	r.drawTexture(atlas, {4, 8, 2, 2}, {10, 10, 20, 20}, Colors::White);
	r.endFrame();

	CHECK(gpu.lastSubmitted.uploads.size() == 1);
	CHECK(gpu.lastSubmitted.uploads[0].texture.id == atlas.id);
	CHECK(gpu.lastSubmitted.uploads[0].dataSize == 16);
	CHECK(gpu.lastSubmitted.uploadPixels.size() == 16);
	CHECK(gpu.lastSubmitted.uploadPixels[0] == 255);
}

TEST(DefaultAssetProvider, loads_memory_tga_texture_and_binary_effect_desc)
{
	MockGpuBackend gpu;
	Renderer r(gpu);
	DefaultAssetProvider assets(r);

	// Minimal 1x1 32-bit uncompressed BGRA TGA (22 bytes, no checksums)
	const uint8_t tga1x1[22] = {
		0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		1, 0, 1, 0, 32, 8,
		0xCC, 0xBB, 0xAA, 0xFF};

	TextureHandle tex = assets.loadTextureFromMemory("pixel", tga1x1, sizeof(tga1x1));
	CHECK(tex.valid());
	CHECK(tex.width == 1 && tex.height == 1);
	CHECK(assets.getTexture("pixel").id == tex.id);

	const uint8_t fakeSpv[8] = {0x03, 0x02, 0x23, 0x07, 0, 0, 1, 0};
	EffectDesc spvDesc{};
	spvDesc.language = ShaderLanguage::SPIRV;
	spvDesc.fragmentBytecode = fakeSpv;
	EffectHandle fx = assets.loadEffectFromDesc("spv_fx", spvDesc);
	CHECK(fx.valid());
	CHECK(gpu.lastCreatedBinary);
	CHECK(assets.getEffect("spv_fx").id == fx.id);
}

TEST(PixelSnapping, subpixel_centered_rect_snaps_edges_cleanly)
{
    const Rect r = snapRectToPixels({10.0f, 16.5f, 120.0f, 27.0f}, 1.0f);
    CHECK_NEAR(r.x, 10.0f, 1e-6f);
    CHECK_NEAR(r.y, 17.0f, 1e-6f);
    CHECK_NEAR(r.width, 120.0f, 1e-6f);
    CHECK_NEAR(r.height, 27.0f, 1e-6f);

    const Rect left = snapRectToPixels({0.0f, 0.0f, 100.4f, 50.0f}, 1.0f);
    const Rect right = snapRectToPixels({100.4f, 0.0f, 100.6f, 50.0f}, 1.0f);
    CHECK_NEAR(left.x + left.width, right.x, 1e-6f);

    const Rect hidpi = snapRectToPixels({10.26f, 16.5f, 120.0f, 27.0f}, 2.0f);
    CHECK_NEAR(hidpi.x, 10.5f, 1e-6f);
    CHECK_NEAR(hidpi.y, 16.5f, 1e-6f);
}

TEST(Renderer, packs_per_corner_radii_in_uber_vertex_without_growing_layout)
{
    MockGpuBackend gpu;
    Renderer r(gpu);
    r.setFramebufferSize(800, 600);
    r.setDpiScale(1.0f);

    const CornerRadii cr{12.0f, 8.0f, 4.0f, 0.0f};
    r.beginFrame();
    r.fillRoundedRect({10, 10, 100, 60}, cr, Colors::White);
    r.strokeRoundedRect({10, 10, 100, 60}, cr, 2.0f, Colors::Black);
    r.drawBoxShadow({10, 10, 100, 60}, cr, {0, 4}, 10.0f, Color{0, 0, 0, 128});
    r.endFrame();

    CHECK(gpu.lastSubmitted.vertices.size() == 12);

    // Quad 0: RoundedFill -> rectParams = {hw, hh, rTL, 0}, extraParams = {mode, rTR, rBR, rBL}
    const UberVertex &vFill = gpu.lastSubmitted.vertices[0];
    CHECK_NEAR(vFill.rectParams.x, 50.0f, 1e-4f);
    CHECK_NEAR(vFill.rectParams.y, 30.0f, 1e-4f);
    CHECK_NEAR(vFill.rectParams.z, 12.0f, 1e-4f);
    CHECK_NEAR(vFill.extraParams.x, static_cast<float>(UberMode::RoundedFill), 1e-4f);
    CHECK_NEAR(vFill.extraParams.y, 8.0f, 1e-4f);
    CHECK_NEAR(vFill.extraParams.z, 4.0f, 1e-4f);
    CHECK_NEAR(vFill.extraParams.w, 0.0f, 1e-4f);

    // Quad 1: RoundedStroke -> rectParams.w = thickness
    const UberVertex &vStroke = gpu.lastSubmitted.vertices[4];
    CHECK_NEAR(vStroke.rectParams.z, 12.0f, 1e-4f);
    CHECK_NEAR(vStroke.rectParams.w, 2.0f, 1e-4f);
    CHECK_NEAR(vStroke.extraParams.x, static_cast<float>(UberMode::RoundedStroke), 1e-4f);
    CHECK_NEAR(vStroke.extraParams.y, 8.0f, 1e-4f);
    CHECK_NEAR(vStroke.extraParams.z, 4.0f, 1e-4f);
    CHECK_NEAR(vStroke.extraParams.w, 0.0f, 1e-4f);

    // Quad 2: BoxShadow -> rectParams.w = sigma (blurPx * 0.5)
    const UberVertex &vShadow = gpu.lastSubmitted.vertices[8];
    CHECK_NEAR(vShadow.rectParams.z, 12.0f, 1e-4f);
    CHECK_NEAR(vShadow.rectParams.w, 5.0f, 1e-4f);
    CHECK_NEAR(vShadow.extraParams.x, static_cast<float>(UberMode::BoxShadow), 1e-4f);
    CHECK_NEAR(vShadow.extraParams.y, 8.0f, 1e-4f);
    CHECK_NEAR(vShadow.extraParams.z, 4.0f, 1e-4f);
    CHECK_NEAR(vShadow.extraParams.w, 0.0f, 1e-4f);
}

TEST(Renderer, cpu_fallback_builds_asymmetric_corner_geometry)
{
    MockGpuBackend gpu;
    gpu.caps.supportsGpuSdf = false;
    Renderer r(gpu);
    r.setFramebufferSize(800, 600);
    r.setDpiScale(1.0f);

    // Only top-left rounded (16px); other three corners sharp (0px)
    const CornerRadii cr{16.0f, 0.0f, 0.0f, 0.0f};
    r.beginFrame();
    r.fillRoundedRect({0, 0, 100, 60}, cr, Colors::White);
    r.endFrame();

    CHECK(gpu.lastSubmitted.vertices.size() > 4);
    bool hasSharpTopRight = false;
    bool hasSharpTopLeft = false;
    for (const auto &v : gpu.lastSubmitted.vertices)
    {
        if (std::abs(v.pos.x - 100.0f) < 1e-3f && std::abs(v.pos.y - 0.0f) < 1e-3f)
            hasSharpTopRight = true;
        if (std::abs(v.pos.x - 0.0f) < 1e-3f && std::abs(v.pos.y - 0.0f) < 1e-3f)
            hasSharpTopLeft = true;
    }
    CHECK(hasSharpTopRight);
    CHECK(!hasSharpTopLeft);

    // Stroke + shadow CPU fallback also succeed with asymmetric radii
    r.beginFrame();
    r.strokeRoundedRect({0, 0, 100, 60}, CornerRadii(16.0f, 8.0f, 0.0f, 4.0f), 2.0f, Colors::Black);
    r.drawBoxShadow({0, 0, 100, 60}, CornerRadii(16.0f, 8.0f, 0.0f, 4.0f), {0, 2}, 4.0f, Color{0, 0, 0, 100});
    r.endFrame();
    CHECK(!gpu.lastSubmitted.vertices.empty());
    CHECK(!gpu.lastSubmitted.indices.empty());
}