#pragma once

// @backend_name     GLFW + OpenGL 3.3
// @backend_target   ZenitUI::HostGLFWOpenGL
// @backend_role     Standalone host composing GLFWPlatform, OpenGLBackend, Renderer, and DefaultAssetProvider
// @backend_features GPU SDF, Effects (GLSL std140 UBO), NestedTargets (MSAA), TargetSubRect, HiDPI
// @backend_classes  ZenitUI::GLFWOpenGLHost

#include "Backend.hpp"
#include "GLFWPlatform.hpp"
#include "OpenGLBackend.hpp"
#include "render/Renderer.hpp"
#include "assets/DefaultAssetProvider.hpp"

#include <memory>

struct GLFWwindow;

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	class GLFWOpenGLHost final : public IBackend
	{
	public:
		GLFWOpenGLHost() = default;
		~GLFWOpenGLHost() override { shutdown(); }

		GLFWOpenGLHost(const GLFWOpenGLHost &) = delete;
		GLFWOpenGLHost &operator=(const GLFWOpenGLHost &) = delete;

		bool init(const WindowConfig &config) override;
		void shutdown() override;
		bool pollFrame() override;
		float deltaTime() const override { return deltaTime_; }
		void beginDraw(Color clearColor) override;
		void endDraw() override;

		std::string_view name() const override
		{
#if defined(__EMSCRIPTEN__)
			return "GLFW + WebGL 2";
#else
			return "GLFW + OpenGL 3.3";
#endif
		}

		IPlatform &platform() override { return *platform_; }
		OpenGLBackend &gpuBackend() override { return *gpu_; }
		Renderer &renderer() override { return *renderer_; }
		IAssetProvider &assets() override { return *assets_; }

		DefaultAssetProvider &defaultAssets() { return *assets_; }
		GLFWwindow *window() const noexcept { return window_; }

	private:
		GLFWwindow *window_{nullptr};
		std::unique_ptr<GLFWPlatform> platform_;
		std::unique_ptr<OpenGLBackend> gpu_;
		std::unique_ptr<Renderer> renderer_;
		std::unique_ptr<DefaultAssetProvider> assets_;

		double lastTimeSec_{0.0};
		float deltaTime_{1.0f / 60.0f};
		bool glfwInitialized_{false};
		bool initialized_{false};
	};

	/** @} */
} // namespace ZenitUI