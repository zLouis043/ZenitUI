#include "VulkanBackend.hpp"
#include "VulkanBuiltInShaders.hpp"
#include "Logger.hpp"

#include <algorithm>
#include <array>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

namespace ZenitUI
{
	namespace
	{
		constexpr uint32_t kSpvMagic = 0x07230203u;
		constexpr uint16_t kSpvOpName = 5u;
		constexpr uint16_t kSpvOpMemberName = 6u;
		constexpr uint16_t kSpvOpTypeInt = 21u;
		constexpr uint16_t kSpvOpTypeFloat = 22u;
		constexpr uint16_t kSpvOpTypeVector = 23u;
		constexpr uint16_t kSpvOpTypeMatrix = 24u;
		constexpr uint16_t kSpvOpTypeSampledImage = 27u;
		constexpr uint16_t kSpvOpTypeStruct = 30u;
		constexpr uint16_t kSpvOpTypePointer = 32u;
		constexpr uint16_t kSpvOpVariable = 59u;
		constexpr uint16_t kSpvOpDecorate = 71u;
		constexpr uint16_t kSpvOpMemberDecorate = 72u;

		constexpr uint32_t kSpvDecBlock = 2u;
		constexpr uint32_t kSpvDecBinding = 33u;
		constexpr uint32_t kSpvDecOffset = 35u;
		constexpr uint32_t kSpvStorageUniformConstant = 0u;
		constexpr uint32_t kSpvStorageUniform = 2u;

		uint32_t alignUpU32(uint32_t v, uint32_t a) noexcept
		{
			const uint32_t align = (a > 1u) ? a : 1u;
			return ((v + align - 1u) / align) * align;
		}

		VkDeviceSize alignUpSize(VkDeviceSize v, VkDeviceSize a) noexcept
		{
			const VkDeviceSize align = (a > 1u) ? a : 1u;
			return ((v + align - 1u) / align) * align;
		}

		std::string readSpvString(const uint32_t *words, uint32_t maxWords)
		{
			std::string out;
			const char *chars = reinterpret_cast<const char *>(words);
			const size_t maxBytes = static_cast<size_t>(maxWords) * 4u;
			for (size_t i = 0; i < maxBytes && chars[i] != '\0'; ++i)
				out.push_back(chars[i]);
			return out;
		}

		// Lightweight native SPIR-V binary reflector for ZenitUI's EffectParams (binding 1)
		// and optional extra sampled-image textures (bindings 2..3 -> slots 0..1).
		void reflectSpirv(std::span<const uint8_t> bytecode, UniformLayout &out)
		{
			if (bytecode.size() < 20 || (bytecode.size() % 4) != 0)
				return;

			const size_t wordCount = bytecode.size() / 4;
			std::vector<uint32_t> words(wordCount);
			std::memcpy(words.data(), bytecode.data(), bytecode.size());
			if (words[0] != kSpvMagic)
				return;

			struct TypeInfo
			{
				enum class Kind
				{
					Unknown,
					Float,
					Int,
					Vector,
					Matrix,
					Struct,
					Pointer,
					SampledImage
				} kind{Kind::Unknown};
				uint32_t elemType{0};
				uint32_t count{0};
				std::vector<uint32_t> members;
			};

			struct VarInfo
			{
				uint32_t ptrType{0};
				uint32_t storageClass{0};
			};

			std::unordered_map<uint32_t, std::string> names;
			std::unordered_map<uint64_t, std::string> memberNames;
			std::unordered_map<uint32_t, uint32_t> bindings;
			std::unordered_map<uint64_t, uint32_t> memberOffsets;
			std::unordered_map<uint32_t, TypeInfo> types;
			std::unordered_map<uint32_t, VarInfo> vars;

			auto packKey = [](uint32_t id, uint32_t member) -> uint64_t
			{
				return (static_cast<uint64_t>(id) << 32) | static_cast<uint64_t>(member);
			};

			size_t i = 5;
			while (i < wordCount)
			{
				const uint32_t header = words[i];
				const uint16_t op = static_cast<uint16_t>(header & 0xFFFFu);
				const uint16_t len = static_cast<uint16_t>(header >> 16);
				if (len == 0 || i + len > wordCount)
					break;

				switch (op)
				{
				case kSpvOpName:
					if (len >= 3)
						names[words[i + 1]] = readSpvString(&words[i + 2], len - 2u);
					break;
				case kSpvOpMemberName:
					if (len >= 4)
						memberNames[packKey(words[i + 1], words[i + 2])] = readSpvString(&words[i + 3], len - 3u);
					break;
				case kSpvOpDecorate:
					if (len >= 4 && words[i + 2] == kSpvDecBinding)
						bindings[words[i + 1]] = words[i + 3];
					else if (len >= 3 && words[i + 2] == kSpvDecBlock)
						(void)0;
					break;
				case kSpvOpMemberDecorate:
					if (len >= 5 && words[i + 3] == kSpvDecOffset)
						memberOffsets[packKey(words[i + 1], words[i + 2])] = words[i + 4];
					break;
				case kSpvOpTypeInt:
					if (len >= 4)
						types[words[i + 1]] = {TypeInfo::Kind::Int, 0, words[i + 2], {}};
					break;
				case kSpvOpTypeFloat:
					if (len >= 3)
						types[words[i + 1]] = {TypeInfo::Kind::Float, 0, words[i + 2], {}};
					break;
				case kSpvOpTypeVector:
					if (len >= 4)
						types[words[i + 1]] = {TypeInfo::Kind::Vector, words[i + 2], words[i + 3], {}};
					break;
				case kSpvOpTypeMatrix:
					if (len >= 4)
						types[words[i + 1]] = {TypeInfo::Kind::Matrix, words[i + 2], words[i + 3], {}};
					break;
				case kSpvOpTypeSampledImage:
					if (len >= 3)
						types[words[i + 1]] = {TypeInfo::Kind::SampledImage, words[i + 2], 0, {}};
					break;
				case kSpvOpTypeStruct:
					if (len >= 2)
					{
						TypeInfo ti{};
						ti.kind = TypeInfo::Kind::Struct;
						for (uint16_t m = 2; m < len; ++m)
							ti.members.push_back(words[i + m]);
						types[words[i + 1]] = std::move(ti);
					}
					break;
				case kSpvOpTypePointer:
					if (len >= 4)
						types[words[i + 1]] = {TypeInfo::Kind::Pointer, words[i + 3], words[i + 2], {}};
					break;
				case kSpvOpVariable:
					if (len >= 4)
						vars[words[i + 2]] = {words[i + 1], words[i + 3]};
					break;
				default:
					break;
				}
				i += len;
			}

			for (const auto &[varId, var] : vars)
			{
				auto bit = bindings.find(varId);
				if (bit == bindings.end())
					continue;
				const uint32_t binding = bit->second;

				auto ptit = types.find(var.ptrType);
				if (ptit == types.end() || ptit->second.kind != TypeInfo::Kind::Pointer)
					continue;
				const uint32_t pointeeId = ptit->second.elemType;
				auto tit = types.find(pointeeId);
				if (tit == types.end())
					continue;

				if (var.storageClass == kSpvStorageUniform && binding == 1u &&
					tit->second.kind == TypeInfo::Kind::Struct)
				{
					uint32_t maxEnd = 0;
					for (uint32_t m = 0; m < tit->second.members.size(); ++m)
					{
						const uint64_t mk = packKey(pointeeId, m);
						auto nit = memberNames.find(mk);
						auto oit = memberOffsets.find(mk);
						if (nit == memberNames.end() || oit == memberOffsets.end())
							continue;

						const uint32_t offset = oit->second;
						const auto &mt = types[tit->second.members[m]];
						UniformFieldType ftype = UniformFieldType::Float;
						uint32_t fsize = 4;

						if (mt.kind == TypeInfo::Kind::Float)
						{
							ftype = UniformFieldType::Float;
							fsize = 4;
						}
						else if (mt.kind == TypeInfo::Kind::Int)
						{
							ftype = UniformFieldType::Int;
							fsize = 4;
						}
						else if (mt.kind == TypeInfo::Kind::Vector)
						{
							if (mt.count == 2)
							{
								ftype = UniformFieldType::Vec2;
								fsize = 8;
							}
							else if (mt.count == 3)
							{
								ftype = UniformFieldType::Vec3;
								fsize = 12;
							}
							else if (mt.count == 4)
							{
								ftype = UniformFieldType::Vec4;
								fsize = 16;
							}
						}
						else if (mt.kind == TypeInfo::Kind::Matrix)
						{
							ftype = UniformFieldType::Mat4;
							fsize = 64;
						}

						out.fields.push_back(UniformFieldDesc{nit->second, offset, fsize, ftype});
						maxEnd = std::max(maxEnd, offset + fsize);
					}
					if (maxEnd > 0)
						out.blockSize = alignUpU32(maxEnd, 16u);
				}
				else if (var.storageClass == kSpvStorageUniformConstant &&
						 tit->second.kind == TypeInfo::Kind::SampledImage &&
						 binding >= 2u && binding < 2u + kMaxExtraEffectTextures)
				{
					auto nit = names.find(varId);
					if (nit != names.end() && !nit->second.empty())
						out.extraTextures.push_back(TextureSlotDesc{nit->second, binding - 2u});
				}
			}
		}

		// Column-major orthographic projection for Vulkan NDC: (0,0)->(-1,-1), (W,H)->(+1,+1)
		void makeVulkanOrtho(float projW, float projH, float outMat[16]) noexcept
		{
			const float w = (projW > 0.001f) ? projW : 1.0f;
			const float h = (projH > 0.001f) ? projH : 1.0f;
			std::memset(outMat, 0, sizeof(float) * 16);
			outMat[0] = 2.0f / w;
			outMat[5] = 2.0f / h;
			outMat[10] = 1.0f;
			outMat[12] = -1.0f;
			outMat[13] = -1.0f;
			outMat[15] = 1.0f;
		}

