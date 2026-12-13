#pragma once

// @backend_name     SDL3 + WebGPU
// @backend_target   ZenitUI::HostSDL3WebGPU
// @backend_role     Cross-platform standalone host composing SDL3Platform, WebGPUBackend, Renderer, and DefaultAssetProvider
// @backend_features GPU SDF, Analytical Shadows, Effects (WGSL), NestedTargets (MSAA), TargetSubRect, NativeReflection, HiDPI
// @backend_classes  ZenitUI::SDL3WebGPUHost

#include "Backend.hpp"
#include "SDL3Platform.hpp"
#include "WebGPUBackend.hpp"
#include "render/Renderer.hpp"
#include "assets/DefaultAssetProvider.hpp"

#include <cstdint>
#include <memory>

struct SDL_Window;

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	class SDL3WebGPUHost final : public IBackend
	{
	public:
		SDL3WebGPUHost() = default;
		~SDL3WebGPUHost() override { shutdown(); }

		SDL3WebGPUHost(const SDL3WebGPUHost &) = delete;
		SDL3WebGPUHost &operator=(const SDL3WebGPUHost &) = delete;

		bool init(const WindowConfig &config) override;
		void shutdown() override;
		bool pollFrame() override;
		float deltaTime() const override { return deltaTime_; }
		void beginDraw(Color clearColor) override;
		void endDraw() override;

		std::string_view name() const override { return "SDL3 + WebGPU"; }

		IPlatform &platform() override { return *platform_; }
		WebGPUBackend &gpuBackend() override { return *gpu_; }
		Renderer &renderer() override { return *renderer_; }
		IAssetProvider &assets() override { return *assets_; }

		DefaultAssetProvider &defaultAssets() { return *assets_; }
		SDL_Window *window() const noexcept { return window_; }

	private:
		bool initWebGPU(const WindowConfig &config);
		void destroyWebGPU();
		WGPUSurface createNativeSurface();

		SDL_Window *window_{nullptr};
		void *metalView_{nullptr}; // SDL_MetalView on macOS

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

		std::unique_ptr<SDL3Platform> platform_;
		std::unique_ptr<WebGPUBackend> gpu_;
		std::unique_ptr<Renderer> renderer_;
		std::unique_ptr<DefaultAssetProvider> assets_;

		uint64_t lastTicksNs_{0};
		float deltaTime_{1.0f / 60.0f};
		bool vsync_{true};
		bool running_{false};
		bool initialized_{false};
	};

	/** @} */
} // namespace ZenitUI