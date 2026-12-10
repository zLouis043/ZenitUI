#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <d3d11shader.h>

#include "D3D11Backend.hpp"
#include "Logger.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

namespace ZenitUI
{
	namespace
	{
		// Explicit IID_ID3D11ShaderReflection (d3dcompiler_47) so both MinGW and MSVC link without dxguid.
		constexpr GUID kIID_ID3D11ShaderReflection = {
			0x8d536ca1u, 0x0ccau, 0x4956u,
			{0xa8u, 0x37u, 0x78u, 0x69u, 0x63u, 0x75u, 0x55u, 0x84u}};

		constexpr size_t kInitialVboVertices = 65536;
		constexpr size_t kInitialEboIndices = 196608;
		constexpr uint32_t kMaxEffectCbufferBytes = 4096;
		constexpr uint32_t kInvalidSlot = 0xFFFFFFFFu;

		// Lightweight RAII COM wrapper (portable across MinGW/w64devkit and MSVC without <wrl/client.h>)
		template <typename T>
		class ComPtr
		{
		public:
			ComPtr() = default;
			explicit ComPtr(T *p) noexcept : ptr_(p) {}
			~ComPtr() { reset(); }

			ComPtr(const ComPtr &) = delete;
			ComPtr &operator=(const ComPtr &) = delete;

			ComPtr(ComPtr &&o) noexcept : ptr_(o.ptr_) { o.ptr_ = nullptr; }
			ComPtr &operator=(ComPtr &&o) noexcept
			{
				if (this != &o)
				{
					reset();
					ptr_ = o.ptr_;
					o.ptr_ = nullptr;
				}
				return *this;
			}

			void reset(T *p = nullptr) noexcept
			{
				if (ptr_)
					ptr_->Release();
				ptr_ = p;
			}

			T **put() noexcept
			{
				reset();
				return &ptr_;
			}

			T *get() const noexcept { return ptr_; }
			T *operator->() const noexcept { return ptr_; }
			explicit operator bool() const noexcept { return ptr_ != nullptr; }

		private:
			T *ptr_{nullptr};
		};

		// ---- ZenitUI Core 2D Unified Uber-Shader (HLSL 5.0) ----

		constexpr const char *kUberVertexShaderHlsl = R"hlsl(
cbuffer FrameConstants : register(b0) {
    column_major float4x4 u_Projection;
};

struct VSIn {
    float2 pos         : POSITION;
    float2 uvOrLocal   : TEXCOORD0;
    float4 color       : COLOR0;
    float4 rectParams  : TEXCOORD1;
    float4 extraParams : TEXCOORD2;
};

struct PSIn {
    float4 pos         : SV_Position;
    float2 uv          : TEXCOORD0;
    float4 color       : COLOR0;
    float4 rectParams  : TEXCOORD1;
    float4 extraParams : TEXCOORD2;
};

PSIn main(VSIn input) {
    PSIn o;
    o.pos = mul(u_Projection, float4(input.pos, 0.0, 1.0));
    o.uv = input.uvOrLocal;
    o.color = input.color;
    o.rectParams = input.rectParams;
    o.extraParams = input.extraParams;
    return o;
}
)hlsl";