		VkPipelineColorBlendAttachmentState makeBlendState(BlendMode mode) noexcept
		{
			VkPipelineColorBlendAttachmentState b{};
			b.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
							   VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
			switch (mode)
			{
			case BlendMode::Alpha:
				b.blendEnable = VK_TRUE;
				b.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
				b.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
				b.colorBlendOp = VK_BLEND_OP_ADD;
				b.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
				b.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
				b.alphaBlendOp = VK_BLEND_OP_ADD;
				break;
			case BlendMode::Premultiplied:
				b.blendEnable = VK_TRUE;
				b.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;
				b.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
				b.colorBlendOp = VK_BLEND_OP_ADD;
				b.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
				b.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
				b.alphaBlendOp = VK_BLEND_OP_ADD;
				break;
			case BlendMode::Replace:
				b.blendEnable = VK_FALSE;
				break;
			}
			return b;
		}
	} // namespace

	struct VulkanBackend::Impl
	{
		// ---- Dynamically loaded Vulkan 1.1 function table ----
		PFN_vkGetDeviceProcAddr vkGetDeviceProcAddr{nullptr};
		PFN_vkGetPhysicalDeviceProperties vkGetPhysicalDeviceProperties{nullptr};
		PFN_vkGetPhysicalDeviceMemoryProperties vkGetPhysicalDeviceMemoryProperties{nullptr};

		PFN_vkDeviceWaitIdle vkDeviceWaitIdle{nullptr};
		PFN_vkCreateBuffer vkCreateBuffer{nullptr};
		PFN_vkDestroyBuffer vkDestroyBuffer{nullptr};
		PFN_vkGetBufferMemoryRequirements vkGetBufferMemoryRequirements{nullptr};
		PFN_vkBindBufferMemory vkBindBufferMemory{nullptr};
		PFN_vkCreateImage vkCreateImage{nullptr};
		PFN_vkDestroyImage vkDestroyImage{nullptr};
		PFN_vkGetImageMemoryRequirements vkGetImageMemoryRequirements{nullptr};
		PFN_vkBindImageMemory vkBindImageMemory{nullptr};
		PFN_vkCreateImageView vkCreateImageView{nullptr};
		PFN_vkDestroyImageView vkDestroyImageView{nullptr};
		PFN_vkAllocateMemory vkAllocateMemory{nullptr};
		PFN_vkFreeMemory vkFreeMemory{nullptr};
		PFN_vkMapMemory vkMapMemory{nullptr};
		PFN_vkUnmapMemory vkUnmapMemory{nullptr};
		PFN_vkCreateSampler vkCreateSampler{nullptr};
		PFN_vkDestroySampler vkDestroySampler{nullptr};
		PFN_vkCreateRenderPass vkCreateRenderPass{nullptr};
		PFN_vkDestroyRenderPass vkDestroyRenderPass{nullptr};
		PFN_vkCreateFramebuffer vkCreateFramebuffer{nullptr};
		PFN_vkDestroyFramebuffer vkDestroyFramebuffer{nullptr};
		PFN_vkCreateDescriptorSetLayout vkCreateDescriptorSetLayout{nullptr};
		PFN_vkDestroyDescriptorSetLayout vkDestroyDescriptorSetLayout{nullptr};
		PFN_vkCreatePipelineLayout vkCreatePipelineLayout{nullptr};
		PFN_vkDestroyPipelineLayout vkDestroyPipelineLayout{nullptr};
		PFN_vkCreateShaderModule vkCreateShaderModule{nullptr};
		PFN_vkDestroyShaderModule vkDestroyShaderModule{nullptr};
		PFN_vkCreateGraphicsPipelines vkCreateGraphicsPipelines{nullptr};
		PFN_vkDestroyPipeline vkDestroyPipeline{nullptr};
		PFN_vkCreateDescriptorPool vkCreateDescriptorPool{nullptr};
		PFN_vkDestroyDescriptorPool vkDestroyDescriptorPool{nullptr};
		PFN_vkResetDescriptorPool vkResetDescriptorPool{nullptr};
		PFN_vkAllocateDescriptorSets vkAllocateDescriptorSets{nullptr};
		PFN_vkUpdateDescriptorSets vkUpdateDescriptorSets{nullptr};
		PFN_vkCreateCommandPool vkCreateCommandPool{nullptr};
		PFN_vkDestroyCommandPool vkDestroyCommandPool{nullptr};
		PFN_vkAllocateCommandBuffers vkAllocateCommandBuffers{nullptr};
		PFN_vkFreeCommandBuffers vkFreeCommandBuffers{nullptr};
		PFN_vkBeginCommandBuffer vkBeginCommandBuffer{nullptr};
		PFN_vkEndCommandBuffer vkEndCommandBuffer{nullptr};
		PFN_vkQueueSubmit vkQueueSubmit{nullptr};
		PFN_vkCreateFence vkCreateFence{nullptr};
		PFN_vkDestroyFence vkDestroyFence{nullptr};
		PFN_vkWaitForFences vkWaitForFences{nullptr};
		PFN_vkResetFences vkResetFences{nullptr};
		PFN_vkCmdPipelineBarrier vkCmdPipelineBarrier{nullptr};
		PFN_vkCmdCopyBufferToImage vkCmdCopyBufferToImage{nullptr};
		PFN_vkCmdBeginRenderPass vkCmdBeginRenderPass{nullptr};
		PFN_vkCmdEndRenderPass vkCmdEndRenderPass{nullptr};
		PFN_vkCmdBindPipeline vkCmdBindPipeline{nullptr};
		PFN_vkCmdSetViewport vkCmdSetViewport{nullptr};
		PFN_vkCmdSetScissor vkCmdSetScissor{nullptr};
		PFN_vkCmdPushConstants vkCmdPushConstants{nullptr};
		PFN_vkCmdBindDescriptorSets vkCmdBindDescriptorSets{nullptr};
		PFN_vkCmdBindVertexBuffers vkCmdBindVertexBuffers{nullptr};
		PFN_vkCmdBindIndexBuffer vkCmdBindIndexBuffer{nullptr};
		PFN_vkCmdDrawIndexed vkCmdDrawIndexed{nullptr};

		// ---- Core handles ----
		VkInstance instance{VK_NULL_HANDLE};
		VkPhysicalDevice physDev{VK_NULL_HANDLE};
		VkDevice device{VK_NULL_HANDLE};
		VkQueue graphicsQueue{VK_NULL_HANDLE};
		uint32_t graphicsQueueFamily{0};
		VkFormat swapchainFormat{VK_FORMAT_B8G8R8A8_UNORM};
		uint32_t framesInFlight{2};
		VkSampleCountFlagBits msaaSamples{VK_SAMPLE_COUNT_1_BIT};
		VkPhysicalDeviceProperties physProps{};
		VkPhysicalDeviceMemoryProperties memProps{};
		uint32_t uniformAlignment{256};
		bool ready{false};

		// ---- Shared static Vulkan resources ----
		VkSampler linearSampler{VK_NULL_HANDLE};
		VkDescriptorSetLayout descSetLayout{VK_NULL_HANDLE};
		VkPipelineLayout pipelineLayout{VK_NULL_HANDLE};
		VkRenderPass swapchainRenderPass{VK_NULL_HANDLE};
		VkRenderPass offscreenClearPass{VK_NULL_HANDLE};
		VkRenderPass offscreenLoadPass{VK_NULL_HANDLE};

		VkShaderModule uberVertMod{VK_NULL_HANDLE};
		VkShaderModule uberFragMod{VK_NULL_HANDLE};
		VkShaderModule effectVertMod{VK_NULL_HANDLE};

		// [0] = swapchain (1x), [1] = offscreen (msaaSamples); [blendMode]
		std::array<std::array<VkPipeline, 3>, 2> uberPipelines{};

		VkCommandPool uploadCmdPool{VK_NULL_HANDLE};
		VkFence uploadFence{VK_NULL_HANDLE};

		TextureHandle whiteTex{};
		uint32_t nextId{1};

		// ---- Dynamic resource tables ----
		struct TextureObj
		{
			VkImage image{VK_NULL_HANDLE};
			VkDeviceMemory memory{VK_NULL_HANDLE};
			VkImageView view{VK_NULL_HANDLE};
			int width{0};
			int height{0};
			bool ownedByTarget{false};
		};

		struct TargetObj
		{
			VkImage colorImage{VK_NULL_HANDLE};
			VkDeviceMemory colorMemory{VK_NULL_HANDLE};
			VkImageView colorView{VK_NULL_HANDLE};

			VkImage msaaImage{VK_NULL_HANDLE};
			VkDeviceMemory msaaMemory{VK_NULL_HANDLE};
			VkImageView msaaView{VK_NULL_HANDLE};

			VkFramebuffer framebuffer{VK_NULL_HANDLE};
			uint32_t textureHandleId{0};
			int width{0};
			int height{0};
		};

		struct EffectObj
		{
			VkShaderModule vertMod{VK_NULL_HANDLE};
			VkShaderModule fragMod{VK_NULL_HANDLE};
			bool ownsVert{false};
			std::array<std::array<VkPipeline, 3>, 2> pipelines{};
		};

		struct BufferArena
		{
			VkBuffer buffer{VK_NULL_HANDLE};
			VkDeviceMemory memory{VK_NULL_HANDLE};
			uint8_t *mapped{nullptr};
			VkDeviceSize capacity{0};
			VkDeviceSize used{0};
		};

		struct GarbageItem
		{
			enum class Kind
			{
				Buffer,
				Image,
				ImageView,
				Framebuffer,
				Pipeline,
				ShaderModule,
				DeviceMemory
			} kind{Kind::Buffer};
			uint64_t handle{0};
		};

