#pragma once

// @backend_name     Direct3D 11
// @backend_target   ZenitUI::RendererD3D11
// @backend_role     Platform-agnostic Windows IGpuBackend with HLSL 5.0 2D SDF Uber-Shader and D3DReflect cbuffer reflection
// @backend_features GPU SDF, Analytical Shadows, Effects (HLSL cbuffer), NestedTargets (MSAA), TargetSubRect
// @backend_classes  ZenitUI::D3D11Backend

#include "render/IGpuBackend.hpp"

#include <memory>

struct ID3D11Device;
struct ID3D11DeviceContext;

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \class D3D11Backend
	 * \ingroup grp_backends
	 * \brief Platform-independent Direct3D 11 `IGpuBackend` with unified HLSL 5.0
	 *        2D SDF Uber-Shader, MSAA off-screen targets, and native `EffectParams` reflection.
	 *
	 * Pass the active backbuffer `ID3D11RenderTargetView*` as `nativeFrameContext`
	 * (via `CommandListRenderer::setNativeFrameContext()`) before `endFrame()`.
	 */
	class D3D11Backend final : public IGpuBackend
	{
	public:
		/**
		 * \brief Initialize Direct3D 11 pipelines and buffers on an existing device/context.
		 * \param device      Non-owning `ID3D11Device*` (AddRef'd internally).
		 * \param context     Non-owning `ID3D11DeviceContext*` (AddRef'd internally).
		 * \param msaaSamples Desired MSAA sample count for off-screen targets (0/1 = disabled, up to 4).
		 */
		D3D11Backend(ID3D11Device *device,
					 ID3D11DeviceContext *context,
					 int msaaSamples = 4);
		~D3D11Backend() override;

		D3D11Backend(const D3D11Backend &) = delete;
		D3D11Backend &operator=(const D3D11Backend &) = delete;

		bool isReady() const noexcept;

		std::string_view name() const override { return "Direct3D 11"; }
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

		/**
		 * \brief Execute texture uploads and render passes in \p frame.
		 * \param frame              Flat recorded frame packet.
		 * \param nativeFrameContext Active backbuffer `ID3D11RenderTargetView*` for main passes.
		 */
		void submit(const RenderFrameData &frame,
					void *nativeFrameContext = nullptr) override;

	private:
		struct Impl;
		std::unique_ptr<Impl> impl_;
	};

	/** @} */
} // namespace ZenitUI