		constexpr const char *kUberPixelShaderHlsl = R"hlsl(
Texture2D    u_Texture : register(t0);
SamplerState u_Sampler : register(s0);

struct PSIn {
    float4 pos         : SV_Position;
    float2 uv          : TEXCOORD0;
    float4 color       : COLOR0;
    float4 rectParams  : TEXCOORD1;
    float4 extraParams : TEXCOORD2;
};

float sdRoundedBox(float2 p, float2 b, float r) {
    float2 q = abs(p) - b + float2(r, r);
    return min(max(q.x, q.y), 0.0) + length(max(q, 0.0)) - r;
}

float aaWidth(float d) {
    return max(length(float2(ddx(d), ddy(d))), 1e-4);
}

float4 erfApprox(float4 x) {
    float4 s = sign(x);
    float4 a = abs(x);
    x = 1.0 + (0.278393 + (0.230389 + 0.078108 * (a * a)) * a) * a;
    x *= x;
    return s - s / (x * x);
}

float roundedBoxShadowX(float x, float y, float sigma, float corner, float2 halfSize) {
    float delta = min(halfSize.y - corner - abs(y), 0.0);
    float curved = halfSize.x - corner + sqrt(max(0.0, corner * corner - delta * delta));
    float2 integral = 0.5 + 0.5 * erfApprox(float4(x + curved, x - curved, 0.0, 0.0) * (0.70710678 / sigma)).xy;
    return integral.x - integral.y;
}

float roundedBoxShadow(float2 p, float2 halfSize, float radius, float sigma) {
    if (sigma < 0.25) {
        float d = sdRoundedBox(p, halfSize, radius);
        return saturate(0.5 - d / aaWidth(d));
    }
    float corner = min(radius, min(halfSize.x, halfSize.y));
    float low = p.y - halfSize.y;
    float high = p.y + halfSize.y;
    float start = clamp(-3.0 * sigma, low, high);
    float end = clamp(3.0 * sigma, low, high);

    float step = (end - start) * 0.25;
    float y = start + step * 0.5;
    float value = 0.0;
    float invTwoSigmaSq = 1.0 / (2.0 * sigma * sigma);
    float norm = step / (2.50662827 * sigma);

    [unroll]
    for (int i = 0; i < 4; ++i) {
        value += roundedBoxShadowX(p.x, p.y - y, sigma, corner, halfSize)
               * exp(-(y * y) * invTwoSigmaSq) * norm;
        y += step;
    }
    return saturate(value);
}

float4 main(PSIn input) : SV_Target {
    float mode = input.extraParams.x;

    if (mode < 0.5) {
        return u_Texture.Sample(u_Sampler, input.uv) * input.color;
    }
    if (mode > 5.5) {
        return input.color;
    }
    if (mode < 1.5) {
        float d = sdRoundedBox(input.uv, input.rectParams.xy, input.rectParams.z);
        float cov = saturate(0.5 - d / aaWidth(d));
        if (cov <= 0.0) discard;
        return float4(input.color.rgb, input.color.a * cov);
    }
    if (mode < 2.5) {
        float2 halfSize = input.rectParams.xy;
        float rOuter = input.rectParams.z;
        float thickness = input.rectParams.w;

        float dOuter = sdRoundedBox(input.uv, halfSize, rOuter);
        float covOuter = saturate(0.5 - dOuter / aaWidth(dOuter));
        float cov = covOuter;
        if (thickness < min(halfSize.x, halfSize.y)) {
            float2 halfInner = max(halfSize - float2(thickness, thickness), float2(0.0, 0.0));
            float rInner = max(rOuter - thickness, 0.0);
            float dInner = sdRoundedBox(input.uv, halfInner, rInner);
            float covInner = saturate(0.5 - dInner / aaWidth(dInner));
            cov = saturate(covOuter - covInner);
        }
        if (cov <= 0.0) discard;
        return float4(input.color.rgb, input.color.a * cov);
    }
    if (mode < 3.5) {
        float d = length(input.uv) - input.rectParams.x;
        float cov = saturate(0.5 - d / aaWidth(d));
        if (cov <= 0.0) discard;
        return float4(input.color.rgb, input.color.a * cov);
    }
    if (mode < 4.5) {
        float cov = roundedBoxShadow(input.uv, input.rectParams.xy, input.rectParams.z, input.rectParams.w);
        if (cov <= 0.0) discard;
        return float4(input.color.rgb, input.color.a * cov);
    }

    float2 halfSize = input.rectParams.xy;
    float topW = input.rectParams.z;
    float rightW = input.rectParams.w;
    float botW = input.extraParams.y;
    float leftW = input.extraParams.z;

    float2 qo = abs(input.uv) - halfSize;
    float dOuter = max(qo.x, qo.y);
    float covOuter = saturate(0.5 - dOuter / aaWidth(dOuter));

    float inMinX = -halfSize.x + leftW;
    float inMaxX =  halfSize.x - rightW;
    float inMinY = -halfSize.y + topW;
    float inMaxY =  halfSize.y - botW;

    float cov = covOuter;
    if (inMaxX > inMinX && inMaxY > inMinY) {
        float2 inCenter = 0.5 * float2(inMinX + inMaxX, inMinY + inMaxY);
        float2 inHalf   = 0.5 * float2(inMaxX - inMinX, inMaxY - inMinY);
        float2 qi = abs(input.uv - inCenter) - inHalf;
        float dInner = max(qi.x, qi.y);
        float covInner = saturate(0.5 - dInner / aaWidth(dInner));
        cov = saturate(covOuter - covInner);
    }
    if (cov <= 0.0) discard;
    return float4(input.color.rgb, input.color.a * cov);
}
)hlsl";

		constexpr const char *kCanonicalEffectVertexShaderHlsl = R"hlsl(
cbuffer FrameConstants : register(b0) {
    column_major float4x4 u_Projection;
};

struct VSIn {
    float2 pos       : POSITION;
    float2 uvOrLocal : TEXCOORD0;
    float4 color     : COLOR0;
};

struct PSIn {
    float4 pos   : SV_Position;
    float2 uv    : TEXCOORD0;
    float4 color : COLOR0;
};

