#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#endif

#include "SDL3VulkanHost.hpp"
#include "VulkanValidation.hpp"
#include "Logger.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#include <algorithm>
#include <cstring>
#include <string>
#include <vector>

namespace ZenitUI
{
	namespace
	{
		struct InstanceProcTable
		{
			PFN_vkDestroyInstance vkDestroyInstance{nullptr};
			PFN_vkDestroySurfaceKHR vkDestroySurfaceKHR{nullptr};
			PFN_vkEnumeratePhysicalDevices vkEnumeratePhysicalDevices{nullptr};
			PFN_vkGetPhysicalDeviceQueueFamilyProperties vkGetPhysicalDeviceQueueFamilyProperties{nullptr};
			PFN_vkGetPhysicalDeviceSurfaceSupportKHR vkGetPhysicalDeviceSurfaceSupportKHR{nullptr};
			PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR vkGetPhysicalDeviceSurfaceCapabilitiesKHR{nullptr};
			PFN_vkGetPhysicalDeviceSurfaceFormatsKHR vkGetPhysicalDeviceSurfaceFormatsKHR{nullptr};
			PFN_vkGetPhysicalDeviceSurfacePresentModesKHR vkGetPhysicalDeviceSurfacePresentModesKHR{nullptr};
			PFN_vkCreateDevice vkCreateDevice{nullptr};

			bool load(PFN_vkGetInstanceProcAddr getInstProc, VkInstance inst)
			{
				if (!getInstProc || !inst)
					return false;
				auto loadFn = [&](auto &fn, const char *name) -> bool
				{
					fn = reinterpret_cast<std::remove_reference_t<decltype(fn)>>(
						getInstProc(inst, name));
					return fn != nullptr;
				};

				return loadFn(vkDestroyInstance, "vkDestroyInstance") &&
					   loadFn(vkDestroySurfaceKHR, "vkDestroySurfaceKHR") &&
					   loadFn(vkEnumeratePhysicalDevices, "vkEnumeratePhysicalDevices") &&
					   loadFn(vkGetPhysicalDeviceQueueFamilyProperties, "vkGetPhysicalDeviceQueueFamilyProperties") &&
					   loadFn(vkGetPhysicalDeviceSurfaceSupportKHR, "vkGetPhysicalDeviceSurfaceSupportKHR") &&
					   loadFn(vkGetPhysicalDeviceSurfaceCapabilitiesKHR, "vkGetPhysicalDeviceSurfaceCapabilitiesKHR") &&
					   loadFn(vkGetPhysicalDeviceSurfaceFormatsKHR, "vkGetPhysicalDeviceSurfaceFormatsKHR") &&
					   loadFn(vkGetPhysicalDeviceSurfacePresentModesKHR, "vkGetPhysicalDeviceSurfacePresentModesKHR") &&
					   loadFn(vkCreateDevice, "vkCreateDevice");
			}
		};

		struct DeviceProcTable
		{
			PFN_vkGetDeviceProcAddr vkGetDeviceProcAddr{nullptr};
			PFN_vkDeviceWaitIdle vkDeviceWaitIdle{nullptr};
			PFN_vkDestroyDevice vkDestroyDevice{nullptr};
			PFN_vkGetDeviceQueue vkGetDeviceQueue{nullptr};

			PFN_vkCreateSwapchainKHR vkCreateSwapchainKHR{nullptr};
			PFN_vkDestroySwapchainKHR vkDestroySwapchainKHR{nullptr};
			PFN_vkGetSwapchainImagesKHR vkGetSwapchainImagesKHR{nullptr};
			PFN_vkAcquireNextImageKHR vkAcquireNextImageKHR{nullptr};
			PFN_vkQueuePresentKHR vkQueuePresentKHR{nullptr};

			PFN_vkCreateImageView vkCreateImageView{nullptr};
			PFN_vkDestroyImageView vkDestroyImageView{nullptr};
			PFN_vkCreateRenderPass vkCreateRenderPass{nullptr};
			PFN_vkDestroyRenderPass vkDestroyRenderPass{nullptr};
			PFN_vkCreateFramebuffer vkCreateFramebuffer{nullptr};
			PFN_vkDestroyFramebuffer vkDestroyFramebuffer{nullptr};

			PFN_vkCreateCommandPool vkCreateCommandPool{nullptr};
			PFN_vkDestroyCommandPool vkDestroyCommandPool{nullptr};
			PFN_vkResetCommandPool vkResetCommandPool{nullptr};
			PFN_vkAllocateCommandBuffers vkAllocateCommandBuffers{nullptr};
			PFN_vkFreeCommandBuffers vkFreeCommandBuffers{nullptr};
			PFN_vkBeginCommandBuffer vkBeginCommandBuffer{nullptr};
			PFN_vkEndCommandBuffer vkEndCommandBuffer{nullptr};
			PFN_vkQueueSubmit vkQueueSubmit{nullptr};

