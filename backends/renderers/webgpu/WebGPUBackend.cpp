#include "WebGPUBackend.hpp"
#include "WebGPUBuiltInShaders.hpp"
#include "WgslReflector.hpp"
#include "Logger.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstring>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace ZenitUI
{
	namespace
	{
		constexpr uint64_t kUniformAlignment = 256u;
		constexpr uint64_t kFrameUniformBindSize = 64u;   // mat4x4<f32>
		constexpr uint64_t kEffectUniformBindSize = 4096u; // matches maxUniformBlockSize

		uint64_t alignUpU64(uint64_t v, uint64_t a) noexcept
		{
			const uint64_t align = (a > 1u) ? a : 1u;
			return ((v + align - 1u) / align) * align;
		}

		WGPUStringView makeWgpuStr(std::string_view sv) noexcept
		{
			WGPUStringView out{};
			out.data = sv.data();
			out.length = sv.size();
			return out;
		}

		// Column-major orthographic projection for WebGPU NDC:
		// (0,0) -> (-1,+1), (W,H) -> (+1,-1), z in [0,1].
		void makeWebGpuOrtho(float projW, float projH, float outMat[16]) noexcept
		{
			const float w = (projW > 0.001f) ? projW : 1.0f;
			const float h = (projH > 0.001f) ? projH : 1.0f;
			std::memset(outMat, 0, sizeof(float) * 16);
			outMat[0] = 2.0f / w;
			outMat[5] = -2.0f / h;
			outMat[10] = 1.0f;
			outMat[12] = -1.0f;
			outMat[13] = 1.0f;
			outMat[15] = 1.0f;
		}

		// Locate the entry point name following `@fragment` or `@vertex` in WGSL source.
		std::string findWgslEntryPoint(std::string_view wgslSource,
									   std::string_view stageAttr,
									   std::string_view fallback)
		{
			const std::string clean = WebGPUDetail::stripWgslComments(wgslSource);
			const std::string_view sv(clean);

			size_t pos = sv.find(stageAttr);
			while (pos != std::string_view::npos)
			{
				const size_t fnPos = sv.find("fn", pos + stageAttr.size());
				if (fnPos == std::string_view::npos)
					break;

				// Ensure `fn` is a standalone keyword
				const bool leftOk = (fnPos == 0) || !WebGPUDetail::isIdentChar(sv[fnPos - 1]);
				const bool rightOk = (fnPos + 2 < sv.size()) && !WebGPUDetail::isIdentChar(sv[fnPos + 2]);
				if (leftOk && rightOk)
				{
					size_t p = fnPos + 2;
					while (p < sv.size() && std::isspace(static_cast<unsigned char>(sv[p])))
						++p;
					const size_t nameStart = p;
					while (p < sv.size() && WebGPUDetail::isIdentChar(sv[p]))
						++p;
					if (p > nameStart)
						return std::string(sv.substr(nameStart, p - nameStart));
				}
				pos = sv.find(stageAttr, pos + stageAttr.size());
			}
			return std::string(fallback);
		}

		WGPUShaderModule createWgslModule(WGPUDevice device, std::string_view source, std::string_view label)
		{
			if (!device || source.empty())
				return nullptr;

			WGPUShaderSourceWGSL wgsl{};
			wgsl.chain.next = nullptr;
			wgsl.chain.sType = WGPUSType_ShaderSourceWGSL;
			wgsl.code = makeWgpuStr(source);

			WGPUShaderModuleDescriptor smd{};
			smd.nextInChain = &wgsl.chain;
			smd.label = makeWgpuStr(label);
			return wgpuDeviceCreateShaderModule(device, &smd);
		}

		struct BindGroupKey
		{
			WGPUTextureView t0{nullptr};
			WGPUTextureView t1{nullptr};
			WGPUTextureView t2{nullptr};
			WGPUBuffer frameBuf{nullptr};
			WGPUBuffer effectBuf{nullptr};

			bool operator==(const BindGroupKey &o) const noexcept
			{
				return t0 == o.t0 && t1 == o.t1 && t2 == o.t2 &&
					   frameBuf == o.frameBuf && effectBuf == o.effectBuf;
			}
		};

		struct BindGroupKeyHash
		{
			size_t operator()(const BindGroupKey &k) const noexcept
			{
				auto mix = [](size_t h, const void *p) noexcept
				{
					return h ^ (std::hash<const void *>{}(p) + 0x9e3779b97f4a7c15ull + (h << 6) + (h >> 2));
				};
				size_t h = 0;
				h = mix(h, k.t0);
				h = mix(h, k.t1);
				h = mix(h, k.t2);
				h = mix(h, k.frameBuf);
				h = mix(h, k.effectBuf);
				return h;
			}
		};
	} // namespace

	struct WebGPUBackend::Impl
	{
		WGPUDevice device{nullptr};
		WGPUQueue queue{nullptr};
		WGPUTextureFormat swapchainFormat{WGPUTextureFormat_BGRA8Unorm};
		uint32_t msaaSamples{1};
		bool ready{false};

		WGPUSampler linearSampler{nullptr};
		WGPUBindGroupLayout bindGroupLayout{nullptr};
		WGPUPipelineLayout pipelineLayout{nullptr};
		WGPUShaderModule builtInModule{nullptr};

		// [0] = swapchain (1x), [1] = offscreen (msaaSamples); [blendMode]
		std::array<std::array<WGPURenderPipeline, 3>, 2> uberPipelines{};

		TextureHandle whiteTex{};
		uint32_t nextId{1};

		struct TextureObj
		{
			WGPUTexture texture{nullptr};
			WGPUTextureView view{nullptr};
			int width{0};
			int height{0};
			bool ownedByTarget{false};
		};

		struct TargetObj
		{
			WGPUTexture colorTex{nullptr};
			WGPUTextureView colorView{nullptr};
			WGPUTexture msaaTex{nullptr};
			WGPUTextureView msaaView{nullptr};
			uint32_t textureHandleId{0};
			int width{0};
			int height{0};
		};

		struct EffectObj
		{
			std::array<std::array<WGPURenderPipeline, 3>, 2> pipelines{};
		};

		struct BufferArena
		{
			WGPUBuffer buffer{nullptr};
			uint64_t capacity{0};
			uint64_t used{0};
			WGPUBufferUsage usage{WGPUBufferUsage_None};
		};

		BufferArena vertexArena;
		BufferArena indexArena;
		BufferArena frameUniformArena;
		BufferArena effectUniformArena;
		std::vector<WGPUBuffer> retiredBuffers;

		std::unordered_map<uint32_t, TextureObj> textures;
		std::unordered_map<uint32_t, TargetObj> targets;
		std::unordered_map<uint32_t, EffectObj> effects;

		void releaseRetiredBuffers()
		{
			for (WGPUBuffer b : retiredBuffers)
			{
				if (b)
					wgpuBufferRelease(b);
			}
			retiredBuffers.clear();
		}

		// Reserve `byteSize` bytes (plus `tailPadding` guaranteed in buffer capacity for dynamic UBO bounds).
		bool allocArena(BufferArena &arena, uint64_t byteSize, uint64_t align,
						uint64_t tailPadding, uint64_t &outOffset)
		{
			const uint64_t aligned = alignUpU64(arena.used, align);
			const uint64_t writeSize = alignUpU64(byteSize, 4u);
			const uint64_t requiredEnd = aligned + std::max(writeSize, tailPadding);

			if (arena.buffer && requiredEnd <= arena.capacity)
			{
				outOffset = aligned;
				arena.used = aligned + writeSize;
				return true;
			}

			if (arena.buffer)
			{
				retiredBuffers.push_back(arena.buffer);
				arena.buffer = nullptr;
			}

			const uint64_t minCap = alignUpU64(std::max(writeSize, tailPadding), 256u);
			const uint64_t newCap = std::max<uint64_t>(minCap, std::max<uint64_t>(65536u, arena.capacity * 2u));

			WGPUBufferDescriptor bd{};
			bd.label = makeWgpuStr("ZenitUI::Arena");
			bd.usage = arena.usage;
			bd.size = newCap;
			bd.mappedAtCreation = false;

			arena.buffer = wgpuDeviceCreateBuffer(device, &bd);
			if (!arena.buffer)
			{
				arena.capacity = 0;
				arena.used = 0;
				return false;
			}

			arena.capacity = newCap;
			arena.used = writeSize;
			outOffset = 0;
			return true;
		}

		bool createLayouts()
		{
			std::array<WGPUBindGroupLayoutEntry, 6> entries{};

			// @binding(0): u_Frame (dynamic uniform, VS)
			entries[0].binding = 0;
			entries[0].visibility = WGPUShaderStage_Vertex;
			entries[0].buffer.type = WGPUBufferBindingType_Uniform;
			entries[0].buffer.hasDynamicOffset = true;
			entries[0].buffer.minBindingSize = kFrameUniformBindSize;

			// @binding(1): u_Sampler (filtering sampler, FS)
			entries[1].binding = 1;
			entries[1].visibility = WGPUShaderStage_Fragment;
			entries[1].sampler.type = WGPUSamplerBindingType_Filtering;

			// @binding(2): u_Texture (2D float texture, FS)
			entries[2].binding = 2;
			entries[2].visibility = WGPUShaderStage_Fragment;
			entries[2].texture.sampleType = WGPUTextureSampleType_Float;
			entries[2].texture.viewDimension = WGPUTextureViewDimension_2D;
			entries[2].texture.multisampled = false;

			// @binding(3): params (dynamic uniform, FS)
			entries[3].binding = 3;
			entries[3].visibility = WGPUShaderStage_Fragment;
			entries[3].buffer.type = WGPUBufferBindingType_Uniform;
			entries[3].buffer.hasDynamicOffset = true;
			entries[3].buffer.minBindingSize = 0;

			// @binding(4..5): extraTextures[0..1] (2D float textures, FS)
			for (uint32_t i = 0; i < 2; ++i)
			{
				entries[4 + i].binding = 4 + i;
				entries[4 + i].visibility = WGPUShaderStage_Fragment;
				entries[4 + i].texture.sampleType = WGPUTextureSampleType_Float;
				entries[4 + i].texture.viewDimension = WGPUTextureViewDimension_2D;
				entries[4 + i].texture.multisampled = false;
			}

			WGPUBindGroupLayoutDescriptor bgld{};
			bgld.label = makeWgpuStr("ZenitUI::BindGroupLayout");
			bgld.entryCount = entries.size();
			bgld.entries = entries.data();
			bindGroupLayout = wgpuDeviceCreateBindGroupLayout(device, &bgld);
			if (!bindGroupLayout)
				return false;

			WGPUPipelineLayoutDescriptor pld{};
			pld.label = makeWgpuStr("ZenitUI::PipelineLayout");
			pld.bindGroupLayoutCount = 1;
			pld.bindGroupLayouts = &bindGroupLayout;
			pipelineLayout = wgpuDeviceCreatePipelineLayout(device, &pld);
			return pipelineLayout != nullptr;
		}

		WGPURenderPipeline buildPipeline(WGPUShaderModule vsMod, std::string_view vsEntry,
										 WGPUShaderModule fsMod, std::string_view fsEntry,
										 WGPUTextureFormat colorFmt, uint32_t sampleCount,
										 BlendMode blend, uint32_t attrCount)
		{
			std::array<WGPUVertexAttribute, 5> attrs{};
			attrs[0].format = WGPUVertexFormat_Float32x2;
			attrs[0].offset = offsetof(UberVertex, pos);
			attrs[0].shaderLocation = 0;

			attrs[1].format = WGPUVertexFormat_Float32x2;
			attrs[1].offset = offsetof(UberVertex, uvOrLocal);
			attrs[1].shaderLocation = 1;

			attrs[2].format = WGPUVertexFormat_Unorm8x4;
			attrs[2].offset = offsetof(UberVertex, color);
			attrs[2].shaderLocation = 2;

			attrs[3].format = WGPUVertexFormat_Float32x4;
			attrs[3].offset = offsetof(UberVertex, rectParams);
			attrs[3].shaderLocation = 3;

			attrs[4].format = WGPUVertexFormat_Float32x4;
			attrs[4].offset = offsetof(UberVertex, extraParams);
			attrs[4].shaderLocation = 4;

			WGPUVertexBufferLayout vbLayout{};
			vbLayout.stepMode = WGPUVertexStepMode_Vertex;
			vbLayout.arrayStride = sizeof(UberVertex);
			vbLayout.attributeCount = std::min<size_t>(attrCount, attrs.size());
			vbLayout.attributes = attrs.data();

			WGPUBlendState blendState{};
			bool useBlend = false;
			switch (blend)
			{
			case BlendMode::Alpha:
				useBlend = true;
				blendState.color.operation = WGPUBlendOperation_Add;
				blendState.color.srcFactor = WGPUBlendFactor_SrcAlpha;
				blendState.color.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
				blendState.alpha.operation = WGPUBlendOperation_Add;
				blendState.alpha.srcFactor = WGPUBlendFactor_One;
				blendState.alpha.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
				break;
			case BlendMode::Premultiplied:
				useBlend = true;
				blendState.color.operation = WGPUBlendOperation_Add;
				blendState.color.srcFactor = WGPUBlendFactor_One;
				blendState.color.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
				blendState.alpha.operation = WGPUBlendOperation_Add;
				blendState.alpha.srcFactor = WGPUBlendFactor_One;
				blendState.alpha.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
				break;
			case BlendMode::Replace:
				useBlend = false;
				break;
			}

			WGPUColorTargetState colorTarget{};
			colorTarget.format = colorFmt;
			colorTarget.blend = useBlend ? &blendState : nullptr;
			colorTarget.writeMask = WGPUColorWriteMask_All;

			WGPUFragmentState fragState{};
			fragState.module = fsMod;
			fragState.entryPoint = makeWgpuStr(fsEntry);
			fragState.targetCount = 1;
			fragState.targets = &colorTarget;

			WGPURenderPipelineDescriptor rpd{};
			rpd.label = makeWgpuStr("ZenitUI::Pipeline");
			rpd.layout = pipelineLayout;
			rpd.vertex.module = vsMod;
			rpd.vertex.entryPoint = makeWgpuStr(vsEntry);
			rpd.vertex.bufferCount = 1;
			rpd.vertex.buffers = &vbLayout;
			rpd.primitive.topology = WGPUPrimitiveTopology_TriangleList;
			rpd.primitive.stripIndexFormat = WGPUIndexFormat_Undefined;
			rpd.primitive.frontFace = WGPUFrontFace_CCW;
			rpd.primitive.cullMode = WGPUCullMode_None;
			rpd.multisample.count = sampleCount;
			rpd.multisample.mask = 0xFFFFFFFFu;
			rpd.multisample.alphaToCoverageEnabled = false;
			rpd.fragment = &fragState;

			return wgpuDeviceCreateRenderPipeline(device, &rpd);
		}

		bool createPipelineVariants(WGPUShaderModule vsMod, std::string_view vsEntry,
									WGPUShaderModule fsMod, std::string_view fsEntry,
									uint32_t attrCount,
									std::array<std::array<WGPURenderPipeline, 3>, 2> &out)
		{
			for (int targetKind = 0; targetKind < 2; ++targetKind)
			{
				const WGPUTextureFormat fmt = (targetKind == 0) ? swapchainFormat : WGPUTextureFormat_RGBA8Unorm;
				const uint32_t samples = (targetKind == 0) ? 1u : msaaSamples;
				for (int b = 0; b < 3; ++b)
				{
					out[targetKind][b] = buildPipeline(
						vsMod, vsEntry, fsMod, fsEntry,
						fmt, samples, static_cast<BlendMode>(b), attrCount);
					if (!out[targetKind][b])
						return false;
				}
			}
			return true;
		}
	};

	WebGPUBackend::WebGPUBackend(const WebGPUBackendInitInfo &info)
		: impl_(std::make_unique<Impl>())
	{
		if (!info.device || !info.queue)
		{
			logError("WebGPUBackend", "", 0, 0, "Null WGPUDevice or WGPUQueue");
			return;
		}

		impl_->device = info.device;
		impl_->queue = info.queue;
		impl_->swapchainFormat = info.swapchainFormat;
		// WebGPU guarantees sample counts 1 and 4 for renderable RGBA8 textures
		impl_->msaaSamples = (info.msaaSamples >= 4) ? 4u : 1u;

		impl_->vertexArena.usage = WGPUBufferUsage_Vertex | WGPUBufferUsage_CopyDst;
		impl_->indexArena.usage = WGPUBufferUsage_Index | WGPUBufferUsage_CopyDst;
		impl_->frameUniformArena.usage = WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst;
		impl_->effectUniformArena.usage = WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst;

		WGPUSamplerDescriptor sd{};
		sd.label = makeWgpuStr("ZenitUI::LinearSampler");
		sd.addressModeU = WGPUAddressMode_ClampToEdge;
		sd.addressModeV = WGPUAddressMode_ClampToEdge;
		sd.addressModeW = WGPUAddressMode_ClampToEdge;
		sd.magFilter = WGPUFilterMode_Linear;
		sd.minFilter = WGPUFilterMode_Linear;
		sd.mipmapFilter = WGPUMipmapFilterMode_Linear;
		sd.lodMinClamp = 0.0f;
		sd.lodMaxClamp = 32.0f;
		sd.compare = WGPUCompareFunction_Undefined;
		sd.maxAnisotropy = 1u;
		impl_->linearSampler = wgpuDeviceCreateSampler(impl_->device, &sd);
		if (!impl_->linearSampler)
			return;

		if (!impl_->createLayouts())
		{
			logError("WebGPUBackend", "", 0, 0, "Failed to create WebGPU bind group / pipeline layouts");
			return;
		}

		impl_->builtInModule = createWgslModule(
			impl_->device, WebGPUShaders::kBuiltInWgslSource, "ZenitUI::BuiltInWGSL");
		if (!impl_->builtInModule)
		{
			logError("WebGPUBackend", "", 0, 0, "Failed to compile built-in WGSL shader module");
			return;
		}

		if (!impl_->createPipelineVariants(
				impl_->builtInModule, "uber_vs",
				impl_->builtInModule, "uber_fs",
				5u, impl_->uberPipelines))
		{
			logError("WebGPUBackend", "", 0, 0, "Failed to create built-in WebGPU render pipelines");
			return;
		}

		const uint8_t whitePx[4] = {255, 255, 255, 255};
		impl_->whiteTex = createTexture(1, 1, whitePx);
		if (!impl_->whiteTex.valid())
			return;

		impl_->ready = true;
	}

	WebGPUBackend::~WebGPUBackend()
	{
		if (!impl_)
			return;

		for (auto &[id, fx] : impl_->effects)
		{
			(void)id;
			for (auto &row : fx.pipelines)
				for (auto &p : row)
					if (p)
						wgpuRenderPipelineRelease(p);
		}
		impl_->effects.clear();

		for (auto &[id, t] : impl_->targets)
		{
			(void)id;
			if (t.msaaView)
				wgpuTextureViewRelease(t.msaaView);
			if (t.msaaTex)
				wgpuTextureRelease(t.msaaTex);
			if (t.colorView)
				wgpuTextureViewRelease(t.colorView);
			if (t.colorTex)
				wgpuTextureRelease(t.colorTex);
		}
		impl_->targets.clear();

		for (auto &[id, tex] : impl_->textures)
		{
			(void)id;
			if (!tex.ownedByTarget)
			{
				if (tex.view)
					wgpuTextureViewRelease(tex.view);
				if (tex.texture)
					wgpuTextureRelease(tex.texture);
			}
		}
		impl_->textures.clear();

		for (auto &row : impl_->uberPipelines)
			for (auto &p : row)
				if (p)
					wgpuRenderPipelineRelease(p);

		if (impl_->vertexArena.buffer)
			wgpuBufferRelease(impl_->vertexArena.buffer);
		if (impl_->indexArena.buffer)
			wgpuBufferRelease(impl_->indexArena.buffer);
		if (impl_->frameUniformArena.buffer)
			wgpuBufferRelease(impl_->frameUniformArena.buffer);
		if (impl_->effectUniformArena.buffer)
			wgpuBufferRelease(impl_->effectUniformArena.buffer);
		impl_->releaseRetiredBuffers();

		if (impl_->builtInModule)
			wgpuShaderModuleRelease(impl_->builtInModule);
		if (impl_->pipelineLayout)
			wgpuPipelineLayoutRelease(impl_->pipelineLayout);
		if (impl_->bindGroupLayout)
			wgpuBindGroupLayoutRelease(impl_->bindGroupLayout);
		if (impl_->linearSampler)
			wgpuSamplerRelease(impl_->linearSampler);

		impl_.reset();
	}

	bool WebGPUBackend::isReady() const noexcept
	{
		return impl_ && impl_->ready;
	}

	void WebGPUBackend::beginHostFrame()
	{
		if (!impl_ || !impl_->ready)
			return;
		impl_->releaseRetiredBuffers();
		impl_->vertexArena.used = 0;
		impl_->indexArena.used = 0;
		impl_->frameUniformArena.used = 0;
		impl_->effectUniformArena.used = 0;
	}

	GpuCapabilities WebGPUBackend::capabilities() const
	{
		GpuCapabilities c{};
		c.shaderLanguage = ShaderLanguage::WGSL;
		c.supportsEffects = true;
		c.supportsNestedTargets = true;
		c.supportsTargetSubRect = true;
		c.supportsNativeReflection = true;
		c.supportsGpuSdf = true;
		c.maxTextureSize = 8192;
		c.maxUniformBlockSize = static_cast<uint32_t>(kEffectUniformBindSize);
		c.uniformAlignment = static_cast<uint32_t>(kUniformAlignment);
		return c;
	}

	TextureHandle WebGPUBackend::createTexture(int w, int h, const uint8_t *rgbaPixels)
	{
		if (!impl_ || !impl_->device || w <= 0 || h <= 0)
			return {};

		WGPUTextureDescriptor td{};
		td.label = makeWgpuStr("ZenitUI::Texture");
		td.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
		td.dimension = WGPUTextureDimension_2D;
		td.size = {static_cast<uint32_t>(w), static_cast<uint32_t>(h), 1u};
		td.format = WGPUTextureFormat_RGBA8Unorm;
		td.mipLevelCount = 1u;
		td.sampleCount = 1u;

		WGPUTexture tex = wgpuDeviceCreateTexture(impl_->device, &td);
		if (!tex)
			return {};

		WGPUTextureView view = wgpuTextureCreateView(tex, nullptr);
		if (!view)
		{
			wgpuTextureRelease(tex);
			return {};
		}

		const size_t totalBytes = static_cast<size_t>(w) * static_cast<size_t>(h) * 4u;
		std::vector<uint8_t> zeros;
		const uint8_t *src = rgbaPixels;
		if (!src)
		{
			zeros.assign(totalBytes, 0u);
			src = zeros.data();
		}

		WGPUTexelCopyTextureInfo dst{};
		dst.texture = tex;
		dst.mipLevel = 0;
		dst.origin = {0u, 0u, 0u};
		dst.aspect = WGPUTextureAspect_All;

		WGPUTexelCopyBufferLayout layout{};
		layout.offset = 0;
		layout.bytesPerRow = static_cast<uint32_t>(w) * 4u;
		layout.rowsPerImage = static_cast<uint32_t>(h);

		WGPUExtent3D extent{static_cast<uint32_t>(w), static_cast<uint32_t>(h), 1u};
		wgpuQueueWriteTexture(impl_->queue, &dst, src, totalBytes, &layout, &extent);

		const uint32_t id = impl_->nextId++;
		impl_->textures[id] = Impl::TextureObj{tex, view, w, h, false};
		return {id, w, h};
	}

	void WebGPUBackend::destroyTexture(TextureHandle t)
	{
		if (!impl_ || !t.valid())
			return;
		auto it = impl_->textures.find(t.id);
		if (it == impl_->textures.end())
			return;
		if (!it->second.ownedByTarget)
		{
			if (it->second.view)
				wgpuTextureViewRelease(it->second.view);
			if (it->second.texture)
				wgpuTextureRelease(it->second.texture);
		}
		impl_->textures.erase(it);
	}

	TargetHandle WebGPUBackend::createTarget(int w, int h)
	{
		if (!impl_ || !impl_->ready || w <= 0 || h <= 0)
			return {};

		WGPUTextureDescriptor colorDesc{};
		colorDesc.label = makeWgpuStr("ZenitUI::TargetColor");
		colorDesc.usage = WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_TextureBinding;
		colorDesc.dimension = WGPUTextureDimension_2D;
		colorDesc.size = {static_cast<uint32_t>(w), static_cast<uint32_t>(h), 1u};
		colorDesc.format = WGPUTextureFormat_RGBA8Unorm;
		colorDesc.mipLevelCount = 1u;
		colorDesc.sampleCount = 1u;

		WGPUTexture colorTex = wgpuDeviceCreateTexture(impl_->device, &colorDesc);
		if (!colorTex)
			return {};
		WGPUTextureView colorView = wgpuTextureCreateView(colorTex, nullptr);
		if (!colorView)
		{
			wgpuTextureRelease(colorTex);
			return {};
		}

		WGPUTexture msaaTex = nullptr;
		WGPUTextureView msaaView = nullptr;
		if (impl_->msaaSamples > 1u)
		{
			WGPUTextureDescriptor msaaDesc = colorDesc;
			msaaDesc.label = makeWgpuStr("ZenitUI::TargetMSAA");
			msaaDesc.usage = WGPUTextureUsage_RenderAttachment;
			msaaDesc.sampleCount = impl_->msaaSamples;

			msaaTex = wgpuDeviceCreateTexture(impl_->device, &msaaDesc);
			if (!msaaTex)
			{
				wgpuTextureViewRelease(colorView);
				wgpuTextureRelease(colorTex);
				return {};
			}
			msaaView = wgpuTextureCreateView(msaaTex, nullptr);
			if (!msaaView)
			{
				wgpuTextureRelease(msaaTex);
				wgpuTextureViewRelease(colorView);
				wgpuTextureRelease(colorTex);
				return {};
			}
		}

		const uint32_t targetId = impl_->nextId++;
		const uint32_t texId = impl_->nextId++;

		impl_->textures[texId] = Impl::TextureObj{colorTex, colorView, w, h, true};
		impl_->targets[targetId] = Impl::TargetObj{colorTex, colorView, msaaTex, msaaView, texId, w, h};
		return {targetId, w, h};
	}

	void WebGPUBackend::destroyTarget(TargetHandle t)
	{
		if (!impl_ || !t.valid())
			return;
		auto it = impl_->targets.find(t.id);
		if (it == impl_->targets.end())
			return;

		impl_->textures.erase(it->second.textureHandleId);
		if (it->second.msaaView)
			wgpuTextureViewRelease(it->second.msaaView);
		if (it->second.msaaTex)
			wgpuTextureRelease(it->second.msaaTex);
		if (it->second.colorView)
			wgpuTextureViewRelease(it->second.colorView);
		if (it->second.colorTex)
			wgpuTextureRelease(it->second.colorTex);
		impl_->targets.erase(it);
	}

	TextureHandle WebGPUBackend::targetTexture(TargetHandle t) const
	{
		if (!impl_ || !t.valid())
			return {};
		if (auto it = impl_->targets.find(t.id); it != impl_->targets.end())
			return {it->second.textureHandleId, it->second.width, it->second.height};
		return {};
	}

	EffectHandle WebGPUBackend::createEffect(const EffectDesc &desc,
											 UniformLayout *outReflectedLayout)
	{
		if (!impl_ || !impl_->ready || desc.fragmentSource.empty())
			return {};

		WGPUShaderModule fsMod = createWgslModule(
			impl_->device, desc.fragmentSource, "ZenitUI::EffectFS");
		if (!fsMod)
		{
			logError("WebGPUBackend", "", 0, 0, "Failed to create WGSL fragment shader module");
			return {};
		}
		const std::string fsEntry = findWgslEntryPoint(desc.fragmentSource, "@fragment", "fs_main");

		WGPUShaderModule vsMod = impl_->builtInModule;
		bool ownsVs = false;
		std::string vsEntry = "canonical_effect_vs";
		uint32_t attrCount = 3u;

		if (!desc.vertexSource.empty())
		{
			vsMod = createWgslModule(impl_->device, desc.vertexSource, "ZenitUI::EffectVS");
			if (!vsMod)
			{
				wgpuShaderModuleRelease(fsMod);
				logError("WebGPUBackend", "", 0, 0, "Failed to create WGSL vertex shader module");
				return {};
			}
			ownsVs = true;
			vsEntry = findWgslEntryPoint(desc.vertexSource, "@vertex", "vs_main");
			attrCount = 5u;
		}

		Impl::EffectObj fx{};
		const bool ok = impl_->createPipelineVariants(vsMod, vsEntry, fsMod, fsEntry, attrCount, fx.pipelines);

		wgpuShaderModuleRelease(fsMod);
		if (ownsVs)
			wgpuShaderModuleRelease(vsMod);

		if (!ok)
		{
			for (auto &row : fx.pipelines)
				for (auto &p : row)
					if (p)
						wgpuRenderPipelineRelease(p);
			logError("WebGPUBackend", "", 0, 0, "Failed to create WebGPU effect render pipelines");
			return {};
		}

		if (outReflectedLayout)
		{
			if (!WebGPUDetail::reflectWgsl(desc.fragmentSource, *outReflectedLayout))
			{
				logWarn("WebGPUBackend", "", 0, 0,
						"WGSL EffectParams reflection failed closed due to an unsupported member type "
						"(supported: f32, i32, u32, vec2/3/4<f32>, mat4x4<f32>); pass an explicit EffectDesc::layout.");
			}
		}

		const uint32_t id = impl_->nextId++;
		impl_->effects[id] = std::move(fx);
		return {id};
	}

	void WebGPUBackend::destroyEffect(EffectHandle e)
	{
		if (!impl_ || !e.valid())
			return;
		auto it = impl_->effects.find(e.id);
		if (it == impl_->effects.end())
			return;
		for (auto &row : it->second.pipelines)
			for (auto &p : row)
				if (p)
					wgpuRenderPipelineRelease(p);
		impl_->effects.erase(it);
	}

	void WebGPUBackend::submit(const RenderFrameData &frame, void *nativeFrameContext)
	{
		if (!impl_ || !impl_->ready || frame.empty() || !nativeFrameContext)
			return;

		const auto *fctx = static_cast<const WebGPUFrameContext *>(nativeFrameContext);
		if (!fctx->encoder || !fctx->swapchainView)
			return;

		// 1. Dynamic texture uploads (ordered before the frame's queue submit)
		if (!frame.uploads.empty() && !frame.uploadPixels.empty())
		{
			for (const TextureUploadCmd &u : frame.uploads)
			{
				auto it = impl_->textures.find(u.texture.id);
				if (it == impl_->textures.end() || !it->second.texture)
					continue;
				const int rx = static_cast<int>(u.region.x);
				const int ry = static_cast<int>(u.region.y);
				const int rw = static_cast<int>(u.region.width);
				const int rh = static_cast<int>(u.region.height);
				if (rw <= 0 || rh <= 0)
					continue;

				const size_t byteSize = static_cast<size_t>(rw) * static_cast<size_t>(rh) * 4u;
				if (u.dataOffset + byteSize > frame.uploadPixels.size())
					continue;

				WGPUTexelCopyTextureInfo dst{};
				dst.texture = it->second.texture;
				dst.mipLevel = 0;
				dst.origin = {static_cast<uint32_t>(rx), static_cast<uint32_t>(ry), 0u};
				dst.aspect = WGPUTextureAspect_All;

				WGPUTexelCopyBufferLayout layout{};
				layout.offset = 0;
				layout.bytesPerRow = static_cast<uint32_t>(rw) * 4u;
				layout.rowsPerImage = static_cast<uint32_t>(rh);

				WGPUExtent3D extent{static_cast<uint32_t>(rw), static_cast<uint32_t>(rh), 1u};
				wgpuQueueWriteTexture(
					impl_->queue, &dst,
					frame.uploadPixels.data() + u.dataOffset, byteSize,
					&layout, &extent);
			}
		}

		if (frame.vertices.empty() || frame.indices.empty() || frame.passes.empty())
			return;

		// 2. Upload vertices, indices, and effect uniforms into per-frame arenas
		const uint64_t vtxBytes = frame.vertices.size() * sizeof(UberVertex);
		uint64_t vtxOffset = 0;
		if (!impl_->allocArena(impl_->vertexArena, vtxBytes, 16u, 0u, vtxOffset))
			return;
		wgpuQueueWriteBuffer(impl_->queue, impl_->vertexArena.buffer, vtxOffset,
							 frame.vertices.data(), static_cast<size_t>(vtxBytes));

		const uint64_t idxBytes = frame.indices.size() * sizeof(uint32_t);
		uint64_t idxOffset = 0;
		if (!impl_->allocArena(impl_->indexArena, idxBytes, 4u, 0u, idxOffset))
			return;
		wgpuQueueWriteBuffer(impl_->queue, impl_->indexArena.buffer, idxOffset,
							 frame.indices.data(), static_cast<size_t>(idxBytes));

		const uint64_t uniWriteBytes = std::max<uint64_t>(
			alignUpU64(frame.uniformData.size(), kUniformAlignment), kUniformAlignment);
		uint64_t uniOffsetBase = 0;
		if (!impl_->allocArena(impl_->effectUniformArena, uniWriteBytes,
							   kUniformAlignment, kEffectUniformBindSize, uniOffsetBase))
			return;

		if (!frame.uniformData.empty())
		{
			const size_t alignedCopy = static_cast<size_t>(alignUpU64(frame.uniformData.size(), 4u));
			if (alignedCopy == frame.uniformData.size())
			{
				wgpuQueueWriteBuffer(impl_->queue, impl_->effectUniformArena.buffer, uniOffsetBase,
									 frame.uniformData.data(), frame.uniformData.size());
			}
			else
			{
				std::vector<uint8_t> padded(alignedCopy, 0u);
				std::memcpy(padded.data(), frame.uniformData.data(), frame.uniformData.size());
				wgpuQueueWriteBuffer(impl_->queue, impl_->effectUniformArena.buffer, uniOffsetBase,
									 padded.data(), padded.size());
			}
		}
		else
		{
			std::array<uint8_t, 256> zeros{};
			wgpuQueueWriteBuffer(impl_->queue, impl_->effectUniformArena.buffer, uniOffsetBase,
								 zeros.data(), zeros.size());
		}

		// Pre-upload all pass projection matrices in one contiguous block of frameUniformArena
		const uint64_t projBlockBytes = frame.passes.size() * kUniformAlignment;
		uint64_t projOffsetBase = 0;
		if (!impl_->allocArena(impl_->frameUniformArena, projBlockBytes,
							   kUniformAlignment, kUniformAlignment, projOffsetBase))
			return;

		{
			std::vector<uint8_t> projStaging(static_cast<size_t>(projBlockBytes), 0u);
			for (size_t pi = 0; pi < frame.passes.size(); ++pi)
			{
				float mat[16];
				makeWebGpuOrtho(frame.passes[pi].projectionW, frame.passes[pi].projectionH, mat);
				std::memcpy(projStaging.data() + pi * kUniformAlignment, mat, sizeof(mat));
			}
			wgpuQueueWriteBuffer(impl_->queue, impl_->frameUniformArena.buffer, projOffsetBase,
								 projStaging.data(), projStaging.size());
		}

		WGPUTextureView whiteView = impl_->textures[impl_->whiteTex.id].view;
		auto resolveView = [&](TextureHandle h) -> WGPUTextureView
		{
			if (h.valid())
			{
				if (auto it = impl_->textures.find(h.id); it != impl_->textures.end() && it->second.view)
					return it->second.view;
			}
			return whiteView;
		};

		// Small bind-group cache for the duration of this submit()
		std::unordered_map<BindGroupKey, WGPUBindGroup, BindGroupKeyHash> bgCache;
		auto getBindGroup = [&](WGPUTextureView t0, WGPUTextureView t1, WGPUTextureView t2) -> WGPUBindGroup
		{
			const BindGroupKey key{t0, t1, t2, impl_->frameUniformArena.buffer, impl_->effectUniformArena.buffer};
			if (auto it = bgCache.find(key); it != bgCache.end())
				return it->second;

			std::array<WGPUBindGroupEntry, 6> entries{};
			entries[0].binding = 0;
			entries[0].buffer = impl_->frameUniformArena.buffer;
			entries[0].offset = 0;
			entries[0].size = kFrameUniformBindSize;

			entries[1].binding = 1;
			entries[1].sampler = impl_->linearSampler;

			entries[2].binding = 2;
			entries[2].textureView = t0;

			entries[3].binding = 3;
			entries[3].buffer = impl_->effectUniformArena.buffer;
			entries[3].offset = 0;
			entries[3].size = kEffectUniformBindSize;

			entries[4].binding = 4;
			entries[4].textureView = t1;

			entries[5].binding = 5;
			entries[5].textureView = t2;

			WGPUBindGroupDescriptor bgd{};
			bgd.label = makeWgpuStr("ZenitUI::DrawBindGroup");
			bgd.layout = impl_->bindGroupLayout;
			bgd.entryCount = entries.size();
			bgd.entries = entries.data();

			WGPUBindGroup bg = wgpuDeviceCreateBindGroup(impl_->device, &bgd);
			if (bg)
				bgCache.emplace(key, bg);
			return bg;
		};

		// 3. Execute render passes in topological order
		for (size_t pi = 0; pi < frame.passes.size(); ++pi)
		{
			const RenderPassCmd &pass = frame.passes[pi];
			const bool isOffscreen = pass.target.valid();

			WGPURenderPassColorAttachment att{};
			att.depthSlice = WGPU_DEPTH_SLICE_UNDEFINED;

			int targetW = static_cast<int>(fctx->swapchainWidth);
			int targetH = static_cast<int>(fctx->swapchainHeight);

			if (isOffscreen)
			{
				auto it = impl_->targets.find(pass.target.id);
				if (it == impl_->targets.end())
					continue;
				targetW = it->second.width;
				targetH = it->second.height;

				if (it->second.msaaView)
				{
					att.view = it->second.msaaView;
					att.resolveTarget = it->second.colorView;
				}
				else
				{
					att.view = it->second.colorView;
					att.resolveTarget = nullptr;
				}

				att.loadOp = pass.clear ? WGPULoadOp_Clear : WGPULoadOp_Load;
				att.storeOp = WGPUStoreOp_Store;
				att.clearValue = {
					pass.clearColor.r / 255.0,
					pass.clearColor.g / 255.0,
					pass.clearColor.b / 255.0,
					pass.clearColor.a / 255.0};
			}
			else
			{
				att.view = fctx->swapchainView;
				att.resolveTarget = nullptr;
				att.loadOp = WGPULoadOp_Load;
				att.storeOp = WGPUStoreOp_Store;
			}

			WGPURenderPassDescriptor rpd{};
			rpd.label = makeWgpuStr("ZenitUI::RenderPass");
			rpd.colorAttachmentCount = 1;
			rpd.colorAttachments = &att;

			WGPURenderPassEncoder rp = wgpuCommandEncoderBeginRenderPass(fctx->encoder, &rpd);
			if (!rp)
				continue;

			const int vpW = std::max(1, std::min(pass.viewportW, targetW));
			const int vpH = std::max(1, std::min(pass.viewportH, targetH));
			wgpuRenderPassEncoderSetViewport(
				rp, 0.0f, 0.0f, static_cast<float>(vpW), static_cast<float>(vpH), 0.0f, 1.0f);

			wgpuRenderPassEncoderSetVertexBuffer(rp, 0, impl_->vertexArena.buffer, vtxOffset, vtxBytes);
			wgpuRenderPassEncoderSetIndexBuffer(rp, impl_->indexArena.buffer, WGPUIndexFormat_Uint32, idxOffset, idxBytes);

			const uint32_t frameDynOffset = static_cast<uint32_t>(projOffsetBase + pi * kUniformAlignment);
			const int targetKind = isOffscreen ? 1 : 0;
			WGPURenderPipeline boundPipe = nullptr;

			const uint32_t endDraw = pass.firstDraw + pass.drawCount;
			for (uint32_t di = pass.firstDraw; di < endDraw && di < frame.draws.size(); ++di)
			{
				const DrawCmd &d = frame.draws[di];
				if (d.indexCount < 3)
					continue;

				int x0 = 0, y0 = 0, x1 = vpW, y1 = vpH;
				if (d.scissorEnabled)
				{
					x0 = std::clamp(static_cast<int>(d.scissorPx.x), 0, vpW);
					y0 = std::clamp(static_cast<int>(d.scissorPx.y), 0, vpH);
					x1 = std::clamp(static_cast<int>(d.scissorPx.x + d.scissorPx.width), x0, vpW);
					y1 = std::clamp(static_cast<int>(d.scissorPx.y + d.scissorPx.height), y0, vpH);
					if (x1 <= x0 || y1 <= y0)
						continue;
				}
				wgpuRenderPassEncoderSetScissorRect(
					rp,
					static_cast<uint32_t>(x0),
					static_cast<uint32_t>(y0),
					static_cast<uint32_t>(x1 - x0),
					static_cast<uint32_t>(y1 - y0));

				const int blendIdx = std::clamp(static_cast<int>(d.blendMode), 0, 2);
				WGPURenderPipeline wantPipe = impl_->uberPipelines[targetKind][blendIdx];
				if (d.effect.valid())
				{
					if (auto fit = impl_->effects.find(d.effect.id); fit != impl_->effects.end())
						wantPipe = fit->second.pipelines[targetKind][blendIdx];
				}
				if (wantPipe != boundPipe)
				{
					wgpuRenderPassEncoderSetPipeline(rp, wantPipe);
					boundPipe = wantPipe;
				}

				WGPUTextureView t0 = resolveView(d.texture);
				WGPUTextureView t1 = d.effect.valid() ? resolveView(d.extraTextures[0]) : whiteView;
				WGPUTextureView t2 = d.effect.valid() ? resolveView(d.extraTextures[1]) : whiteView;
				WGPUBindGroup bg = getBindGroup(t0, t1, t2);
				if (!bg)
					continue;

				const uint32_t effectDynOffset = static_cast<uint32_t>(
					uniOffsetBase + ((d.effect.valid() && d.uniformSize > 0) ? d.uniformOffset : 0u));
				const uint32_t dynOffsets[2] = {frameDynOffset, effectDynOffset};
				wgpuRenderPassEncoderSetBindGroup(rp, 0, bg, 2, dynOffsets);

				wgpuRenderPassEncoderDrawIndexed(rp, d.indexCount, 1u, d.firstIndex, 0, 0u);
			}

			wgpuRenderPassEncoderEnd(rp);
			wgpuRenderPassEncoderRelease(rp);
		}

		// Command encoder retains references to bound bind groups; release our local handles now
		for (auto &[key, bg] : bgCache)
		{
			(void)key;
			if (bg)
				wgpuBindGroupRelease(bg);
		}
	}
} // namespace ZenitUI