#pragma once

// @backend_name     Direct3D 12
// @backend_target   ZenitUI::RendererD3D12
// @backend_role     Platform-agnostic Windows Direct3D 12 IGpuBackend (HLSL 5.0 SDF, D3DReflect, MSAA targets)
// @backend_features GPU SDF, Analytical Shadows, Effects (HLSL cbuffer), NestedTargets (MSAA), TargetSubRect, NativeReflection
// @backend_classes  ZenitUI::D3D12Backend

#include "render/IGpuBackend.hpp"

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#endif

#include <d3d12.h>
#include <dxgi.h>

#include <cstdint>
#include <memory>

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \struct D3D12BackendInitInfo
	 * \brief External Direct3D 12 handles supplied by the host or engine to construct `D3D12Backend`.
	 */
	struct D3D12BackendInitInfo
	{
		ID3D12Device *device{nullptr};
		ID3D12CommandQueue *commandQueue{nullptr};
		DXGI_FORMAT swapchainFormat{DXGI_FORMAT_B8G8R8A8_UNORM};
		uint32_t framesInFlight{2};
		int msaaSamples{4};
	};

	/**
	 * \struct D3D12FrameContext
	 * \brief Per-frame native context passed via `Renderer::setNativeFrameContext(&ctx)`.
	 */
	struct D3D12FrameContext
	{
		ID3D12GraphicsCommandList *commandList{nullptr};
		D3D12_CPU_DESCRIPTOR_HANDLE backbufferRtv{};
		uint32_t frameIndex{0};
	};

	/**
	 * \class D3D12Backend
	 * \ingroup grp_backends
	 * \brief Platform-agnostic Windows Direct3D 12 `IGpuBackend` with analytical 2D SDF uber-shader,
	 *        HLSL 5.0 effect compilation + `D3DReflect`, MSAA off-screen resolve, and per-frame arenas.
	 */
	class D3D12Backend final : public IGpuBackend
	{
	public:
		explicit D3D12Backend(const D3D12BackendInitInfo &info);
		~D3D12Backend() override;

		D3D12Backend(const D3D12Backend &) = delete;
		D3D12Backend &operator=(const D3D12Backend &) = delete;

		bool isReady() const noexcept;

		/**
		 * \brief Reset per-frame upload arenas, SRV heap cursor, and release retired GPU resources
		 *        for \p frameIndex after the host fence has completed.
		 */
		void beginHostFrame(uint32_t frameIndex);

		/**
		 * \brief Flush all deferred GPU resource deletions (call after the host drains its queue).
		 */
		void flushAllDeferred();

		// ---- IGpuBackend ----

		std::string_view name() const override { return "Direct3D 12"; }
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