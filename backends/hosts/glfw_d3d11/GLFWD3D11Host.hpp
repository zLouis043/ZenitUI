#pragma once

// @backend_name     GLFW + Direct3D 11
// @backend_target   ZenitUI::HostGLFWD3D11
// @backend_role     Standalone Windows host composing GLFWPlatform, D3D11Backend, CommandListRenderer, and DefaultAssetProvider
// @backend_features GPU SDF, Effects (HLSL), NestedTargets (MSAA), TargetSubRect, HiDPI
// @backend_classes  ZenitUI::GLFWD3D11Host

#include "Backend.hpp"
#include "GLFWPlatform.hpp"
#include "D3D11Backend.hpp"
#include "render/CommandListRenderer.hpp"
#include "assets/DefaultAssetProvider.hpp"

#include <memory>

struct GLFWwindow;
struct ID3D11Device;
struct ID3D11DeviceContext;
struct ID3D11RenderTargetView;
struct IDXGISwapChain;

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	class GLFWD3D11Host final : public IBackend
	{
	public:
		GLFWD3D11Host() = default;
		~GLFWD3D11Host() override { shutdown(); }

		GLFWD3D11Host(const GLFWD3D11Host &) = delete;
		GLFWD3D11Host &operator=(const GLFWD3D11Host &) = delete;

		bool init(const WindowConfig &config) override;
		void shutdown() override;
		bool pollFrame() override;
		float deltaTime() const override { return deltaTime_; }
		void beginDraw(Color clearColor) override;
		void endDraw() override;

		std::string_view name() const override { return "GLFW + Direct3D 11"; }

		IPlatform &platform() override { return *platform_; }
		IRenderer &renderer() override { return *renderer_; }
		IAssetProvider &assets() override { return *assets_; }

		CommandListRenderer &commandRenderer() { return *renderer_; }
		D3D11Backend &gpuBackend() { return *gpu_; }
		DefaultAssetProvider &defaultAssets() { return *assets_; }
		GLFWwindow *window() const noexcept { return window_; }

	private:
		bool createBackbufferRtv();
		void resizeSwapChainIfNeeded(int fbW, int fbH);

		GLFWwindow *window_{nullptr};
		ID3D11Device *device_{nullptr};
		ID3D11DeviceContext *context_{nullptr};
		IDXGISwapChain *swapChain_{nullptr};
		ID3D11RenderTargetView *backbufferRtv_{nullptr};

		std::unique_ptr<GLFWPlatform> platform_;
		std::unique_ptr<D3D11Backend> gpu_;
		std::unique_ptr<CommandListRenderer> renderer_;
		std::unique_ptr<DefaultAssetProvider> assets_;

		int swapW_{0};
		int swapH_{0};
		double lastTimeSec_{0.0};
		float deltaTime_{1.0f / 60.0f};
		bool vsync_{true};
		bool glfwInitialized_{false};
		bool initialized_{false};
	};

	/** @} */
} // namespace ZenitUI