		struct FrameArena
		{
			BufferArena vertex;
			BufferArena index;
			BufferArena uniform;
			BufferArena staging;
			VkDescriptorPool descPool{VK_NULL_HANDLE};
			std::vector<GarbageItem> garbage;
		};

		std::unordered_map<uint32_t, TextureObj> textures;
		std::unordered_map<uint32_t, TargetObj> targets;
		std::unordered_map<uint32_t, EffectObj> effects;
		std::vector<FrameArena> frames;
		uint32_t currentFrameIdx{0};

		bool loadFunctions(PFN_vkGetInstanceProcAddr getInstProc)
		{
			if (!getInstProc || !instance || !device)
				return false;

			auto loadInst = [&](auto &fn, const char *name) -> bool
			{
				fn = reinterpret_cast<std::remove_reference_t<decltype(fn)>>(getInstProc(instance, name));
				return fn != nullptr;
			};
			if (!loadInst(vkGetDeviceProcAddr, "vkGetDeviceProcAddr") ||
				!loadInst(vkGetPhysicalDeviceProperties, "vkGetPhysicalDeviceProperties") ||
				!loadInst(vkGetPhysicalDeviceMemoryProperties, "vkGetPhysicalDeviceMemoryProperties"))
				return false;

			auto loadDev = [&](auto &fn, const char *name) -> bool
			{
				fn = reinterpret_cast<std::remove_reference_t<decltype(fn)>>(vkGetDeviceProcAddr(device, name));
				return fn != nullptr;
			};

			return loadDev(vkDeviceWaitIdle, "vkDeviceWaitIdle") &&
				   loadDev(vkCreateBuffer, "vkCreateBuffer") &&
				   loadDev(vkDestroyBuffer, "vkDestroyBuffer") &&
				   loadDev(vkGetBufferMemoryRequirements, "vkGetBufferMemoryRequirements") &&
				   loadDev(vkBindBufferMemory, "vkBindBufferMemory") &&
				   loadDev(vkCreateImage, "vkCreateImage") &&
				   loadDev(vkDestroyImage, "vkDestroyImage") &&
				   loadDev(vkGetImageMemoryRequirements, "vkGetImageMemoryRequirements") &&
				   loadDev(vkBindImageMemory, "vkBindImageMemory") &&
				   loadDev(vkCreateImageView, "vkCreateImageView") &&
				   loadDev(vkDestroyImageView, "vkDestroyImageView") &&
				   loadDev(vkAllocateMemory, "vkAllocateMemory") &&
				   loadDev(vkFreeMemory, "vkFreeMemory") &&
				   loadDev(vkMapMemory, "vkMapMemory") &&
				   loadDev(vkUnmapMemory, "vkUnmapMemory") &&
				   loadDev(vkCreateSampler, "vkCreateSampler") &&
				   loadDev(vkDestroySampler, "vkDestroySampler") &&
				   loadDev(vkCreateRenderPass, "vkCreateRenderPass") &&
				   loadDev(vkDestroyRenderPass, "vkDestroyRenderPass") &&
				   loadDev(vkCreateFramebuffer, "vkCreateFramebuffer") &&
				   loadDev(vkDestroyFramebuffer, "vkDestroyFramebuffer") &&
				   loadDev(vkCreateDescriptorSetLayout, "vkCreateDescriptorSetLayout") &&
				   loadDev(vkDestroyDescriptorSetLayout, "vkDestroyDescriptorSetLayout") &&
				   loadDev(vkCreatePipelineLayout, "vkCreatePipelineLayout") &&
				   loadDev(vkDestroyPipelineLayout, "vkDestroyPipelineLayout") &&
				   loadDev(vkCreateShaderModule, "vkCreateShaderModule") &&
				   loadDev(vkDestroyShaderModule, "vkDestroyShaderModule") &&
				   loadDev(vkCreateGraphicsPipelines, "vkCreateGraphicsPipelines") &&
				   loadDev(vkDestroyPipeline, "vkDestroyPipeline") &&
				   loadDev(vkCreateDescriptorPool, "vkCreateDescriptorPool") &&
				   loadDev(vkDestroyDescriptorPool, "vkDestroyDescriptorPool") &&
				   loadDev(vkResetDescriptorPool, "vkResetDescriptorPool") &&
				   loadDev(vkAllocateDescriptorSets, "vkAllocateDescriptorSets") &&
				   loadDev(vkUpdateDescriptorSets, "vkUpdateDescriptorSets") &&
				   loadDev(vkCreateCommandPool, "vkCreateCommandPool") &&
				   loadDev(vkDestroyCommandPool, "vkDestroyCommandPool") &&
				   loadDev(vkAllocateCommandBuffers, "vkAllocateCommandBuffers") &&
				   loadDev(vkFreeCommandBuffers, "vkFreeCommandBuffers") &&
				   loadDev(vkBeginCommandBuffer, "vkBeginCommandBuffer") &&
				   loadDev(vkEndCommandBuffer, "vkEndCommandBuffer") &&
				   loadDev(vkQueueSubmit, "vkQueueSubmit") &&
				   loadDev(vkCreateFence, "vkCreateFence") &&
				   loadDev(vkDestroyFence, "vkDestroyFence") &&
				   loadDev(vkWaitForFences, "vkWaitForFences") &&
				   loadDev(vkResetFences, "vkResetFences") &&
				   loadDev(vkCmdPipelineBarrier, "vkCmdPipelineBarrier") &&
				   loadDev(vkCmdCopyBufferToImage, "vkCmdCopyBufferToImage") &&
				   loadDev(vkCmdBeginRenderPass, "vkCmdBeginRenderPass") &&
				   loadDev(vkCmdEndRenderPass, "vkCmdEndRenderPass") &&
				   loadDev(vkCmdBindPipeline, "vkCmdBindPipeline") &&
				   loadDev(vkCmdSetViewport, "vkCmdSetViewport") &&
				   loadDev(vkCmdSetScissor, "vkCmdSetScissor") &&
				   loadDev(vkCmdPushConstants, "vkCmdPushConstants") &&
				   loadDev(vkCmdBindDescriptorSets, "vkCmdBindDescriptorSets") &&
				   loadDev(vkCmdBindVertexBuffers, "vkCmdBindVertexBuffers") &&
				   loadDev(vkCmdBindIndexBuffer, "vkCmdBindIndexBuffer") &&
				   loadDev(vkCmdDrawIndexed, "vkCmdDrawIndexed");
		}

		uint32_t findMemoryType(uint32_t typeBits, VkMemoryPropertyFlags props) const
		{
			for (uint32_t i = 0; i < memProps.memoryTypeCount; ++i)
			{
				if ((typeBits & (1u << i)) && (memProps.memoryTypes[i].propertyFlags & props) == props)
					return i;
			}
			return UINT32_MAX;
		}

		void deferDestroy(GarbageItem::Kind kind, uint64_t handle)
		{
			if (handle == 0)
				return;
			if (!frames.empty())
				frames[currentFrameIdx % frames.size()].garbage.push_back({kind, handle});
		}

		void flushGarbage(FrameArena &fa)
		{
			for (const auto &g : fa.garbage)
			{
				switch (g.kind)
				{
				case GarbageItem::Kind::Buffer:
					vkDestroyBuffer(device, reinterpret_cast<VkBuffer>(g.handle), nullptr);
					break;
				case GarbageItem::Kind::Image:
					vkDestroyImage(device, reinterpret_cast<VkImage>(g.handle), nullptr);
					break;
				case GarbageItem::Kind::ImageView:
					vkDestroyImageView(device, reinterpret_cast<VkImageView>(g.handle), nullptr);
					break;
				case GarbageItem::Kind::Framebuffer:
					vkDestroyFramebuffer(device, reinterpret_cast<VkFramebuffer>(g.handle), nullptr);
					break;
				case GarbageItem::Kind::Pipeline:
					vkDestroyPipeline(device, reinterpret_cast<VkPipeline>(g.handle), nullptr);
					break;
				case GarbageItem::Kind::ShaderModule:
					vkDestroyShaderModule(device, reinterpret_cast<VkShaderModule>(g.handle), nullptr);
					break;
				case GarbageItem::Kind::DeviceMemory:
					vkFreeMemory(device, reinterpret_cast<VkDeviceMemory>(g.handle), nullptr);
					break;
				}
			}
			fa.garbage.clear();
		}

