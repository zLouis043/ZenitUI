#pragma once

// @backend_name     SDL3 + Direct3D 12
// @backend_target   ZenitUI::HostSDL3D3D12
// @backend_role     Standalone Windows host composing SDL3Platform, D3D12Backend, Renderer, and DefaultAssetProvider
// @backend_features GPU SDF, Analytical Shadows, Effects (HLSL cbuffer), NestedTargets (MSAA), TargetSubRect, NativeReflection, HiDPI
// @backend_classes  ZenitUI::SDL3D3D12Host

#include "Backend.hpp"
#include "SDL3Platform.hpp"
#include "D3D12Backend.hpp"
#include "D3D12Common.hpp"
#include "render/Renderer.hpp"
#include "assets/DefaultAssetProvider.hpp"

#include <array>
#include <cstdint>
#include <memory>

struct SDL_Window;

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	class SDL3D3D12Host final : public IBackend
	{
	public:
		SDL3D3D12Host() = default;
		~SDL3D3D12Host() override { shutdown(); }

		SDL3D3D12Host(const SDL3D3D12Host &) = delete;
		SDL3D3D12Host &operator=(const SDL3D3D12Host &) = delete;

		bool init(const WindowConfig &config) override;
		void shutdown() override;
		bool pollFrame() override;
		float deltaTime() const override { return deltaTime_; }
		void beginDraw(Color clearColor) override;
		void endDraw() override;

		std::string_view name() const override { return "SDL3 + Direct3D 12"; }

		IPlatform &platform() override { return *platform_; }
		D3D12Backend &gpuBackend() override { return *gpu_; }
		Renderer &renderer() override { return *renderer_; }
		IAssetProvider &assets() override { return *assets_; }

		DefaultAssetProvider &defaultAssets() { return *assets_; }
		SDL_Window *window() const noexcept { return window_; }

	private:
		static constexpr uint32_t kFramesInFlight = 2;

		bool initD3D12(const WindowConfig &config);
		void destroyD3D12();
		bool createBackbufferViews();
		void releaseBackbufferViews();
		bool resizeSwapchain(int w, int h);
		void waitForFenceValue(uint64_t value);
		void waitForGpu();

		SDL_Window *window_{nullptr};

		D3D12Detail::ComPtr<ID3D12Device> device_;
		D3D12Detail::ComPtr<ID3D12CommandQueue> commandQueue_;
		D3D12Detail::ComPtr<IDXGISwapChain3> swapchain_;
		D3D12Detail::ComPtr<ID3D12DescriptorHeap> rtvHeap_;
		UINT rtvDescSize_{0};

		std::array<D3D12Detail::ComPtr<ID3D12Resource>, kFramesInFlight> backbuffers_;
		std::array<D3D12Detail::ComPtr<ID3D12CommandAllocator>, kFramesInFlight> cmdAllocators_;
		D3D12Detail::ComPtr<ID3D12GraphicsCommandList> cmdList_;

		D3D12Detail::ComPtr<ID3D12Fence> fence_;
		HANDLE fenceEvent_{nullptr};
		std::array<uint64_t, kFramesInFlight> fenceValues_{};
		uint64_t nextFenceValue_{0};

		int swapWidth_{0};
		int swapHeight_{0};
		uint32_t frameIndex_{0};
		uint32_t backbufferIndex_{0};
		bool frameStarted_{false};
		bool swapchainDirty_{false};
		D3D12FrameContext activeFrameCtx_{};

		std::unique_ptr<SDL3Platform> platform_;
		std::unique_ptr<D3D12Backend> gpu_;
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