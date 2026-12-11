#import <Metal/Metal.h>
#import <Foundation/Foundation.h>

#include "MetalBackend.hpp"
#include "MetalBuiltInShaders.hpp"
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
		constexpr NSUInteger kUniformAlignment = 256u;

		NSUInteger alignUp(NSUInteger v, NSUInteger a) noexcept
		{
			const NSUInteger align = (a > 1u) ? a : 1u;
			return ((v + align - 1u) / align) * align;
		}

		// Column-major orthographic projection for Metal NDC:
		// (0,0) -> (-1,+1), (W,H) -> (+1,-1), z in [0,1].
		void makeMetalOrtho(float projW, float projH, float outMat[16]) noexcept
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

		MTLVertexDescriptor *makeVertexDescriptor(uint32_t attrCount)
		{
			MTLVertexDescriptor *vd = [MTLVertexDescriptor vertexDescriptor];

			vd.attributes[0].format = MTLVertexFormatFloat2;
			vd.attributes[0].offset = offsetof(UberVertex, pos);
			vd.attributes[0].bufferIndex = 0;

			vd.attributes[1].format = MTLVertexFormatFloat2;
			vd.attributes[1].offset = offsetof(UberVertex, uvOrLocal);
			vd.attributes[1].bufferIndex = 0;

			vd.attributes[2].format = MTLVertexFormatUChar4Normalized;
			vd.attributes[2].offset = offsetof(UberVertex, color);
			vd.attributes[2].bufferIndex = 0;

			if (attrCount > 3u)
			{
				vd.attributes[3].format = MTLVertexFormatFloat4;
				vd.attributes[3].offset = offsetof(UberVertex, rectParams);
				vd.attributes[3].bufferIndex = 0;

				vd.attributes[4].format = MTLVertexFormatFloat4;
				vd.attributes[4].offset = offsetof(UberVertex, extraParams);
				vd.attributes[4].bufferIndex = 0;
			}

			vd.layouts[0].stride = sizeof(UberVertex);
			vd.layouts[0].stepRate = 1;
			vd.layouts[0].stepFunction = MTLVertexStepFunctionPerVertex;
			return vd;
		}

		void configureBlend(MTLRenderPipelineColorAttachmentDescriptor *att, BlendMode mode)
		{
			att.writeMask = MTLColorWriteMaskAll;
			switch (mode)
			{
			case BlendMode::Alpha:
				att.blendingEnabled = YES;
				att.rgbBlendOperation = MTLBlendOperationAdd;
				att.alphaBlendOperation = MTLBlendOperationAdd;
				att.sourceRGBBlendFactor = MTLBlendFactorSourceAlpha;
				att.destinationRGBBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
				att.sourceAlphaBlendFactor = MTLBlendFactorOne;
				att.destinationAlphaBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
				break;
			case BlendMode::Premultiplied:
				att.blendingEnabled = YES;
				att.rgbBlendOperation = MTLBlendOperationAdd;
				att.alphaBlendOperation = MTLBlendOperationAdd;
				att.sourceRGBBlendFactor = MTLBlendFactorOne;
				att.destinationRGBBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
				att.sourceAlphaBlendFactor = MTLBlendFactorOne;
				att.destinationAlphaBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
				break;
			case BlendMode::Replace:
				att.blendingEnabled = NO;
				break;
			}
		}

		void populateStructFields(MTLStructType *st, UniformLayout &out)
		{
			if (!st)
				return;

			uint32_t maxEnd = 0;
			for (MTLStructMember *m in st.members)
			{
				if (!m.name || m.name.length == 0)
					continue;

				UniformFieldType ftype = UniformFieldType::Float;
				uint32_t fsize = 4;
				bool supported = true;

				switch (m.dataType)
				{
				case MTLDataTypeFloat:
					ftype = UniformFieldType::Float;
					fsize = 4;
					break;
				case MTLDataTypeInt:
				case MTLDataTypeUInt:
					ftype = UniformFieldType::Int;
					fsize = 4;
					break;
				case MTLDataTypeFloat2:
					ftype = UniformFieldType::Vec2;
					fsize = 8;
					break;
				case MTLDataTypeFloat3:
					ftype = UniformFieldType::Vec3;
					fsize = 12;
					break;
				case MTLDataTypeFloat4:
					ftype = UniformFieldType::Vec4;
					fsize = 16;
					break;
				case MTLDataTypeFloat4x4:
					ftype = UniformFieldType::Mat4;
					fsize = 64;
					break;
				default:
					supported = false;
					break;
				}

				if (!supported)
					continue;

				const uint32_t offset = static_cast<uint32_t>(m.offset);
				out.fields.push_back(UniformFieldDesc{
					std::string([m.name UTF8String]),
					offset,
					fsize,
					ftype});
				maxEnd = std::max(maxEnd, offset + fsize);
			}

			if (maxEnd > 0)
				out.blockSize = static_cast<uint32_t>(alignUp(maxEnd, 16u));
		}

		void reflectMetalPipeline(MTLRenderPipelineReflection *refl, UniformLayout &out)
		{
			if (!refl)
				return;

#if defined(__MAC_OS_X_VERSION_MAX_ALLOWED) && __MAC_OS_X_VERSION_MAX_ALLOWED >= 130000
			if (@available(macOS 13.0, *))
			{
				for (id<MTLBinding> binding in refl.fragmentBindings)
				{
					if (binding.type == MTLBindingTypeBuffer && binding.index == 1u)
					{
						id<MTLBufferBinding> bufBinding = (id<MTLBufferBinding>)binding;
						populateStructFields(bufBinding.bufferStructType, out);
					}
					else if (binding.type == MTLBindingTypeTexture &&
							 binding.index >= 1u &&
							 binding.index < 1u + kMaxExtraEffectTextures)
					{
						if (binding.name && binding.name.length > 0)
						{
							out.extraTextures.push_back(TextureSlotDesc{
								std::string([binding.name UTF8String]),
								static_cast<uint32_t>(binding.index - 1u)});
						}
					}
				}
				return;
			}
#endif

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
			for (MTLArgument *arg in refl.fragmentArguments)
			{
				if (arg.type == MTLArgumentTypeBuffer && arg.index == 1u)
				{
					populateStructFields(arg.bufferStructType, out);
				}
				else if (arg.type == MTLArgumentTypeTexture &&
						 arg.index >= 1u &&
						 arg.index < 1u + kMaxExtraEffectTextures)
				{
					if (arg.name && arg.name.length > 0)
					{
						out.extraTextures.push_back(TextureSlotDesc{
							std::string([arg.name UTF8String]),
							static_cast<uint32_t>(arg.index - 1u)});
					}
				}
			}
#pragma clang diagnostic pop
		}

		id<MTLFunction> findFragmentFunction(id<MTLLibrary> lib)
		{
			if (!lib)
				return nil;
			if (id<MTLFunction> fn = [lib newFunctionWithName:@"fs_main"])
				return fn;
			if (id<MTLFunction> fn = [lib newFunctionWithName:@"fragment_main"])
				return fn;
			for (NSString *name in lib.functionNames)
			{
				id<MTLFunction> fn = [lib newFunctionWithName:name];
				if (fn && fn.functionType == MTLFunctionTypeFragment)
					return fn;
			}
			return nil;
		}

		id<MTLFunction> findVertexFunction(id<MTLLibrary> lib)
		{
			if (!lib)
				return nil;
			if (id<MTLFunction> fn = [lib newFunctionWithName:@"vs_main"])
				return fn;
			if (id<MTLFunction> fn = [lib newFunctionWithName:@"vertex_main"])
				return fn;
			for (NSString *name in lib.functionNames)
			{
				id<MTLFunction> fn = [lib newFunctionWithName:name];
				if (fn && fn.functionType == MTLFunctionTypeVertex)
					return fn;
			}
			return nil;
		}
	} // namespace

	struct MetalBackend::Impl
	{
		id<MTLDevice> device{nil};
		id<MTLCommandQueue> commandQueue{nil};
		MTLPixelFormat swapchainFormat{MTLPixelFormatBGRA8Unorm};
		uint32_t framesInFlight{2};
		NSUInteger msaaSamples{1};
		bool ready{false};

		id<MTLSamplerState> linearSampler{nil};
		id<MTLLibrary> builtInLib{nil};
		id<MTLFunction> uberVs{nil};
		id<MTLFunction> uberFs{nil};
		id<MTLFunction> effectVs{nil};

		// [0] = swapchain (1x), [1] = offscreen (msaaSamples); [blendMode]
		std::array<std::array<id<MTLRenderPipelineState>, 3>, 2> uberPipelines{};

		TextureHandle whiteTex{};
		uint32_t nextId{1};

		struct TextureObj
		{
			id<MTLTexture> texture{nil};
			int width{0};
			int height{0};
			bool ownedByTarget{false};
		};

		struct TargetObj
		{
			id<MTLTexture> colorTexture{nil};
			id<MTLTexture> msaaTexture{nil};
			uint32_t textureHandleId{0};
			int width{0};
			int height{0};
		};

		struct EffectObj
		{
			std::array<std::array<id<MTLRenderPipelineState>, 3>, 2> pipelines{};
		};

		struct BufferArena
		{
			id<MTLBuffer> buffer{nil};
			NSUInteger capacity{0};
			NSUInteger used{0};
		};

		struct FrameArena
		{
			BufferArena vertex;
			BufferArena index;
			BufferArena uniform;
			BufferArena staging;
		};

		std::unordered_map<uint32_t, TextureObj> textures;
		std::unordered_map<uint32_t, TargetObj> targets;
		std::unordered_map<uint32_t, EffectObj> effects;
		std::vector<FrameArena> frames;

		bool ensureArena(BufferArena &arena, NSUInteger required)
		{
			if (arena.buffer != nil && arena.capacity >= required)
				return true;

			const NSUInteger newCap = std::max<NSUInteger>(
				required, std::max<NSUInteger>(65536u, arena.capacity * 2u));
			id<MTLBuffer> nextBuf = [device newBufferWithLength:newCap
														options:MTLResourceStorageModeShared];
			if (!nextBuf)
				return false;

			// Retain already-written prefix if the arena grows mid-frame across multiple submit() calls
			if (arena.buffer != nil && arena.used > 0)
				std::memcpy(nextBuf.contents, arena.buffer.contents, arena.used);

			arena.buffer = nextBuf;
			arena.capacity = newCap;
			return true;
		}

		id<MTLRenderPipelineState> buildPipeline(id<MTLFunction> vs,
												 id<MTLFunction> fs,
												 MTLPixelFormat colorFmt,
												 NSUInteger sampleCount,
												 BlendMode blend,
												 uint32_t vertexAttrCount,
												 MTLRenderPipelineReflection *__autoreleasing *outReflection)
		{
			MTLRenderPipelineDescriptor *desc = [[MTLRenderPipelineDescriptor alloc] init];
			desc.vertexFunction = vs;
			desc.fragmentFunction = fs;
			desc.vertexDescriptor = makeVertexDescriptor(vertexAttrCount);
			desc.rasterSampleCount = sampleCount;
			desc.colorAttachments[0].pixelFormat = colorFmt;
			configureBlend(desc.colorAttachments[0], blend);

			NSError *err = nil;
			id<MTLRenderPipelineState> pso = nil;
			if (outReflection != nullptr)
			{
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
				const MTLPipelineOption opts = MTLPipelineOptionArgumentInfo | MTLPipelineOptionBufferTypeInfo;
#pragma clang diagnostic pop
				pso = [device newRenderPipelineStateWithDescriptor:desc
														   options:opts
														reflection:outReflection
															 error:&err];
			}
			else
			{
				pso = [device newRenderPipelineStateWithDescriptor:desc error:&err];
			}

			if (!pso)
			{
				const char *msg = err ? [[err localizedDescription] UTF8String] : "unknown error";
				logError("MetalBackend", "", 0, 0,
						 std::string("Failed to create MTLRenderPipelineState: ") + msg);
			}
			return pso;
		}

		bool createPipelineVariants(id<MTLFunction> vs,
									id<MTLFunction> fs,
									uint32_t vertexAttrCount,
									std::array<std::array<id<MTLRenderPipelineState>, 3>, 2> &out,
									UniformLayout *outReflectedLayout = nullptr)
		{
			bool reflected = false;
			for (int targetKind = 0; targetKind < 2; ++targetKind)
			{
				const MTLPixelFormat fmt = (targetKind == 0) ? swapchainFormat : MTLPixelFormatRGBA8Unorm;
				const NSUInteger samples = (targetKind == 0) ? 1u : msaaSamples;
				for (int b = 0; b < 3; ++b)
				{
					MTLRenderPipelineReflection *refl = nil;
					const bool wantRefl = (outReflectedLayout != nullptr && !reflected);
					out[targetKind][b] = buildPipeline(
						vs, fs, fmt, samples, static_cast<BlendMode>(b), vertexAttrCount,
						wantRefl ? &refl : nullptr);
					if (!out[targetKind][b])
						return false;
					if (wantRefl && refl)
					{
						reflectMetalPipeline(refl, *outReflectedLayout);
						reflected = true;
					}
				}
			}
			return true;
		}
	};

	MetalBackend::MetalBackend(const MetalBackendInitInfo &info)
		: impl_(std::make_unique<Impl>())
	{
		@autoreleasepool
		{
			if (!info.device || !info.commandQueue)
			{
				logError("MetalBackend", "", 0, 0, "Null MTLDevice or MTLCommandQueue");
				return;
			}

			impl_->device = (__bridge id<MTLDevice>)info.device;
			impl_->commandQueue = (__bridge id<MTLCommandQueue>)info.commandQueue;
			impl_->swapchainFormat = static_cast<MTLPixelFormat>(info.swapchainPixelFormat);
			impl_->framesInFlight = std::max<uint32_t>(1u, info.framesInFlight);

			if (info.msaaSamples >= 4 && [impl_->device supportsTextureSampleCount:4])
				impl_->msaaSamples = 4;
			else if (info.msaaSamples >= 2 && [impl_->device supportsTextureSampleCount:2])
				impl_->msaaSamples = 2;
			else
				impl_->msaaSamples = 1;

			// Linear clamp sampler
			MTLSamplerDescriptor *sd = [[MTLSamplerDescriptor alloc] init];
			sd.minFilter = MTLSamplerMinMagFilterLinear;
			sd.magFilter = MTLSamplerMinMagFilterLinear;
			sd.mipFilter = MTLSamplerMipFilterNotMipmapped;
			sd.sAddressMode = MTLSamplerAddressModeClampToEdge;
			sd.tAddressMode = MTLSamplerAddressModeClampToEdge;
			sd.rAddressMode = MTLSamplerAddressModeClampToEdge;
			impl_->linearSampler = [impl_->device newSamplerStateWithDescriptor:sd];
			if (!impl_->linearSampler)
				return;

			// Compile built-in MSL shaders
			NSError *err = nil;
			NSString *src = [NSString stringWithUTF8String:MetalShaders::kBuiltInMslSource];
			impl_->builtInLib = [impl_->device newLibraryWithSource:src options:nil error:&err];
			if (!impl_->builtInLib)
			{
				const char *msg = err ? [[err localizedDescription] UTF8String] : "unknown error";
				logError("MetalBackend", "", 0, 0,
						 std::string("Failed to compile built-in MSL shaders: ") + msg);
				return;
			}

			impl_->uberVs = [impl_->builtInLib newFunctionWithName:@"uber_vs"];
			impl_->uberFs = [impl_->builtInLib newFunctionWithName:@"uber_fs"];
			impl_->effectVs = [impl_->builtInLib newFunctionWithName:@"canonical_effect_vs"];
			if (!impl_->uberVs || !impl_->uberFs || !impl_->effectVs)
			{
				logError("MetalBackend", "", 0, 0, "Missing built-in MSL entry points");
				return;
			}

			if (!impl_->createPipelineVariants(impl_->uberVs, impl_->uberFs, 5u, impl_->uberPipelines))
				return;

			impl_->frames.resize(impl_->framesInFlight);

			const uint8_t whitePx[4] = {255, 255, 255, 255};
			impl_->whiteTex = createTexture(1, 1, whitePx);
			if (!impl_->whiteTex.valid())
				return;

			impl_->ready = true;
		}
	}

	MetalBackend::~MetalBackend()
	{
		@autoreleasepool
		{
			impl_.reset();
		}
	}

	bool MetalBackend::isReady() const noexcept
	{
		return impl_ && impl_->ready;
	}

	void MetalBackend::beginHostFrame(uint32_t frameIndex)
	{
		if (!impl_ || !impl_->ready || impl_->frames.empty())
			return;
		auto &fa = impl_->frames[frameIndex % impl_->frames.size()];
		fa.vertex.used = 0;
		fa.index.used = 0;
		fa.uniform.used = 0;
		fa.staging.used = 0;
	}

	GpuCapabilities MetalBackend::capabilities() const
	{
		GpuCapabilities c{};
		c.shaderLanguage = ShaderLanguage::MSL;
		c.supportsEffects = true;
		c.supportsNestedTargets = true;
		c.supportsTargetSubRect = true;
		c.supportsNativeReflection = true;
		c.supportsGpuSdf = true;
		c.maxTextureSize = 16384;
		c.maxUniformBlockSize = 4096;
		c.uniformAlignment = static_cast<uint32_t>(kUniformAlignment);
		return c;
	}

	TextureHandle MetalBackend::createTexture(int w, int h, const uint8_t *rgbaPixels)
	{
		if (!impl_ || !impl_->device || w <= 0 || h <= 0)
			return {};

		@autoreleasepool
		{
			MTLTextureDescriptor *td = [MTLTextureDescriptor
				texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
											 width:static_cast<NSUInteger>(w)
											height:static_cast<NSUInteger>(h)
										 mipmapped:NO];
			td.usage = MTLTextureUsageShaderRead;
			td.storageMode = MTLStorageModePrivate;

			id<MTLTexture> tex = [impl_->device newTextureWithDescriptor:td];
			if (!tex)
				return {};

			const NSUInteger rowBytes = static_cast<NSUInteger>(w) * 4u;
			const NSUInteger totalBytes = rowBytes * static_cast<NSUInteger>(h);
			id<MTLBuffer> stage = [impl_->device newBufferWithLength:totalBytes
															 options:MTLResourceStorageModeShared];
			if (!stage)
				return {};

			if (rgbaPixels)
				std::memcpy(stage.contents, rgbaPixels, totalBytes);
			else
				std::memset(stage.contents, 0, totalBytes);

			id<MTLCommandBuffer> cmd = [impl_->commandQueue commandBuffer];
			id<MTLBlitCommandEncoder> blit = [cmd blitCommandEncoder];
			[blit copyFromBuffer:stage
					sourceOffset:0
			   sourceBytesPerRow:rowBytes
			 sourceBytesPerImage:totalBytes
					  sourceSize:MTLSizeMake(static_cast<NSUInteger>(w), static_cast<NSUInteger>(h), 1)
					   toTexture:tex
				destinationSlice:0
				destinationLevel:0
			   destinationOrigin:MTLOriginMake(0, 0, 0)];
			[blit endEncoding];
			[cmd commit];
			[cmd waitUntilCompleted];

			const uint32_t id = impl_->nextId++;
			impl_->textures[id] = Impl::TextureObj{tex, w, h, false};
			return {id, w, h};
		}
	}

	void MetalBackend::destroyTexture(TextureHandle t)
	{
		if (!impl_ || !t.valid())
			return;
		auto it = impl_->textures.find(t.id);
		if (it != impl_->textures.end())
			impl_->textures.erase(it);
	}

	TargetHandle MetalBackend::createTarget(int w, int h)
	{
		if (!impl_ || !impl_->ready || w <= 0 || h <= 0)
			return {};

		@autoreleasepool
		{
			MTLTextureDescriptor *colorDesc = [MTLTextureDescriptor
				texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
											 width:static_cast<NSUInteger>(w)
											height:static_cast<NSUInteger>(h)
										 mipmapped:NO];
			colorDesc.usage = MTLTextureUsageRenderTarget | MTLTextureUsageShaderRead;
			colorDesc.storageMode = MTLStorageModePrivate;

			id<MTLTexture> colorTex = [impl_->device newTextureWithDescriptor:colorDesc];
			if (!colorTex)
				return {};

			id<MTLTexture> msaaTex = nil;
			if (impl_->msaaSamples > 1)
			{
				MTLTextureDescriptor *msaaDesc = [[MTLTextureDescriptor alloc] init];
				msaaDesc.textureType = MTLTextureType2DMultisample;
				msaaDesc.pixelFormat = MTLPixelFormatRGBA8Unorm;
				msaaDesc.width = static_cast<NSUInteger>(w);
				msaaDesc.height = static_cast<NSUInteger>(h);
				msaaDesc.sampleCount = impl_->msaaSamples;
				msaaDesc.usage = MTLTextureUsageRenderTarget;
				msaaDesc.storageMode = MTLStorageModePrivate;
				msaaTex = [impl_->device newTextureWithDescriptor:msaaDesc];
				if (!msaaTex)
					return {};
			}

			const uint32_t targetId = impl_->nextId++;
			const uint32_t texId = impl_->nextId++;

			impl_->textures[texId] = Impl::TextureObj{colorTex, w, h, true};
			impl_->targets[targetId] = Impl::TargetObj{colorTex, msaaTex, texId, w, h};
			return {targetId, w, h};
		}
	}

	void MetalBackend::destroyTarget(TargetHandle t)
	{
		if (!impl_ || !t.valid())
			return;
		auto it = impl_->targets.find(t.id);
		if (it == impl_->targets.end())
			return;
		impl_->textures.erase(it->second.textureHandleId);
		impl_->targets.erase(it);
	}

	TextureHandle MetalBackend::targetTexture(TargetHandle t) const
	{
		if (!impl_ || !t.valid())
			return {};
		if (auto it = impl_->targets.find(t.id); it != impl_->targets.end())
			return {it->second.textureHandleId, it->second.width, it->second.height};
		return {};
	}

	EffectHandle MetalBackend::createEffect(const EffectDesc &desc,
											UniformLayout *outReflectedLayout)
	{
		if (!impl_ || !impl_->ready)
			return {};

		@autoreleasepool
		{
			NSError *err = nil;
			id<MTLLibrary> fragLib = nil;

			if (!desc.fragmentSource.empty())
			{
				NSString *src = [[NSString alloc] initWithBytes:desc.fragmentSource.data()
														 length:desc.fragmentSource.size()
													   encoding:NSUTF8StringEncoding];
				fragLib = [impl_->device newLibraryWithSource:src options:nil error:&err];
			}
			else if (!desc.fragmentBytecode.empty())
			{
				dispatch_data_t data = dispatch_data_create(
					desc.fragmentBytecode.data(),
					desc.fragmentBytecode.size(),
					dispatch_get_main_queue(),
					DISPATCH_DATA_DESTRUCTOR_DEFAULT);
				fragLib = [impl_->device newLibraryWithData:data error:&err];
			}

			if (!fragLib)
			{
				const char *msg = err ? [[err localizedDescription] UTF8String] : "empty fragment shader";
				logError("MetalBackend", "", 0, 0,
						 std::string("Failed to compile MSL fragment shader: ") + msg);
				return {};
			}

			id<MTLFunction> fs = findFragmentFunction(fragLib);
			if (!fs)
			{
				logError("MetalBackend", "", 0, 0, "No fragment function found in MSL shader");
				return {};
			}

			id<MTLFunction> vs = impl_->effectVs;
			uint32_t attrCount = 3u;

			if (!desc.vertexSource.empty())
			{
				NSString *vsrc = [[NSString alloc] initWithBytes:desc.vertexSource.data()
														  length:desc.vertexSource.size()
														encoding:NSUTF8StringEncoding];
				id<MTLLibrary> vertLib = [impl_->device newLibraryWithSource:vsrc options:nil error:&err];
				if (!vertLib)
				{
					const char *msg = err ? [[err localizedDescription] UTF8String] : "unknown error";
					logError("MetalBackend", "", 0, 0,
							 std::string("Failed to compile MSL vertex shader: ") + msg);
					return {};
				}
				id<MTLFunction> customVs = findVertexFunction(vertLib);
				if (customVs)
				{
					vs = customVs;
					attrCount = 5u;
				}
			}

			Impl::EffectObj fx{};
			if (!impl_->createPipelineVariants(vs, fs, attrCount, fx.pipelines, outReflectedLayout))
				return {};

			const uint32_t id = impl_->nextId++;
			impl_->effects[id] = std::move(fx);
			return {id};
		}
	}

	void MetalBackend::destroyEffect(EffectHandle e)
	{
		if (!impl_ || !e.valid())
			return;
		impl_->effects.erase(e.id);
	}

	void MetalBackend::submit(const RenderFrameData &frame, void *nativeFrameContext)
	{
		if (!impl_ || !impl_->ready || frame.empty() || !nativeFrameContext)
			return;

		const auto *fctx = static_cast<const MetalFrameContext *>(nativeFrameContext);
		if (!fctx->commandBuffer || !fctx->drawableTexture)
			return;

		@autoreleasepool
		{
			id<MTLCommandBuffer> cmd = (__bridge id<MTLCommandBuffer>)fctx->commandBuffer;
			id<MTLTexture> drawableTex = (__bridge id<MTLTexture>)fctx->drawableTexture;
			auto &fa = impl_->frames[fctx->frameIndex % impl_->frames.size()];

			// 1. Dynamic texture uploads BEFORE opening any render pass
			if (!frame.uploads.empty() && !frame.uploadPixels.empty())
			{
				const NSUInteger uploadBytes = frame.uploadPixels.size();
				const NSUInteger stageOffset = alignUp(fa.staging.used, 4u);
				if (impl_->ensureArena(fa.staging, stageOffset + uploadBytes))
				{
					std::memcpy(static_cast<uint8_t *>(fa.staging.buffer.contents) + stageOffset,
								frame.uploadPixels.data(), uploadBytes);
					fa.staging.used = stageOffset + uploadBytes;

					id<MTLBlitCommandEncoder> blit = [cmd blitCommandEncoder];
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

						const NSUInteger rowBytes = static_cast<NSUInteger>(rw) * 4u;
						const NSUInteger imgBytes = rowBytes * static_cast<NSUInteger>(rh);
						[blit copyFromBuffer:fa.staging.buffer
								sourceOffset:stageOffset + u.dataOffset
						   sourceBytesPerRow:rowBytes
						 sourceBytesPerImage:imgBytes
								  sourceSize:MTLSizeMake(static_cast<NSUInteger>(rw), static_cast<NSUInteger>(rh), 1)
								   toTexture:it->second.texture
							destinationSlice:0
							destinationLevel:0
						   destinationOrigin:MTLOriginMake(static_cast<NSUInteger>(rx), static_cast<NSUInteger>(ry), 0)];
					}
					[blit endEncoding];
				}
			}

			if (frame.vertices.empty() || frame.indices.empty() || frame.passes.empty())
				return;

			// 2. Append vertex, index, and uniform data to this frame's arenas
			const NSUInteger vtxBytes = frame.vertices.size() * sizeof(UberVertex);
			const NSUInteger vtxOffset = alignUp(fa.vertex.used, 16u);
			if (!impl_->ensureArena(fa.vertex, vtxOffset + vtxBytes))
				return;
			std::memcpy(static_cast<uint8_t *>(fa.vertex.buffer.contents) + vtxOffset,
						frame.vertices.data(), vtxBytes);
			fa.vertex.used = vtxOffset + vtxBytes;

			const NSUInteger idxBytes = frame.indices.size() * sizeof(uint32_t);
			const NSUInteger idxOffset = alignUp(fa.index.used, 4u);
			if (!impl_->ensureArena(fa.index, idxOffset + idxBytes))
				return;
			std::memcpy(static_cast<uint8_t *>(fa.index.buffer.contents) + idxOffset,
						frame.indices.data(), idxBytes);
			fa.index.used = idxOffset + idxBytes;

			const NSUInteger uniOffsetBase = alignUp(fa.uniform.used, kUniformAlignment);
			const NSUInteger uniBytes = std::max<NSUInteger>(frame.uniformData.size(), kUniformAlignment);
			if (!impl_->ensureArena(fa.uniform, uniOffsetBase + uniBytes))
				return;
			if (!frame.uniformData.empty())
				std::memcpy(static_cast<uint8_t *>(fa.uniform.buffer.contents) + uniOffsetBase,
							frame.uniformData.data(), frame.uniformData.size());
			else
				std::memset(static_cast<uint8_t *>(fa.uniform.buffer.contents) + uniOffsetBase,
							0, kUniformAlignment);
			fa.uniform.used = uniOffsetBase + uniBytes;

			id<MTLTexture> whiteTexObj = impl_->textures[impl_->whiteTex.id].texture;
			auto resolveTex = [&](TextureHandle h) -> id<MTLTexture>
			{
				if (h.valid())
				{
					if (auto it = impl_->textures.find(h.id); it != impl_->textures.end() && it->second.texture)
						return it->second.texture;
				}
				return whiteTexObj;
			};

			// 3. Execute render passes in topological order
			for (const RenderPassCmd &pass : frame.passes)
			{
				const bool isOffscreen = pass.target.valid();
				MTLRenderPassDescriptor *rpd = [MTLRenderPassDescriptor renderPassDescriptor];
				MTLRenderPassColorAttachmentDescriptor *att = rpd.colorAttachments[0];

				NSUInteger targetW = drawableTex.width;
				NSUInteger targetH = drawableTex.height;

				if (isOffscreen)
				{
					auto it = impl_->targets.find(pass.target.id);
					if (it == impl_->targets.end())
						continue;
					targetW = static_cast<NSUInteger>(it->second.width);
					targetH = static_cast<NSUInteger>(it->second.height);

					if (it->second.msaaTexture)
					{
						att.texture = it->second.msaaTexture;
						att.resolveTexture = it->second.colorTexture;
						att.storeAction = MTLStoreActionStoreAndMultisampleResolve;
					}
					else
					{
						att.texture = it->second.colorTexture;
						att.storeAction = MTLStoreActionStore;
					}

					att.loadAction = pass.clear ? MTLLoadActionClear : MTLLoadActionLoad;
					if (pass.clear)
					{
						att.clearColor = MTLClearColorMake(
							pass.clearColor.r / 255.0,
							pass.clearColor.g / 255.0,
							pass.clearColor.b / 255.0,
							pass.clearColor.a / 255.0);
					}
				}
				else
				{
					att.texture = drawableTex;
					att.loadAction = MTLLoadActionLoad;
					att.storeAction = MTLStoreActionStore;
				}

				id<MTLRenderCommandEncoder> enc = [cmd renderCommandEncoderWithDescriptor:rpd];
				if (!enc)
					continue;

				const int vpW = std::max(1, std::min(pass.viewportW, static_cast<int>(targetW)));
				const int vpH = std::max(1, std::min(pass.viewportH, static_cast<int>(targetH)));

				MTLViewport vp{};
				vp.originX = 0.0;
				vp.originY = 0.0;
				vp.width = static_cast<double>(vpW);
				vp.height = static_cast<double>(vpH);
				vp.znear = 0.0;
				vp.zfar = 1.0;
				[enc setViewport:vp];
				[enc setCullMode:MTLCullModeNone];

				float proj[16];
				makeMetalOrtho(pass.projectionW, pass.projectionH, proj);
				[enc setVertexBuffer:fa.vertex.buffer offset:vtxOffset atIndex:0];
				[enc setVertexBytes:proj length:sizeof(proj) atIndex:1];
				[enc setFragmentSamplerState:impl_->linearSampler atIndex:0];
				[enc setFragmentBuffer:fa.uniform.buffer offset:uniOffsetBase atIndex:1];

				const int targetKind = isOffscreen ? 1 : 0;
				id<MTLRenderPipelineState> boundPipe = nil;

				const uint32_t endDraw = pass.firstDraw + pass.drawCount;
				for (uint32_t di = pass.firstDraw; di < endDraw && di < frame.draws.size(); ++di)
				{
					const DrawCmd &d = frame.draws[di];
					if (d.indexCount < 3)
						continue;

					MTLScissorRect scissor{};
					if (d.scissorEnabled)
					{
						const int x0 = std::clamp(static_cast<int>(d.scissorPx.x), 0, vpW);
						const int y0 = std::clamp(static_cast<int>(d.scissorPx.y), 0, vpH);
						const int x1 = std::clamp(static_cast<int>(d.scissorPx.x + d.scissorPx.width), x0, vpW);
						const int y1 = std::clamp(static_cast<int>(d.scissorPx.y + d.scissorPx.height), y0, vpH);
						if (x1 <= x0 || y1 <= y0)
							continue;
						scissor = {static_cast<NSUInteger>(x0), static_cast<NSUInteger>(y0),
								   static_cast<NSUInteger>(x1 - x0), static_cast<NSUInteger>(y1 - y0)};
					}
					else
					{
						scissor = {0, 0, static_cast<NSUInteger>(vpW), static_cast<NSUInteger>(vpH)};
					}
					[enc setScissorRect:scissor];

					const int blendIdx = std::clamp(static_cast<int>(d.blendMode), 0, 2);
					id<MTLRenderPipelineState> wantPipe = impl_->uberPipelines[targetKind][blendIdx];
					if (d.effect.valid())
					{
						if (auto fit = impl_->effects.find(d.effect.id); fit != impl_->effects.end())
							wantPipe = fit->second.pipelines[targetKind][blendIdx];
					}
					if (wantPipe != boundPipe)
					{
						[enc setRenderPipelineState:wantPipe];
						boundPipe = wantPipe;
					}

					[enc setFragmentTexture:resolveTex(d.texture) atIndex:0];
					if (d.effect.valid())
					{
						[enc setFragmentTexture:resolveTex(d.extraTextures[0]) atIndex:1];
						[enc setFragmentTexture:resolveTex(d.extraTextures[1]) atIndex:2];
						const NSUInteger dynOffset = uniOffsetBase + ((d.uniformSize > 0) ? d.uniformOffset : 0u);
						[enc setFragmentBufferOffset:dynOffset atIndex:1];
					}

					const NSUInteger drawIdxByteOffset = idxOffset + static_cast<NSUInteger>(d.firstIndex) * sizeof(uint32_t);
					[enc drawIndexedPrimitives:MTLPrimitiveTypeTriangle
									indexCount:d.indexCount
									 indexType:MTLIndexTypeUInt32
								   indexBuffer:fa.index.buffer
							 indexBufferOffset:drawIdxByteOffset];
				}

				[enc endEncoding];
			}
		}
	}
} // namespace ZenitUI