#pragma once

// @backend_name     SDL3 + Metal
// @backend_target   ZenitUI::HostSDL3Metal
// @backend_role     Standalone Apple host composing SDL3Platform, MetalBackend, Renderer, and DefaultAssetProvider
// @backend_features GPU SDF, Effects (MSL), NestedTargets (MSAA), TargetSubRect, NativeReflection, HiDPI
// @backend_classes  ZenitUI::SDL3MetalHost

#include "Backend.hpp"
#include "SDL3Platform.hpp"
#include "MetalBackend.hpp"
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

	class SDL3MetalHost final : public IBackend
	{
	public:
		SDL3MetalHost();
		~SDL3MetalHost() override;

		SDL3MetalHost(const SDL3MetalHost &) = delete;
		SDL3MetalHost &operator=(const SDL3MetalHost &) = delete;

		bool init(const WindowConfig &config) override;
		void shutdown() override;
		bool pollFrame() override;
		float deltaTime() const override { return deltaTime_; }
		void beginDraw(Color clearColor) override;
		void endDraw() override;

		std::string_view name() const override { return "SDL3 + Metal"; }

		IPlatform &platform() override { return *platform_; }
		MetalBackend &gpuBackend() override { return *gpu_; }
		Renderer &renderer() override { return *renderer_; }
		IAssetProvider &assets() override { return *assets_; }

		DefaultAssetProvider &defaultAssets() { return *assets_; }
		SDL_Window *window() const noexcept { return window_; }

	private:
		struct MetalState;

		SDL_Window *window_{nullptr};
		std::unique_ptr<MetalState> mtl_;

		static constexpr uint32_t kFramesInFlight = 2;
		uint32_t frameIndex_{0};
		bool frameStarted_{false};
		MetalFrameContext activeFrameCtx_{};

		std::unique_ptr<SDL3Platform> platform_;
		std::unique_ptr<MetalBackend> gpu_;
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