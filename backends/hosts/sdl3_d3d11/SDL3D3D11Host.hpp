#pragma once

// @backend_name     SDL3 + Direct3D 11
// @backend_target   ZenitUI::HostSDL3D3D11
// @backend_role     Standalone Windows host composing SDL3Platform, D3D11Backend, CommandListRenderer, and DefaultAssetProvider
// @backend_features GPU SDF, Effects (HLSL), NestedTargets (MSAA), TargetSubRect, HiDPI
// @backend_classes  ZenitUI::SDL3D3D11Host

#include "Backend.hpp"
#include "SDL3Platform.hpp"
#include "D3D11Backend.hpp"
#include "render/CommandListRenderer.hpp"
#include "assets/DefaultAssetProvider.hpp"

#include <cstdint>
#include <memory>

struct SDL_Window;
struct ID3D11Device;
struct ID3D11DeviceContext;
struct ID3D11RenderTargetView;
struct IDXGISwapChain;

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	class SDL3D3D11Host final : public IBackend
	{
	public:
		SDL3D3D11Host() = default;
		~SDL3D3D11Host() override { shutdown(); }

		SDL3D3D11Host(const SDL3D3D11Host &) = delete;
		SDL3D3D11Host &operator=(const SDL3D3D11Host &) = delete;

		bool init(const WindowConfig &config) override;
		void shutdown() override;
		bool pollFrame() override;
		float deltaTime() const override { return deltaTime_; }
		void beginDraw(Color clearColor) override;
		void endDraw() override;

		std::string_view name() const override { return "SDL3 + Direct3D 11"; }

		IPlatform &platform() override { return *platform_; }
		IRenderer &renderer() override { return *renderer_; }
		IAssetProvider &assets() override { return *assets_; }

		CommandListRenderer &commandRenderer() { return *renderer_; }
		D3D11Backend &gpuBackend() { return *gpu_; }
		DefaultAssetProvider &defaultAssets() { return *assets_; }
		SDL_Window *window() const noexcept { return window_; }

	private:
		bool createBackbufferRtv();
		void resizeSwapChainIfNeeded(int fbW, int fbH);

		SDL_Window *window_{nullptr};
		ID3D11Device *device_{nullptr};
		ID3D11DeviceContext *context_{nullptr};
		IDXGISwapChain *swapChain_{nullptr};
		ID3D11RenderTargetView *backbufferRtv_{nullptr};

		std::unique_ptr<SDL3Platform> platform_;
		std::unique_ptr<D3D11Backend> gpu_;
		std::unique_ptr<CommandListRenderer> renderer_;
		std::unique_ptr<DefaultAssetProvider> assets_;

		int swapW_{0};
		int swapH_{0};
		uint64_t lastTicksNs_{0};
		float deltaTime_{1.0f / 60.0f};
		bool vsync_{true};
		bool running_{false};
		bool initialized_{false};
	};

	/** @} */
} // namespace ZenitUI