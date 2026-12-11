#pragma once

// @backend_name     SDL3 + Vulkan 1.1
// @backend_target   ZenitUI::HostSDL3Vulkan
// @backend_role     Standalone host composing SDL3Platform, VulkanBackend, Renderer, and DefaultAssetProvider
// @backend_features GPU SDF, Effects (SPIR-V), NestedTargets (MSAA), TargetSubRect, NativeReflection, HiDPI
// @backend_classes  ZenitUI::SDL3VulkanHost

#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES
#endif
#include <vulkan/vulkan.h>

#include "Backend.hpp"
#include "SDL3Platform.hpp"
#include "VulkanBackend.hpp"
#include "render/Renderer.hpp"
#include "assets/DefaultAssetProvider.hpp"

#include <cstdint>
#include <memory>
#include <vector>

struct SDL_Window;

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	class SDL3VulkanHost final : public IBackend
	{
	public:
		SDL3VulkanHost() = default;
		~SDL3VulkanHost() override { shutdown(); }

		SDL3VulkanHost(const SDL3VulkanHost &) = delete;
		SDL3VulkanHost &operator=(const SDL3VulkanHost &) = delete;

		bool init(const WindowConfig &config) override;
		void shutdown() override;
		bool pollFrame() override;
		float deltaTime() const override { return deltaTime_; }
		void beginDraw(Color clearColor) override;
		void endDraw() override;

		std::string_view name() const override { return "SDL3 + Vulkan 1.1"; }

		IPlatform &platform() override { return *platform_; }
		VulkanBackend &gpuBackend() override { return *gpu_; }
		Renderer &renderer() override { return *renderer_; }
		IAssetProvider &assets() override { return *assets_; }

		DefaultAssetProvider &defaultAssets() { return *assets_; }
		SDL_Window *window() const noexcept { return window_; }

	private:
		struct FrameSync
		{
			VkCommandPool cmdPool{VK_NULL_HANDLE};
			VkCommandBuffer cmdBuf{VK_NULL_HANDLE};
			VkFence inFlightFence{VK_NULL_HANDLE};
			VkSemaphore imageAvailable{VK_NULL_HANDLE};
		};

		bool initVulkan(const WindowConfig &config);
		void destroyVulkan();
		bool createSwapchainAndViews(int w, int h);
		void destroySwapchainAndViews();
		bool recreateSwapchain(int w, int h);

		SDL_Window *window_{nullptr};

		PFN_vkGetInstanceProcAddr vkGetInstanceProcAddr_{nullptr};
		VkInstance instance_{VK_NULL_HANDLE};
		VkDebugUtilsMessengerEXT debugMessenger_{VK_NULL_HANDLE};
		VkSurfaceKHR surface_{VK_NULL_HANDLE};
		VkPhysicalDevice physDev_{VK_NULL_HANDLE};
		VkDevice device_{VK_NULL_HANDLE};
		VkQueue graphicsQueue_{VK_NULL_HANDLE};
		uint32_t graphicsQueueFamily_{0};

		VkFormat swapchainFormat_{VK_FORMAT_B8G8R8A8_UNORM};
		VkColorSpaceKHR swapchainColorSpace_{VK_COLOR_SPACE_SRGB_NONLINEAR_KHR};
		VkPresentModeKHR presentMode_{VK_PRESENT_MODE_FIFO_KHR};
		VkSwapchainKHR swapchain_{VK_NULL_HANDLE};
		VkExtent2D swapchainExtent_{0, 0};
		VkRenderPass clearRenderPass_{VK_NULL_HANDLE};

		std::vector<VkImage> swapchainImages_;
		std::vector<VkImageView> swapchainImageViews_;
		std::vector<VkFramebuffer> swapchainFramebuffers_;
		std::vector<VkSemaphore> renderFinishedSemaphores_;

		static constexpr uint32_t kFramesInFlight = 2;
		std::vector<FrameSync> frames_;
		uint32_t frameIndex_{0};
		uint32_t currentImageIndex_{0};
		bool frameStarted_{false};
		bool swapchainDirty_{false};
		VulkanFrameContext activeFrameCtx_{};

		std::unique_ptr<SDL3Platform> platform_;
		std::unique_ptr<VulkanBackend> gpu_;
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