			PFN_vkCreateFence vkCreateFence{nullptr};
			PFN_vkDestroyFence vkDestroyFence{nullptr};
			PFN_vkWaitForFences vkWaitForFences{nullptr};
			PFN_vkResetFences vkResetFences{nullptr};

			PFN_vkCreateSemaphore vkCreateSemaphore{nullptr};
			PFN_vkDestroySemaphore vkDestroySemaphore{nullptr};

			PFN_vkCmdBeginRenderPass vkCmdBeginRenderPass{nullptr};
			PFN_vkCmdEndRenderPass vkCmdEndRenderPass{nullptr};
			PFN_vkCmdPipelineBarrier vkCmdPipelineBarrier{nullptr};

			bool load(PFN_vkGetInstanceProcAddr getInstProc, VkInstance inst, VkDevice dev)
			{
				if (!getInstProc || !inst || !dev)
					return false;
				vkGetDeviceProcAddr = reinterpret_cast<PFN_vkGetDeviceProcAddr>(
					getInstProc(inst, "vkGetDeviceProcAddr"));
				if (!vkGetDeviceProcAddr)
					return false;

				auto loadFn = [&](auto &fn, const char *name) -> bool
				{
					fn = reinterpret_cast<std::remove_reference_t<decltype(fn)>>(
						vkGetDeviceProcAddr(dev, name));
					return fn != nullptr;
				};

				return loadFn(vkDeviceWaitIdle, "vkDeviceWaitIdle") &&
					   loadFn(vkDestroyDevice, "vkDestroyDevice") &&
					   loadFn(vkGetDeviceQueue, "vkGetDeviceQueue") &&
					   loadFn(vkCreateSwapchainKHR, "vkCreateSwapchainKHR") &&
					   loadFn(vkDestroySwapchainKHR, "vkDestroySwapchainKHR") &&
					   loadFn(vkGetSwapchainImagesKHR, "vkGetSwapchainImagesKHR") &&
					   loadFn(vkAcquireNextImageKHR, "vkAcquireNextImageKHR") &&
					   loadFn(vkQueuePresentKHR, "vkQueuePresentKHR") &&
					   loadFn(vkCreateImageView, "vkCreateImageView") &&
					   loadFn(vkDestroyImageView, "vkDestroyImageView") &&
					   loadFn(vkCreateRenderPass, "vkCreateRenderPass") &&
					   loadFn(vkDestroyRenderPass, "vkDestroyRenderPass") &&
					   loadFn(vkCreateFramebuffer, "vkCreateFramebuffer") &&
					   loadFn(vkDestroyFramebuffer, "vkDestroyFramebuffer") &&
					   loadFn(vkCreateCommandPool, "vkCreateCommandPool") &&
					   loadFn(vkDestroyCommandPool, "vkDestroyCommandPool") &&
					   loadFn(vkResetCommandPool, "vkResetCommandPool") &&
					   loadFn(vkAllocateCommandBuffers, "vkAllocateCommandBuffers") &&
					   loadFn(vkFreeCommandBuffers, "vkFreeCommandBuffers") &&
					   loadFn(vkBeginCommandBuffer, "vkBeginCommandBuffer") &&
					   loadFn(vkEndCommandBuffer, "vkEndCommandBuffer") &&
					   loadFn(vkQueueSubmit, "vkQueueSubmit") &&
					   loadFn(vkCreateFence, "vkCreateFence") &&
					   loadFn(vkDestroyFence, "vkDestroyFence") &&
					   loadFn(vkWaitForFences, "vkWaitForFences") &&
					   loadFn(vkResetFences, "vkResetFences") &&
					   loadFn(vkCreateSemaphore, "vkCreateSemaphore") &&
					   loadFn(vkDestroySemaphore, "vkDestroySemaphore") &&
					   loadFn(vkCmdBeginRenderPass, "vkCmdBeginRenderPass") &&
					   loadFn(vkCmdEndRenderPass, "vkCmdEndRenderPass") &&
					   loadFn(vkCmdPipelineBarrier, "vkCmdPipelineBarrier");
			}
		};

		InstanceProcTable gInstProc{};
		DeviceProcTable gDevProc{};
	} // namespace

	bool SDL3VulkanHost::createSwapchainAndViews(int w, int h)
	{
		if (!physDev_ || !device_ || !surface_ || !gpu_)
			return false;

		VkSurfaceCapabilitiesKHR caps{};
		if (gInstProc.vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physDev_, surface_, &caps) != VK_SUCCESS)
			return false;

