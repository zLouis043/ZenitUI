#pragma once

#include "render/IGpuBackend.hpp"

#include <memory>

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \class RaylibGpuBackend
	 * \ingroup grp_backends
	 * \brief `IGpuBackend` executing `RenderFrameData` via Raylib / `rlgl`.
	 *
	 * Declares `supportsGpuSdf = false` so `Renderer` tessellates rounded shapes,
	 * borders, circles, and shadows into triangles submitted directly to `rlgl`.
	 */
	class RaylibGpuBackend final : public IGpuBackend
	{
	public:
		RaylibGpuBackend();
		~RaylibGpuBackend() override;

		RaylibGpuBackend(const RaylibGpuBackend &) = delete;
		RaylibGpuBackend &operator=(const RaylibGpuBackend &) = delete;

		std::string_view name() const override { return "Raylib (rlgl)"; }
		GpuCapabilities capabilities() const override;

		TextureHandle createTexture(int w, int h, const uint8_t *rgbaPixels = nullptr) override;
		void destroyTexture(TextureHandle t) override;

		TargetHandle createTarget(int w, int h) override;
		void destroyTarget(TargetHandle t) override;
		TextureHandle targetTexture(TargetHandle t) const override;
		bool targetsOriginBottomLeft() const noexcept override { return true; }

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