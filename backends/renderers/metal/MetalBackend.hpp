#pragma once

// @backend_name     Metal
// @backend_target   ZenitUI::RendererMetal
// @backend_role     Platform-agnostic Apple Metal IGpuBackend (GPU SDF, MSL reflection, MSAA targets)
// @backend_features GPU SDF, Effects (MSL), NestedTargets (MSAA), TargetSubRect, NativeReflection
// @backend_classes  ZenitUI::MetalBackend

#include "render/IGpuBackend.hpp"

#include <cstdint>
#include <memory>

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \struct MetalBackendInitInfo
	 * \brief External Metal handles supplied by the host or engine to construct `MetalBackend`.
	 */
	struct MetalBackendInitInfo
	{
		void *device{nullptr};             ///< `id<MTLDevice>` (retained internally by MetalBackend).
		void *commandQueue{nullptr};       ///< `id<MTLCommandQueue>` (retained internally).
		uint32_t swapchainPixelFormat{80}; ///< `MTLPixelFormat` (`80` = `MTLPixelFormatBGRA8Unorm`).
		uint32_t framesInFlight{2};
		int msaaSamples{4};
	};

	/**
	 * \struct MetalFrameContext
	 * \brief Per-frame native context passed via `Renderer::setNativeFrameContext(&ctx)`.
	 */
	struct MetalFrameContext
	{
		void *commandBuffer{nullptr};   ///< Active `id<MTLCommandBuffer>` for this frame.
		void *drawableTexture{nullptr}; ///< Current `CAMetalDrawable.texture` (`id<MTLTexture>`).
		uint32_t frameIndex{0};
	};

	/**
	 * \class MetalBackend
	 * \ingroup grp_backends
	 * \brief Platform-agnostic Apple Metal `IGpuBackend` with analytical 2D SDF uber-shader,
	 *        runtime MSL compilation, native `MTLRenderPipelineReflection`, and MSAA off-screen targets.
	 */
	class MetalBackend final : public IGpuBackend
	{
	public:
		explicit MetalBackend(const MetalBackendInitInfo &info);
		~MetalBackend() override;

		MetalBackend(const MetalBackend &) = delete;
		MetalBackend &operator=(const MetalBackend &) = delete;

		bool isReady() const noexcept;

		/**
		 * \brief Reset per-frame vertex/index/uniform/staging buffer arenas for \p frameIndex.
		 *        Call once per host frame after waiting on the frame's in-flight semaphore.
		 */
		void beginHostFrame(uint32_t frameIndex);

		// ---- IGpuBackend ----

		std::string_view name() const override { return "Metal"; }
		GpuCapabilities capabilities() const override;

		TextureHandle createTexture(int w, int h, const uint8_t *rgbaPixels = nullptr) override;
		void destroyTexture(TextureHandle t) override;

		TargetHandle createTarget(int w, int h) override;
		void destroyTarget(TargetHandle t) override;
		TextureHandle targetTexture(TargetHandle t) const override;
		bool targetsOriginBottomLeft() const noexcept override { return false; }

		EffectHandle createEffect(const EffectDesc &desc,
								  UniformLayout *outReflectedLayout = nullptr) override;
		void destroyEffect(EffectHandle e) override;

		void submit(const RenderFrameData &frame,
					void *nativeFrameContext = nullptr) override;

	private:
		struct Impl;
		std::unique_ptr<Impl> impl_;
	};

	/** @} */
} // namespace ZenitUI