#pragma once

// @backend_name     GLFW + WebGPU
// @backend_target   ZenitUI::HostGLFWWebGPU
// @backend_role     Cross-platform standalone host composing GLFWPlatform, WebGPUBackend, Renderer, and DefaultAssetProvider
// @backend_features GPU SDF, Analytical Shadows, Effects (WGSL), NestedTargets (MSAA), TargetSubRect, NativeReflection, HiDPI
// @backend_classes  ZenitUI::GLFWWebGPUHost

#include "Backend.hpp"
#include "GLFWPlatform.hpp"
#include "WebGPUBackend.hpp"
#include "render/Renderer.hpp"
#include "assets/DefaultAssetProvider.hpp"

#include <cstdint>
#include <memory>

struct GLFWwindow;

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	class GLFWWebGPUHost final : public IBackend
	{
	public:
		GLFWWebGPUHost() = default;
		~GLFWWebGPUHost() override { shutdown(); }

		GLFWWebGPUHost(const GLFWWebGPUHost &) = delete;
		GLFWWebGPUHost &operator=(const GLFWWebGPUHost &) = delete;

		bool init(const WindowConfig &config) override;
		void shutdown() override;
		bool pollFrame() override;
		float deltaTime() const override { return deltaTime_; }
		void beginDraw(Color clearColor) override;
		void endDraw() override;

		std::string_view name() const override { return "GLFW + WebGPU"; }

		IPlatform &platform() override { return *platform_; }
		WebGPUBackend &gpuBackend() override { return *gpu_; }
		Renderer &renderer() override { return *renderer_; }
		IAssetProvider &assets() override { return *assets_; }

		DefaultAssetProvider &defaultAssets() { return *assets_; }
		GLFWwindow *window() const noexcept { return window_; }

	private:
		bool initWebGPU(const WindowConfig &config);
		void destroyWebGPU();
		WGPUSurface createNativeSurface();

		GLFWwindow *window_{nullptr};
		void *metalLayer_{nullptr}; // Retained CAMetalLayer on macOS

		WGPUInstance instance_{nullptr};
		WGPUSurface surface_{nullptr};
		WGPUAdapter adapter_{nullptr};
		WGPUDevice device_{nullptr};
		WGPUQueue queue_{nullptr};
		WGPUTextureFormat surfaceFormat_{WGPUTextureFormat_BGRA8Unorm};

		int surfaceWidth_{0};
		int surfaceHeight_{0};
		bool surfaceDirty_{false};

		bool frameStarted_{false};
		WGPUSurfaceTexture currentSurfTex_{};
		WGPUTextureView currentView_{nullptr};
		WGPUCommandEncoder currentEncoder_{nullptr};
		WebGPUFrameContext activeFrameCtx_{};

		std::unique_ptr<GLFWPlatform> platform_;
		std::unique_ptr<WebGPUBackend> gpu_;
		std::unique_ptr<Renderer> renderer_;
		std::unique_ptr<DefaultAssetProvider> assets_;

		double lastTimeSec_{0.0};
		float deltaTime_{1.0f / 60.0f};
		bool vsync_{true};
		bool glfwInitialized_{false};
		bool initialized_{false};
	};

	/** @} */
} // namespace ZenitUI