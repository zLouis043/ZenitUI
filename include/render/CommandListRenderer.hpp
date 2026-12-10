#pragma once

#include "IGpuBackend.hpp"
#include "IRenderer.hpp"

#include <array>
#include <cstdint>
#include <span>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	class CommandListRenderer final : public IRenderer, public IEffectDevice
	{
	public:
		explicit CommandListRenderer(IGpuBackend &backend);
		~CommandListRenderer() override;

		CommandListRenderer(const CommandListRenderer &) = delete;
		CommandListRenderer &operator=(const CommandListRenderer &) = delete;

		void setFramebufferSize(int widthPx, int heightPx) noexcept;
		void setFrameTime(double seconds) noexcept;
		void setNativeFrameContext(void *nativeCtx) noexcept;

		IGpuBackend &backend() noexcept { return backend_; }
		const IGpuBackend &backend() const noexcept { return backend_; }
		const RenderFrameData &lastFrame() const noexcept { return frame_; }

		// ---- IRenderer: Lifecycle & Capabilities ----

		void beginFrame() override;
		void endFrame() override;
		void setDpiScale(float scale) override;

		bool supports(Feature f) const override;
		ShaderLanguage shaderLanguage() const override;
		void setGeometryMode(GeometryMode mode) override;
		GeometryMode geometryMode() const override;

		// ---- IRenderer: Geometry & SDF Shape Primitives ----

		void drawGeometry(std::span<const Vertex2D> vertices,
						  std::span<const uint32_t> indices,
						  TextureHandle tex = {}) override;
		void fillRect(Rect r, Color c) override;
		void fillRoundedRect(Rect r, float radiusPx, Color c) override;
		void fillCircle(Vec2 center, float radius, Color c) override;
		void strokeRect(Rect r, float thickness, Color c) override;
		void strokeRoundedRect(Rect r, float radiusPx, float thickness, Color c) override;
		void fillBorder(Rect r, EdgeInsets sides, Color c) override;
		void drawBoxShadow(Rect r, float radiusPx, Vec2 offset, float blurPx, Color c) override;

		// ---- IRenderer: Textures ----

		TextureHandle createTexture(int w, int h, const uint8_t *rgbaPixels = nullptr) override;
		void updateTexture(TextureHandle t, Rect region, const uint8_t *rgbaPixels) override;
		void destroyTexture(TextureHandle t) override;

		// ---- IRenderer: State Stacks ----

		void pushTransform(const Transform2D &t) override;
		void popTransform() override;
		void pushClip(Rect r) override;
		void popClip() override;
		Rect getClipRect() const override;
		void pushEffect(EffectHandle e) override;
		void popEffect() override;
		void setBlendMode(BlendMode mode) override;

		// ---- IRenderer: Off-Screen Targets ----

		TargetHandle createTarget(int w, int h) override;
		void destroyTarget(TargetHandle t) override;
		void pushTarget(TargetHandle t) override;
		void popTarget() override;
		void drawTarget(TargetHandle t, Rect dst, Color tint) override;
		void drawTarget(TargetHandle t, Rect src, Rect dst, Color tint) override;
		void clearTarget(TargetHandle t, Color c) override;
		bool inTarget() const override;

		// ---- IRenderer & IEffectDevice: Shader Effects & Uniforms ----

		EffectHandle createEffect(std::string_view fsSource,
								  std::string_view vsSource = {}) override;
		EffectHandle createEffect(const EffectDesc &desc) override;
		void destroyEffect(EffectHandle e) override;

		void setEffectFloat(EffectHandle e, const char *name, float value) override;
		void setEffectVec2(EffectHandle e, const char *name, Vec2 value) override;
		void setEffectVec3(EffectHandle e, const char *name, Vec3 value) override;
		void setEffectVec4f(EffectHandle e, const char *name, Vec4 value) override;
		void setEffectVec4(EffectHandle e, const char *name, Color value) override;

		void setEffectBlock(EffectHandle e, std::span<const uint8_t> bytes) override;
		void setEffectTexture(EffectHandle e, uint32_t slot, TextureHandle tex) override;
		void setEffectTexture(EffectHandle e, std::string_view name, TextureHandle tex) override;
		using IEffectDevice::setEffectBlock;

	private:
		struct OpenPass
		{
			TargetHandle target{};
			int viewportW{0};
			int viewportH{0};
			float projectionW{1.0f};
			float projectionH{1.0f};
			bool clear{false};
			Color clearColor{0, 0, 0, 0};

			bool savedClipActive{false};
			Rect savedCurrentClip{};
			std::vector<Rect> savedClipStack;
			std::vector<Transform2D> savedTransformStack;

			std::vector<DrawCmd> draws;
			std::vector<uint32_t> sampledTargetIds;

			bool hasOpenDraw{false};
			bool openDrawHasTexture{false};
			DrawCmd openDraw{};
		};

		struct EffectState
		{
			UniformLayout layout;
			std::vector<uint8_t> staging;
			std::array<TextureHandle, kMaxExtraEffectTextures> extraTextures{};
			uint64_t version{1};
			uint32_t lastSnapOffset{0};
			uint32_t lastSnapSize{0};
			uint64_t lastSnapVersion{0};
			uint64_t lastSnapFrame{0};
		};

		bool canUseGpuSdf() const noexcept;
		bool hasActivePass() const noexcept { return !passStack_.empty(); }
		OpenPass &activePass() { return passStack_.back(); }
		void closeOpenDraw(OpenPass &pass);
		void finalizePassSegment(OpenPass &pass);
		void splitOpenPassesIfTargetSampled(TargetHandle target);
		void ensureDrawBatch(TextureHandle tex, bool requiresTexture);
		void snapshotActiveUniforms(EffectHandle fx, uint32_t &outOffset, uint32_t &outSize);
		Vec2 transformPoint(Vec2 p) const;
		Rect transformClipToScreen(const Rect &local) const;
		Rect computePhysicalScissor(const Rect &clip, const OpenPass &pass) const;
		void pushQuadIndices(uint32_t base);
		void pushSdfQuad(Rect logicalRect, float pad, Color c, Vec4 rectParams, Vec4 extraParams);
		void pushTexturedQuad(Rect dst, float u0, float v0, float u1, float v1, Color c, TextureHandle tex);
		void writeUniformBytes(EffectHandle e, const char *name, const void *data, size_t size);

		IGpuBackend &backend_;
		GpuCapabilities caps_{};
		GeometryMode geoMode_{GeometryMode::GpuSdf};

		int fbWidth_{1};
		int fbHeight_{1};
		float dpiScale_{1.0f};
		double frameTime_{0.0};
		void *nativeFrameCtx_{nullptr};
		uint64_t frameCounter_{0};

		RenderFrameData frame_;
		std::vector<OpenPass> passStack_;

		bool clipActive_{false};
		Rect currentClip_{0.0f, 0.0f, 1.0f, 1.0f};
		std::vector<Rect> clipStack_;
		std::vector<Transform2D> transformStack_;
		std::vector<EffectHandle> effectStack_;
		BlendMode blendMode_{BlendMode::Alpha};

		std::unordered_map<uint32_t, EffectState> effects_;
		std::unordered_map<uint32_t, TextureHandle> targetTextures_;
	};

	/** @} */
} // namespace ZenitUI