		bool ensureArena(BufferArena &arena, VkDeviceSize required, VkBufferUsageFlags usage)
		{
			if (arena.buffer != VK_NULL_HANDLE && arena.capacity >= required)
				return true;

			if (arena.buffer != VK_NULL_HANDLE)
			{
				if (arena.mapped)
				{
					vkUnmapMemory(device, arena.memory);
					arena.mapped = nullptr;
				}
				deferDestroy(GarbageItem::Kind::Buffer, reinterpret_cast<uint64_t>(arena.buffer));
				deferDestroy(GarbageItem::Kind::DeviceMemory, reinterpret_cast<uint64_t>(arena.memory));
				arena.buffer = VK_NULL_HANDLE;
				arena.memory = VK_NULL_HANDLE;
				arena.capacity = 0;
				arena.used = 0;
			}

			const VkDeviceSize newCap = std::max<VkDeviceSize>(required, std::max<VkDeviceSize>(65536u, arena.capacity * 2u));

			VkBufferCreateInfo bci{};
			bci.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
			bci.size = newCap;
			bci.usage = usage;
			bci.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

			if (vkCreateBuffer(device, &bci, nullptr, &arena.buffer) != VK_SUCCESS)
				return false;

			VkMemoryRequirements req{};
			vkGetBufferMemoryRequirements(device, arena.buffer, &req);
			const uint32_t memType = findMemoryType(
				req.memoryTypeBits,
				VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
			if (memType == UINT32_MAX)
			{
				vkDestroyBuffer(device, arena.buffer, nullptr);
				arena.buffer = VK_NULL_HANDLE;
				return false;
			}

			VkMemoryAllocateInfo mai{};
			mai.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
			mai.allocationSize = req.size;
			mai.memoryTypeIndex = memType;
			if (vkAllocateMemory(device, &mai, nullptr, &arena.memory) != VK_SUCCESS)
			{
				vkDestroyBuffer(device, arena.buffer, nullptr);
				arena.buffer = VK_NULL_HANDLE;
				return false;
			}

			vkBindBufferMemory(device, arena.buffer, arena.memory, 0);
			void *ptr = nullptr;
			if (vkMapMemory(device, arena.memory, 0, newCap, 0, &ptr) != VK_SUCCESS)
				return false;

			arena.mapped = static_cast<uint8_t *>(ptr);
			arena.capacity = newCap;
			arena.used = 0;
			return true;
		}

		VkShaderModule createShaderModule(const uint32_t *code, size_t byteSize)
		{
			if (!code || byteSize == 0 || (byteSize % 4) != 0)
				return VK_NULL_HANDLE;
			VkShaderModuleCreateInfo ci{};
			ci.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
			ci.codeSize = byteSize;
			ci.pCode = code;
			VkShaderModule mod = VK_NULL_HANDLE;
			if (vkCreateShaderModule(device, &ci, nullptr, &mod) != VK_SUCCESS)
				return VK_NULL_HANDLE;
			return mod;
		}

		bool createRenderPasses()
		{
			// 1. Swapchain render pass: LOAD_OP_LOAD so multiple submit() calls (app + Inspector) compose cleanly
			{
				VkAttachmentDescription colorAtt{};
				colorAtt.format = swapchainFormat;
				colorAtt.samples = VK_SAMPLE_COUNT_1_BIT;
				colorAtt.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
				colorAtt.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
				colorAtt.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
				colorAtt.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
				colorAtt.initialLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
				colorAtt.finalLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

				VkAttachmentReference colorRef{0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
				VkSubpassDescription subpass{};
				subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
				subpass.colorAttachmentCount = 1;
				subpass.pColorAttachments = &colorRef;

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
				rpci.pSubpasses = &subpass;
				rpci.dependencyCount = 1;
				rpci.pDependencies = &dep;
				if (vkCreateRenderPass(device, &rpci, nullptr, &swapchainRenderPass) != VK_SUCCESS)
					return false;
			}

			// 2. Offscreen render passes (CLEAR and LOAD variants, with optional MSAA resolve)
			auto buildOffscreenPass = [&](VkAttachmentLoadOp loadOp, VkRenderPass &outPass) -> bool
			{
				const bool useMsaa = (msaaSamples != VK_SAMPLE_COUNT_1_BIT);
				std::array<VkAttachmentDescription, 2> atts{};
				uint32_t attCount = useMsaa ? 2u : 1u;

				if (useMsaa)
				{
					// Attachment 0: MSAA render surface
					atts[0].format = VK_FORMAT_R8G8B8A8_UNORM;
					atts[0].samples = msaaSamples;
					atts[0].loadOp = loadOp;
					atts[0].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
					atts[0].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
					atts[0].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
					atts[0].initialLayout = (loadOp == VK_ATTACHMENT_LOAD_OP_CLEAR)
												? VK_IMAGE_LAYOUT_UNDEFINED
												: VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
					atts[0].finalLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

					// Attachment 1: 1x resolved sampled texture
					atts[1].format = VK_FORMAT_R8G8B8A8_UNORM;
					atts[1].samples = VK_SAMPLE_COUNT_1_BIT;
					atts[1].loadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
					atts[1].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
					atts[1].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
					atts[1].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
					atts[1].initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
					atts[1].finalLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
				}
				else
				{
					atts[0].format = VK_FORMAT_R8G8B8A8_UNORM;
					atts[0].samples = VK_SAMPLE_COUNT_1_BIT;
					atts[0].loadOp = loadOp;
					atts[0].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
					atts[0].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
					atts[0].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
					atts[0].initialLayout = (loadOp == VK_ATTACHMENT_LOAD_OP_CLEAR)
												? VK_IMAGE_LAYOUT_UNDEFINED
												: VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
					atts[0].finalLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
				}

				VkAttachmentReference colorRef{0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
				VkAttachmentReference resolveRef{1, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};

				VkSubpassDescription subpass{};
				subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
				subpass.colorAttachmentCount = 1;
				subpass.pColorAttachments = &colorRef;
				subpass.pResolveAttachments = useMsaa ? &resolveRef : nullptr;

				std::array<VkSubpassDependency, 2> deps{};
				deps[0].srcSubpass = VK_SUBPASS_EXTERNAL;
				deps[0].dstSubpass = 0;
				deps[0].srcStageMask = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
				deps[0].dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
				deps[0].srcAccessMask = VK_ACCESS_SHADER_READ_BIT;
				deps[0].dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

				deps[1].srcSubpass = 0;
				deps[1].dstSubpass = VK_SUBPASS_EXTERNAL;
				deps[1].srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
				deps[1].dstStageMask = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
				deps[1].srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
				deps[1].dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

				VkRenderPassCreateInfo rpci{};
				rpci.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
				rpci.attachmentCount = attCount;
				rpci.pAttachments = atts.data();
				rpci.subpassCount = 1;
				rpci.pSubpasses = &subpass;
				rpci.dependencyCount = static_cast<uint32_t>(deps.size());
				rpci.pDependencies = deps.data();
				return vkCreateRenderPass(device, &rpci, nullptr, &outPass) == VK_SUCCESS;
			};

			return buildOffscreenPass(VK_ATTACHMENT_LOAD_OP_CLEAR, offscreenClearPass) &&
				   buildOffscreenPass(VK_ATTACHMENT_LOAD_OP_LOAD, offscreenLoadPass);
		}

		VkPipeline buildPipeline(VkShaderModule vs, VkShaderModule fs,
								 VkRenderPass rp, VkSampleCountFlagBits samples,
								 BlendMode blend)
		{
			VkPipelineShaderStageCreateInfo stages[2]{};
			stages[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
			stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
			stages[0].module = vs;
			stages[0].pName = "main";
			stages[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
			stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
			stages[1].module = fs;
			stages[1].pName = "main";

			VkVertexInputBindingDescription binding{};
			binding.binding = 0;
			binding.stride = sizeof(UberVertex);
			binding.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

			std::array<VkVertexInputAttributeDescription, 5> attrs{{
				{0, 0, VK_FORMAT_R32G32_SFLOAT, static_cast<uint32_t>(offsetof(UberVertex, pos))},
				{1, 0, VK_FORMAT_R32G32_SFLOAT, static_cast<uint32_t>(offsetof(UberVertex, uvOrLocal))},
				{2, 0, VK_FORMAT_R8G8B8A8_UNORM, static_cast<uint32_t>(offsetof(UberVertex, color))},
				{3, 0, VK_FORMAT_R32G32B32A32_SFLOAT, static_cast<uint32_t>(offsetof(UberVertex, rectParams))},
				{4, 0, VK_FORMAT_R32G32B32A32_SFLOAT, static_cast<uint32_t>(offsetof(UberVertex, extraParams))},
			}};

			VkPipelineVertexInputStateCreateInfo vi{};
			vi.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
			vi.vertexBindingDescriptionCount = 1;
			vi.pVertexBindingDescriptions = &binding;
			vi.vertexAttributeDescriptionCount = static_cast<uint32_t>(attrs.size());
			vi.pVertexAttributeDescriptions = attrs.data();

			VkPipelineInputAssemblyStateCreateInfo ia{};
			ia.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
			ia.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;

			VkPipelineViewportStateCreateInfo vp{};
			vp.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
			vp.viewportCount = 1;
			vp.scissorCount = 1;

			VkPipelineRasterizationStateCreateInfo rs{};
			rs.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
			rs.polygonMode = VK_POLYGON_MODE_FILL;
			rs.cullMode = VK_CULL_MODE_NONE;
			rs.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
			rs.lineWidth = 1.0f;

			VkPipelineMultisampleStateCreateInfo ms{};
			ms.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
			ms.rasterizationSamples = samples;

			VkPipelineColorBlendAttachmentState cba = makeBlendState(blend);
			VkPipelineColorBlendStateCreateInfo cb{};
			cb.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
			cb.attachmentCount = 1;
			cb.pAttachments = &cba;

			const VkDynamicState dynStates[2] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
			VkPipelineDynamicStateCreateInfo dyn{};
			dyn.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
			dyn.dynamicStateCount = 2;
			dyn.pDynamicStates = dynStates;

			VkGraphicsPipelineCreateInfo pci{};
			pci.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
			pci.stageCount = 2;
			pci.pStages = stages;
			pci.pVertexInputState = &vi;
			pci.pInputAssemblyState = &ia;
			pci.pViewportState = &vp;
			pci.pRasterizationState = &rs;
			pci.pMultisampleState = &ms;
			pci.pColorBlendState = &cb;
			pci.pDynamicState = &dyn;
			pci.layout = pipelineLayout;
			pci.renderPass = rp;
			pci.subpass = 0;

			VkPipeline pipe = VK_NULL_HANDLE;
			if (vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pci, nullptr, &pipe) != VK_SUCCESS)
				return VK_NULL_HANDLE;
			return pipe;
		}

		bool createPipelineVariants(VkShaderModule vs, VkShaderModule fs,
									std::array<std::array<VkPipeline, 3>, 2> &out)
		{
			for (int targetKind = 0; targetKind < 2; ++targetKind)
			{
				VkRenderPass rp = (targetKind == 0) ? swapchainRenderPass : offscreenClearPass;
				VkSampleCountFlagBits samples = (targetKind == 0) ? VK_SAMPLE_COUNT_1_BIT : msaaSamples;
				for (int b = 0; b < 3; ++b)
				{
					out[targetKind][b] = buildPipeline(vs, fs, rp, samples, static_cast<BlendMode>(b));
					if (out[targetKind][b] == VK_NULL_HANDLE)
						return false;
				}
			}
			return true;
		}

		void transitionImage(VkCommandBuffer cmd, VkImage img,
							 VkImageLayout oldLayout, VkImageLayout newLayout,
							 VkAccessFlags srcAccess, VkAccessFlags dstAccess,
							 VkPipelineStageFlags srcStage, VkPipelineStageFlags dstStage)
		{
			VkImageMemoryBarrier bar{};
			bar.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
			bar.oldLayout = oldLayout;
			bar.newLayout = newLayout;
			bar.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
			bar.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
			bar.image = img;
			bar.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
			bar.srcAccessMask = srcAccess;
			bar.dstAccessMask = dstAccess;
			vkCmdPipelineBarrier(cmd, srcStage, dstStage, 0, 0, nullptr, 0, nullptr, 1, &bar);
		}

		bool createImage2D(int w, int h, VkSampleCountFlagBits samples, VkImageUsageFlags usage,
						   VkImage &outImg, VkDeviceMemory &outMem, VkImageView &outView)
		{
			VkImageCreateInfo ici{};
			ici.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
			ici.imageType = VK_IMAGE_TYPE_2D;
			ici.format = VK_FORMAT_R8G8B8A8_UNORM;
			ici.extent = {static_cast<uint32_t>(w), static_cast<uint32_t>(h), 1u};
			ici.mipLevels = 1;
			ici.arrayLayers = 1;
			ici.samples = samples;
			ici.tiling = VK_IMAGE_TILING_OPTIMAL;
			ici.usage = usage;
			ici.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
			ici.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;

			if (vkCreateImage(device, &ici, nullptr, &outImg) != VK_SUCCESS)
				return false;

			VkMemoryRequirements req{};
			vkGetImageMemoryRequirements(device, outImg, &req);
			const uint32_t memType = findMemoryType(req.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
			if (memType == UINT32_MAX)
			{
				vkDestroyImage(device, outImg, nullptr);
				outImg = VK_NULL_HANDLE;
				return false;
			}

			VkMemoryAllocateInfo mai{};
			mai.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
			mai.allocationSize = req.size;
			mai.memoryTypeIndex = memType;
			if (vkAllocateMemory(device, &mai, nullptr, &outMem) != VK_SUCCESS)
			{
				vkDestroyImage(device, outImg, nullptr);
				outImg = VK_NULL_HANDLE;
				return false;
			}

			vkBindImageMemory(device, outImg, outMem, 0);

			VkImageViewCreateInfo ivci{};
			ivci.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
			ivci.image = outImg;
			ivci.viewType = VK_IMAGE_VIEW_TYPE_2D;
			ivci.format = VK_FORMAT_R8G8B8A8_UNORM;
			ivci.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
			if (vkCreateImageView(device, &ivci, nullptr, &outView) != VK_SUCCESS)
			{
				vkFreeMemory(device, outMem, nullptr);
				vkDestroyImage(device, outImg, nullptr);
				outImg = VK_NULL_HANDLE;
				outMem = VK_NULL_HANDLE;
				return false;
			}
			return true;
		}

		bool immediateUploadTexture(VkImage img, int w, int h, const uint8_t *rgbaPixels)
		{
			const VkDeviceSize byteSize = static_cast<VkDeviceSize>(w) * static_cast<VkDeviceSize>(h) * 4u;

			VkBuffer stageBuf = VK_NULL_HANDLE;
			VkDeviceMemory stageMem = VK_NULL_HANDLE;
			VkBufferCreateInfo bci{};
			bci.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
			bci.size = byteSize;
			bci.usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
			bci.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
			if (vkCreateBuffer(device, &bci, nullptr, &stageBuf) != VK_SUCCESS)
				return false;

			VkMemoryRequirements req{};
			vkGetBufferMemoryRequirements(device, stageBuf, &req);
			const uint32_t memType = findMemoryType(
				req.memoryTypeBits,
				VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
			if (memType == UINT32_MAX)
			{
				vkDestroyBuffer(device, stageBuf, nullptr);
				return false;
			}

			VkMemoryAllocateInfo mai{};
			mai.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
			mai.allocationSize = req.size;
			mai.memoryTypeIndex = memType;
			if (vkAllocateMemory(device, &mai, nullptr, &stageMem) != VK_SUCCESS)
			{
				vkDestroyBuffer(device, stageBuf, nullptr);
				return false;
			}
			vkBindBufferMemory(device, stageBuf, stageMem, 0);

			void *mapped = nullptr;
			vkMapMemory(device, stageMem, 0, byteSize, 0, &mapped);
			if (rgbaPixels)
				std::memcpy(mapped, rgbaPixels, static_cast<size_t>(byteSize));
			else
				std::memset(mapped, 0, static_cast<size_t>(byteSize));
			vkUnmapMemory(device, stageMem);

			VkCommandBufferAllocateInfo cbai{};
			cbai.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
			cbai.commandPool = uploadCmdPool;
			cbai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
			cbai.commandBufferCount = 1;
			VkCommandBuffer cmd = VK_NULL_HANDLE;
			vkAllocateCommandBuffers(device, &cbai, &cmd);

			VkCommandBufferBeginInfo bi{};
			bi.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
			bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
			vkBeginCommandBuffer(cmd, &bi);

			transitionImage(cmd, img,
							VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
							0, VK_ACCESS_TRANSFER_WRITE_BIT,
							VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT);

			VkBufferImageCopy region{};
			region.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
			region.imageExtent = {static_cast<uint32_t>(w), static_cast<uint32_t>(h), 1u};
			vkCmdCopyBufferToImage(cmd, stageBuf, img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);

			transitionImage(cmd, img,
							VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
							VK_ACCESS_TRANSFER_WRITE_BIT, VK_ACCESS_SHADER_READ_BIT,
							VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);

			vkEndCommandBuffer(cmd);

			vkResetFences(device, 1, &uploadFence);
			VkSubmitInfo si{};
			si.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
			si.commandBufferCount = 1;
			si.pCommandBuffers = &cmd;
			vkQueueSubmit(graphicsQueue, 1, &si, uploadFence);
			vkWaitForFences(device, 1, &uploadFence, VK_TRUE, UINT64_MAX);

			vkFreeCommandBuffers(device, uploadCmdPool, 1, &cmd);
			vkDestroyBuffer(device, stageBuf, nullptr);
			vkFreeMemory(device, stageMem, nullptr);
			return true;
		}
	};

	VulkanBackend::VulkanBackend(const VulkanBackendInitInfo &info)
		: impl_(std::make_unique<Impl>())
	{
		impl_->instance = info.instance;
		impl_->physDev = info.physicalDevice;
		impl_->device = info.device;
		impl_->graphicsQueue = info.graphicsQueue;
		impl_->graphicsQueueFamily = info.graphicsQueueFamily;
		impl_->swapchainFormat = info.swapchainFormat;
		impl_->framesInFlight = std::max<uint32_t>(1u, info.framesInFlight);

		if (!impl_->loadFunctions(info.getInstanceProcAddr))
		{
			logError("VulkanBackend", "", 0, 0, "Failed to resolve Vulkan 1.1 function pointers");
			return;
		}

		impl_->vkGetPhysicalDeviceProperties(impl_->physDev, &impl_->physProps);
		impl_->vkGetPhysicalDeviceMemoryProperties(impl_->physDev, &impl_->memProps);

		impl_->uniformAlignment = std::max<uint32_t>(
			16u, static_cast<uint32_t>(impl_->physProps.limits.minUniformBufferOffsetAlignment));

		const VkSampleCountFlags supported = impl_->physProps.limits.framebufferColorSampleCounts;
		if (info.msaaSamples >= 4 && (supported & VK_SAMPLE_COUNT_4_BIT))
			impl_->msaaSamples = VK_SAMPLE_COUNT_4_BIT;
		else if (info.msaaSamples >= 2 && (supported & VK_SAMPLE_COUNT_2_BIT))
			impl_->msaaSamples = VK_SAMPLE_COUNT_2_BIT;
		else
			impl_->msaaSamples = VK_SAMPLE_COUNT_1_BIT;

		// Sampler
		{
			VkSamplerCreateInfo sci{};
			sci.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
			sci.magFilter = VK_FILTER_LINEAR;
			sci.minFilter = VK_FILTER_LINEAR;
			sci.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
			sci.addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
			sci.addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
			sci.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
			if (impl_->vkCreateSampler(impl_->device, &sci, nullptr, &impl_->linearSampler) != VK_SUCCESS)
				return;
		}

		// Descriptor set layout: binding 0 (u_Texture), binding 1 (EffectParams dynamic UBO), bindings 2..3 (extra textures)
		{
			std::array<VkDescriptorSetLayoutBinding, 4> bindings{};
			bindings[0] = {0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};
			bindings[1] = {1, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};
			bindings[2] = {2, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};
			bindings[3] = {3, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};

			VkDescriptorSetLayoutCreateInfo dlci{};
			dlci.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
			dlci.bindingCount = static_cast<uint32_t>(bindings.size());
			dlci.pBindings = bindings.data();
			if (impl_->vkCreateDescriptorSetLayout(impl_->device, &dlci, nullptr, &impl_->descSetLayout) != VK_SUCCESS)
				return;
		}

		// Pipeline layout: 64-byte mat4 push constant + set 0
		{
			VkPushConstantRange pcr{};
			pcr.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;
			pcr.offset = 0;
			pcr.size = 64;

			VkPipelineLayoutCreateInfo plci{};
			plci.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
			plci.setLayoutCount = 1;
			plci.pSetLayouts = &impl_->descSetLayout;
			plci.pushConstantRangeCount = 1;
			plci.pPushConstantRanges = &pcr;
			if (impl_->vkCreatePipelineLayout(impl_->device, &plci, nullptr, &impl_->pipelineLayout) != VK_SUCCESS)
				return;
		}

		if (!impl_->createRenderPasses())
			return;

		// Built-in SPIR-V shader modules
		impl_->uberVertMod = impl_->createShaderModule(
			VulkanShaders::kUberVertSpv, sizeof(VulkanShaders::kUberVertSpv));
		impl_->uberFragMod = impl_->createShaderModule(
			VulkanShaders::kUberFragSpv, sizeof(VulkanShaders::kUberFragSpv));
		impl_->effectVertMod = impl_->createShaderModule(
			VulkanShaders::kCanonicalEffectVertSpv, sizeof(VulkanShaders::kCanonicalEffectVertSpv));

		if (!impl_->uberVertMod || !impl_->uberFragMod || !impl_->effectVertMod)
		{
			logError("VulkanBackend", "", 0, 0, "Failed to create built-in Vulkan shader modules");
			return;
		}

		if (!impl_->createPipelineVariants(impl_->uberVertMod, impl_->uberFragMod, impl_->uberPipelines))
		{
			logError("VulkanBackend", "", 0, 0, "Failed to create built-in Vulkan graphics pipelines");
			return;
		}

		// Upload command pool & fence
		{
			VkCommandPoolCreateInfo cpci{};
			cpci.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
			cpci.flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT;
			cpci.queueFamilyIndex = impl_->graphicsQueueFamily;
			if (impl_->vkCreateCommandPool(impl_->device, &cpci, nullptr, &impl_->uploadCmdPool) != VK_SUCCESS)
				return;

			VkFenceCreateInfo fci{};
			fci.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
			if (impl_->vkCreateFence(impl_->device, &fci, nullptr, &impl_->uploadFence) != VK_SUCCESS)
				return;
		}

		// Per-frame arenas & descriptor pools
		impl_->frames.resize(impl_->framesInFlight);
		for (auto &fa : impl_->frames)
		{
			VkDescriptorPoolSize poolSizes[2]{
				{VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1536},
				{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 512},
			};
			VkDescriptorPoolCreateInfo dpci{};
			dpci.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
			dpci.maxSets = 512;
			dpci.poolSizeCount = 2;
			dpci.pPoolSizes = poolSizes;
			if (impl_->vkCreateDescriptorPool(impl_->device, &dpci, nullptr, &fa.descPool) != VK_SUCCESS)
				return;
		}

		const uint8_t whitePx[4] = {255, 255, 255, 255};
		impl_->whiteTex = createTexture(1, 1, whitePx);
		if (!impl_->whiteTex.valid())
			return;

		impl_->ready = true;
	}

	VulkanBackend::~VulkanBackend()
	{
		if (!impl_ || !impl_->device || !impl_->vkDeviceWaitIdle)
			return;

		impl_->vkDeviceWaitIdle(impl_->device);

		for (auto &[id, fx] : impl_->effects)
		{
			for (auto &row : fx.pipelines)
				for (VkPipeline p : row)
					if (p)
						impl_->vkDestroyPipeline(impl_->device, p, nullptr);
			if (fx.fragMod)
				impl_->vkDestroyShaderModule(impl_->device, fx.fragMod, nullptr);
			if (fx.ownsVert && fx.vertMod)
				impl_->vkDestroyShaderModule(impl_->device, fx.vertMod, nullptr);
		}
		impl_->effects.clear();

		for (auto &[id, tg] : impl_->targets)
		{
			if (tg.framebuffer)
				impl_->vkDestroyFramebuffer(impl_->device, tg.framebuffer, nullptr);
			if (tg.msaaView)
				impl_->vkDestroyImageView(impl_->device, tg.msaaView, nullptr);
			if (tg.msaaImage)
				impl_->vkDestroyImage(impl_->device, tg.msaaImage, nullptr);
			if (tg.msaaMemory)
				impl_->vkFreeMemory(impl_->device, tg.msaaMemory, nullptr);
			if (tg.colorView)
				impl_->vkDestroyImageView(impl_->device, tg.colorView, nullptr);
			if (tg.colorImage)
				impl_->vkDestroyImage(impl_->device, tg.colorImage, nullptr);
			if (tg.colorMemory)
				impl_->vkFreeMemory(impl_->device, tg.colorMemory, nullptr);
		}
		impl_->targets.clear();

		for (auto &[id, tx] : impl_->textures)
		{
			if (!tx.ownedByTarget)
			{
				if (tx.view)
					impl_->vkDestroyImageView(impl_->device, tx.view, nullptr);
				if (tx.image)
					impl_->vkDestroyImage(impl_->device, tx.image, nullptr);
				if (tx.memory)
					impl_->vkFreeMemory(impl_->device, tx.memory, nullptr);
			}
		}
		impl_->textures.clear();

		for (auto &fa : impl_->frames)
		{
			impl_->flushGarbage(fa);
			auto destroyArena = [&](Impl::BufferArena &a)
			{
				if (a.mapped)
					impl_->vkUnmapMemory(impl_->device, a.memory);
				if (a.buffer)
					impl_->vkDestroyBuffer(impl_->device, a.buffer, nullptr);
				if (a.memory)
					impl_->vkFreeMemory(impl_->device, a.memory, nullptr);
			};
			destroyArena(fa.vertex);
			destroyArena(fa.index);
			destroyArena(fa.uniform);
			destroyArena(fa.staging);
			if (fa.descPool)
				impl_->vkDestroyDescriptorPool(impl_->device, fa.descPool, nullptr);
		}
		impl_->frames.clear();

		for (auto &row : impl_->uberPipelines)
			for (VkPipeline p : row)
				if (p)
					impl_->vkDestroyPipeline(impl_->device, p, nullptr);

		if (impl_->uberVertMod)
			impl_->vkDestroyShaderModule(impl_->device, impl_->uberVertMod, nullptr);
		if (impl_->uberFragMod)
			impl_->vkDestroyShaderModule(impl_->device, impl_->uberFragMod, nullptr);
		if (impl_->effectVertMod)
			impl_->vkDestroyShaderModule(impl_->device, impl_->effectVertMod, nullptr);

		if (impl_->uploadFence)
			impl_->vkDestroyFence(impl_->device, impl_->uploadFence, nullptr);
		if (impl_->uploadCmdPool)
			impl_->vkDestroyCommandPool(impl_->device, impl_->uploadCmdPool, nullptr);
		if (impl_->offscreenClearPass)
			impl_->vkDestroyRenderPass(impl_->device, impl_->offscreenClearPass, nullptr);
		if (impl_->offscreenLoadPass)
			impl_->vkDestroyRenderPass(impl_->device, impl_->offscreenLoadPass, nullptr);
		if (impl_->swapchainRenderPass)
			impl_->vkDestroyRenderPass(impl_->device, impl_->swapchainRenderPass, nullptr);
		if (impl_->pipelineLayout)
			impl_->vkDestroyPipelineLayout(impl_->device, impl_->pipelineLayout, nullptr);
		if (impl_->descSetLayout)
			impl_->vkDestroyDescriptorSetLayout(impl_->device, impl_->descSetLayout, nullptr);
		if (impl_->linearSampler)
			impl_->vkDestroySampler(impl_->device, impl_->linearSampler, nullptr);
	}

	bool VulkanBackend::isReady() const noexcept
	{
		return impl_ && impl_->ready;
	}

	VkRenderPass VulkanBackend::swapchainRenderPass() const noexcept
	{
		return impl_ ? impl_->swapchainRenderPass : VK_NULL_HANDLE;
	}

	void VulkanBackend::beginHostFrame(uint32_t frameIndex)
	{
		if (!impl_ || !impl_->ready || impl_->frames.empty())
			return;
		impl_->currentFrameIdx = frameIndex % static_cast<uint32_t>(impl_->frames.size());
		auto &fa = impl_->frames[impl_->currentFrameIdx];
		impl_->flushGarbage(fa);
		fa.vertex.used = 0;
		fa.index.used = 0;
		fa.uniform.used = 0;
		fa.staging.used = 0;
		impl_->vkResetDescriptorPool(impl_->device, fa.descPool, 0);
	}

	void VulkanBackend::waitIdle()
	{
		if (!impl_ || !impl_->device || !impl_->vkDeviceWaitIdle)
			return;
		impl_->vkDeviceWaitIdle(impl_->device);
		for (auto &fa : impl_->frames)
			impl_->flushGarbage(fa);
	}

	GpuCapabilities VulkanBackend::capabilities() const
	{
		GpuCapabilities c{};
		c.shaderLanguage = ShaderLanguage::SPIRV;
		c.supportsEffects = true;
		c.supportsNestedTargets = true;
		c.supportsTargetSubRect = true;
		c.supportsNativeReflection = true;
		c.supportsGpuSdf = true;
		c.maxTextureSize = impl_ ? static_cast<int>(impl_->physProps.limits.maxImageDimension2D) : 4096;
		c.maxUniformBlockSize = 4096;
		c.uniformAlignment = impl_ ? impl_->uniformAlignment : 256u;
		return c;
	}

	TextureHandle VulkanBackend::createTexture(int w, int h, const uint8_t *rgbaPixels)
	{
		if (!impl_ || w <= 0 || h <= 0)
			return {};

		Impl::TextureObj obj{};
		obj.width = w;
		obj.height = h;
		if (!impl_->createImage2D(
				w, h, VK_SAMPLE_COUNT_1_BIT,
				VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
				obj.image, obj.memory, obj.view))
			return {};

		if (!impl_->immediateUploadTexture(obj.image, w, h, rgbaPixels))
		{
			impl_->vkDestroyImageView(impl_->device, obj.view, nullptr);
			impl_->vkDestroyImage(impl_->device, obj.image, nullptr);
			impl_->vkFreeMemory(impl_->device, obj.memory, nullptr);
			return {};
		}

		const uint32_t id = impl_->nextId++;
		impl_->textures[id] = obj;
		return {id, w, h};
	}

	void VulkanBackend::destroyTexture(TextureHandle t)
	{
		if (!impl_ || !t.valid())
			return;
		auto it = impl_->textures.find(t.id);
		if (it == impl_->textures.end())
			return;
		if (!it->second.ownedByTarget)
		{
			impl_->deferDestroy(Impl::GarbageItem::Kind::ImageView, reinterpret_cast<uint64_t>(it->second.view));
			impl_->deferDestroy(Impl::GarbageItem::Kind::Image, reinterpret_cast<uint64_t>(it->second.image));
			impl_->deferDestroy(Impl::GarbageItem::Kind::DeviceMemory, reinterpret_cast<uint64_t>(it->second.memory));
		}
		impl_->textures.erase(it);
	}

	TargetHandle VulkanBackend::createTarget(int w, int h)
	{
		if (!impl_ || !impl_->ready || w <= 0 || h <= 0)
			return {};

		Impl::TargetObj tg{};
		tg.width = w;
		tg.height = h;

		if (!impl_->createImage2D(
				w, h, VK_SAMPLE_COUNT_1_BIT,
				VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
				tg.colorImage, tg.colorMemory, tg.colorView))
			return {};

		const bool useMsaa = (impl_->msaaSamples != VK_SAMPLE_COUNT_1_BIT);
		if (useMsaa)
		{
			if (!impl_->createImage2D(
					w, h, impl_->msaaSamples,
					VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
					tg.msaaImage, tg.msaaMemory, tg.msaaView))
			{
				impl_->vkDestroyImageView(impl_->device, tg.colorView, nullptr);
				impl_->vkDestroyImage(impl_->device, tg.colorImage, nullptr);
				impl_->vkFreeMemory(impl_->device, tg.colorMemory, nullptr);
				return {};
			}
		}

		VkImageView fbAtts[2] = {
			useMsaa ? tg.msaaView : tg.colorView,
			tg.colorView};

		VkFramebufferCreateInfo fci{};
		fci.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
		fci.renderPass = impl_->offscreenClearPass;
		fci.attachmentCount = useMsaa ? 2u : 1u;
		fci.pAttachments = fbAtts;
		fci.width = static_cast<uint32_t>(w);
		fci.height = static_cast<uint32_t>(h);
		fci.layers = 1;

		if (impl_->vkCreateFramebuffer(impl_->device, &fci, nullptr, &tg.framebuffer) != VK_SUCCESS)
		{
			if (tg.msaaView)
				impl_->vkDestroyImageView(impl_->device, tg.msaaView, nullptr);
			if (tg.msaaImage)
				impl_->vkDestroyImage(impl_->device, tg.msaaImage, nullptr);
			if (tg.msaaMemory)
				impl_->vkFreeMemory(impl_->device, tg.msaaMemory, nullptr);
			impl_->vkDestroyImageView(impl_->device, tg.colorView, nullptr);
			impl_->vkDestroyImage(impl_->device, tg.colorImage, nullptr);
			impl_->vkFreeMemory(impl_->device, tg.colorMemory, nullptr);
			return {};
		}

		const uint32_t targetId = impl_->nextId++;
		const uint32_t texId = impl_->nextId++;
		tg.textureHandleId = texId;

		Impl::TextureObj texObj{};
		texObj.image = tg.colorImage;
		texObj.memory = tg.colorMemory;
		texObj.view = tg.colorView;
		texObj.width = w;
		texObj.height = h;
		texObj.ownedByTarget = true;

		impl_->textures[texId] = texObj;
		impl_->targets[targetId] = tg;
		return {targetId, w, h};
	}

	void VulkanBackend::destroyTarget(TargetHandle t)
	{
		if (!impl_ || !t.valid())
			return;
		auto it = impl_->targets.find(t.id);
		if (it == impl_->targets.end())
			return;

		impl_->textures.erase(it->second.textureHandleId);
		impl_->deferDestroy(Impl::GarbageItem::Kind::Framebuffer, reinterpret_cast<uint64_t>(it->second.framebuffer));
		if (it->second.msaaView)
			impl_->deferDestroy(Impl::GarbageItem::Kind::ImageView, reinterpret_cast<uint64_t>(it->second.msaaView));
		if (it->second.msaaImage)
			impl_->deferDestroy(Impl::GarbageItem::Kind::Image, reinterpret_cast<uint64_t>(it->second.msaaImage));
		if (it->second.msaaMemory)
			impl_->deferDestroy(Impl::GarbageItem::Kind::DeviceMemory, reinterpret_cast<uint64_t>(it->second.msaaMemory));
		impl_->deferDestroy(Impl::GarbageItem::Kind::ImageView, reinterpret_cast<uint64_t>(it->second.colorView));
		impl_->deferDestroy(Impl::GarbageItem::Kind::Image, reinterpret_cast<uint64_t>(it->second.colorImage));
		impl_->deferDestroy(Impl::GarbageItem::Kind::DeviceMemory, reinterpret_cast<uint64_t>(it->second.colorMemory));
		impl_->targets.erase(it);
	}

	TextureHandle VulkanBackend::targetTexture(TargetHandle t) const
	{
		if (!impl_ || !t.valid())
			return {};
		if (auto it = impl_->targets.find(t.id); it != impl_->targets.end())
			return {it->second.textureHandleId, it->second.width, it->second.height};
		return {};
	}

	EffectHandle VulkanBackend::createEffect(const EffectDesc &desc,
											 UniformLayout *outReflectedLayout)
	{
		if (!impl_ || !impl_->ready || !desc.isBinary() || desc.fragmentBytecode.empty())
			return {};

		if ((desc.fragmentBytecode.size() % 4) != 0)
			return {};

		std::vector<uint32_t> fragWords(desc.fragmentBytecode.size() / 4);
		std::memcpy(fragWords.data(), desc.fragmentBytecode.data(), desc.fragmentBytecode.size());

		VkShaderModule fragMod = impl_->createShaderModule(fragWords.data(), desc.fragmentBytecode.size());
		if (!fragMod)
		{
			logError("VulkanBackend", "", 0, 0, "Failed to create fragment SPIR-V shader module");
			return {};
		}

		VkShaderModule vertMod = impl_->effectVertMod;
		bool ownsVert = false;
		if (!desc.vertexBytecode.empty() && (desc.vertexBytecode.size() % 4) == 0)
		{
			std::vector<uint32_t> vertWords(desc.vertexBytecode.size() / 4);
			std::memcpy(vertWords.data(), desc.vertexBytecode.data(), desc.vertexBytecode.size());
			vertMod = impl_->createShaderModule(vertWords.data(), desc.vertexBytecode.size());
			if (!vertMod)
			{
				impl_->vkDestroyShaderModule(impl_->device, fragMod, nullptr);
				return {};
			}
			ownsVert = true;
		}

		Impl::EffectObj fx{};
		fx.vertMod = vertMod;
		fx.fragMod = fragMod;
		fx.ownsVert = ownsVert;

		if (!impl_->createPipelineVariants(vertMod, fragMod, fx.pipelines))
		{
			for (auto &row : fx.pipelines)
				for (VkPipeline p : row)
					if (p)
						impl_->vkDestroyPipeline(impl_->device, p, nullptr);
			impl_->vkDestroyShaderModule(impl_->device, fragMod, nullptr);
			if (ownsVert)
				impl_->vkDestroyShaderModule(impl_->device, vertMod, nullptr);
			return {};
		}

		if (outReflectedLayout)
			reflectSpirv(desc.fragmentBytecode, *outReflectedLayout);

		const uint32_t id = impl_->nextId++;
		impl_->effects[id] = fx;
		return {id};
	}

	void VulkanBackend::destroyEffect(EffectHandle e)
	{
		if (!impl_ || !e.valid())
			return;
		auto it = impl_->effects.find(e.id);
		if (it == impl_->effects.end())
			return;

		for (auto &row : it->second.pipelines)
			for (VkPipeline p : row)
				if (p)
					impl_->deferDestroy(Impl::GarbageItem::Kind::Pipeline, reinterpret_cast<uint64_t>(p));
		impl_->deferDestroy(Impl::GarbageItem::Kind::ShaderModule, reinterpret_cast<uint64_t>(it->second.fragMod));
		if (it->second.ownsVert)
			impl_->deferDestroy(Impl::GarbageItem::Kind::ShaderModule, reinterpret_cast<uint64_t>(it->second.vertMod));
		impl_->effects.erase(it);
	}

	void VulkanBackend::submit(const RenderFrameData &frame, void *nativeFrameContext)
	{
		if (!impl_ || !impl_->ready || frame.empty() || !nativeFrameContext)
			return;

		const auto *fctx = static_cast<const VulkanFrameContext *>(nativeFrameContext);
		if (!fctx->commandBuffer || !fctx->swapchainFramebuffer)
			return;

		VkCommandBuffer cmd = fctx->commandBuffer;
		auto &fa = impl_->frames[fctx->frameIndex % impl_->frames.size()];

		// 1. Dynamic texture uploads BEFORE opening any render pass
		if (!frame.uploads.empty() && !frame.uploadPixels.empty())
		{
			const VkDeviceSize uploadBytes = frame.uploadPixels.size();
			const VkDeviceSize stageOffset = alignUpSize(fa.staging.used, 4u);
			if (impl_->ensureArena(fa.staging, stageOffset + uploadBytes, VK_BUFFER_USAGE_TRANSFER_SRC_BIT))
			{
				std::memcpy(fa.staging.mapped + stageOffset, frame.uploadPixels.data(), static_cast<size_t>(uploadBytes));
				fa.staging.used = stageOffset + uploadBytes;

				for (const TextureUploadCmd &u : frame.uploads)
				{
					auto it = impl_->textures.find(u.texture.id);
					if (it == impl_->textures.end())
						continue;
					const int rx = static_cast<int>(u.region.x);
					const int ry = static_cast<int>(u.region.y);
					const int rw = static_cast<int>(u.region.width);
					const int rh = static_cast<int>(u.region.height);
					if (rw <= 0 || rh <= 0)
						continue;

					impl_->transitionImage(
						cmd, it->second.image,
						VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
						VK_ACCESS_SHADER_READ_BIT, VK_ACCESS_TRANSFER_WRITE_BIT,
						VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT);

					VkBufferImageCopy region{};
					region.bufferOffset = stageOffset + u.dataOffset;
					region.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
					region.imageOffset = {rx, ry, 0};
					region.imageExtent = {static_cast<uint32_t>(rw), static_cast<uint32_t>(rh), 1u};
					impl_->vkCmdCopyBufferToImage(cmd, fa.staging.buffer, it->second.image,
												  VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);

					impl_->transitionImage(
						cmd, it->second.image,
						VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
						VK_ACCESS_TRANSFER_WRITE_BIT, VK_ACCESS_SHADER_READ_BIT,
						VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);
				}
			}
		}

		if (frame.vertices.empty() || frame.indices.empty() || frame.passes.empty())
			return;

		// 2. Append vertex, index, and uniform data to this frame's arenas
		const VkDeviceSize vtxBytes = frame.vertices.size() * sizeof(UberVertex);
		const VkDeviceSize vtxOffset = alignUpSize(fa.vertex.used, 16u);
		if (!impl_->ensureArena(fa.vertex, vtxOffset + vtxBytes, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT))
			return;
		std::memcpy(fa.vertex.mapped + vtxOffset, frame.vertices.data(), static_cast<size_t>(vtxBytes));
		fa.vertex.used = vtxOffset + vtxBytes;

		const VkDeviceSize idxBytes = frame.indices.size() * sizeof(uint32_t);
		const VkDeviceSize idxOffset = alignUpSize(fa.index.used, 4u);
		if (!impl_->ensureArena(fa.index, idxOffset + idxBytes, VK_BUFFER_USAGE_INDEX_BUFFER_BIT))
			return;
		std::memcpy(fa.index.mapped + idxOffset, frame.indices.data(), static_cast<size_t>(idxBytes));
		fa.index.used = idxOffset + idxBytes;

		const VkDeviceSize uniAlign = impl_->uniformAlignment;
		const VkDeviceSize uniOffsetBase = alignUpSize(fa.uniform.used, uniAlign);
		const VkDeviceSize uniBytes = std::max<VkDeviceSize>(frame.uniformData.size(), uniAlign);
		if (!impl_->ensureArena(fa.uniform, uniOffsetBase + uniBytes, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT))
			return;
		if (!frame.uniformData.empty())
			std::memcpy(fa.uniform.mapped + uniOffsetBase, frame.uniformData.data(), frame.uniformData.size());
		else
			std::memset(fa.uniform.mapped + uniOffsetBase, 0, static_cast<size_t>(uniAlign));
		fa.uniform.used = uniOffsetBase + uniBytes;

		VkImageView whiteView = impl_->textures[impl_->whiteTex.id].view;
		auto resolveView = [&](TextureHandle h) -> VkImageView
		{
			if (h.valid())
			{
				if (auto it = impl_->textures.find(h.id); it != impl_->textures.end())
					return it->second.view;
			}
			return whiteView;
		};

		// 3. Execute render passes in topological order
		for (const RenderPassCmd &pass : frame.passes)
		{
			const bool isOffscreen = pass.target.valid();
			VkRenderPass rp = impl_->swapchainRenderPass;
			VkFramebuffer fb = fctx->swapchainFramebuffer;

			if (isOffscreen)
			{
				auto it = impl_->targets.find(pass.target.id);
				if (it == impl_->targets.end())
					continue;
				rp = pass.clear ? impl_->offscreenClearPass : impl_->offscreenLoadPass;
				fb = it->second.framebuffer;
			}

			VkClearValue clearVal{};
			clearVal.color.float32[0] = pass.clearColor.r / 255.0f;
			clearVal.color.float32[1] = pass.clearColor.g / 255.0f;
			clearVal.color.float32[2] = pass.clearColor.b / 255.0f;
			clearVal.color.float32[3] = pass.clearColor.a / 255.0f;

			VkRenderPassBeginInfo rpbi{};
			rpbi.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
			rpbi.renderPass = rp;
			rpbi.framebuffer = fb;
			rpbi.renderArea.offset = {0, 0};
			rpbi.renderArea.extent = {
				static_cast<uint32_t>(std::max(1, pass.viewportW)),
				static_cast<uint32_t>(std::max(1, pass.viewportH))};
			rpbi.clearValueCount = (isOffscreen && pass.clear) ? 1u : 0u;
			rpbi.pClearValues = (isOffscreen && pass.clear) ? &clearVal : nullptr;

			impl_->vkCmdBeginRenderPass(cmd, &rpbi, VK_SUBPASS_CONTENTS_INLINE);

			VkViewport vp{};
			vp.x = 0.0f;
			vp.y = 0.0f;
			vp.width = static_cast<float>(std::max(1, pass.viewportW));
			vp.height = static_cast<float>(std::max(1, pass.viewportH));
			vp.minDepth = 0.0f;
			vp.maxDepth = 1.0f;
			impl_->vkCmdSetViewport(cmd, 0, 1, &vp);

			float proj[16];
			makeVulkanOrtho(pass.projectionW, pass.projectionH, proj);
			impl_->vkCmdPushConstants(cmd, impl_->pipelineLayout, VK_SHADER_STAGE_VERTEX_BIT, 0, 64, proj);

			impl_->vkCmdBindVertexBuffers(cmd, 0, 1, &fa.vertex.buffer, &vtxOffset);
			impl_->vkCmdBindIndexBuffer(cmd, fa.index.buffer, idxOffset, VK_INDEX_TYPE_UINT32);

			const int targetKind = isOffscreen ? 1 : 0;
			VkPipeline boundPipe = VK_NULL_HANDLE;

			const uint32_t endDraw = pass.firstDraw + pass.drawCount;
			for (uint32_t di = pass.firstDraw; di < endDraw && di < frame.draws.size(); ++di)
			{
				const DrawCmd &d = frame.draws[di];
				if (d.indexCount < 3)
					continue;

				const int blendIdx = std::clamp(static_cast<int>(d.blendMode), 0, 2);
				VkPipeline wantPipe = impl_->uberPipelines[targetKind][blendIdx];
				if (d.effect.valid())
				{
					if (auto fit = impl_->effects.find(d.effect.id); fit != impl_->effects.end())
						wantPipe = fit->second.pipelines[targetKind][blendIdx];
				}
				if (wantPipe != boundPipe)
				{
					impl_->vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, wantPipe);
					boundPipe = wantPipe;
				}

				VkRect2D scissor{};
				if (d.scissorEnabled)
				{
					const int x0 = std::clamp(static_cast<int>(d.scissorPx.x), 0, pass.viewportW);
					const int y0 = std::clamp(static_cast<int>(d.scissorPx.y), 0, pass.viewportH);
					const int x1 = std::clamp(static_cast<int>(d.scissorPx.x + d.scissorPx.width), x0, pass.viewportW);
					const int y1 = std::clamp(static_cast<int>(d.scissorPx.y + d.scissorPx.height), y0, pass.viewportH);
					scissor.offset = {x0, y0};
					scissor.extent = {static_cast<uint32_t>(x1 - x0), static_cast<uint32_t>(y1 - y0)};
				}
				else
				{
					scissor.offset = {0, 0};
					scissor.extent = {
						static_cast<uint32_t>(std::max(1, pass.viewportW)),
						static_cast<uint32_t>(std::max(1, pass.viewportH))};
				}
				impl_->vkCmdSetScissor(cmd, 0, 1, &scissor);

				// Allocate per-draw descriptor set from the frame's resettable pool
				VkDescriptorSetAllocateInfo dsai{};
				dsai.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
				dsai.descriptorPool = fa.descPool;
				dsai.descriptorSetCount = 1;
				dsai.pSetLayouts = &impl_->descSetLayout;
				VkDescriptorSet dset = VK_NULL_HANDLE;
				if (impl_->vkAllocateDescriptorSets(impl_->device, &dsai, &dset) != VK_SUCCESS)
					continue;

				VkDescriptorImageInfo img0{impl_->linearSampler, resolveView(d.texture), VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
				VkDescriptorImageInfo img1{impl_->linearSampler, resolveView(d.extraTextures[0]), VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
				VkDescriptorImageInfo img2{impl_->linearSampler, resolveView(d.extraTextures[1]), VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};

				const VkDeviceSize uboRange = std::max<VkDeviceSize>(
					(d.uniformSize > 0) ? d.uniformSize : 16u, 16u);
				VkDescriptorBufferInfo bufInfo{fa.uniform.buffer, 0, uboRange};

				std::array<VkWriteDescriptorSet, 4> writes{};
				writes[0] = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, nullptr, dset, 0, 0, 1,
							 VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, &img0, nullptr, nullptr};
				writes[1] = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, nullptr, dset, 1, 0, 1,
							 VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, nullptr, &bufInfo, nullptr};
				writes[2] = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, nullptr, dset, 2, 0, 1,
							 VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, &img1, nullptr, nullptr};
				writes[3] = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, nullptr, dset, 3, 0, 1,
							 VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, &img2, nullptr, nullptr};
				impl_->vkUpdateDescriptorSets(impl_->device, static_cast<uint32_t>(writes.size()), writes.data(), 0, nullptr);

				const uint32_t dynOffset = static_cast<uint32_t>(
					uniOffsetBase + ((d.uniformSize > 0) ? d.uniformOffset : 0u));
				impl_->vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, impl_->pipelineLayout,
											   0, 1, &dset, 1, &dynOffset);

				impl_->vkCmdDrawIndexed(cmd, d.indexCount, 1, d.firstIndex, 0, 0);
			}

			impl_->vkCmdEndRenderPass(cmd);
		}
	}
} // namespace ZenitUI