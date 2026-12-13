#pragma once

// @backend_name     WebGPU
// @backend_target   ZenitUI::RendererWebGPU
// @backend_role     Cross-platform WebGPU (webgpu.h / wgpu-native) IGpuBackend with WGSL SDF, reflection, and MSAA targets
// @backend_features GPU SDF, Analytical Shadows, Effects (WGSL), NestedTargets (MSAA), TargetSubRect, NativeReflection
// @backend_classes  ZenitUI::WebGPUBackend

#include "render/IGpuBackend.hpp"

#include <webgpu/webgpu.h>

#include <cstdint>
#include <memory>

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \struct WebGPUBackendInitInfo
	 * \brief External WebGPU handles supplied by the host or engine to construct `WebGPUBackend`.
	 */
	struct WebGPUBackendInitInfo
	{
		WGPUDevice device{nullptr};
		WGPUQueue queue{nullptr};
		WGPUTextureFormat swapchainFormat{WGPUTextureFormat_BGRA8Unorm};
		int msaaSamples{4};
	};

	/**
	 * \struct WebGPUFrameContext
	 * \brief Per-frame native context passed via `Renderer::setNativeFrameContext(&ctx)`.
	 */
	struct WebGPUFrameContext
	{
		WGPUCommandEncoder encoder{nullptr};
		WGPUTextureView swapchainView{nullptr};
		uint32_t swapchainWidth{1};
		uint32_t swapchainHeight{1};
	};

	/**
	 * \class WebGPUBackend
	 * \ingroup grp_backends
	 * \brief Cross-platform WebGPU `IGpuBackend` with analytical 2D SDF uber-shader,
	 *        runtime WGSL effect compilation + reflection, MSAA off-screen resolve,
	 *        and dynamic uniform buffer arenas.
	 */
	class WebGPUBackend final : public IGpuBackend
	{
	public:
		explicit WebGPUBackend(const WebGPUBackendInitInfo &info);
		~WebGPUBackend() override;

		WebGPUBackend(const WebGPUBackend &) = delete;
		WebGPUBackend &operator=(const WebGPUBackend &) = delete;

		bool isReady() const noexcept;

		/**
		 * \brief Reset per-frame upload arena cursors and release retired GPU buffers.
		 *        Call once per host frame before the first `submit()`.
		 */
		void beginHostFrame();

		// ---- IGpuBackend ----

		std::string_view name() const override { return "WebGPU"; }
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