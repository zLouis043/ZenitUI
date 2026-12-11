#pragma once

// @backend_name     Vulkan 1.1
// @backend_target   ZenitUI::RendererVulkan
// @backend_role     Platform-agnostic Vulkan 1.1 IGpuBackend (GPU SDF, SPIR-V reflection, MSAA targets, dynamic loader)
// @backend_features GPU SDF, Effects (SPIR-V), NestedTargets (MSAA), TargetSubRect, NativeReflection
// @backend_classes  ZenitUI::VulkanBackend

#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES
#endif
#include <vulkan/vulkan.h>

#include "render/IGpuBackend.hpp"

#include <cstdint>
#include <memory>

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \struct VulkanBackendInitInfo
	 * \brief External Vulkan handles supplied by the host or engine to construct `VulkanBackend`.
	 */
	struct VulkanBackendInitInfo
	{
		PFN_vkGetInstanceProcAddr getInstanceProcAddr{nullptr};
		VkInstance instance{VK_NULL_HANDLE};
		VkPhysicalDevice physicalDevice{VK_NULL_HANDLE};
		VkDevice device{VK_NULL_HANDLE};
		VkQueue graphicsQueue{VK_NULL_HANDLE};
		uint32_t graphicsQueueFamily{0};
		VkFormat swapchainFormat{VK_FORMAT_B8G8R8A8_UNORM};
		uint32_t framesInFlight{2};
		int msaaSamples{4};
	};

	/**
	 * \struct VulkanFrameContext
	 * \brief Per-frame native context passed via `Renderer::setNativeFrameContext(&ctx)`.
	 */
	struct VulkanFrameContext
	{
		VkCommandBuffer commandBuffer{VK_NULL_HANDLE};
		VkFramebuffer swapchainFramebuffer{VK_NULL_HANDLE};
		uint32_t frameIndex{0};
	};

	/**
	 * \class VulkanBackend
	 * \ingroup grp_backends
	 * \brief Platform-agnostic Vulkan 1.1 `IGpuBackend` with analytical 2D SDF uber-shader,
	 *        SPIR-V reflection, MSAA off-screen render targets, and multi-submit frame arenas.
	 */
	class VulkanBackend final : public IGpuBackend
	{
	public:
		explicit VulkanBackend(const VulkanBackendInitInfo &info);
		~VulkanBackend() override;

		VulkanBackend(const VulkanBackend &) = delete;
		VulkanBackend &operator=(const VulkanBackend &) = delete;

		bool isReady() const noexcept;

		/**
		 * \brief Render pass compatible with swapchain framebuffers (`LOAD_OP_LOAD`,
		 *        `COLOR_ATTACHMENT_OPTIMAL` -> `COLOR_ATTACHMENT_OPTIMAL`).
		 */
		VkRenderPass swapchainRenderPass() const noexcept;

		/**
		 * \brief Reset per-frame staging/vertex/index/UBO/descriptor arenas and flush
		 *        deferred deletions for \p frameIndex. Call once per host frame after
		 *        waiting on the frame's in-flight fence.
		 */
		void beginHostFrame(uint32_t frameIndex);

		/** \brief Wait for GPU idle and flush all pending deferred deletions. */
		void waitIdle();

		// ---- IGpuBackend ----

		std::string_view name() const override { return "Vulkan 1.1"; }
		GpuCapabilities capabilities() const override;

		TextureHandle createTexture(int w, int h, const uint8_t *rgbaPixels = nullptr) override;
		void destroyTexture(TextureHandle t) override;

		TargetHandle createTarget(int w, int h) override;
		void destroyTarget(TargetHandle t) override;
		TextureHandle targetTexture(TargetHandle t) const override;
		bool targetsOriginBottomLeft() const noexcept override { return false; }

		EffectHandle createEffect(const EffectDesc &desc,
								  UniformLayout *outReflectedLayout = nullptr) override;
		void destroyEffect(EffectHandle e) override;

		void submit(const RenderFrameData &frame,
					void *nativeFrameContext = nullptr) override;

	private:
		struct Impl;
		std::unique_ptr<Impl> impl_;
	};

	/** @} */
} // namespace ZenitUI