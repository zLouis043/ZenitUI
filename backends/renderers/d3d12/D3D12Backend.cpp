#include "D3D12Backend.hpp"
#include "D3D12Common.hpp"
#include "D3D12BuiltInShaders.hpp"
#include "Logger.hpp"

#include <d3dcompiler.h>
#include <d3d11shader.h>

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
		using D3D12Detail::ComPtr;

		constexpr uint64_t kUniformAlignment = 256u;
		constexpr uint32_t kMaxOffscreenRtvs = 512u;
		constexpr uint32_t kInitialSrvHeapSize = 16384u;

		// Standard IID_ID3D11ShaderReflection (works with D3DReflect on DXBC ps_5_0 without dxguid.lib)
		constexpr GUID kIID_ID3D11ShaderReflection = {
			0x8d536ca1, 0x0cca, 0x4956, {0xa8, 0x37, 0x78, 0x69, 0x63, 0x75, 0x55, 0x84}};

		uint64_t alignUpU64(uint64_t v, uint64_t a) noexcept
		{
			const uint64_t align = (a > 1u) ? a : 1u;
			return ((v + align - 1u) / align) * align;
		}

		// Column-major orthographic projection for D3D12 NDC:
		// (0,0) -> (-1,+1), (W,H) -> (+1,-1), z in [0,1].
		void makeD3D12Ortho(float projW, float projH, float outMat[16]) noexcept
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

		D3D12_HEAP_PROPERTIES makeHeapProps(D3D12_HEAP_TYPE type) noexcept
		{
			D3D12_HEAP_PROPERTIES hp{};
			hp.Type = type;
			hp.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
			hp.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
			hp.CreationNodeMask = 1;
			hp.VisibleNodeMask = 1;
			return hp;
		}

		D3D12_RESOURCE_DESC makeBufferDesc(uint64_t byteSize) noexcept
		{
			D3D12_RESOURCE_DESC rd{};
			rd.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
			rd.Alignment = 0;
			rd.Width = byteSize;
			rd.Height = 1;
			rd.DepthOrArraySize = 1;
			rd.MipLevels = 1;
			rd.Format = DXGI_FORMAT_UNKNOWN;
			rd.SampleDesc = {1, 0};
			rd.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
			rd.Flags = D3D12_RESOURCE_FLAG_NONE;
			return rd;
		}

		D3D12_RESOURCE_BARRIER makeTransitionBarrier(ID3D12Resource *res,
													 D3D12_RESOURCE_STATES before,
													 D3D12_RESOURCE_STATES after) noexcept
		{
			D3D12_RESOURCE_BARRIER b{};
			b.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
			b.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
			b.Transition.pResource = res;
			b.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
			b.Transition.StateBefore = before;
			b.Transition.StateAfter = after;
			return b;
		}

		D3D12_RENDER_TARGET_BLEND_DESC makeBlendDesc(BlendMode mode) noexcept
		{
			D3D12_RENDER_TARGET_BLEND_DESC b{};
			b.RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL;
			switch (mode)
			{
			case BlendMode::Alpha:
				b.BlendEnable = TRUE;
				b.SrcBlend = D3D12_BLEND_SRC_ALPHA;
				b.DestBlend = D3D12_BLEND_INV_SRC_ALPHA;
				b.BlendOp = D3D12_BLEND_OP_ADD;
				b.SrcBlendAlpha = D3D12_BLEND_ONE;
				b.DestBlendAlpha = D3D12_BLEND_INV_SRC_ALPHA;
				b.BlendOpAlpha = D3D12_BLEND_OP_ADD;
				break;
			case BlendMode::Premultiplied:
				b.BlendEnable = TRUE;
				b.SrcBlend = D3D12_BLEND_ONE;
				b.DestBlend = D3D12_BLEND_INV_SRC_ALPHA;
				b.BlendOp = D3D12_BLEND_OP_ADD;
				b.SrcBlendAlpha = D3D12_BLEND_ONE;
				b.DestBlendAlpha = D3D12_BLEND_INV_SRC_ALPHA;
				b.BlendOpAlpha = D3D12_BLEND_OP_ADD;
				break;
			case BlendMode::Replace:
				b.BlendEnable = FALSE;
				break;
			}
			return b;
		}

		bool compileHlsl(const char *src, size_t len, const char *entry, const char *target,
						 ComPtr<ID3DBlob> &outBlob)
		{
			ComPtr<ID3DBlob> errBlob;
			UINT flags = D3DCOMPILE_ENABLE_STRICTNESS;
#if !defined(NDEBUG)
			flags |= D3DCOMPILE_DEBUG;
#else
			flags |= D3DCOMPILE_OPTIMIZATION_LEVEL3;
#endif
			HRESULT hr = D3DCompile(src, len, nullptr, nullptr, nullptr,
									entry, target, flags, 0,
									outBlob.put(), errBlob.put());
			if (FAILED(hr) || !outBlob)
			{
				std::string msg = "D3DCompile failed";
				if (errBlob && errBlob->GetBufferPointer() && errBlob->GetBufferSize() > 0)
					msg.assign(static_cast<const char *>(errBlob->GetBufferPointer()), errBlob->GetBufferSize());
				logError("D3D12Backend", "", 0, 0, msg);
				return false;
			}
			return true;
		}

		void reflectDxbc(const void *bytecode, size_t byteSize, UniformLayout &out)
		{
			if (!bytecode || byteSize == 0)
				return;

			ComPtr<ID3D11ShaderReflection> refl;
			if (FAILED(D3DReflect(bytecode, byteSize, kIID_ID3D11ShaderReflection, refl.putVoid())) || !refl)
				return;

			D3D11_SHADER_DESC sdesc{};
			if (FAILED(refl->GetDesc(&sdesc)))
				return;

			for (UINT i = 0; i < sdesc.BoundResources; ++i)
			{
				D3D11_SHADER_INPUT_BIND_DESC rdesc{};
				if (FAILED(refl->GetResourceBindingDesc(i, &rdesc)))
					continue;

				if (rdesc.Type == D3D_SIT_CBUFFER && rdesc.BindPoint == 1u)
				{
					ID3D11ShaderReflectionConstantBuffer *cb = refl->GetConstantBufferByName(rdesc.Name);
					if (!cb)
						continue;
					D3D11_SHADER_BUFFER_DESC cbDesc{};
					if (FAILED(cb->GetDesc(&cbDesc)))
						continue;

					uint32_t maxEnd = 0;
					auto emitType = [&](auto &&self, const char *name, uint32_t baseOffset,
										ID3D11ShaderReflectionType *vtype) -> void
					{
						if (!vtype)
							return;
						D3D11_SHADER_TYPE_DESC tdesc{};
						if (FAILED(vtype->GetDesc(&tdesc)))
							return;

						if (tdesc.Class == D3D_SVC_STRUCT)
						{
							for (UINT m = 0; m < tdesc.Members; ++m)
							{
								const char *mName = vtype->GetMemberTypeName(m);
								ID3D11ShaderReflectionType *mType = vtype->GetMemberTypeByIndex(m);
								if (!mType)
									continue;
								D3D11_SHADER_TYPE_DESC mDesc{};
								if (FAILED(mType->GetDesc(&mDesc)))
									continue;
								self(self, mName, baseOffset + mDesc.Offset, mType);
							}
							return;
						}

						if (!name || name[0] == '\0')
							return;

						UniformFieldType ftype = UniformFieldType::Float;
						uint32_t fsize = 4;
						bool supported = true;

						if (tdesc.Class == D3D_SVC_SCALAR)
						{
							if (tdesc.Type == D3D_SVT_FLOAT)
							{
								ftype = UniformFieldType::Float;
								fsize = 4;
							}
							else if (tdesc.Type == D3D_SVT_INT || tdesc.Type == D3D_SVT_UINT || tdesc.Type == D3D_SVT_BOOL)
							{
								ftype = UniformFieldType::Int;
								fsize = 4;
							}
							else
							{
								supported = false;
							}
						}
						else if (tdesc.Class == D3D_SVC_VECTOR)
						{
							if (tdesc.Columns == 2)
							{
								ftype = UniformFieldType::Vec2;
								fsize = 8;
							}
							else if (tdesc.Columns == 3)
							{
								ftype = UniformFieldType::Vec3;
								fsize = 12;
							}
							else if (tdesc.Columns == 4)
							{
								ftype = UniformFieldType::Vec4;
								fsize = 16;
							}
							else
							{
								supported = false;
							}
						}
						else if (tdesc.Class == D3D_SVC_MATRIX_COLUMNS || tdesc.Class == D3D_SVC_MATRIX_ROWS)
						{
							ftype = UniformFieldType::Mat4;
							fsize = 64;
						}
						else
						{
							supported = false;
						}

						if (!supported)
							return;

						out.fields.push_back(UniformFieldDesc{
							std::string(name),
							baseOffset,
							fsize,
							ftype});
						maxEnd = std::max(maxEnd, baseOffset + fsize);
					};

					for (UINT v = 0; v < cbDesc.Variables; ++v)
					{
						ID3D11ShaderReflectionVariable *var = cb->GetVariableByIndex(v);
						if (!var)
							continue;
						D3D11_SHADER_VARIABLE_DESC vdesc{};
						if (FAILED(var->GetDesc(&vdesc)))
							continue;
						emitType(emitType, vdesc.Name, vdesc.StartOffset, var->GetType());
					}

					if (maxEnd > 0)
						out.blockSize = static_cast<uint32_t>(alignUpU64(maxEnd, 16u));
				}
				else if (rdesc.Type == D3D_SIT_TEXTURE &&
						 rdesc.BindPoint >= 1u &&
						 rdesc.BindPoint < 1u + kMaxExtraEffectTextures)
				{
					if (rdesc.Name && rdesc.Name[0] != '\0')
						out.extraTextures.push_back(TextureSlotDesc{std::string(rdesc.Name), rdesc.BindPoint - 1u});
				}
			}
		}
	} // namespace

	struct D3D12Backend::Impl
	{
		ComPtr<ID3D12Device> device;
		ComPtr<ID3D12CommandQueue> commandQueue;
		DXGI_FORMAT swapchainFormat{DXGI_FORMAT_B8G8R8A8_UNORM};
		uint32_t framesInFlight{2};
		uint32_t msaaSamples{1};
		UINT rtvDescSize{0};
		UINT srvDescSize{0};
		bool ready{false};

		ComPtr<ID3D12RootSignature> rootSig;
		ComPtr<ID3DBlob> uberVsBlob;
		ComPtr<ID3DBlob> uberPsBlob;
		ComPtr<ID3DBlob> effectVsBlob;

		// [0] = swapchain (1x), [1] = offscreen (msaaSamples); [blendMode]
		std::array<std::array<ComPtr<ID3D12PipelineState>, 3>, 2> uberPipelines;

		// Offscreen RTV descriptor heap + freelist
		ComPtr<ID3D12DescriptorHeap> rtvHeap;
		std::vector<uint32_t> freeRtvIndices;

		// Immediate upload path for createTexture()
		ComPtr<ID3D12CommandAllocator> uploadAlloc;
		ComPtr<ID3D12GraphicsCommandList> uploadCmd;
		ComPtr<ID3D12Fence> uploadFence;
		HANDLE uploadEvent{nullptr};
		uint64_t uploadFenceVal{0};

		TextureHandle whiteTex{};
		uint32_t nextId{1};

		struct TextureObj
		{
			ComPtr<ID3D12Resource> resource;
			int width{0};
			int height{0};
			bool ownedByTarget{false};
		};

		struct TargetObj
		{
			ComPtr<ID3D12Resource> colorTex;
			ComPtr<ID3D12Resource> msaaTex;
			uint32_t rtvIndex{0};
			uint32_t textureHandleId{0};
			int width{0};
			int height{0};
		};

		struct EffectObj
		{
			std::array<std::array<ComPtr<ID3D12PipelineState>, 3>, 2> pipelines;
		};

		struct BufferArena
		{
			ComPtr<ID3D12Resource> resource;
			uint8_t *mapped{nullptr};
			uint64_t capacity{0};
			uint64_t used{0};
		};

		struct FrameArena
		{
			BufferArena vertex;
			BufferArena index;
			BufferArena uniform;
			BufferArena staging;

			ComPtr<ID3D12DescriptorHeap> srvHeap;
			uint32_t srvCapacity{0};
			uint32_t srvUsed{0};

			std::vector<ComPtr<IUnknown>> garbage;
			std::vector<uint32_t> retiredRtvIndices;
		};

		std::unordered_map<uint32_t, TextureObj> textures;
		std::unordered_map<uint32_t, TargetObj> targets;
		std::unordered_map<uint32_t, EffectObj> effects;
		std::vector<FrameArena> frames;
		uint32_t currentFrameIdx{0};

		~Impl()
		{
			if (uploadEvent)
			{
				CloseHandle(uploadEvent);
				uploadEvent = nullptr;
			}
		}

		void deferRelease(IUnknown *obj)
		{
			if (!obj || frames.empty())
				return;
			obj->AddRef();
			frames[currentFrameIdx % frames.size()].garbage.emplace_back(obj);
		}

		void deferRtvIndex(uint32_t idx)
		{
			if (frames.empty())
				freeRtvIndices.push_back(idx);
			else
				frames[currentFrameIdx % frames.size()].retiredRtvIndices.push_back(idx);
		}

		void flushFrameGarbage(FrameArena &fa)
		{
			fa.garbage.clear();
			for (uint32_t idx : fa.retiredRtvIndices)
				freeRtvIndices.push_back(idx);
			fa.retiredRtvIndices.clear();
		}

		D3D12_CPU_DESCRIPTOR_HANDLE rtvCpuHandle(uint32_t idx) const
		{
			D3D12_CPU_DESCRIPTOR_HANDLE h = rtvHeap->GetCPUDescriptorHandleForHeapStart();
			h.ptr += static_cast<SIZE_T>(idx) * rtvDescSize;
			return h;
		}

		bool allocUploadBuffer(BufferArena &arena, uint64_t byteSize, uint64_t align, uint64_t &outOffset)
		{
			const uint64_t aligned = alignUpU64(arena.used, align);
			if (arena.resource && aligned + byteSize <= arena.capacity)
			{
				outOffset = aligned;
				arena.used = aligned + byteSize;
				return true;
			}

			if (arena.resource)
			{
				if (arena.mapped)
				{
					arena.resource->Unmap(0, nullptr);
					arena.mapped = nullptr;
				}
				deferRelease(arena.resource.get());
				arena.resource.reset();
				arena.capacity = 0;
				arena.used = 0;
			}

			const uint64_t newCap = std::max<uint64_t>(
				alignUpU64(byteSize, 256u),
				std::max<uint64_t>(65536u, arena.capacity * 2u));

			const D3D12_HEAP_PROPERTIES hp = makeHeapProps(D3D12_HEAP_TYPE_UPLOAD);
			const D3D12_RESOURCE_DESC rd = makeBufferDesc(newCap);
			if (FAILED(device->CreateCommittedResource(
					&hp, D3D12_HEAP_FLAG_NONE, &rd,
					D3D12_RESOURCE_STATE_GENERIC_READ, nullptr,
					IID_PPV_ARGS(arena.resource.put()))))
				return false;

			D3D12_RANGE readRange{0, 0};
			void *ptr = nullptr;
			if (FAILED(arena.resource->Map(0, &readRange, &ptr)) || !ptr)
			{
				arena.resource.reset();
				return false;
			}

			arena.mapped = static_cast<uint8_t *>(ptr);
			arena.capacity = newCap;
			arena.used = byteSize;
			outOffset = 0;
			return true;
		}

		bool createSrvHeap(FrameArena &fa, uint32_t capacity)
		{
			D3D12_DESCRIPTOR_HEAP_DESC hd{};
			hd.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
			hd.NumDescriptors = capacity;
			hd.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;
			hd.NodeMask = 0;

			ComPtr<ID3D12DescriptorHeap> heap;
			if (FAILED(device->CreateDescriptorHeap(&hd, IID_PPV_ARGS(heap.put()))) || !heap)
				return false;

			if (fa.srvHeap)
				deferRelease(fa.srvHeap.get());

			fa.srvHeap = std::move(heap);
			fa.srvCapacity = capacity;
			fa.srvUsed = 0;
			return true;
		}

		bool createRootSignature()
		{
			D3D12_DESCRIPTOR_RANGE srvRange{};
			srvRange.RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SRV;
			srvRange.NumDescriptors = 3; // t0 (u_Texture), t1..t2 (extraTextures[0..1])
			srvRange.BaseShaderRegister = 0;
			srvRange.RegisterSpace = 0;
			srvRange.OffsetInDescriptorsFromTableStart = 0;

			std::array<D3D12_ROOT_PARAMETER, 3> params{};

			// Param 0: float4x4 u_Projection at b0 (VS)
			params[0].ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS;
			params[0].Constants.ShaderRegister = 0;
			params[0].Constants.RegisterSpace = 0;
			params[0].Constants.Num32BitValues = 16;
			params[0].ShaderVisibility = D3D12_SHADER_VISIBILITY_VERTEX;

			// Param 1: EffectParams CBV at b1 (PS)
			params[1].ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV;
			params[1].Descriptor.ShaderRegister = 1;
			params[1].Descriptor.RegisterSpace = 0;
			params[1].ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;

			// Param 2: SRV table t0..t2 (PS)
			params[2].ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
			params[2].DescriptorTable.NumDescriptorRanges = 1;
			params[2].DescriptorTable.pDescriptorRanges = &srvRange;
			params[2].ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;

			D3D12_STATIC_SAMPLER_DESC samp{};
			samp.Filter = D3D12_FILTER_MIN_MAG_MIP_LINEAR;
			samp.AddressU = D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
			samp.AddressV = D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
			samp.AddressW = D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
			samp.MipLODBias = 0.0f;
			samp.MaxAnisotropy = 1;
			samp.ComparisonFunc = D3D12_COMPARISON_FUNC_NEVER;
			samp.BorderColor = D3D12_STATIC_BORDER_COLOR_TRANSPARENT_BLACK;
			samp.MinLOD = 0.0f;
			samp.MaxLOD = D3D12_FLOAT32_MAX;
			samp.ShaderRegister = 0;
			samp.RegisterSpace = 0;
			samp.ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;

			D3D12_ROOT_SIGNATURE_DESC rsd{};
			rsd.NumParameters = static_cast<UINT>(params.size());
			rsd.pParameters = params.data();
			rsd.NumStaticSamplers = 1;
			rsd.pStaticSamplers = &samp;
			rsd.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;

			ComPtr<ID3DBlob> sigBlob, errBlob;
			if (FAILED(D3D12SerializeRootSignature(&rsd, D3D_ROOT_SIGNATURE_VERSION_1,
												   sigBlob.put(), errBlob.put())) || !sigBlob)
			{
				if (errBlob && errBlob->GetBufferPointer())
					logError("D3D12Backend", "", 0, 0,
							 std::string(static_cast<const char *>(errBlob->GetBufferPointer()),
										 errBlob->GetBufferSize()));
				return false;
			}

			return SUCCEEDED(device->CreateRootSignature(
				0, sigBlob->GetBufferPointer(), sigBlob->GetBufferSize(),
				IID_PPV_ARGS(rootSig.put())));
		}

		ComPtr<ID3D12PipelineState> buildPipeline(const D3D12_SHADER_BYTECODE &vs,
												  const D3D12_SHADER_BYTECODE &ps,
												  DXGI_FORMAT rtvFormat,
												  uint32_t sampleCount,
												  BlendMode blend,
												  uint32_t attrCount)
		{
			static const std::array<D3D12_INPUT_ELEMENT_DESC, 5> kLayout = {{
				{"POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, static_cast<UINT>(offsetof(UberVertex, pos)),
				 D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
				{"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, static_cast<UINT>(offsetof(UberVertex, uvOrLocal)),
				 D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
				{"COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, static_cast<UINT>(offsetof(UberVertex, color)),
				 D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
				{"TEXCOORD", 1, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, static_cast<UINT>(offsetof(UberVertex, rectParams)),
				 D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
				{"TEXCOORD", 2, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, static_cast<UINT>(offsetof(UberVertex, extraParams)),
				 D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
			}};

			D3D12_GRAPHICS_PIPELINE_STATE_DESC psd{};
			psd.pRootSignature = rootSig.get();
			psd.VS = vs;
			psd.PS = ps;
			psd.BlendState.AlphaToCoverageEnable = FALSE;
			psd.BlendState.IndependentBlendEnable = FALSE;
			psd.BlendState.RenderTarget[0] = makeBlendDesc(blend);
			psd.SampleMask = UINT_MAX;

			psd.RasterizerState.FillMode = D3D12_FILL_MODE_SOLID;
			psd.RasterizerState.CullMode = D3D12_CULL_MODE_NONE;
			psd.RasterizerState.FrontCounterClockwise = FALSE;
			psd.RasterizerState.DepthClipEnable = TRUE;
			psd.RasterizerState.MultisampleEnable = (sampleCount > 1) ? TRUE : FALSE;

			psd.DepthStencilState.DepthEnable = FALSE;
			psd.DepthStencilState.StencilEnable = FALSE;

			psd.InputLayout.pInputElementDescs = kLayout.data();
			psd.InputLayout.NumElements = std::min<UINT>(attrCount, static_cast<UINT>(kLayout.size()));
			psd.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
			psd.NumRenderTargets = 1;
			psd.RTVFormats[0] = rtvFormat;
			psd.SampleDesc.Count = sampleCount;
			psd.SampleDesc.Quality = 0;

			ComPtr<ID3D12PipelineState> pso;
			if (FAILED(device->CreateGraphicsPipelineState(&psd, IID_PPV_ARGS(pso.put()))))
				return {};
			return pso;
		}

		bool createPipelineVariants(const D3D12_SHADER_BYTECODE &vs,
									const D3D12_SHADER_BYTECODE &ps,
									uint32_t attrCount,
									std::array<std::array<ComPtr<ID3D12PipelineState>, 3>, 2> &out)
		{
			for (int targetKind = 0; targetKind < 2; ++targetKind)
			{
				const DXGI_FORMAT fmt = (targetKind == 0) ? swapchainFormat : DXGI_FORMAT_R8G8B8A8_UNORM;
				const uint32_t samples = (targetKind == 0) ? 1u : msaaSamples;
				for (int b = 0; b < 3; ++b)
				{
					out[targetKind][b] = buildPipeline(vs, ps, fmt, samples, static_cast<BlendMode>(b), attrCount);
					if (!out[targetKind][b])
						return false;
				}
			}
			return true;
		}

		bool immediateUploadTexture(ID3D12Resource *dstTex, int w, int h, const uint8_t *rgbaPixels)
		{
			const uint64_t srcRowBytes = static_cast<uint64_t>(w) * 4u;
			const uint64_t dstRowPitch = alignUpU64(srcRowBytes, D3D12_TEXTURE_DATA_PITCH_ALIGNMENT);
			const uint64_t totalBytes = dstRowPitch * static_cast<uint64_t>(h);

			const D3D12_HEAP_PROPERTIES upHeap = makeHeapProps(D3D12_HEAP_TYPE_UPLOAD);
			const D3D12_RESOURCE_DESC upDesc = makeBufferDesc(totalBytes);
			ComPtr<ID3D12Resource> stageBuf;
			if (FAILED(device->CreateCommittedResource(
					&upHeap, D3D12_HEAP_FLAG_NONE, &upDesc,
					D3D12_RESOURCE_STATE_GENERIC_READ, nullptr,
					IID_PPV_ARGS(stageBuf.put()))))
				return false;

			D3D12_RANGE readRange{0, 0};
			void *mapped = nullptr;
			if (FAILED(stageBuf->Map(0, &readRange, &mapped)) || !mapped)
				return false;

			uint8_t *dst = static_cast<uint8_t *>(mapped);
			if (rgbaPixels)
			{
				for (int y = 0; y < h; ++y)
					std::memcpy(dst + static_cast<uint64_t>(y) * dstRowPitch,
								rgbaPixels + static_cast<uint64_t>(y) * srcRowBytes,
								static_cast<size_t>(srcRowBytes));
			}
			else
			{
				std::memset(dst, 0, static_cast<size_t>(totalBytes));
			}
			stageBuf->Unmap(0, nullptr);

			if (FAILED(uploadAlloc->Reset()) || FAILED(uploadCmd->Reset(uploadAlloc.get(), nullptr)))
				return false;

			D3D12_TEXTURE_COPY_LOCATION dstLoc{};
			dstLoc.pResource = dstTex;
			dstLoc.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
			dstLoc.SubresourceIndex = 0;

			D3D12_TEXTURE_COPY_LOCATION srcLoc{};
			srcLoc.pResource = stageBuf.get();
			srcLoc.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
			srcLoc.PlacedFootprint.Offset = 0;
			srcLoc.PlacedFootprint.Footprint.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
			srcLoc.PlacedFootprint.Footprint.Width = static_cast<UINT>(w);
			srcLoc.PlacedFootprint.Footprint.Height = static_cast<UINT>(h);
			srcLoc.PlacedFootprint.Footprint.Depth = 1;
			srcLoc.PlacedFootprint.Footprint.RowPitch = static_cast<UINT>(dstRowPitch);

			uploadCmd->CopyTextureRegion(&dstLoc, 0, 0, 0, &srcLoc, nullptr);

			D3D12_RESOURCE_BARRIER bar = makeTransitionBarrier(
				dstTex, D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
			uploadCmd->ResourceBarrier(1, &bar);

			if (FAILED(uploadCmd->Close()))
				return false;

			ID3D12CommandList *lists[] = {uploadCmd.get()};
			commandQueue->ExecuteCommandLists(1, lists);

			++uploadFenceVal;
			if (FAILED(commandQueue->Signal(uploadFence.get(), uploadFenceVal)))
				return false;
			if (uploadFence->GetCompletedValue() < uploadFenceVal)
			{
				uploadFence->SetEventOnCompletion(uploadFenceVal, uploadEvent);
				WaitForSingleObject(uploadEvent, INFINITE);
			}
			return true;
		}
	};

	D3D12Backend::D3D12Backend(const D3D12BackendInitInfo &info)
		: impl_(std::make_unique<Impl>())
	{
		if (!info.device || !info.commandQueue)
		{
			logError("D3D12Backend", "", 0, 0, "Null ID3D12Device or ID3D12CommandQueue");
			return;
		}

		info.device->AddRef();
		impl_->device = ComPtr<ID3D12Device>(info.device);
		info.commandQueue->AddRef();
		impl_->commandQueue = ComPtr<ID3D12CommandQueue>(info.commandQueue);
		impl_->swapchainFormat = info.swapchainFormat;
		impl_->framesInFlight = std::max<uint32_t>(1u, info.framesInFlight);

		impl_->rtvDescSize = impl_->device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
		impl_->srvDescSize = impl_->device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);

		// Query MSAA support for offscreen RGBA8 targets
		impl_->msaaSamples = 1;
		if (info.msaaSamples >= 4)
		{
			D3D12_FEATURE_DATA_MULTISAMPLE_QUALITY_LEVELS mql{};
			mql.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
			mql.SampleCount = 4;
			if (SUCCEEDED(impl_->device->CheckFeatureSupport(
					D3D12_FEATURE_MULTISAMPLE_QUALITY_LEVELS, &mql, sizeof(mql))) &&
				mql.NumQualityLevels > 0)
			{
				impl_->msaaSamples = 4;
			}
		}
		if (impl_->msaaSamples == 1 && info.msaaSamples >= 2)
		{
			D3D12_FEATURE_DATA_MULTISAMPLE_QUALITY_LEVELS mql{};
			mql.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
			mql.SampleCount = 2;
			if (SUCCEEDED(impl_->device->CheckFeatureSupport(
					D3D12_FEATURE_MULTISAMPLE_QUALITY_LEVELS, &mql, sizeof(mql))) &&
				mql.NumQualityLevels > 0)
			{
				impl_->msaaSamples = 2;
			}
		}

		// Offscreen RTV descriptor heap
		{
			D3D12_DESCRIPTOR_HEAP_DESC hd{};
			hd.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
			hd.NumDescriptors = kMaxOffscreenRtvs;
			hd.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
			if (FAILED(impl_->device->CreateDescriptorHeap(&hd, IID_PPV_ARGS(impl_->rtvHeap.put()))))
				return;

			impl_->freeRtvIndices.reserve(kMaxOffscreenRtvs);
			for (uint32_t i = kMaxOffscreenRtvs; i > 0; --i)
				impl_->freeRtvIndices.push_back(i - 1u);
		}

		// Immediate upload objects
		if (FAILED(impl_->device->CreateCommandAllocator(
				D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(impl_->uploadAlloc.put()))) ||
			FAILED(impl_->device->CreateCommandList(
				0, D3D12_COMMAND_LIST_TYPE_DIRECT, impl_->uploadAlloc.get(), nullptr,
				IID_PPV_ARGS(impl_->uploadCmd.put()))) ||
			FAILED(impl_->uploadCmd->Close()) ||
			FAILED(impl_->device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(impl_->uploadFence.put()))))
		{
			logError("D3D12Backend", "", 0, 0, "Failed to create D3D12 upload command objects");
			return;
		}
		impl_->uploadEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
		if (!impl_->uploadEvent)
			return;

		if (!impl_->createRootSignature())
		{
			logError("D3D12Backend", "", 0, 0, "Failed to create D3D12 root signature");
			return;
		}

		if (!compileHlsl(D3D12Shaders::kUberVsHlsl, std::strlen(D3D12Shaders::kUberVsHlsl),
						 "main", "vs_5_0", impl_->uberVsBlob) ||
			!compileHlsl(D3D12Shaders::kUberPsHlsl, std::strlen(D3D12Shaders::kUberPsHlsl),
						 "main", "ps_5_0", impl_->uberPsBlob) ||
			!compileHlsl(D3D12Shaders::kCanonicalEffectVsHlsl, std::strlen(D3D12Shaders::kCanonicalEffectVsHlsl),
						 "main", "vs_5_0", impl_->effectVsBlob))
		{
			return;
		}

		D3D12_SHADER_BYTECODE uberVs{impl_->uberVsBlob->GetBufferPointer(), impl_->uberVsBlob->GetBufferSize()};
		D3D12_SHADER_BYTECODE uberPs{impl_->uberPsBlob->GetBufferPointer(), impl_->uberPsBlob->GetBufferSize()};
		if (!impl_->createPipelineVariants(uberVs, uberPs, 5u, impl_->uberPipelines))
		{
			logError("D3D12Backend", "", 0, 0, "Failed to create built-in D3D12 pipeline states");
			return;
		}

		impl_->frames.resize(impl_->framesInFlight);
		for (auto &fa : impl_->frames)
		{
			if (!impl_->createSrvHeap(fa, kInitialSrvHeapSize))
				return;
		}

		const uint8_t whitePx[4] = {255, 255, 255, 255};
		impl_->whiteTex = createTexture(1, 1, whitePx);
		if (!impl_->whiteTex.valid())
			return;

		impl_->ready = true;
	}

	D3D12Backend::~D3D12Backend()
	{
		if (!impl_)
			return;
		for (auto &fa : impl_->frames)
		{
			auto unmapArena = [](Impl::BufferArena &a)
			{
				if (a.resource && a.mapped)
				{
					a.resource->Unmap(0, nullptr);
					a.mapped = nullptr;
				}
			};
			unmapArena(fa.vertex);
			unmapArena(fa.index);
			unmapArena(fa.uniform);
			unmapArena(fa.staging);
			impl_->flushFrameGarbage(fa);
		}
		impl_.reset();
	}

	bool D3D12Backend::isReady() const noexcept
	{
		return impl_ && impl_->ready;
	}

	void D3D12Backend::beginHostFrame(uint32_t frameIndex)
	{
		if (!impl_ || !impl_->ready || impl_->frames.empty())
			return;
		impl_->currentFrameIdx = frameIndex % static_cast<uint32_t>(impl_->frames.size());
		auto &fa = impl_->frames[impl_->currentFrameIdx];
		impl_->flushFrameGarbage(fa);
		fa.vertex.used = 0;
		fa.index.used = 0;
		fa.uniform.used = 0;
		fa.staging.used = 0;
		fa.srvUsed = 0;
	}

	void D3D12Backend::flushAllDeferred()
	{
		if (!impl_)
			return;
		for (auto &fa : impl_->frames)
			impl_->flushFrameGarbage(fa);
	}

	GpuCapabilities D3D12Backend::capabilities() const
	{
		GpuCapabilities c{};
		c.shaderLanguage = ShaderLanguage::HLSL;
		c.supportsEffects = true;
		c.supportsNestedTargets = true;
		c.supportsTargetSubRect = true;
		c.supportsNativeReflection = true;
		c.supportsGpuSdf = true;
		c.maxTextureSize = D3D12_REQ_TEXTURE2D_U_OR_V_DIMENSION;
		c.maxUniformBlockSize = 4096;
		c.uniformAlignment = static_cast<uint32_t>(kUniformAlignment);
		return c;
	}

	TextureHandle D3D12Backend::createTexture(int w, int h, const uint8_t *rgbaPixels)
	{
		if (!impl_ || !impl_->device || w <= 0 || h <= 0)
			return {};

		const D3D12_HEAP_PROPERTIES defHeap = makeHeapProps(D3D12_HEAP_TYPE_DEFAULT);
		D3D12_RESOURCE_DESC td{};
		td.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
		td.Width = static_cast<UINT64>(w);
		td.Height = static_cast<UINT>(h);
		td.DepthOrArraySize = 1;
		td.MipLevels = 1;
		td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		td.SampleDesc = {1, 0};
		td.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
		td.Flags = D3D12_RESOURCE_FLAG_NONE;

		ComPtr<ID3D12Resource> tex;
		if (FAILED(impl_->device->CreateCommittedResource(
				&defHeap, D3D12_HEAP_FLAG_NONE, &td,
				D3D12_RESOURCE_STATE_COPY_DEST, nullptr,
				IID_PPV_ARGS(tex.put()))))
			return {};

		if (!impl_->immediateUploadTexture(tex.get(), w, h, rgbaPixels))
			return {};

		const uint32_t id = impl_->nextId++;
		impl_->textures[id] = Impl::TextureObj{std::move(tex), w, h, false};
		return {id, w, h};
	}

	void D3D12Backend::destroyTexture(TextureHandle t)
	{
		if (!impl_ || !t.valid())
			return;
		auto it = impl_->textures.find(t.id);
		if (it == impl_->textures.end())
			return;
		if (!it->second.ownedByTarget && it->second.resource)
			impl_->deferRelease(it->second.resource.get());
		impl_->textures.erase(it);
	}

	TargetHandle D3D12Backend::createTarget(int w, int h)
	{
		if (!impl_ || !impl_->ready || w <= 0 || h <= 0 || impl_->freeRtvIndices.empty())
			return {};

		const D3D12_HEAP_PROPERTIES defHeap = makeHeapProps(D3D12_HEAP_TYPE_DEFAULT);
		D3D12_CLEAR_VALUE optClear{};
		optClear.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		optClear.Color[0] = 0.0f;
		optClear.Color[1] = 0.0f;
		optClear.Color[2] = 0.0f;
		optClear.Color[3] = 0.0f;

		D3D12_RESOURCE_DESC colorDesc{};
		colorDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
		colorDesc.Width = static_cast<UINT64>(w);
		colorDesc.Height = static_cast<UINT>(h);
		colorDesc.DepthOrArraySize = 1;
		colorDesc.MipLevels = 1;
		colorDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		colorDesc.SampleDesc = {1, 0};
		colorDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
		colorDesc.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;

		ComPtr<ID3D12Resource> colorTex;
		if (FAILED(impl_->device->CreateCommittedResource(
				&defHeap, D3D12_HEAP_FLAG_NONE, &colorDesc,
				D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, &optClear,
				IID_PPV_ARGS(colorTex.put()))))
			return {};

		ComPtr<ID3D12Resource> msaaTex;
		if (impl_->msaaSamples > 1)
		{
			D3D12_RESOURCE_DESC msaaDesc = colorDesc;
			msaaDesc.SampleDesc = {impl_->msaaSamples, 0};
			if (FAILED(impl_->device->CreateCommittedResource(
					&defHeap, D3D12_HEAP_FLAG_NONE, &msaaDesc,
					D3D12_RESOURCE_STATE_RENDER_TARGET, &optClear,
					IID_PPV_ARGS(msaaTex.put()))))
				return {};
		}

		const uint32_t rtvIdx = impl_->freeRtvIndices.back();
		impl_->freeRtvIndices.pop_back();

		D3D12_RENDER_TARGET_VIEW_DESC rtvDesc{};
		rtvDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		rtvDesc.ViewDimension = (msaaTex ? D3D12_RTV_DIMENSION_TEXTURE2DMS : D3D12_RTV_DIMENSION_TEXTURE2D);
		impl_->device->CreateRenderTargetView(
			msaaTex ? msaaTex.get() : colorTex.get(),
			&rtvDesc,
			impl_->rtvCpuHandle(rtvIdx));

		const uint32_t targetId = impl_->nextId++;
		const uint32_t texId = impl_->nextId++;

		impl_->textures[texId] = Impl::TextureObj{colorTex, w, h, true};
		impl_->targets[targetId] = Impl::TargetObj{
			std::move(colorTex), std::move(msaaTex), rtvIdx, texId, w, h};
		return {targetId, w, h};
	}

	void D3D12Backend::destroyTarget(TargetHandle t)
	{
		if (!impl_ || !t.valid())
			return;
		auto it = impl_->targets.find(t.id);
		if (it == impl_->targets.end())
			return;

		impl_->textures.erase(it->second.textureHandleId);
		if (it->second.msaaTex)
			impl_->deferRelease(it->second.msaaTex.get());
		if (it->second.colorTex)
			impl_->deferRelease(it->second.colorTex.get());
		impl_->deferRtvIndex(it->second.rtvIndex);
		impl_->targets.erase(it);
	}

	TextureHandle D3D12Backend::targetTexture(TargetHandle t) const
	{
		if (!impl_ || !t.valid())
			return {};
		if (auto it = impl_->targets.find(t.id); it != impl_->targets.end())
			return {it->second.textureHandleId, it->second.width, it->second.height};
		return {};
	}

	EffectHandle D3D12Backend::createEffect(const EffectDesc &desc,
											UniformLayout *outReflectedLayout)
	{
		if (!impl_ || !impl_->ready)
			return {};

		ComPtr<ID3DBlob> psBlob;
		D3D12_SHADER_BYTECODE psBc{};
		if (!desc.fragmentSource.empty())
		{
			if (!compileHlsl(desc.fragmentSource.data(), desc.fragmentSource.size(),
							 "main", "ps_5_0", psBlob))
				return {};
			psBc = {psBlob->GetBufferPointer(), psBlob->GetBufferSize()};
		}
		else if (!desc.fragmentBytecode.empty())
		{
			psBc = {desc.fragmentBytecode.data(), desc.fragmentBytecode.size()};
		}
		else
		{
			return {};
		}

		ComPtr<ID3DBlob> vsBlob;
		D3D12_SHADER_BYTECODE vsBc{
			impl_->effectVsBlob->GetBufferPointer(),
			impl_->effectVsBlob->GetBufferSize()};
		uint32_t attrCount = 3u;

		if (!desc.vertexSource.empty())
		{
			if (!compileHlsl(desc.vertexSource.data(), desc.vertexSource.size(),
							 "main", "vs_5_0", vsBlob))
				return {};
			vsBc = {vsBlob->GetBufferPointer(), vsBlob->GetBufferSize()};
			attrCount = 5u;
		}
		else if (!desc.vertexBytecode.empty())
		{
			vsBc = {desc.vertexBytecode.data(), desc.vertexBytecode.size()};
			attrCount = 5u;
		}

		Impl::EffectObj fx{};
		if (!impl_->createPipelineVariants(vsBc, psBc, attrCount, fx.pipelines))
			return {};

		if (outReflectedLayout)
			reflectDxbc(psBc.pShaderBytecode, psBc.BytecodeLength, *outReflectedLayout);

		const uint32_t id = impl_->nextId++;
		impl_->effects[id] = std::move(fx);
		return {id};
	}

	void D3D12Backend::destroyEffect(EffectHandle e)
	{
		if (!impl_ || !e.valid())
			return;
		auto it = impl_->effects.find(e.id);
		if (it == impl_->effects.end())
			return;

		for (auto &row : it->second.pipelines)
			for (auto &p : row)
				if (p)
					impl_->deferRelease(p.get());
		impl_->effects.erase(it);
	}

	void D3D12Backend::submit(const RenderFrameData &frame, void *nativeFrameContext)
	{
		if (!impl_ || !impl_->ready || frame.empty() || !nativeFrameContext)
			return;

		const auto *fctx = static_cast<const D3D12FrameContext *>(nativeFrameContext);
		if (!fctx->commandList || fctx->backbufferRtv.ptr == 0)
			return;

		ID3D12GraphicsCommandList *cmd = fctx->commandList;
		auto &fa = impl_->frames[fctx->frameIndex % impl_->frames.size()];

		// 1. Dynamic texture uploads BEFORE opening any render target pass
		if (!frame.uploads.empty() && !frame.uploadPixels.empty())
		{
			for (const TextureUploadCmd &u : frame.uploads)
			{
				auto it = impl_->textures.find(u.texture.id);
				if (it == impl_->textures.end() || !it->second.resource)
					continue;
				const int rx = static_cast<int>(u.region.x);
				const int ry = static_cast<int>(u.region.y);
				const int rw = static_cast<int>(u.region.width);
				const int rh = static_cast<int>(u.region.height);
				if (rw <= 0 || rh <= 0)
					continue;

				const uint64_t srcRowBytes = static_cast<uint64_t>(rw) * 4u;
				const uint64_t dstRowPitch = alignUpU64(srcRowBytes, D3D12_TEXTURE_DATA_PITCH_ALIGNMENT);
				const uint64_t totalBytes = dstRowPitch * static_cast<uint64_t>(rh);
				if (u.dataOffset + srcRowBytes * static_cast<uint64_t>(rh) > frame.uploadPixels.size())
					continue;

				uint64_t stageOff = 0;
				if (!impl_->allocUploadBuffer(fa.staging, totalBytes,
											  D3D12_TEXTURE_DATA_PLACEMENT_ALIGNMENT, stageOff))
					continue;

				const uint8_t *src = frame.uploadPixels.data() + u.dataOffset;
				uint8_t *dst = fa.staging.mapped + stageOff;
				for (int y = 0; y < rh; ++y)
					std::memcpy(dst + static_cast<uint64_t>(y) * dstRowPitch,
								src + static_cast<uint64_t>(y) * srcRowBytes,
								static_cast<size_t>(srcRowBytes));

				D3D12_RESOURCE_BARRIER toCopy = makeTransitionBarrier(
					it->second.resource.get(),
					D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
					D3D12_RESOURCE_STATE_COPY_DEST);
				cmd->ResourceBarrier(1, &toCopy);

				D3D12_TEXTURE_COPY_LOCATION dstLoc{};
				dstLoc.pResource = it->second.resource.get();
				dstLoc.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
				dstLoc.SubresourceIndex = 0;

				D3D12_TEXTURE_COPY_LOCATION srcLoc{};
				srcLoc.pResource = fa.staging.resource.get();
				srcLoc.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
				srcLoc.PlacedFootprint.Offset = stageOff;
				srcLoc.PlacedFootprint.Footprint.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
				srcLoc.PlacedFootprint.Footprint.Width = static_cast<UINT>(rw);
				srcLoc.PlacedFootprint.Footprint.Height = static_cast<UINT>(rh);
				srcLoc.PlacedFootprint.Footprint.Depth = 1;
				srcLoc.PlacedFootprint.Footprint.RowPitch = static_cast<UINT>(dstRowPitch);

				cmd->CopyTextureRegion(&dstLoc, static_cast<UINT>(rx), static_cast<UINT>(ry), 0, &srcLoc, nullptr);

				D3D12_RESOURCE_BARRIER toSrv = makeTransitionBarrier(
					it->second.resource.get(),
					D3D12_RESOURCE_STATE_COPY_DEST,
					D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
				cmd->ResourceBarrier(1, &toSrv);
			}
		}

		if (frame.vertices.empty() || frame.indices.empty() || frame.passes.empty())
			return;

		// 2. Upload vertex, index, and uniform buffers for this submit()
		const uint64_t vtxBytes = frame.vertices.size() * sizeof(UberVertex);
		uint64_t vtxOffset = 0;
		if (!impl_->allocUploadBuffer(fa.vertex, vtxBytes, 16u, vtxOffset))
			return;
		std::memcpy(fa.vertex.mapped + vtxOffset, frame.vertices.data(), static_cast<size_t>(vtxBytes));

		const uint64_t idxBytes = frame.indices.size() * sizeof(uint32_t);
		uint64_t idxOffset = 0;
		if (!impl_->allocUploadBuffer(fa.index, idxBytes, 4u, idxOffset))
			return;
		std::memcpy(fa.index.mapped + idxOffset, frame.indices.data(), static_cast<size_t>(idxBytes));

		const uint64_t uniBytes = std::max<uint64_t>(
			alignUpU64(frame.uniformData.size(), kUniformAlignment), kUniformAlignment);
		uint64_t uniOffsetBase = 0;
		if (!impl_->allocUploadBuffer(fa.uniform, uniBytes, kUniformAlignment, uniOffsetBase))
			return;
		if (!frame.uniformData.empty())
			std::memcpy(fa.uniform.mapped + uniOffsetBase, frame.uniformData.data(), frame.uniformData.size());
		else
			std::memset(fa.uniform.mapped + uniOffsetBase, 0, static_cast<size_t>(kUniformAlignment));

		const D3D12_GPU_VIRTUAL_ADDRESS uniBaseGpuAddr =
			fa.uniform.resource->GetGPUVirtualAddress() + uniOffsetBase;

		ID3D12Resource *whiteRes = impl_->textures[impl_->whiteTex.id].resource.get();
		auto resolveTex = [&](TextureHandle h) -> ID3D12Resource *
		{
			if (h.valid())
			{
				if (auto it = impl_->textures.find(h.id); it != impl_->textures.end() && it->second.resource)
					return it->second.resource.get();
			}
			return whiteRes;
		};

		// Bind shared pipeline state for this submit()
		cmd->SetGraphicsRootSignature(impl_->rootSig.get());
		ID3D12DescriptorHeap *heaps[] = {fa.srvHeap.get()};
		cmd->SetDescriptorHeaps(1, heaps);
		cmd->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		D3D12_VERTEX_BUFFER_VIEW vbv{};
		vbv.BufferLocation = fa.vertex.resource->GetGPUVirtualAddress() + vtxOffset;
		vbv.SizeInBytes = static_cast<UINT>(vtxBytes);
		vbv.StrideInBytes = sizeof(UberVertex);
		cmd->IASetVertexBuffers(0, 1, &vbv);

		D3D12_INDEX_BUFFER_VIEW ibv{};
		ibv.BufferLocation = fa.index.resource->GetGPUVirtualAddress() + idxOffset;
		ibv.SizeInBytes = static_cast<UINT>(idxBytes);
		ibv.Format = DXGI_FORMAT_R32_UINT;
		cmd->IASetIndexBuffer(&ibv);

		D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc{};
		srvDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
		srvDesc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
		srvDesc.Texture2D.MipLevels = 1;

		// 3. Execute render passes in topological order
		for (const RenderPassCmd &pass : frame.passes)
		{
			const bool isOffscreen = pass.target.valid();
			Impl::TargetObj *targetObj = nullptr;
			D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle = fctx->backbufferRtv;

			if (isOffscreen)
			{
				auto it = impl_->targets.find(pass.target.id);
				if (it == impl_->targets.end())
					continue;
				targetObj = &it->second;
				rtvHandle = impl_->rtvCpuHandle(targetObj->rtvIndex);

				if (!targetObj->msaaTex)
				{
					D3D12_RESOURCE_BARRIER toRt = makeTransitionBarrier(
						targetObj->colorTex.get(),
						D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
						D3D12_RESOURCE_STATE_RENDER_TARGET);
					cmd->ResourceBarrier(1, &toRt);
				}

				if (pass.clear)
				{
					const float cc[4] = {
						pass.clearColor.r / 255.0f,
						pass.clearColor.g / 255.0f,
						pass.clearColor.b / 255.0f,
						pass.clearColor.a / 255.0f};
					cmd->ClearRenderTargetView(rtvHandle, cc, 0, nullptr);
				}
			}

			cmd->OMSetRenderTargets(1, &rtvHandle, FALSE, nullptr);

			const int vpW = std::max(1, pass.viewportW);
			const int vpH = std::max(1, pass.viewportH);
			D3D12_VIEWPORT vp{};
			vp.TopLeftX = 0.0f;
			vp.TopLeftY = 0.0f;
			vp.Width = static_cast<float>(vpW);
			vp.Height = static_cast<float>(vpH);
			vp.MinDepth = 0.0f;
			vp.MaxDepth = 1.0f;
			cmd->RSSetViewports(1, &vp);

			float proj[16];
			makeD3D12Ortho(pass.projectionW, pass.projectionH, proj);
			cmd->SetGraphicsRoot32BitConstants(0, 16, proj, 0);
			cmd->SetGraphicsRootConstantBufferView(1, uniBaseGpuAddr);

			const int targetKind = isOffscreen ? 1 : 0;
			ID3D12PipelineState *boundPso = nullptr;

			const uint32_t endDraw = pass.firstDraw + pass.drawCount;
			for (uint32_t di = pass.firstDraw; di < endDraw && di < frame.draws.size(); ++di)
			{
				const DrawCmd &d = frame.draws[di];
				if (d.indexCount < 3)
					continue;

				D3D12_RECT scissor{};
				if (d.scissorEnabled)
				{
					const LONG x0 = std::clamp<LONG>(static_cast<LONG>(d.scissorPx.x), 0, vpW);
					const LONG y0 = std::clamp<LONG>(static_cast<LONG>(d.scissorPx.y), 0, vpH);
					const LONG x1 = std::clamp<LONG>(static_cast<LONG>(d.scissorPx.x + d.scissorPx.width), x0, vpW);
					const LONG y1 = std::clamp<LONG>(static_cast<LONG>(d.scissorPx.y + d.scissorPx.height), y0, vpH);
					if (x1 <= x0 || y1 <= y0)
						continue;
					scissor = {x0, y0, x1, y1};
				}
				else
				{
					scissor = {0, 0, vpW, vpH};
				}
				cmd->RSSetScissorRects(1, &scissor);

				const int blendIdx = std::clamp(static_cast<int>(d.blendMode), 0, 2);
				ID3D12PipelineState *wantPso = impl_->uberPipelines[targetKind][blendIdx].get();
				if (d.effect.valid())
				{
					if (auto fit = impl_->effects.find(d.effect.id); fit != impl_->effects.end())
						wantPso = fit->second.pipelines[targetKind][blendIdx].get();
				}
				if (wantPso != boundPso)
				{
					cmd->SetPipelineState(wantPso);
					boundPso = wantPso;
				}

				// Allocate 3 SRVs (t0, t1, t2) from this frame's shader-visible heap
				if (fa.srvUsed + 3u > fa.srvCapacity)
				{
					if (!impl_->createSrvHeap(fa, std::max<uint32_t>(kInitialSrvHeapSize, fa.srvCapacity * 2u)))
						continue;
					ID3D12DescriptorHeap *newHeaps[] = {fa.srvHeap.get()};
					cmd->SetDescriptorHeaps(1, newHeaps);
				}

				const uint32_t srvBase = fa.srvUsed;
				fa.srvUsed += 3u;

				D3D12_CPU_DESCRIPTOR_HANDLE cpuBase = fa.srvHeap->GetCPUDescriptorHandleForHeapStart();
				cpuBase.ptr += static_cast<SIZE_T>(srvBase) * impl_->srvDescSize;

				D3D12_GPU_DESCRIPTOR_HANDLE gpuBase = fa.srvHeap->GetGPUDescriptorHandleForHeapStart();
				gpuBase.ptr += static_cast<UINT64>(srvBase) * impl_->srvDescSize;

				ID3D12Resource *t0 = resolveTex(d.texture);
				ID3D12Resource *t1 = d.effect.valid() ? resolveTex(d.extraTextures[0]) : whiteRes;
				ID3D12Resource *t2 = d.effect.valid() ? resolveTex(d.extraTextures[1]) : whiteRes;

				D3D12_CPU_DESCRIPTOR_HANDLE h0 = cpuBase;
				D3D12_CPU_DESCRIPTOR_HANDLE h1{cpuBase.ptr + impl_->srvDescSize};
				D3D12_CPU_DESCRIPTOR_HANDLE h2{cpuBase.ptr + static_cast<SIZE_T>(2u) * impl_->srvDescSize};
				impl_->device->CreateShaderResourceView(t0, &srvDesc, h0);
				impl_->device->CreateShaderResourceView(t1, &srvDesc, h1);
				impl_->device->CreateShaderResourceView(t2, &srvDesc, h2);

				cmd->SetGraphicsRootDescriptorTable(2, gpuBase);

				if (d.effect.valid())
				{
					const uint64_t dynOffset = (d.uniformSize > 0) ? d.uniformOffset : 0u;
					cmd->SetGraphicsRootConstantBufferView(1, uniBaseGpuAddr + dynOffset);
				}

				cmd->DrawIndexedInstanced(d.indexCount, 1, d.firstIndex, 0, 0);
			}

			// Transition / resolve offscreen target so subsequent passes can sample it
			if (targetObj)
			{
				if (targetObj->msaaTex)
				{
					D3D12_RESOURCE_BARRIER preResolve[2] = {
						makeTransitionBarrier(targetObj->msaaTex.get(),
											  D3D12_RESOURCE_STATE_RENDER_TARGET,
											  D3D12_RESOURCE_STATE_RESOLVE_SOURCE),
						makeTransitionBarrier(targetObj->colorTex.get(),
											  D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
											  D3D12_RESOURCE_STATE_RESOLVE_DEST),
					};
					cmd->ResourceBarrier(2, preResolve);

					cmd->ResolveSubresource(
						targetObj->colorTex.get(), 0,
						targetObj->msaaTex.get(), 0,
						DXGI_FORMAT_R8G8B8A8_UNORM);

					D3D12_RESOURCE_BARRIER postResolve[2] = {
						makeTransitionBarrier(targetObj->colorTex.get(),
											  D3D12_RESOURCE_STATE_RESOLVE_DEST,
											  D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE),
						makeTransitionBarrier(targetObj->msaaTex.get(),
											  D3D12_RESOURCE_STATE_RESOLVE_SOURCE,
											  D3D12_RESOURCE_STATE_RENDER_TARGET),
					};
					cmd->ResourceBarrier(2, postResolve);
				}
				else
				{
					D3D12_RESOURCE_BARRIER toSrv = makeTransitionBarrier(
						targetObj->colorTex.get(),
						D3D12_RESOURCE_STATE_RENDER_TARGET,
						D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
					cmd->ResourceBarrier(1, &toSrv);
				}
			}
		}
	}
} // namespace ZenitUI