PSIn main(VSIn input) {
    PSIn o;
    o.pos = mul(u_Projection, float4(input.pos, 0.0, 1.0));
    o.uv = input.uvOrLocal;
    o.color = input.color;
    return o;
}
)hlsl";

		void makeOrthoTopDownD3D(float w, float h, float out[16])
		{
			const float safeW = (w > 0.0f) ? w : 1.0f;
			const float safeH = (h > 0.0f) ? h : 1.0f;
			std::fill(out, out + 16, 0.0f);
			// Column-major matrix matching HLSL `mul(u_Projection, float4(pos, 0, 1))`
			out[0] = 2.0f / safeW;
			out[5] = -2.0f / safeH;
			out[10] = 1.0f;
			out[12] = -1.0f;
			out[13] = 1.0f;
			out[15] = 1.0f;
		}

		bool mapHlslType(const D3D11_SHADER_TYPE_DESC &td, UniformFieldType &outType, uint32_t &outSize) noexcept
		{
			if (td.Class == D3D_SVC_SCALAR)
			{
				if (td.Type == D3D_SVT_FLOAT)
				{
					outType = UniformFieldType::Float;
					outSize = 4;
					return true;
				}
				if (td.Type == D3D_SVT_INT || td.Type == D3D_SVT_UINT)
				{
					outType = UniformFieldType::Int;
					outSize = 4;
					return true;
				}
			}
			else if (td.Class == D3D_SVC_VECTOR && td.Type == D3D_SVT_FLOAT)
			{
				if (td.Columns == 2)
				{
					outType = UniformFieldType::Vec2;
					outSize = 8;
					return true;
				}
				if (td.Columns == 3)
				{
					outType = UniformFieldType::Vec3;
					outSize = 12;
					return true;
				}
				if (td.Columns == 4)
				{
					outType = UniformFieldType::Vec4;
					outSize = 16;
					return true;
				}
			}
			else if ((td.Class == D3D_SVC_MATRIX_COLUMNS || td.Class == D3D_SVC_MATRIX_ROWS) &&
					 td.Type == D3D_SVT_FLOAT && td.Rows == 4 && td.Columns == 4)
			{
				outType = UniformFieldType::Mat4;
				outSize = 64;
				return true;
			}
			return false;
		}

		ComPtr<ID3DBlob> compileHlsl(std::string_view src, const char *entry, const char *profile)
		{
			ComPtr<ID3DBlob> code;
			ComPtr<ID3DBlob> errors;
			const UINT flags = D3DCOMPILE_ENABLE_STRICTNESS | D3DCOMPILE_OPTIMIZATION_LEVEL3;
			HRESULT hr = D3DCompile(
				src.data(), src.size(),
				nullptr, nullptr, nullptr,
				entry, profile, flags, 0,
				code.put(), errors.put());
			if (FAILED(hr))
			{
				std::string msg = "HLSL compile failed (" + std::string(profile) + "): ";
				if (errors && errors->GetBufferPointer())
					msg.append(static_cast<const char *>(errors->GetBufferPointer()), errors->GetBufferSize());
				logError("D3D11Backend", "", 0, 0, msg);
				return {};
			}
			return code;
		}
	} // namespace

	struct D3D11Backend::Impl
	{
		struct TextureObj
		{
			ComPtr<ID3D11Texture2D> tex;
			ComPtr<ID3D11ShaderResourceView> srv;
			int width{0};
			int height{0};
			bool ownedByTarget{false};
		};

		struct ShaderObj
		{
			ComPtr<ID3D11VertexShader> vs;
			ComPtr<ID3D11PixelShader> ps;
			ComPtr<ID3D11InputLayout> layout;
			uint32_t effectParamsSlot{kInvalidSlot};
		};

		struct TargetObj
		{
			ComPtr<ID3D11Texture2D> resolvedTex;
			ComPtr<ID3D11RenderTargetView> rtv;
			ComPtr<ID3D11ShaderResourceView> srv;
			uint32_t textureHandleId{0};

			ComPtr<ID3D11Texture2D> msaaTex;
			ComPtr<ID3D11RenderTargetView> msaaRtv;

			int width{0};
			int height{0};
		};

		ComPtr<ID3D11Device> device;
		ComPtr<ID3D11DeviceContext> ctx;
		bool ready{false};
		GpuCapabilities caps{};
		int targetSamples{1};

		ComPtr<ID3D11VertexShader> uberVs;
		ComPtr<ID3D11PixelShader> uberPs;
		ComPtr<ID3D11InputLayout> uberLayout;

		ComPtr<ID3D11VertexShader> canonicalEffectVs;
		ComPtr<ID3D11InputLayout> canonicalEffectLayout;

		ComPtr<ID3D11Buffer> vbo;
		ComPtr<ID3D11Buffer> ebo;
		ComPtr<ID3D11Buffer> frameCb;
		ComPtr<ID3D11Buffer> effectCb;
		size_t vboCapacity{0};
		size_t eboCapacity{0};

		ComPtr<ID3D11BlendState> blendAlpha;
		ComPtr<ID3D11BlendState> blendPremul;
		ComPtr<ID3D11BlendState> blendReplace;
		ComPtr<ID3D11RasterizerState> rasterState;
		ComPtr<ID3D11DepthStencilState> depthDisabled;
		ComPtr<ID3D11SamplerState> linearSampler;

		ComPtr<ID3D11Texture2D> whiteTex;
		ComPtr<ID3D11ShaderResourceView> whiteSrv;

		uint32_t nextId{1};
		std::unordered_map<uint32_t, TextureObj> textures;
		std::unordered_map<uint32_t, ShaderObj> shaders;
		std::unordered_map<uint32_t, TargetObj> targets;

		bool ensureVertexBuffer(size_t count)
		{
			if (count <= vboCapacity && vbo)
				return true;
			const size_t newCap = std::max(count, std::max(kInitialVboVertices, vboCapacity * 2u));
			D3D11_BUFFER_DESC bd{};
			bd.ByteWidth = static_cast<UINT>(newCap * sizeof(UberVertex));
			bd.Usage = D3D11_USAGE_DYNAMIC;
			bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
			bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
			ComPtr<ID3D11Buffer> next;
			if (FAILED(device->CreateBuffer(&bd, nullptr, next.put())))
				return false;
			vbo = std::move(next);
			vboCapacity = newCap;
			return true;
		}

		bool ensureIndexBuffer(size_t count)
		{
			if (count <= eboCapacity && ebo)
				return true;
			const size_t newCap = std::max(count, std::max(kInitialEboIndices, eboCapacity * 2u));
			D3D11_BUFFER_DESC bd{};
			bd.ByteWidth = static_cast<UINT>(newCap * sizeof(uint32_t));
			bd.Usage = D3D11_USAGE_DYNAMIC;
			bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
			bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
			ComPtr<ID3D11Buffer> next;
			if (FAILED(device->CreateBuffer(&bd, nullptr, next.put())))
				return false;
			ebo = std::move(next);
			eboCapacity = newCap;
			return true;
		}

		uint32_t reflectPixelShader(const void *bytecode, size_t bytecodeSize, UniformLayout *outLayout)
		{
			uint32_t effectSlot = kInvalidSlot;
			ComPtr<ID3D11ShaderReflection> refl;
			if (FAILED(D3DReflect(bytecode, bytecodeSize, kIID_ID3D11ShaderReflection,
								  reinterpret_cast<void **>(refl.put()))) ||
				!refl)
			{
				return effectSlot;
			}

			D3D11_SHADER_DESC sdesc{};
			if (FAILED(refl->GetDesc(&sdesc)))
				return effectSlot;

			for (UINT i = 0; i < sdesc.BoundResources; ++i)
			{
				D3D11_SHADER_INPUT_BIND_DESC bdesc{};
				if (FAILED(refl->GetResourceBindingDesc(i, &bdesc)) || !bdesc.Name)
					continue;

				if (bdesc.Type == D3D_SIT_CBUFFER && std::strcmp(bdesc.Name, "EffectParams") == 0)
				{
					effectSlot = bdesc.BindPoint;
				}
				else if (bdesc.Type == D3D_SIT_TEXTURE &&
						 bdesc.BindPoint >= 1u &&
						 bdesc.BindPoint <= kMaxExtraEffectTextures)
				{
					if (outLayout)
					{
						outLayout->extraTextures.push_back(TextureSlotDesc{
							std::string(bdesc.Name),
							static_cast<uint32_t>(bdesc.BindPoint - 1u)});
					}
				}
			}

			if (effectSlot != kInvalidSlot && outLayout)
			{
				ID3D11ShaderReflectionConstantBuffer *cb = refl->GetConstantBufferByName("EffectParams");
				D3D11_SHADER_BUFFER_DESC cbDesc{};
				if (cb && SUCCEEDED(cb->GetDesc(&cbDesc)))
				{
					outLayout->blockSize = cbDesc.Size;
					for (UINT vi = 0; vi < cbDesc.Variables; ++vi)
					{
						ID3D11ShaderReflectionVariable *var = cb->GetVariableByIndex(vi);
						D3D11_SHADER_VARIABLE_DESC vdesc{};
						if (!var || FAILED(var->GetDesc(&vdesc)) || !vdesc.Name)
							continue;
						ID3D11ShaderReflectionType *vtype = var->GetType();
						D3D11_SHADER_TYPE_DESC tdesc{};
						if (!vtype || FAILED(vtype->GetDesc(&tdesc)))
							continue;
						UniformFieldType ftype{};
						uint32_t fsize = 0;
						if (!mapHlslType(tdesc, ftype, fsize))
							continue;
						outLayout->fields.push_back(UniformFieldDesc{
							std::string(vdesc.Name),
							vdesc.StartOffset,
							fsize,
							ftype});
					}
				}
			}

			return effectSlot;
		}
	};

	D3D11Backend::D3D11Backend(ID3D11Device *device,
							   ID3D11DeviceContext *context,
							   int msaaSamples)
		: impl_(std::make_unique<Impl>())
	{
		if (!device || !context)
			return;

		device->AddRef();
		context->AddRef();
		impl_->device.reset(device);
		impl_->ctx.reset(context);

		// Determine highest supported MSAA sample count up to requested msaaSamples
		if (msaaSamples >= 2)
		{
			for (int s = std::min(msaaSamples, 4); s >= 2; s /= 2)
			{
				UINT quality = 0;
				if (SUCCEEDED(device->CheckMultisampleQualityLevels(
						DXGI_FORMAT_R8G8B8A8_UNORM, static_cast<UINT>(s), &quality)) &&
					quality > 0)
				{
					impl_->targetSamples = s;
					break;
				}
			}
		}

		// 1. Compile Uber-Shader and canonical effect Vertex Shader
		ComPtr<ID3DBlob> uberVsBlob = compileHlsl(kUberVertexShaderHlsl, "main", "vs_5_0");
		ComPtr<ID3DBlob> uberPsBlob = compileHlsl(kUberPixelShaderHlsl, "main", "ps_5_0");
		ComPtr<ID3DBlob> effVsBlob = compileHlsl(kCanonicalEffectVertexShaderHlsl, "main", "vs_5_0");
		if (!uberVsBlob || !uberPsBlob || !effVsBlob)
			return;

		if (FAILED(device->CreateVertexShader(uberVsBlob->GetBufferPointer(), uberVsBlob->GetBufferSize(),
											  nullptr, impl_->uberVs.put())) ||
			FAILED(device->CreatePixelShader(uberPsBlob->GetBufferPointer(), uberPsBlob->GetBufferSize(),
											 nullptr, impl_->uberPs.put())) ||
			FAILED(device->CreateVertexShader(effVsBlob->GetBufferPointer(), effVsBlob->GetBufferSize(),
											  nullptr, impl_->canonicalEffectVs.put())))
		{
			logError("D3D11Backend", "", 0, 0, "Failed to create built-in D3D11 shaders");
			return;
		}

		const D3D11_INPUT_ELEMENT_DESC uberElems[5] = {
			{"POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, offsetof(UberVertex, pos), D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, offsetof(UberVertex, uvOrLocal), D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, offsetof(UberVertex, color), D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"TEXCOORD", 1, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, offsetof(UberVertex, rectParams), D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"TEXCOORD", 2, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, offsetof(UberVertex, extraParams), D3D11_INPUT_PER_VERTEX_DATA, 0},
		};
		if (FAILED(device->CreateInputLayout(uberElems, 5,
											 uberVsBlob->GetBufferPointer(), uberVsBlob->GetBufferSize(),
											 impl_->uberLayout.put())) ||
			FAILED(device->CreateInputLayout(uberElems, 3,
											 effVsBlob->GetBufferPointer(), effVsBlob->GetBufferSize(),
											 impl_->canonicalEffectLayout.put())))
		{
			logError("D3D11Backend", "", 0, 0, "Failed to create D3D11 input layouts");
			return;
		}

		// 2. Dynamic geometry and constant buffers
		if (!impl_->ensureVertexBuffer(kInitialVboVertices) ||
			!impl_->ensureIndexBuffer(kInitialEboIndices))
		{
			logError("D3D11Backend", "", 0, 0, "Failed to create D3D11 vertex/index buffers");
			return;
		}

		{
			D3D11_BUFFER_DESC cbDesc{};
			cbDesc.ByteWidth = 64;
			cbDesc.Usage = D3D11_USAGE_DYNAMIC;
			cbDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
			cbDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
			if (FAILED(device->CreateBuffer(&cbDesc, nullptr, impl_->frameCb.put())))
				return;

			cbDesc.ByteWidth = kMaxEffectCbufferBytes;
			if (FAILED(device->CreateBuffer(&cbDesc, nullptr, impl_->effectCb.put())))
				return;
		}

		// 3. Pipeline states (3 BlendModes, Rasterizer with scissor+MSAA, Depth disabled, Linear Clamp Sampler)
		{
			D3D11_BLEND_DESC bd{};
			auto &rt = bd.RenderTarget[0];
			rt.RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

			rt.BlendEnable = TRUE;
			rt.SrcBlend = D3D11_BLEND_SRC_ALPHA;
			rt.DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
			rt.BlendOp = D3D11_BLEND_OP_ADD;
			rt.SrcBlendAlpha = D3D11_BLEND_ONE;
			rt.DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
			rt.BlendOpAlpha = D3D11_BLEND_OP_ADD;
			if (FAILED(device->CreateBlendState(&bd, impl_->blendAlpha.put())))
				return;

			rt.SrcBlend = D3D11_BLEND_ONE;
			if (FAILED(device->CreateBlendState(&bd, impl_->blendPremul.put())))
				return;

			rt.BlendEnable = FALSE;
			if (FAILED(device->CreateBlendState(&bd, impl_->blendReplace.put())))
				return;
		}

		{
			D3D11_RASTERIZER_DESC rd{};
			rd.FillMode = D3D11_FILL_SOLID;
			rd.CullMode = D3D11_CULL_NONE;
			rd.ScissorEnable = TRUE;
			rd.DepthClipEnable = TRUE;
			rd.MultisampleEnable = TRUE;
			if (FAILED(device->CreateRasterizerState(&rd, impl_->rasterState.put())))
				return;
		}

		{
			D3D11_DEPTH_STENCIL_DESC dsd{};
			dsd.DepthEnable = FALSE;
			dsd.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
			dsd.StencilEnable = FALSE;
			if (FAILED(device->CreateDepthStencilState(&dsd, impl_->depthDisabled.put())))
				return;
		}

		{
			D3D11_SAMPLER_DESC sd{};
			sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
			sd.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
			sd.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
			sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
			sd.ComparisonFunc = D3D11_COMPARISON_NEVER;
			sd.MaxLOD = D3D11_FLOAT32_MAX;
			if (FAILED(device->CreateSamplerState(&sd, impl_->linearSampler.put())))
				return;
		}

		// 4. 1x1 white fallback texture
		{
			const uint32_t whitePixel = 0xFFFFFFFFu;
			D3D11_TEXTURE2D_DESC td{};
			td.Width = 1;
			td.Height = 1;
			td.MipLevels = 1;
			td.ArraySize = 1;
			td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
			td.SampleDesc.Count = 1;
			td.Usage = D3D11_USAGE_IMMUTABLE;
			td.BindFlags = D3D11_BIND_SHADER_RESOURCE;

			D3D11_SUBRESOURCE_DATA initData{};
			initData.pSysMem = &whitePixel;
			initData.SysMemPitch = 4;

			if (FAILED(device->CreateTexture2D(&td, &initData, impl_->whiteTex.put())) ||
				FAILED(device->CreateShaderResourceView(impl_->whiteTex.get(), nullptr, impl_->whiteSrv.put())))
				return;
		}

		impl_->caps.shaderLanguage = ShaderLanguage::HLSL;
		impl_->caps.supportsEffects = true;
		impl_->caps.supportsNestedTargets = true;
		impl_->caps.supportsTargetSubRect = true;
		impl_->caps.supportsNativeReflection = true;
		impl_->caps.supportsGpuSdf = true;
		impl_->caps.maxTextureSize = D3D11_REQ_TEXTURE2D_U_OR_V_DIMENSION;
		impl_->caps.maxUniformBlockSize = kMaxEffectCbufferBytes;
		impl_->caps.uniformAlignment = 256;
		impl_->ready = true;
	}

	D3D11Backend::~D3D11Backend() = default;

	bool D3D11Backend::isReady() const noexcept
	{
		return impl_ && impl_->ready;
	}

	GpuCapabilities D3D11Backend::capabilities() const
	{
		return impl_ ? impl_->caps : GpuCapabilities{};
	}

	TextureHandle D3D11Backend::createTexture(int w, int h, const uint8_t *rgbaPixels)
	{
		if (!isReady() || w <= 0 || h <= 0)
			return {};

		std::vector<uint8_t> zeros;
		const uint8_t *data = rgbaPixels;
		if (!data)
		{
			zeros.assign(static_cast<size_t>(w) * static_cast<size_t>(h) * 4u, 0u);
			data = zeros.data();
		}

		D3D11_TEXTURE2D_DESC td{};
		td.Width = static_cast<UINT>(w);
		td.Height = static_cast<UINT>(h);
		td.MipLevels = 1;
		td.ArraySize = 1;
		td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		td.SampleDesc.Count = 1;
		td.Usage = D3D11_USAGE_DEFAULT;
		td.BindFlags = D3D11_BIND_SHADER_RESOURCE;

		D3D11_SUBRESOURCE_DATA initData{};
		initData.pSysMem = data;
		initData.SysMemPitch = static_cast<UINT>(w * 4);

		Impl::TextureObj obj{};
		obj.width = w;
		obj.height = h;
		if (FAILED(impl_->device->CreateTexture2D(&td, &initData, obj.tex.put())) ||
			FAILED(impl_->device->CreateShaderResourceView(obj.tex.get(), nullptr, obj.srv.put())))
		{
			logError("D3D11Backend", "", 0, 0, "Failed to create D3D11 2D texture");
			return {};
		}

		const uint32_t id = impl_->nextId++;
		impl_->textures.emplace(id, std::move(obj));
		return {id, w, h};
	}

	void D3D11Backend::destroyTexture(TextureHandle t)
	{
		if (!isReady())
			return;
		impl_->textures.erase(t.id);
	}

	TargetHandle D3D11Backend::createTarget(int w, int h)
	{
		if (!isReady() || w <= 0 || h <= 0)
			return {};

		D3D11_TEXTURE2D_DESC td{};
		td.Width = static_cast<UINT>(w);
		td.Height = static_cast<UINT>(h);
		td.MipLevels = 1;
		td.ArraySize = 1;
		td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		td.SampleDesc.Count = 1;
		td.Usage = D3D11_USAGE_DEFAULT;
		td.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;

		Impl::TargetObj obj{};
		obj.width = w;
		obj.height = h;
		if (FAILED(impl_->device->CreateTexture2D(&td, nullptr, obj.resolvedTex.put())) ||
			FAILED(impl_->device->CreateRenderTargetView(obj.resolvedTex.get(), nullptr, obj.rtv.put())) ||
			FAILED(impl_->device->CreateShaderResourceView(obj.resolvedTex.get(), nullptr, obj.srv.put())))
		{
			logError("D3D11Backend", "", 0, 0, "Failed to create off-screen D3D11 render target");
			return {};
		}

		if (impl_->targetSamples >= 2)
		{
			D3D11_TEXTURE2D_DESC msDesc = td;
			msDesc.SampleDesc.Count = static_cast<UINT>(impl_->targetSamples);
			msDesc.BindFlags = D3D11_BIND_RENDER_TARGET;
			if (SUCCEEDED(impl_->device->CreateTexture2D(&msDesc, nullptr, obj.msaaTex.put())))
			{
				if (FAILED(impl_->device->CreateRenderTargetView(obj.msaaTex.get(), nullptr, obj.msaaRtv.put())))
				{
					obj.msaaTex.reset();
					obj.msaaRtv.reset();
				}
			}
		}

		const uint32_t targetId = impl_->nextId++;
		const uint32_t texId = impl_->nextId++;
		obj.textureHandleId = texId;

		Impl::TextureObj texRef{};
		obj.resolvedTex->AddRef();
		obj.srv->AddRef();
		texRef.tex.reset(obj.resolvedTex.get());
		texRef.srv.reset(obj.srv.get());
		texRef.width = w;
		texRef.height = h;
		texRef.ownedByTarget = true;

		impl_->textures.emplace(texId, std::move(texRef));
		impl_->targets.emplace(targetId, std::move(obj));
		return {targetId, w, h};
	}

	void D3D11Backend::destroyTarget(TargetHandle t)
	{
		if (!isReady())
			return;
		if (auto it = impl_->targets.find(t.id); it != impl_->targets.end())
		{
			impl_->textures.erase(it->second.textureHandleId);
			impl_->targets.erase(it);
		}
	}

	TextureHandle D3D11Backend::targetTexture(TargetHandle t) const
	{
		if (!impl_)
			return {};
		if (auto it = impl_->targets.find(t.id); it != impl_->targets.end())
			return {it->second.textureHandleId, it->second.width, it->second.height};
		return {};
	}

	EffectHandle D3D11Backend::createEffect(const EffectDesc &desc,
											UniformLayout *outReflectedLayout)
	{
		if (!isReady() || !desc.valid())
			return {};

		const std::string entry = desc.entryPoint.empty() ? std::string("main") : std::string(desc.entryPoint);

		ComPtr<ID3DBlob> psBlob;
		const void *psBytes = nullptr;
		size_t psSize = 0;

		if (desc.isBinary())
		{
			psBytes = desc.fragmentBytecode.data();
			psSize = desc.fragmentBytecode.size();
		}
		else
		{
			psBlob = compileHlsl(desc.fragmentSource, entry.c_str(), "ps_5_0");
			if (!psBlob)
				return {};
			psBytes = psBlob->GetBufferPointer();
			psSize = psBlob->GetBufferSize();
		}

		Impl::ShaderObj sh{};
		if (FAILED(impl_->device->CreatePixelShader(psBytes, psSize, nullptr, sh.ps.put())))
		{
			logError("D3D11Backend", "", 0, 0, "CreatePixelShader failed");
			return {};
		}

		if (!desc.vertexBytecode.empty() || !desc.vertexSource.empty())
		{
			ComPtr<ID3DBlob> vsBlob;
			const void *vsBytes = nullptr;
			size_t vsSize = 0;
			if (!desc.vertexBytecode.empty())
			{
				vsBytes = desc.vertexBytecode.data();
				vsSize = desc.vertexBytecode.size();
			}
			else
			{
				vsBlob = compileHlsl(desc.vertexSource, entry.c_str(), "vs_5_0");
				if (!vsBlob)
					return {};
				vsBytes = vsBlob->GetBufferPointer();
				vsSize = vsBlob->GetBufferSize();
			}

			const D3D11_INPUT_ELEMENT_DESC effElems[3] = {
				{"POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, offsetof(UberVertex, pos), D3D11_INPUT_PER_VERTEX_DATA, 0},
				{"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, offsetof(UberVertex, uvOrLocal), D3D11_INPUT_PER_VERTEX_DATA, 0},
				{"COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, offsetof(UberVertex, color), D3D11_INPUT_PER_VERTEX_DATA, 0},
			};
			if (FAILED(impl_->device->CreateVertexShader(vsBytes, vsSize, nullptr, sh.vs.put())) ||
				FAILED(impl_->device->CreateInputLayout(effElems, 3, vsBytes, vsSize, sh.layout.put())))
			{
				logError("D3D11Backend", "", 0, 0, "Custom vertex shader creation failed");
				return {};
			}
		}
		else
		{
			impl_->canonicalEffectVs->AddRef();
			impl_->canonicalEffectLayout->AddRef();
			sh.vs.reset(impl_->canonicalEffectVs.get());
			sh.layout.reset(impl_->canonicalEffectLayout.get());
		}

		sh.effectParamsSlot = impl_->reflectPixelShader(psBytes, psSize, outReflectedLayout);

		const uint32_t id = impl_->nextId++;
		impl_->shaders.emplace(id, std::move(sh));
		return {id};
	}

	void D3D11Backend::destroyEffect(EffectHandle e)
	{
		if (!isReady())
			return;
		impl_->shaders.erase(e.id);
	}

	void D3D11Backend::submit(const RenderFrameData &frame, void *nativeFrameContext)
	{
		if (!isReady() || frame.empty())
			return;

		ID3D11DeviceContext *ctx = impl_->ctx.get();
		ID3D11RenderTargetView *mainRtv = static_cast<ID3D11RenderTargetView *>(nativeFrameContext);

		// 1. Execute all dynamic texture sub-rect uploads before opening any render pass
		for (const TextureUploadCmd &u : frame.uploads)
		{
			auto it = impl_->textures.find(u.texture.id);
			if (it == impl_->textures.end() || !it->second.tex)
				continue;

			const int rx = static_cast<int>(u.region.x);
			const int ry = static_cast<int>(u.region.y);
			const int rw = static_cast<int>(u.region.width);
			const int rh = static_cast<int>(u.region.height);
			if (rx < 0 || ry < 0 || rw <= 0 || rh <= 0 ||
				rx + rw > it->second.width || ry + rh > it->second.height ||
				static_cast<size_t>(u.dataOffset) + u.dataSize > frame.uploadPixels.size())
				continue;

			D3D11_BOX box{};
			box.left = static_cast<UINT>(rx);
			box.top = static_cast<UINT>(ry);
			box.front = 0;
			box.right = static_cast<UINT>(rx + rw);
			box.bottom = static_cast<UINT>(ry + rh);
			box.back = 1;

			ctx->UpdateSubresource(
				it->second.tex.get(), 0, &box,
				frame.uploadPixels.data() + u.dataOffset,
				static_cast<UINT>(rw * 4), 0);
		}

		if (frame.passes.empty())
			return;

		// 2. Upload per-frame vertex & index buffers once
		if (!frame.vertices.empty())
		{
			if (!impl_->ensureVertexBuffer(frame.vertices.size()))
				return;
			D3D11_MAPPED_SUBRESOURCE mapped{};
			if (SUCCEEDED(ctx->Map(impl_->vbo.get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
			{
				std::memcpy(mapped.pData, frame.vertices.data(), frame.vertices.size() * sizeof(UberVertex));
				ctx->Unmap(impl_->vbo.get(), 0);
			}
		}

		if (!frame.indices.empty())
		{
			if (!impl_->ensureIndexBuffer(frame.indices.size()))
				return;
			D3D11_MAPPED_SUBRESOURCE mapped{};
			if (SUCCEEDED(ctx->Map(impl_->ebo.get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
			{
				std::memcpy(mapped.pData, frame.indices.data(), frame.indices.size() * sizeof(uint32_t));
				ctx->Unmap(impl_->ebo.get(), 0);
			}
		}

		// 3. Bind common pipeline state
		const UINT stride = sizeof(UberVertex);
		const UINT offset = 0;
		ID3D11Buffer *vb = impl_->vbo.get();
		ctx->IASetVertexBuffers(0, 1, &vb, &stride, &offset);
		ctx->IASetIndexBuffer(impl_->ebo.get(), DXGI_FORMAT_R32_UINT, 0);
		ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		ctx->RSSetState(impl_->rasterState.get());
		ctx->OMSetDepthStencilState(impl_->depthDisabled.get(), 0);

		ID3D11Buffer *fcb = impl_->frameCb.get();
		ctx->VSSetConstantBuffers(0, 1, &fcb);

		ID3D11SamplerState *samplers[1 + kMaxExtraEffectTextures];
		for (auto &s : samplers)
			s = impl_->linearSampler.get();
		ctx->PSSetSamplers(0, static_cast<UINT>(1 + kMaxExtraEffectTextures), samplers);

		const float blendFactor[4] = {0.0f, 0.0f, 0.0f, 0.0f};
		ctx->OMSetBlendState(impl_->blendAlpha.get(), blendFactor, 0xFFFFFFFFu);

		BlendMode curBlend = BlendMode::Alpha;
		ID3D11VertexShader *curVs = nullptr;
		ID3D11PixelShader *curPs = nullptr;
		ID3D11InputLayout *curLayout = nullptr;
		std::array<ID3D11ShaderResourceView *, 1 + kMaxExtraEffectTextures> curSrvs{};
		D3D11_RECT curScissor{-1, -1, -1, -1};
		uint32_t lastUniOff = 0xFFFFFFFFu;
		uint32_t lastUniSize = 0;
		uint32_t boundEffectCbSlot = kInvalidSlot;

		auto resolveSrv = [&](TextureHandle h) -> ID3D11ShaderResourceView *
		{
			if (!h.valid())
				return impl_->whiteSrv.get();
			if (auto it = impl_->textures.find(h.id); it != impl_->textures.end() && it->second.srv)
				return it->second.srv.get();
			return impl_->whiteSrv.get();
		};

		auto applyBlend = [&](BlendMode mode)
		{
			if (curBlend == mode)
				return;
			curBlend = mode;
			ID3D11BlendState *bs = impl_->blendAlpha.get();
			if (mode == BlendMode::Premultiplied)
				bs = impl_->blendPremul.get();
			else if (mode == BlendMode::Replace)
				bs = impl_->blendReplace.get();
			ctx->OMSetBlendState(bs, blendFactor, 0xFFFFFFFFu);
		};

		// 4. Execute render passes in topological order
		for (const RenderPassCmd &pass : frame.passes)
		{
			const Impl::TargetObj *targetObj = nullptr;
			ID3D11RenderTargetView *rtv = nullptr;
			if (pass.target.valid())
			{
				auto it = impl_->targets.find(pass.target.id);
				if (it == impl_->targets.end())
					continue;
				targetObj = &it->second;
				rtv = targetObj->msaaRtv ? targetObj->msaaRtv.get() : targetObj->rtv.get();
			}
			else
			{
				rtv = mainRtv;
			}

			if (!rtv)
				continue;

			// Unbind SRVs before binding an RTV so D3D11 never sees simultaneous read+write on a target
			ID3D11ShaderResourceView *nullSrvs[1 + kMaxExtraEffectTextures]{};
			ctx->PSSetShaderResources(0, static_cast<UINT>(1 + kMaxExtraEffectTextures), nullSrvs);
			curSrvs.fill(nullptr);

			ctx->OMSetRenderTargets(1, &rtv, nullptr);

			D3D11_VIEWPORT vp{};
			vp.TopLeftX = 0.0f;
			vp.TopLeftY = 0.0f;
			vp.Width = static_cast<float>(std::max(1, pass.viewportW));
			vp.Height = static_cast<float>(std::max(1, pass.viewportH));
			vp.MinDepth = 0.0f;
			vp.MaxDepth = 1.0f;
			ctx->RSSetViewports(1, &vp);

			float projection[16]{};
			makeOrthoTopDownD3D(pass.projectionW, pass.projectionH, projection);
			{
				D3D11_MAPPED_SUBRESOURCE mapped{};
				if (SUCCEEDED(ctx->Map(impl_->frameCb.get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
				{
					std::memcpy(mapped.pData, projection, sizeof(projection));
					ctx->Unmap(impl_->frameCb.get(), 0);
				}
			}

			if (pass.clear)
			{
				const float cc[4] = {
					pass.clearColor.r / 255.0f,
					pass.clearColor.g / 255.0f,
					pass.clearColor.b / 255.0f,
					pass.clearColor.a / 255.0f};
				ctx->ClearRenderTargetView(rtv, cc);
			}

			const uint32_t endDraw = pass.firstDraw + pass.drawCount;
			for (uint32_t di = pass.firstDraw; di < endDraw && di < frame.draws.size(); ++di)
			{
				const DrawCmd &d = frame.draws[di];
				if (d.indexCount == 0)
					continue;

				applyBlend(d.blendMode);

				D3D11_RECT sr{};
				if (d.scissorEnabled)
				{
					const int sx = static_cast<int>(d.scissorPx.x);
					const int sy = static_cast<int>(d.scissorPx.y);
					const int sw = static_cast<int>(d.scissorPx.width);
					const int sh = static_cast<int>(d.scissorPx.height);
					if (sw <= 0 || sh <= 0)
					{
						sr = {0, 0, 0, 0};
					}
					else
					{
						sr.left = std::max(0, sx);
						sr.top = std::max(0, sy);
						sr.right = std::max<LONG>(sr.left, sx + sw);
						sr.bottom = std::max<LONG>(sr.top, sy + sh);
					}
				}
				else
				{
					sr = {0, 0, static_cast<LONG>(pass.viewportW), static_cast<LONG>(pass.viewportH)};
				}
				if (sr.left != curScissor.left || sr.top != curScissor.top ||
					sr.right != curScissor.right || sr.bottom != curScissor.bottom)
				{
					ctx->RSSetScissorRects(1, &sr);
					curScissor = sr;
				}

				ID3D11VertexShader *wantVs = impl_->uberVs.get();
				ID3D11PixelShader *wantPs = impl_->uberPs.get();
				ID3D11InputLayout *wantLayout = impl_->uberLayout.get();
				uint32_t wantCbSlot = kInvalidSlot;

				if (d.effect.valid())
				{
					if (auto sit = impl_->shaders.find(d.effect.id); sit != impl_->shaders.end())
					{
						wantVs = sit->second.vs.get();
						wantPs = sit->second.ps.get();
						wantLayout = sit->second.layout.get();
						wantCbSlot = sit->second.effectParamsSlot;
					}
				}

				if (wantLayout != curLayout)
				{
					ctx->IASetInputLayout(wantLayout);
					curLayout = wantLayout;
				}
				if (wantVs != curVs)
				{
					ctx->VSSetShader(wantVs, nullptr, 0);
					curVs = wantVs;
				}
				if (wantPs != curPs)
				{
					ctx->PSSetShader(wantPs, nullptr, 0);
					curPs = wantPs;
				}

				ID3D11ShaderResourceView *srv0 = resolveSrv(d.texture);
				if (srv0 != curSrvs[0])
				{
					ctx->PSSetShaderResources(0, 1, &srv0);
					curSrvs[0] = srv0;
				}
				for (size_t s = 0; s < kMaxExtraEffectTextures; ++s)
				{
					if (d.extraTextures[s].valid())
					{
						ID3D11ShaderResourceView *exSrv = resolveSrv(d.extraTextures[s]);
						if (exSrv != curSrvs[1 + s])
						{
							ctx->PSSetShaderResources(static_cast<UINT>(1 + s), 1, &exSrv);
							curSrvs[1 + s] = exSrv;
						}
					}
				}

				if (d.effect.valid() && d.uniformSize > 0 && wantCbSlot != kInvalidSlot &&
					static_cast<size_t>(d.uniformOffset) + d.uniformSize <= frame.uniformData.size())
				{
					if (d.uniformOffset != lastUniOff || d.uniformSize != lastUniSize)
					{
						D3D11_MAPPED_SUBRESOURCE mapped{};
						if (SUCCEEDED(ctx->Map(impl_->effectCb.get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
						{
							const size_t copyBytes = std::min<size_t>(d.uniformSize, kMaxEffectCbufferBytes);
							std::memcpy(mapped.pData, frame.uniformData.data() + d.uniformOffset, copyBytes);
							ctx->Unmap(impl_->effectCb.get(), 0);
						}
						lastUniOff = d.uniformOffset;
						lastUniSize = d.uniformSize;
					}
					if (boundEffectCbSlot != wantCbSlot)
					{
						ID3D11Buffer *ecb = impl_->effectCb.get();
						ctx->PSSetConstantBuffers(wantCbSlot, 1, &ecb);
						boundEffectCbSlot = wantCbSlot;
					}
				}

				ctx->DrawIndexed(d.indexCount, d.firstIndex, 0);
			}

			// Resolve MSAA off-screen render target into sampleable texture before downstream passes read it
			if (targetObj && targetObj->msaaTex)
			{
				ID3D11RenderTargetView *nullRtv = nullptr;
				ctx->OMSetRenderTargets(1, &nullRtv, nullptr);
				ctx->ResolveSubresource(
					targetObj->resolvedTex.get(), 0,
					targetObj->msaaTex.get(), 0,
					DXGI_FORMAT_R8G8B8A8_UNORM);
			}
		}

		// 5. Leave clean state (unbind SRVs and restore main RTV)
		ID3D11ShaderResourceView *nullSrvs[1 + kMaxExtraEffectTextures]{};
		ctx->PSSetShaderResources(0, static_cast<UINT>(1 + kMaxExtraEffectTextures), nullSrvs);
		if (mainRtv)
			ctx->OMSetRenderTargets(1, &mainRtv, nullptr);
	}
} // namespace ZenitUI