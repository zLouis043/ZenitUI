#pragma once

// @backend_name     OpenGL 3.3 Core
// @backend_target   ZenitUI::RendererOpenGL
// @backend_role     Platform-agnostic IGpuBackend with 2D SDF Uber-Shader and UBO reflection
// @backend_features GPU SDF, Analytical Shadows, Effects (std140 UBO), NestedTargets (MSAA), TargetSubRect
// @backend_classes  ZenitUI::OpenGLBackend

#include "render/IGpuBackend.hpp"

#include <memory>

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \brief Function pointer type used to resolve OpenGL 3.3 Core entry points
	 *        (compatible with `SDL_GL_GetProcAddress`, `glfwGetProcAddress`, `wglGetProcAddress`, etc.).
	 */
	using GLProcLoader = void *(*)(const char *name);

	/**
	 * \class OpenGLBackend
	 * \ingroup grp_backends
	 * \brief Platform-independent OpenGL 3.3 Core `IGpuBackend` with unified 2D SDF Uber-Shader
	 *        and native `EffectParams` UBO reflection.
	 */
	class OpenGLBackend final : public IGpuBackend
	{
	public:
		/**
		 * \brief Initialize OpenGL 3.3 Core resources on the currently active GL context.
		 * \param loader Proc-address loader supplied by the windowing/context layer.
		 * \param msaaSamples Desired MSAA sample count for off-screen targets (0/1 = disabled, up to 4).
		 */
		explicit OpenGLBackend(GLProcLoader loader, int msaaSamples = 4);
		~OpenGLBackend() override;

		OpenGLBackend(const OpenGLBackend &) = delete;
		OpenGLBackend &operator=(const OpenGLBackend &) = delete;

		bool isReady() const noexcept;

		std::string_view name() const override { return "OpenGL 3.3 Core"; }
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