		uint32_t modeCount = 0;
		gInstProc.vkGetPhysicalDeviceSurfacePresentModesKHR(physDev_, surface_, &modeCount, nullptr);
		std::vector<VkPresentModeKHR> modes(modeCount);
		if (modeCount > 0)
			gInstProc.vkGetPhysicalDeviceSurfacePresentModesKHR(physDev_, surface_, &modeCount, modes.data());

		presentMode_ = VK_PRESENT_MODE_FIFO_KHR;
		if (!vsync_)
		{
			for (VkPresentModeKHR m : modes)
			{
				if (m == VK_PRESENT_MODE_MAILBOX_KHR)
				{
					presentMode_ = m;
					break;
				}
				if (m == VK_PRESENT_MODE_IMMEDIATE_KHR)
					presentMode_ = m;
			}
		}

		VkExtent2D extent{};
		if (caps.currentExtent.width != UINT32_MAX)
		{
			extent = caps.currentExtent;
		}
		else
		{
			extent.width = std::clamp(static_cast<uint32_t>(std::max(1, w)),
									  caps.minImageExtent.width, caps.maxImageExtent.width);
			extent.height = std::clamp(static_cast<uint32_t>(std::max(1, h)),
									   caps.minImageExtent.height, caps.maxImageExtent.height);
		}
		if (extent.width == 0 || extent.height == 0)
			return false;
		swapchainExtent_ = extent;

		uint32_t imgCount = std::max<uint32_t>(caps.minImageCount, kFramesInFlight);
		if (caps.maxImageCount > 0 && imgCount > caps.maxImageCount)
			imgCount = caps.maxImageCount;

		VkSwapchainCreateInfoKHR sci{};
		sci.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
		sci.surface = surface_;
		sci.minImageCount = imgCount;
		sci.imageFormat = swapchainFormat_;
		sci.imageColorSpace = swapchainColorSpace_;
		sci.imageExtent = swapchainExtent_;
		sci.imageArrayLayers = 1;
		sci.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
		sci.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
		sci.preTransform = caps.currentTransform;
		sci.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
		sci.presentMode = presentMode_;
		sci.clipped = VK_TRUE;
		sci.oldSwapchain = swapchain_;

		VkSwapchainKHR newSwap = VK_NULL_HANDLE;
		if (gDevProc.vkCreateSwapchainKHR(device_, &sci, nullptr, &newSwap) != VK_SUCCESS)
			return false;

		if (swapchain_ != VK_NULL_HANDLE)
		{
			gDevProc.vkDestroySwapchainKHR(device_, swapchain_, nullptr);
			swapchain_ = VK_NULL_HANDLE;
		}
		swapchain_ = newSwap;

		uint32_t actualImgs = 0;
		gDevProc.vkGetSwapchainImagesKHR(device_, swapchain_, &actualImgs, nullptr);
		swapchainImages_.resize(actualImgs);
		gDevProc.vkGetSwapchainImagesKHR(device_, swapchain_, &actualImgs, swapchainImages_.data());

		swapchainImageViews_.resize(actualImgs, VK_NULL_HANDLE);
		swapchainFramebuffers_.resize(actualImgs, VK_NULL_HANDLE);
		renderFinishedSemaphores_.resize(actualImgs, VK_NULL_HANDLE);

		VkRenderPass rp = gpu_->swapchainRenderPass();
		VkSemaphoreCreateInfo semCi{};
		semCi.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

		for (uint32_t i = 0; i < actualImgs; ++i)
		{
			VkImageViewCreateInfo ivci{};
			ivci.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
			ivci.image = swapchainImages_[i];
			ivci.viewType = VK_IMAGE_VIEW_TYPE_2D;
			ivci.format = swapchainFormat_;
			ivci.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
			if (gDevProc.vkCreateImageView(device_, &ivci, nullptr, &swapchainImageViews_[i]) != VK_SUCCESS)
				return false;

			VkFramebufferCreateInfo fbci{};
			fbci.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
			fbci.renderPass = rp;
			fbci.attachmentCount = 1;
			fbci.pAttachments = &swapchainImageViews_[i];
			fbci.width = swapchainExtent_.width;
			fbci.height = swapchainExtent_.height;
			fbci.layers = 1;
			if (gDevProc.vkCreateFramebuffer(device_, &fbci, nullptr, &swapchainFramebuffers_[i]) != VK_SUCCESS)
				return false;

			if (gDevProc.vkCreateSemaphore(device_, &semCi, nullptr, &renderFinishedSemaphores_[i]) != VK_SUCCESS)
				return false;
		}

