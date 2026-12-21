#pragma once

#include "IGpuBackend.hpp"

#include <array>
#include <cstdint>
#include <span>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <vector>

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \class IRendererObserver
	 * \brief Optional diagnostic/test hook invoked by `Renderer` (default `nullptr`, zero overhead in production).
	 */
	class IRendererObserver
	{
	public:
		virtual ~IRendererObserver() = default;
		virtual void onFillRect(Rect /*r*/, Color /*c*/) {}
		virtual void onDrawGeometry(size_t /*vertCount*/, size_t /*idxCount*/, TextureHandle /*tex*/) {}
		virtual void onUpdateTexture(TextureHandle /*t*/, Rect /*region*/, const uint8_t * /*rgba*/) {}
		virtual void onPushTransform(const Transform2D & /*t*/) {}
		virtual void onPushClip(Rect /*r*/) {}
		virtual void onPopClip() {}
		virtual void onPushEffect(EffectHandle /*e*/) {}
		virtual void onPushTarget(TargetHandle /*t*/) {}
		virtual void onPopTarget() {}
		virtual void onDrawTarget(TargetHandle /*t*/, Rect /*src*/, Rect /*dst*/) {}
		virtual void onSetEffectFloat(EffectHandle /*e*/, const char * /*name*/, float /*v*/) {}
		virtual void onSetEffectVec2(EffectHandle /*e*/, const char * /*name*/, Vec2 /*v*/) {}
		virtual void onSetEffectVec3(EffectHandle /*e*/, const char * /*name*/, Vec3 /*v*/) {}
		virtual void onSetEffectVec4f(EffectHandle /*e*/, const char * /*name*/, Vec4 /*v*/) {}
		virtual void onSetEffectVec4(EffectHandle /*e*/, const char * /*name*/, Color /*v*/) {}
	};

	/**
	 * \class Renderer
	 * \ingroup grp_backends
	 * \brief Concrete command-list renderer driving any `IGpuBackend`.
	 *
	 * Owns transform/clip/effect/target stacks, GPU SDF or CPU `Geometry2D`
	 * batching, topological off-screen render-pass sorting, and aligned uniform
	 * block snapshotting.
	 */
	class Renderer
	{
	public:
		explicit Renderer(IGpuBackend &backend);
		~Renderer();

		Renderer(const Renderer &) = delete;
		Renderer &operator=(const Renderer &) = delete;

		void setFramebufferSize(int widthPx, int heightPx) noexcept;
		void setFrameTime(double seconds) noexcept;
		void setNativeFrameContext(void *nativeCtx) noexcept;

		IGpuBackend &backend() noexcept { return backend_; }
		const IGpuBackend &backend() const noexcept { return backend_; }
		const RenderFrameData &lastFrame() const noexcept { return frame_; }

		void setObserver(IRendererObserver *obs) noexcept { observer_ = obs; }

		// ---- Lifecycle & Capabilities ----

		void beginFrame();
		void endFrame();
		void setDpiScale(float scale);

		bool supports(Feature f) const;
		ShaderLanguage shaderLanguage() const;
		void setGeometryMode(GeometryMode mode);
		GeometryMode geometryMode() const;

		// ---- Geometry & SDF Shape Primitives ----

		void drawGeometry(std::span<const Vertex2D> vertices,
						  std::span<const uint32_t> indices,
						  TextureHandle tex = {});
		void drawTextGeometry(std::span<const Vertex2D> vertices,
                                      std::span<const uint32_t> indices,
                                      TextureHandle atlasTex);
		void fillRect(Rect r, Color c);
		void fillRoundedRect(Rect r, CornerRadii radii, Color c);
		void fillCircle(Vec2 center, float radius, Color c);
		void strokeRect(Rect r, float thickness, Color c);
		void strokeRoundedRect(Rect r, CornerRadii radii, float thickness, Color c);
		void fillBorder(Rect r, EdgeInsets sides, Color c);
		void drawBoxShadow(Rect r, CornerRadii radii, Vec2 offset, float blurPx, Color c);

		// ---- Textures & Nine-Slice ----

		TextureHandle createTexture(int w, int h, const uint8_t *rgbaPixels = nullptr);
		void updateTexture(TextureHandle t, Rect region, const uint8_t *rgbaPixels);
		void destroyTexture(TextureHandle t);
		void drawTexture(TextureHandle t, Rect src, Rect dst, Color tint);
		void drawNineSlice(TextureHandle t, NineSlice s, Rect dst, Color tint);

		// ---- State Stacks ----

		void pushTransform(const Transform2D &t);
		void popTransform();
		bool hasActiveTransform() const noexcept { return !transformStack_.empty(); }
		Rect transformRectToPass(const Rect &r) const;
		void pushClip(Rect r);
		void popClip();
		Rect getClipRect() const;
		Rect currentPassClip() const noexcept
		{
			if (clipActive_)
				return currentClip_;
			if (!passStack_.empty())
				return {0.0f, 0.0f, passStack_.back().projectionW, passStack_.back().projectionH};
			return {0.0f, 0.0f,
					static_cast<float>(fbWidth_) / dpiScale_,
					static_cast<float>(fbHeight_) / dpiScale_};
		}
		void pushEffect(EffectHandle e);
		void popEffect();
		void setBlendMode(BlendMode mode);

		// ---- Off-Screen Render Targets ----

		TargetHandle createTarget(int w, int h);
		void destroyTarget(TargetHandle t);
		void pushTarget(TargetHandle t);
		void popTarget();
		void drawTarget(TargetHandle t, Rect dst, Color tint);
		void drawTarget(TargetHandle t, Rect src, Rect dst, Color tint);
		void clearTarget(TargetHandle t, Color c);
		bool inTarget() const noexcept { return passStack_.size() > 1; }

		// ---- Shader Effects & Uniforms ----

		EffectHandle createEffect(std::string_view fsSource,
								  std::string_view vsSource = {});
		EffectHandle createEffect(const EffectDesc &desc);
		void destroyEffect(EffectHandle e);

		void setEffectFloat(EffectHandle e, const char *name, float value);
		void setEffectVec2(EffectHandle e, const char *name, Vec2 value);
		void setEffectVec3(EffectHandle e, const char *name, Vec3 value);
		void setEffectVec4f(EffectHandle e, const char *name, Vec4 value);
		void setEffectVec4(EffectHandle e, const char *name, Color value);

		void setEffectBlock(EffectHandle e, std::span<const uint8_t> bytes);
		template <typename T>
		void setEffectBlock(EffectHandle e, const T &block)
		{
			static_assert(std::is_trivially_copyable_v<T>,
						  "Effect uniform block must be trivially copyable");
			setEffectBlock(e, std::span<const uint8_t>(
								  reinterpret_cast<const uint8_t *>(&block), sizeof(T)));
		}

		void setEffectTexture(EffectHandle e, uint32_t slot, TextureHandle tex);
		void setEffectTexture(EffectHandle e, std::string_view name, TextureHandle tex);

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
		void emitGeometry(std::span<const Vertex2D> vertices,
                                  std::span<const uint32_t> indices,
                                  TextureHandle tex,
                                  bool isTextGlyph = false);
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

		IRendererObserver *observer_{nullptr};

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

	inline float snapToPhysicalPixel(float v, float dpiScale = 1.0f) noexcept
    {
        const float s = (dpiScale > 0.01f) ? dpiScale : 1.0f;
        return std::round(v * s) / s;
    }

    inline Rect snapRectToPixels(Rect r, float dpiScale = 1.0f) noexcept
    {
        const float s = (dpiScale > 0.01f) ? dpiScale : 1.0f;
        const float x0 = std::round(r.x * s) / s;
        const float y0 = std::round(r.y * s) / s;
        const float x1 = std::round((r.x + r.width) * s) / s;
        const float y1 = std::round((r.y + r.height) * s) / s;
        return {x0, y0, std::max(0.0f, x1 - x0), std::max(0.0f, y1 - y0)};
    }

	/** @} */
} // namespace ZenitUI