#pragma once

#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES
#endif
#include <vulkan/vulkan.h>

#include "Logger.hpp"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace ZenitUI::VulkanDetail
{
	inline constexpr const char *kValidationLayerName = "VK_LAYER_KHRONOS_validation";

	inline bool isValidationRequested()
	{
		std::string val;
#if defined(_MSC_VER)
		char *buf = nullptr;
		size_t len = 0;
		if (_dupenv_s(&buf, &len, "ZENITUI_VK_VALIDATION") == 0 && buf != nullptr)
		{
			val.assign(buf);
			std::free(buf);
		}
#else
		if (const char *env = std::getenv("ZENITUI_VK_VALIDATION"))
			val.assign(env);
#endif
		if (!val.empty())
			return val != "0" && val != "false" && val != "FALSE" && val != "off" && val != "OFF";

#if !defined(NDEBUG)
		return true;
#else
		return false;
#endif
	}

	inline bool hasInstanceLayer(PFN_vkGetInstanceProcAddr getInstProc, const char *layerName)
	{
		if (!getInstProc || !layerName)
			return false;
		auto enumLayers = reinterpret_cast<PFN_vkEnumerateInstanceLayerProperties>(
			getInstProc(VK_NULL_HANDLE, "vkEnumerateInstanceLayerProperties"));
		if (!enumLayers)
			return false;

		uint32_t count = 0;
		if (enumLayers(&count, nullptr) != VK_SUCCESS || count == 0)
			return false;
		std::vector<VkLayerProperties> props(count);
		if (enumLayers(&count, props.data()) != VK_SUCCESS)
			return false;

		for (const auto &p : props)
		{
			if (std::strcmp(p.layerName, layerName) == 0)
				return true;
		}
		return false;
	}

	inline bool hasInstanceExtension(PFN_vkGetInstanceProcAddr getInstProc, const char *extName)
	{
		if (!getInstProc || !extName)
			return false;
		auto enumExts = reinterpret_cast<PFN_vkEnumerateInstanceExtensionProperties>(
			getInstProc(VK_NULL_HANDLE, "vkEnumerateInstanceExtensionProperties"));
		if (!enumExts)
			return false;

		uint32_t count = 0;
		if (enumExts(nullptr, &count, nullptr) != VK_SUCCESS || count == 0)
			return false;
		std::vector<VkExtensionProperties> props(count);
		if (enumExts(nullptr, &count, props.data()) != VK_SUCCESS)
			return false;

		for (const auto &p : props)
		{
			if (std::strcmp(p.extensionName, extName) == 0)
				return true;
		}
		return false;
	}

	inline bool hasDeviceExtension(PFN_vkGetInstanceProcAddr getInstProc,
								   VkInstance instance,
								   VkPhysicalDevice physDev,
								   const char *extName)
	{
		if (!getInstProc || !instance || !physDev || !extName)
			return false;
		auto enumDevExts = reinterpret_cast<PFN_vkEnumerateDeviceExtensionProperties>(
			getInstProc(instance, "vkEnumerateDeviceExtensionProperties"));
		if (!enumDevExts)
			return false;

		uint32_t count = 0;
		if (enumDevExts(physDev, nullptr, &count, nullptr) != VK_SUCCESS || count == 0)
			return false;
		std::vector<VkExtensionProperties> props(count);
		if (enumDevExts(physDev, nullptr, &count, props.data()) != VK_SUCCESS)
			return false;

		for (const auto &p : props)
		{
			if (std::strcmp(p.extensionName, extName) == 0)
				return true;
		}
		return false;
	}

	inline VKAPI_ATTR VkBool32 VKAPI_CALL validationDebugCallback(
		VkDebugUtilsMessageSeverityFlagBitsEXT severity,
		VkDebugUtilsMessageTypeFlagsEXT /*type*/,
		const VkDebugUtilsMessengerCallbackDataEXT *callbackData,
		void * /*userData*/)
	{
		const char *msg = (callbackData && callbackData->pMessage)
							  ? callbackData->pMessage
							  : "(no Vulkan validation message)";
		if (severity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT)
			logError("VulkanValidation", "", 0, 0, msg);
		else if (severity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
			logWarn("VulkanValidation", "", 0, 0, msg);
		return VK_FALSE;
	}

	inline VkDebugUtilsMessengerCreateInfoEXT makeDebugMessengerCreateInfo() noexcept
	{
		VkDebugUtilsMessengerCreateInfoEXT ci{};
		ci.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
		ci.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
							 VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
		ci.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
						 VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
						 VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
		ci.pfnUserCallback = &validationDebugCallback;
		return ci;
	}

	inline void appendValidationIfEnabled(PFN_vkGetInstanceProcAddr getInstProc,
										  std::vector<const char *> &instExts,
										  std::vector<const char *> &instLayers,
										  bool &outHasDebugUtils)
	{
		outHasDebugUtils = false;
		if (!isValidationRequested())
			return;

		if (!hasInstanceLayer(getInstProc, kValidationLayerName))
		{
			logWarn("VulkanValidation", "", 0, 0,
					"ZENITUI_VK_VALIDATION enabled, but VK_LAYER_KHRONOS_validation is not installed");
			return;
		}

		instLayers.push_back(kValidationLayerName);
		if (hasInstanceExtension(getInstProc, VK_EXT_DEBUG_UTILS_EXTENSION_NAME))
		{
			const bool alreadyListed = std::any_of(instExts.begin(), instExts.end(), [](const char *s)
												   { return std::strcmp(s, VK_EXT_DEBUG_UTILS_EXTENSION_NAME) == 0; });
			if (!alreadyListed)
				instExts.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
			outHasDebugUtils = true;
		}
	}

	inline VkDebugUtilsMessengerEXT createDebugMessenger(PFN_vkGetInstanceProcAddr getInstProc,
														 VkInstance instance)
	{
		if (!getInstProc || !instance)
			return VK_NULL_HANDLE;
		auto createFn = reinterpret_cast<PFN_vkCreateDebugUtilsMessengerEXT>(
			getInstProc(instance, "vkCreateDebugUtilsMessengerEXT"));
		if (!createFn)
			return VK_NULL_HANDLE;

		VkDebugUtilsMessengerCreateInfoEXT ci = makeDebugMessengerCreateInfo();
		VkDebugUtilsMessengerEXT messenger = VK_NULL_HANDLE;
		if (createFn(instance, &ci, nullptr, &messenger) != VK_SUCCESS)
			return VK_NULL_HANDLE;
		return messenger;
	}

	inline void destroyDebugMessenger(PFN_vkGetInstanceProcAddr getInstProc,
									  VkInstance instance,
									  VkDebugUtilsMessengerEXT &messenger)
	{
		if (!messenger || !getInstProc || !instance)
			return;
		auto destroyFn = reinterpret_cast<PFN_vkDestroyDebugUtilsMessengerEXT>(
			getInstProc(instance, "vkDestroyDebugUtilsMessengerEXT"));
		if (destroyFn)
			destroyFn(instance, messenger, nullptr);
		messenger = VK_NULL_HANDLE;
	}
} // namespace ZenitUI::VulkanDetail