		swapchainDirty_ = false;
		return true;
	}

	void SDL3VulkanHost::destroySwapchainAndViews()
	{
		if (!device_)
			return;
		for (VkSemaphore sem : renderFinishedSemaphores_)
			if (sem != VK_NULL_HANDLE)
				gDevProc.vkDestroySemaphore(device_, sem, nullptr);
		renderFinishedSemaphores_.clear();

		for (VkFramebuffer fb : swapchainFramebuffers_)
			if (fb != VK_NULL_HANDLE)
				gDevProc.vkDestroyFramebuffer(device_, fb, nullptr);
		swapchainFramebuffers_.clear();

		for (VkImageView iv : swapchainImageViews_)
			if (iv != VK_NULL_HANDLE)
				gDevProc.vkDestroyImageView(device_, iv, nullptr);
		swapchainImageViews_.clear();
		swapchainImages_.clear();

		if (swapchain_ != VK_NULL_HANDLE)
		{
			gDevProc.vkDestroySwapchainKHR(device_, swapchain_, nullptr);
			swapchain_ = VK_NULL_HANDLE;
		}
	}

	bool SDL3VulkanHost::recreateSwapchain(int w, int h)
	{
		if (w <= 0 || h <= 0)
			return false;
		if (renderer_)
			renderer_->setNativeFrameContext(nullptr);
		if (gpu_)
			gpu_->waitIdle();
		if (device_ && gDevProc.vkDeviceWaitIdle)
			gDevProc.vkDeviceWaitIdle(device_);

		destroySwapchainAndViews();
		return createSwapchainAndViews(w, h);
	}

	bool SDL3VulkanHost::initVulkan(const WindowConfig &config)
	{
		vkGetInstanceProcAddr_ = reinterpret_cast<PFN_vkGetInstanceProcAddr>(
			SDL_Vulkan_GetVkGetInstanceProcAddr());
		if (!vkGetInstanceProcAddr_)
		{
			logError("SDL3VulkanHost", "", 0, 0, "SDL_Vulkan_GetVkGetInstanceProcAddr failed");
			return false;
		}

		auto vkCreateInstanceFn = reinterpret_cast<PFN_vkCreateInstance>(
			vkGetInstanceProcAddr_(VK_NULL_HANDLE, "vkCreateInstance"));
		if (!vkCreateInstanceFn)
		{
			logError("SDL3VulkanHost", "", 0, 0, "vkCreateInstance not found");
			return false;
		}

		Uint32 sdlExtCount = 0;
		const char *const *sdlExts = SDL_Vulkan_GetInstanceExtensions(&sdlExtCount);
		std::vector<const char *> instExts;
		if (sdlExts && sdlExtCount > 0)
			instExts.assign(sdlExts, sdlExts + sdlExtCount);
#if defined(__APPLE__) && defined(VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME)
		if (std::find_if(instExts.begin(), instExts.end(), [](const char *s)
						 { return std::strcmp(s, VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME) == 0; }) == instExts.end())
		{
			instExts.push_back(VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME);
		}
#endif

		std::vector<const char *> instLayers;
		bool hasDebugUtils = false;
		VulkanDetail::appendValidationIfEnabled(vkGetInstanceProcAddr_, instExts, instLayers, hasDebugUtils);
		VkDebugUtilsMessengerCreateInfoEXT dbgCi = VulkanDetail::makeDebugMessengerCreateInfo();

		VkApplicationInfo appInfo{};
		appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
		appInfo.pApplicationName = config.title.c_str();
		appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
		appInfo.pEngineName = "ZenitUI";
		appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
		appInfo.apiVersion = VK_API_VERSION_1_1;

		VkInstanceCreateInfo ici{};
		ici.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
		ici.pNext = hasDebugUtils ? &dbgCi : nullptr;
		ici.pApplicationInfo = &appInfo;
		ici.enabledLayerCount = static_cast<uint32_t>(instLayers.size());
		ici.ppEnabledLayerNames = instLayers.empty() ? nullptr : instLayers.data();
		ici.enabledExtensionCount = static_cast<uint32_t>(instExts.size());
		ici.ppEnabledExtensionNames = instExts.empty() ? nullptr : instExts.data();
#if defined(__APPLE__) && defined(VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR)
		ici.flags |= VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;
#endif

		if (vkCreateInstanceFn(&ici, nullptr, &instance_) != VK_SUCCESS || !instance_)
		{
			logError("SDL3VulkanHost", "", 0, 0, "vkCreateInstance failed");
			return false;
		}

		if (hasDebugUtils)
			debugMessenger_ = VulkanDetail::createDebugMessenger(vkGetInstanceProcAddr_, instance_);

		if (!gInstProc.load(vkGetInstanceProcAddr_, instance_))
		{
			logError("SDL3VulkanHost", "", 0, 0, "Failed to load Vulkan instance functions");
			return false;
		}

		if (!SDL_Vulkan_CreateSurface(window_, instance_, nullptr, &surface_))
		{
			logError("SDL3VulkanHost", "", 0, 0,
					 std::string("SDL_Vulkan_CreateSurface failed: ") + SDL_GetError());
			return false;
		}

		uint32_t gpuCount = 0;
		gInstProc.vkEnumeratePhysicalDevices(instance_, &gpuCount, nullptr);
		if (gpuCount == 0)
		{
			logError("SDL3VulkanHost", "", 0, 0, "No Vulkan physical devices found");
			return false;
		}
		std::vector<VkPhysicalDevice> gpus(gpuCount);
		gInstProc.vkEnumeratePhysicalDevices(instance_, &gpuCount, gpus.data());

		physDev_ = gpus[0];
		bool foundQueue = false;
		for (VkPhysicalDevice pd : gpus)
		{
			uint32_t qCount = 0;
			gInstProc.vkGetPhysicalDeviceQueueFamilyProperties(pd, &qCount, nullptr);
			std::vector<VkQueueFamilyProperties> qProps(qCount);
			gInstProc.vkGetPhysicalDeviceQueueFamilyProperties(pd, &qCount, qProps.data());

			for (uint32_t q = 0; q < qCount; ++q)
			{
				VkBool32 presentSupport = VK_FALSE;
				gInstProc.vkGetPhysicalDeviceSurfaceSupportKHR(pd, q, surface_, &presentSupport);
				if ((qProps[q].queueFlags & VK_QUEUE_GRAPHICS_BIT) && presentSupport == VK_TRUE)
				{
					physDev_ = pd;
					graphicsQueueFamily_ = q;
					foundQueue = true;
					break;
				}
			}
			if (foundQueue)
				break;
		}
		if (!foundQueue)
		{
			logError("SDL3VulkanHost", "", 0, 0, "No Vulkan queue family supports both graphics and presentation");
			return false;
		}

		const float queuePrio = 1.0f;
		VkDeviceQueueCreateInfo dqci{};
		dqci.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
		dqci.queueFamilyIndex = graphicsQueueFamily_;
		dqci.queueCount = 1;
		dqci.pQueuePriorities = &queuePrio;

		std::vector<const char *> devExts = {VK_KHR_SWAPCHAIN_EXTENSION_NAME};
		if (VulkanDetail::hasDeviceExtension(vkGetInstanceProcAddr_, instance_, physDev_, "VK_KHR_portability_subset"))
			devExts.push_back("VK_KHR_portability_subset");

		VkDeviceCreateInfo dci{};
		dci.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
		dci.queueCreateInfoCount = 1;
		dci.pQueueCreateInfos = &dqci;
		dci.enabledExtensionCount = static_cast<uint32_t>(devExts.size());
		dci.ppEnabledExtensionNames = devExts.data();

		if (gInstProc.vkCreateDevice(physDev_, &dci, nullptr, &device_) != VK_SUCCESS || !device_)
		{
			logError("SDL3VulkanHost", "", 0, 0, "vkCreateDevice failed");
			return false;
		}

		if (!gDevProc.load(vkGetInstanceProcAddr_, instance_, device_))
		{
			logError("SDL3VulkanHost", "", 0, 0, "Failed to load Vulkan device functions");
			return false;
		}

		gDevProc.vkGetDeviceQueue(device_, graphicsQueueFamily_, 0, &graphicsQueue_);

		// Select swapchain surface format once so VulkanBackend, clearRenderPass_, and swapchain agree
		uint32_t fmtCount = 0;
		gInstProc.vkGetPhysicalDeviceSurfaceFormatsKHR(physDev_, surface_, &fmtCount, nullptr);
		if (fmtCount == 0)
			return false;
		std::vector<VkSurfaceFormatKHR> fmts(fmtCount);
		gInstProc.vkGetPhysicalDeviceSurfaceFormatsKHR(physDev_, surface_, &fmtCount, fmts.data());
		VkSurfaceFormatKHR chosenFmt = fmts[0];
		for (const auto &f : fmts)
		{
			if (f.format == VK_FORMAT_B8G8R8A8_UNORM && f.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
			{
				chosenFmt = f;
				break;
			}
			if (f.format == VK_FORMAT_R8G8B8A8_UNORM && f.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
			{
				chosenFmt = f;
				break;
			}
		}
		swapchainFormat_ = chosenFmt.format;
		swapchainColorSpace_ = chosenFmt.colorSpace;

		VulkanBackendInitInfo vkInfo{};
		vkInfo.getInstanceProcAddr = vkGetInstanceProcAddr_;
		vkInfo.instance = instance_;
		vkInfo.physicalDevice = physDev_;
		vkInfo.device = device_;
		vkInfo.graphicsQueue = graphicsQueue_;
		vkInfo.graphicsQueueFamily = graphicsQueueFamily_;
		vkInfo.swapchainFormat = swapchainFormat_;
		vkInfo.framesInFlight = kFramesInFlight;
		vkInfo.msaaSamples = config.msaa ? 4 : 1;

		gpu_ = std::make_unique<VulkanBackend>(vkInfo);
		if (!gpu_->isReady())
		{
			logError("SDL3VulkanHost", "", 0, 0, "VulkanBackend initialization failed");
			return false;
		}

		// Cached CLEAR render pass (UNDEFINED -> COLOR_ATTACHMENT_OPTIMAL, compatible with swapchainFramebuffers_)
		{
			VkAttachmentDescription colorAtt{};
			colorAtt.format = swapchainFormat_;
			colorAtt.samples = VK_SAMPLE_COUNT_1_BIT;
			colorAtt.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
			colorAtt.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
			colorAtt.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
			colorAtt.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
			colorAtt.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
			colorAtt.finalLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

			VkAttachmentReference colorRef{0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
			VkSubpassDescription sub{};
			sub.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
			sub.colorAttachmentCount = 1;
			sub.pColorAttachments = &colorRef;

			VkSubpassDependency dep{};
			dep.srcSubpass = VK_SUBPASS_EXTERNAL;
			dep.dstSubpass = 0;
			dep.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
			dep.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
			dep.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_SHADER_READ_BIT;
			dep.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

			VkRenderPassCreateInfo rpci{};
			rpci.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
			rpci.attachmentCount = 1;
			rpci.pAttachments = &colorAtt;
			rpci.subpassCount = 1;
			rpci.pSubpasses = &sub;
			rpci.dependencyCount = 1;
			rpci.pDependencies = &dep;
			if (gDevProc.vkCreateRenderPass(device_, &rpci, nullptr, &clearRenderPass_) != VK_SUCCESS)
				return false;
		}

		int fbW = 1, fbH = 1;
		SDL_GetWindowSizeInPixels(window_, &fbW, &fbH);
		if (!createSwapchainAndViews(std::max(1, fbW), std::max(1, fbH)))
		{
			logError("SDL3VulkanHost", "", 0, 0, "Failed to create initial Vulkan swapchain");
			return false;
		}

		frames_.resize(kFramesInFlight);
		for (auto &f : frames_)
		{
			VkCommandPoolCreateInfo cpci{};
			cpci.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
			cpci.flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT;
			cpci.queueFamilyIndex = graphicsQueueFamily_;
			if (gDevProc.vkCreateCommandPool(device_, &cpci, nullptr, &f.cmdPool) != VK_SUCCESS)
				return false;

			VkCommandBufferAllocateInfo cbai{};
			cbai.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
			cbai.commandPool = f.cmdPool;
			cbai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
			cbai.commandBufferCount = 1;
			if (gDevProc.vkAllocateCommandBuffers(device_, &cbai, &f.cmdBuf) != VK_SUCCESS)
				return false;

			VkFenceCreateInfo fci{};
			fci.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
			fci.flags = VK_FENCE_CREATE_SIGNALED_BIT;
			if (gDevProc.vkCreateFence(device_, &fci, nullptr, &f.inFlightFence) != VK_SUCCESS)
				return false;

			VkSemaphoreCreateInfo sci{};
			sci.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
			if (gDevProc.vkCreateSemaphore(device_, &sci, nullptr, &f.imageAvailable) != VK_SUCCESS)
				return false;
		}

		return true;
	}

	void SDL3VulkanHost::destroyVulkan()
	{
		if (renderer_)
			renderer_->setNativeFrameContext(nullptr);

		if (gpu_)
			gpu_->waitIdle();

		if (device_ && gDevProc.vkDeviceWaitIdle)
			gDevProc.vkDeviceWaitIdle(device_);

		destroySwapchainAndViews();

		if (device_)
		{
			if (clearRenderPass_ != VK_NULL_HANDLE)
			{
				gDevProc.vkDestroyRenderPass(device_, clearRenderPass_, nullptr);
				clearRenderPass_ = VK_NULL_HANDLE;
			}
			for (auto &f : frames_)
			{
				if (f.inFlightFence)
					gDevProc.vkDestroyFence(device_, f.inFlightFence, nullptr);
				if (f.imageAvailable)
					gDevProc.vkDestroySemaphore(device_, f.imageAvailable, nullptr);
				if (f.cmdBuf)
					gDevProc.vkFreeCommandBuffers(device_, f.cmdPool, 1, &f.cmdBuf);
				if (f.cmdPool)
					gDevProc.vkDestroyCommandPool(device_, f.cmdPool, nullptr);
			}
			frames_.clear();
		}

		assets_.reset();
		renderer_.reset();
		gpu_.reset();

		if (device_ && gDevProc.vkDestroyDevice)
		{
			gDevProc.vkDestroyDevice(device_, nullptr);
			device_ = VK_NULL_HANDLE;
		}

		if (surface_ && instance_ && gInstProc.vkDestroySurfaceKHR)
		{
			gInstProc.vkDestroySurfaceKHR(instance_, surface_, nullptr);
			surface_ = VK_NULL_HANDLE;
		}

		VulkanDetail::destroyDebugMessenger(vkGetInstanceProcAddr_, instance_, debugMessenger_);

		if (instance_ && gInstProc.vkDestroyInstance)
		{
			gInstProc.vkDestroyInstance(instance_, nullptr);
			instance_ = VK_NULL_HANDLE;
		}
	}

	bool SDL3VulkanHost::init(const WindowConfig &config)
	{
		if (initialized_)
			return true;

		if (!SDL_Init(SDL_INIT_VIDEO))
		{
			logError("SDL3VulkanHost", "", 0, 0, std::string("SDL_Init failed: ") + SDL_GetError());
			return false;
		}

		SDL_WindowFlags flags = SDL_WINDOW_VULKAN | SDL_WINDOW_HIGH_PIXEL_DENSITY;
		if (config.resizable)
			flags |= SDL_WINDOW_RESIZABLE;

		window_ = SDL_CreateWindow(config.title.c_str(), config.width, config.height, flags);
		if (!window_)
		{
			logError("SDL3VulkanHost", "", 0, 0, std::string("SDL_CreateWindow failed: ") + SDL_GetError());
			SDL_Quit();
			return false;
		}

		if (config.minWidth > 0 && config.minHeight > 0)
			SDL_SetWindowMinimumSize(window_, config.minWidth, config.minHeight);

		vsync_ = config.vsync;
		platform_ = std::make_unique<SDL3Platform>(window_);

		if (!initVulkan(config))
		{
			shutdown();
			return false;
		}

		renderer_ = std::make_unique<Renderer>(*gpu_);
		renderer_->setGeometryMode(config.geometryMode);
		renderer_->setFramebufferSize(
			std::max(1, static_cast<int>(swapchainExtent_.width)),
			std::max(1, static_cast<int>(swapchainExtent_.height)));
		assets_ = std::make_unique<DefaultAssetProvider>(*renderer_);

		lastTicksNs_ = SDL_GetTicksNS();
		deltaTime_ = 1.0f / 60.0f;
		frameIndex_ = 0;
		running_ = true;
		initialized_ = true;
		return true;
	}

	void SDL3VulkanHost::shutdown()
	{
		if (!initialized_ && !window_ && !instance_)
			return;

		unbind();
		destroyVulkan();
		platform_.reset();

		if (window_)
		{
			SDL_DestroyWindow(window_);
			window_ = nullptr;
		}
		SDL_Quit();
		running_ = false;
		initialized_ = false;
	}

	bool SDL3VulkanHost::pollFrame()
	{
		if (!initialized_)
			return false;

		const uint64_t now = SDL_GetTicksNS();
		const double elapsed = static_cast<double>(now - lastTicksNs_) * 1e-9;
		lastTicksNs_ = now;
		deltaTime_ = static_cast<float>(std::clamp(elapsed, 0.0001, 0.1));

		SDL_Event ev;
		while (SDL_PollEvent(&ev))
		{
			if (ev.type == SDL_EVENT_QUIT)
				running_ = false;
			else if (ev.type == SDL_EVENT_WINDOW_RESIZED ||
					 ev.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED)
				swapchainDirty_ = true;
		}

		if (window_ && renderer_)
		{
			int fbW = 0, fbH = 0;
			SDL_GetWindowSizeInPixels(window_, &fbW, &fbH);
			if (fbW > 0 && fbH > 0)
				renderer_->setFramebufferSize(fbW, fbH);
		}
		return running_;
	}

	void SDL3VulkanHost::beginDraw(Color clearColor)
	{
		frameStarted_ = false;
		if (!initialized_ || !window_ || !gpu_ || !renderer_ || frames_.empty())
			return;

		int fbW = 0, fbH = 0;
		SDL_GetWindowSizeInPixels(window_, &fbW, &fbH);
		if (fbW <= 0 || fbH <= 0)
			return;

		if (swapchainDirty_ ||
			static_cast<uint32_t>(fbW) != swapchainExtent_.width ||
			static_cast<uint32_t>(fbH) != swapchainExtent_.height)
		{
			if (!recreateSwapchain(fbW, fbH))
				return;
		}

		FrameSync &fs = frames_[frameIndex_ % static_cast<uint32_t>(frames_.size())];
		gDevProc.vkWaitForFences(device_, 1, &fs.inFlightFence, VK_TRUE, UINT64_MAX);

		uint32_t imgIdx = 0;
		VkResult acq = gDevProc.vkAcquireNextImageKHR(
			device_, swapchain_, UINT64_MAX, fs.imageAvailable, VK_NULL_HANDLE, &imgIdx);
		if (acq == VK_ERROR_OUT_OF_DATE_KHR)
		{
			recreateSwapchain(fbW, fbH);
			return;
		}
		if (acq != VK_SUCCESS && acq != VK_SUBOPTIMAL_KHR)
			return;
		if (acq == VK_SUBOPTIMAL_KHR)
			swapchainDirty_ = true;

		gDevProc.vkResetFences(device_, 1, &fs.inFlightFence);
		gDevProc.vkResetCommandPool(device_, fs.cmdPool, 0);
		gpu_->beginHostFrame(frameIndex_);

		currentImageIndex_ = imgIdx;

		VkCommandBufferBeginInfo cbbi{};
		cbbi.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
		cbbi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
		gDevProc.vkBeginCommandBuffer(fs.cmdBuf, &cbbi);

		// Transition UNDEFINED -> COLOR_ATTACHMENT_OPTIMAL and clear backbuffer using cached clearRenderPass_
		VkClearValue cv{};
		cv.color.float32[0] = clearColor.r / 255.0f;
		cv.color.float32[1] = clearColor.g / 255.0f;
		cv.color.float32[2] = clearColor.b / 255.0f;
		cv.color.float32[3] = clearColor.a / 255.0f;

		VkRenderPassBeginInfo rpbi{};
		rpbi.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
		rpbi.renderPass = clearRenderPass_;
		rpbi.framebuffer = swapchainFramebuffers_[currentImageIndex_];
		rpbi.renderArea.offset = {0, 0};
		rpbi.renderArea.extent = swapchainExtent_;
		rpbi.clearValueCount = 1;
		rpbi.pClearValues = &cv;

		gDevProc.vkCmdBeginRenderPass(fs.cmdBuf, &rpbi, VK_SUBPASS_CONTENTS_INLINE);
		gDevProc.vkCmdEndRenderPass(fs.cmdBuf);

		activeFrameCtx_.commandBuffer = fs.cmdBuf;
		activeFrameCtx_.swapchainFramebuffer = swapchainFramebuffers_[currentImageIndex_];
		activeFrameCtx_.frameIndex = frameIndex_;

		renderer_->setFramebufferSize(
			static_cast<int>(swapchainExtent_.width),
			static_cast<int>(swapchainExtent_.height));
		if (platform_)
			renderer_->setFrameTime(platform_->time());
		renderer_->setNativeFrameContext(&activeFrameCtx_);
		frameStarted_ = true;
	}

	void SDL3VulkanHost::endDraw()
	{
		if (!frameStarted_)
			return;
		frameStarted_ = false;

		if (renderer_)
			renderer_->setNativeFrameContext(nullptr);

		FrameSync &fs = frames_[frameIndex_ % static_cast<uint32_t>(frames_.size())];
		VkSemaphore renderFinished = renderFinishedSemaphores_[currentImageIndex_];

		VkImageMemoryBarrier toPresent{};
		toPresent.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
		toPresent.oldLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
		toPresent.newLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
		toPresent.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
		toPresent.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
		toPresent.image = swapchainImages_[currentImageIndex_];
		toPresent.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
		toPresent.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
		toPresent.dstAccessMask = 0;
		gDevProc.vkCmdPipelineBarrier(
			fs.cmdBuf,
			VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
			VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,
			0, 0, nullptr, 0, nullptr, 1, &toPresent);

		gDevProc.vkEndCommandBuffer(fs.cmdBuf);

		const VkPipelineStageFlags waitStage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
		VkSubmitInfo si{};
		si.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
		si.waitSemaphoreCount = 1;
		si.pWaitSemaphores = &fs.imageAvailable;
		si.pWaitDstStageMask = &waitStage;
		si.commandBufferCount = 1;
		si.pCommandBuffers = &fs.cmdBuf;
		si.signalSemaphoreCount = 1;
		si.pSignalSemaphores = &renderFinished;

		gDevProc.vkQueueSubmit(graphicsQueue_, 1, &si, fs.inFlightFence);

		VkPresentInfoKHR pi{};
		pi.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
		pi.waitSemaphoreCount = 1;
		pi.pWaitSemaphores = &renderFinished;
		pi.swapchainCount = 1;
		pi.pSwapchains = &swapchain_;
		pi.pImageIndices = &currentImageIndex_;

		const VkResult pres = gDevProc.vkQueuePresentKHR(graphicsQueue_, &pi);
		if (pres == VK_ERROR_OUT_OF_DATE_KHR || pres == VK_SUBOPTIMAL_KHR)
			swapchainDirty_ = true;

		++frameIndex_;
	}
} // namespace ZenitUI