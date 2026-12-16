#pragma once

#include "render/IGpuBackend.hpp"
#include "render/Renderer.hpp"

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace ZenitUI::Test
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	class MockGpuBackend final : public IGpuBackend
	{
	public:
		struct DynamicTexture
		{
			int width{0};
			int height{0};
			std::vector<uint8_t> pixels;
		};

		bool supportsEffects{false};
		bool supportsNestedTargets{false};
		bool supportsTargetSubRect{false};
		bool supportsGpuSdf{false};

		int createTargetCount{0};
		int destroyTargetCount{0};
		int liveTargets{0};
		int lastCreatedTargetW{0};
		int lastCreatedTargetH{0};

		int createTextureCount{0};
		int updateTextureCount{0};
		int destroyTextureCount{0};
		int liveTextures{0};
		std::unordered_map<uint32_t, DynamicTexture> dynamicTextures;
		std::unordered_map<uint32_t, TextureHandle> targetTextures;

		int submitCount{0};
		RenderFrameData lastSubmitted;

		void reset();
		void applyTextureUpdate(TextureHandle t, Rect region, const uint8_t *rgbaPixels);

		std::string_view name() const override { return "MockGpuBackend"; }
		GpuCapabilities capabilities() const override;

		TextureHandle createTexture(int w, int h, const uint8_t *rgbaPixels = nullptr) override;
		void destroyTexture(TextureHandle t) override;
		TargetHandle createTarget(int w, int h) override;
		void destroyTarget(TargetHandle t) override;
		TextureHandle targetTexture(TargetHandle t) const override;
		EffectHandle createEffect(const EffectDesc &desc, UniformLayout *outReflected = nullptr) override;
		void destroyEffect(EffectHandle e) override;
		void submit(const RenderFrameData &frame, void *nativeFrameContext = nullptr) override;

	private:
		uint32_t nextId_{1};
	};

	struct MockGpuStorage
	{
		MockGpuBackend gpu;
	};

	class MockRenderer final : private MockGpuStorage, public Renderer, private IRendererObserver
	{
	public:
		using DynamicTexture = MockGpuBackend::DynamicTexture;

		template <typename T>
		struct CapturedUniform
		{
			std::string name;
			T value;
		};

		// Capability toggles forwarded transparently to MockGpuBackend
		bool &supportsEffects{gpu.supportsEffects};
		bool &supportsNestedTargets{gpu.supportsNestedTargets};
		bool &supportsTargetSubRect{gpu.supportsTargetSubRect};

		// Resource counters forwarded from MockGpuBackend
		int &createTargetCount{gpu.createTargetCount};
		int &destroyTargetCount{gpu.destroyTargetCount};
		int &liveTargets{gpu.liveTargets};
		int &lastCreatedTargetW{gpu.lastCreatedTargetW};
		int &lastCreatedTargetH{gpu.lastCreatedTargetH};
		int &createTextureCount{gpu.createTextureCount};
		int &updateTextureCount{gpu.updateTextureCount};
		int &destroyTextureCount{gpu.destroyTextureCount};
		int &liveTextures{gpu.liveTextures};
		std::unordered_map<uint32_t, DynamicTexture> &dynamicTextures{gpu.dynamicTextures};

		// Recording counters populated by IRendererObserver
		int fillRectCount{0};
		int drawTextCount{0};
		int pushClipCount{0};
		int popClipCount{0};
		int pushEffectCount{0};
		int pushTargetCount{0};
		int activeTargetDepth{0};
		size_t drawGeometryCalls{0};
		size_t verticesSubmitted{0};
		size_t indicesSubmitted{0};
		float charWidth{8.0f};

		EffectHandle lastPushedEffect{};
		Rect lastDrawTargetSrc{};
		Rect lastDrawTargetDst{};

		std::vector<std::string> drawnTexts;
		std::vector<Transform2D> transformHistory;
		std::vector<CapturedUniform<float>> capturedFloat;
		std::vector<CapturedUniform<Vec2>> capturedVec2;
		std::vector<CapturedUniform<Vec3>> capturedVec3;
		std::vector<CapturedUniform<Vec4>> capturedVec4f;
		std::vector<CapturedUniform<Color>> capturedColor;

		MockRenderer();
		~MockRenderer() override;

		void reset();
		MockGpuBackend &gpuBackend() noexcept { return gpu; }
		const MockGpuBackend &gpuBackend() const noexcept { return gpu; }

	private:
		void onFillRect(Rect, Color) override { ++fillRectCount; }
		void onDrawGeometry(size_t vc, size_t ic, TextureHandle) override
		{
			++drawGeometryCalls;
			verticesSubmitted += vc;
			indicesSubmitted += ic;
		}
		void onUpdateTexture(TextureHandle t, Rect region, const uint8_t *rgba) override
		{
			gpu.applyTextureUpdate(t, region, rgba);
		}
		void onPushTransform(const Transform2D &t) override { transformHistory.push_back(t); }
		void onPushClip(Rect) override { ++pushClipCount; }
		void onPopClip() override { ++popClipCount; }
		void onPushEffect(EffectHandle e) override
		{
			++pushEffectCount;
			lastPushedEffect = e;
		}
		void onPushTarget(TargetHandle) override
		{
			++pushTargetCount;
			++activeTargetDepth;
		}
		void onPopTarget() override
		{
			if (activeTargetDepth > 0)
				--activeTargetDepth;
		}
		void onDrawTarget(TargetHandle t, Rect src, Rect dst) override
		{
			lastDrawTargetSrc = supportsTargetSubRect
									? src
									: Rect{0.0f, 0.0f, static_cast<float>(t.width), static_cast<float>(t.height)};
			lastDrawTargetDst = dst;
		}
		void onSetEffectFloat(EffectHandle, const char *name, float v) override { capturedFloat.push_back({name, v}); }
		void onSetEffectVec2(EffectHandle, const char *name, Vec2 v) override { capturedVec2.push_back({name, v}); }
		void onSetEffectVec3(EffectHandle, const char *name, Vec3 v) override { capturedVec3.push_back({name, v}); }
		void onSetEffectVec4f(EffectHandle, const char *name, Vec4 v) override { capturedVec4f.push_back({name, v}); }
		void onSetEffectVec4(EffectHandle, const char *name, Color v) override { capturedColor.push_back({name, v}); }
	};

	/** @} */
} // namespace ZenitUI::Test