#pragma once

// @backend_name     GLFW + Metal
// @backend_target   ZenitUI::HostGLFWMetal
// @backend_role     Standalone Apple host composing GLFWPlatform, MetalBackend, Renderer, and DefaultAssetProvider
// @backend_features GPU SDF, Effects (MSL), NestedTargets (MSAA), TargetSubRect, NativeReflection, HiDPI
// @backend_classes  ZenitUI::GLFWMetalHost

#include "Backend.hpp"
#include "GLFWPlatform.hpp"
#include "MetalBackend.hpp"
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

	class GLFWMetalHost final : public IBackend
	{
	public:
		GLFWMetalHost();
		~GLFWMetalHost() override;

		GLFWMetalHost(const GLFWMetalHost &) = delete;
		GLFWMetalHost &operator=(const GLFWMetalHost &) = delete;

		bool init(const WindowConfig &config) override;
		void shutdown() override;
		bool pollFrame() override;
		float deltaTime() const override { return deltaTime_; }
		void beginDraw(Color clearColor) override;
		void endDraw() override;

		std::string_view name() const override { return "GLFW + Metal"; }

		IPlatform &platform() override { return *platform_; }
		MetalBackend &gpuBackend() override { return *gpu_; }
		Renderer &renderer() override { return *renderer_; }
		IAssetProvider &assets() override { return *assets_; }

		DefaultAssetProvider &defaultAssets() { return *assets_; }
		GLFWwindow *window() const noexcept { return window_; }

	private:
		struct MetalState;

		GLFWwindow *window_{nullptr};
		std::unique_ptr<MetalState> mtl_;

		static constexpr uint32_t kFramesInFlight = 2;
		uint32_t frameIndex_{0};
		bool frameStarted_{false};
		MetalFrameContext activeFrameCtx_{};

		std::unique_ptr<GLFWPlatform> platform_;
		std::unique_ptr<MetalBackend> gpu_;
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