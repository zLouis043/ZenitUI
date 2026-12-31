#pragma once
// Generated from backends/renderers/shaders/uber.slang by tools/compile_shaders.cmake - do not edit manually.

namespace ZenitUI::D3D12Shaders
{
	inline constexpr const char *kUberVsHlsl = R"HLSL(
#pragma pack_matrix(column_major)
#ifdef SLANG_HLSL_ENABLE_NVAPI
#include "nvHLSLExtns.h"
#endif

#ifndef __DXC_VERSION_MAJOR
// warning X3557: loop doesn't seem to do anything, forcing loop to unroll
#pragma warning(disable : 3557)
#endif

struct SLANG_ParameterGroup_FrameConstants_0
{
    float4x4 u_Projection;
};

cbuffer FrameConstants : register(b0)
{
    SLANG_ParameterGroup_FrameConstants_0 FrameConstants;
}
float4 zenitProject_0(float2 pos_0)
{
    return mul(FrameConstants.u_Projection, float4(pos_0, 0.0f, 1.0f));
}

struct UberVaryings_0
{
    float4 pos_1 : SV_Position;
    float2 v_UV_0 : TEXCOORD0;
    float4 v_Color_0 : COLOR0;
    float4 v_RectParams_0 : TEXCOORD1;
    float4 v_ExtraParams_0 : TEXCOORD2;
};

struct UberVSIn_0
{
    float2 a_Pos_0 : POSITION;
    float2 a_UVOrLocal_0 : TEXCOORD0;
    float4 a_Color_0 : COLOR0;
    float4 a_RectParams_0 : TEXCOORD1;
    float4 a_ExtraParams_0 : TEXCOORD2;
};

UberVaryings_0 main(UberVSIn_0 input_0)
{
    UberVaryings_0 o_0;
    o_0.pos_1 = zenitProject_0(input_0.a_Pos_0);
    o_0.v_UV_0 = input_0.a_UVOrLocal_0;
    o_0.v_Color_0 = input_0.a_Color_0;
    o_0.v_RectParams_0 = input_0.a_RectParams_0;
    o_0.v_ExtraParams_0 = input_0.a_ExtraParams_0;
    return o_0;
}

)HLSL";

	inline constexpr const char *kUberPsHlsl = R"HLSL(
#pragma pack_matrix(column_major)
#ifdef SLANG_HLSL_ENABLE_NVAPI
#include "nvHLSLExtns.h"
#endif

#ifndef __DXC_VERSION_MAJOR
// warning X3557: loop doesn't seem to do anything, forcing loop to unroll
#pragma warning(disable : 3557)
#endif

Texture2D<float4 > u_Texture : register(t0);

SamplerState u_Sampler : register(s0);

float4 zenitSampleTex_0(float2 uv_0)
{
    return u_Texture.Sample(u_Sampler, uv_0);
}

float sdRoundedBox4_0(float2 p_0, float2 b_0, float4 radii_0)
{
    float2 rPair_0;
    if((p_0.x) > 0.0f)
    {
        rPair_0 = radii_0.yz;
    }
    else
    {
        rPair_0 = radii_0.xw;
    }
    float r_0;
    if((p_0.y) > 0.0f)
    {
        r_0 = rPair_0.y;
    }
    else
    {
        r_0 = rPair_0.x;
    }
    float2 q_0 = abs(p_0) - b_0 + float2(r_0, r_0);
    return min(max(q_0.x, q_0.y), 0.0f) + length(max(q_0, float2(0.0f, 0.0f))) - r_0;
}

float4 erfApprox_0(float4 xIn_0)
{
    float4 _S1 = float4(sign(xIn_0));
    float4 a_0 = abs(xIn_0);
    float4 x_0 = 1.0f + (0.27839300036430359f + (0.23038899898529053f + 0.07810799777507782f * (a_0 * a_0)) * a_0) * a_0;
    float4 x_1 = x_0 * x_0;
    return _S1 - _S1 / (x_1 * x_1);
}

float roundedBoxShadowX_0(float x_2, float y_0, float sigma_0, float4 radii_1, float2 halfSize_0)
{
    float2 c_0;
    if(y_0 > 0.0f)
    {
        c_0 = radii_1.wz;
    }
    else
    {
        c_0 = radii_1.xy;
    }
    float ay_0 = abs(y_0);
    float _S2 = halfSize_0.y;
    float _S3 = c_0.x;
    float _S4 = min(_S2 - _S3 - ay_0, 0.0f);
    float _S5 = c_0.y;
    float _S6 = min(_S2 - _S5 - ay_0, 0.0f);
    float _S7 = halfSize_0.x;
    float2 integral_0 = 0.5f + 0.5f * erfApprox_0(float4(x_2 + (_S7 - _S3 + sqrt(max(0.0f, _S3 * _S3 - _S4 * _S4))), x_2 - (_S7 - _S5 + sqrt(max(0.0f, _S5 * _S5 - _S6 * _S6))), 0.0f, 0.0f) * (0.70710676908493042f / sigma_0)).xy;
    return integral_0.x - integral_0.y;
}

float roundedBoxShadow_0(float2 p_1, float2 halfSize_1, float4 radii_2, float sigma_1, float pxWidth_0)
{
    float _S8 = halfSize_1.y;
    float _S9 = min(halfSize_1.x, _S8);
    float4 clamped_0 = min(radii_2, float4(_S9, _S9, _S9, _S9));
    if(sigma_1 < 0.25f)
    {
        return clamp(0.5f - sdRoundedBox4_0(p_1, halfSize_1, clamped_0) / pxWidth_0, 0.0f, 1.0f);
    }
    float _S10 = p_1.y;
    float low_0 = _S10 - _S8;
    float high_0 = _S10 + _S8;
    float start_0 = clamp(-3.0f * sigma_1, low_0, high_0);
    float stepY_0 = (clamp(3.0f * sigma_1, low_0, high_0) - start_0) * 0.25f;
    float _S11 = start_0 + stepY_0 * 0.5f;
    float _S12 = 1.0f / (2.0f * sigma_1 * sigma_1);
    float _S13 = stepY_0 / (2.50662827491760254f * sigma_1);
    int i_0 = int(0);
    float y_1 = _S11;
    float value_0 = 0.0f;
    [unroll]
    for(;;)
    {
        if(i_0 < int(4))
        {
        }
        else
        {
            break;
        }
        float value_1 = value_0 + roundedBoxShadowX_0(p_1.x, _S10 - y_1, sigma_1, clamped_0, halfSize_1) * exp(- (y_1 * y_1) * _S12) * _S13;
        float y_2 = y_1 + stepY_0;
        i_0 = i_0 + int(1);
        y_1 = y_2;
        value_0 = value_1;
    }
    return clamp(value_0, 0.0f, 1.0f);
}

struct UberVaryings_0
{
    float4 pos_0 : SV_Position;
    float2 v_UV_0 : TEXCOORD0;
    float4 v_Color_0 : COLOR0;
    float4 v_RectParams_0 : TEXCOORD1;
    float4 v_ExtraParams_0 : TEXCOORD2;
};

float4 main(UberVaryings_0 input_0) : SV_TARGET
{
    float4 texColor_0 = zenitSampleTex_0(input_0.v_UV_0);
    float _S14 = max(0.5f * (length(ddx(input_0.v_UV_0)) + length(ddy(input_0.v_UV_0))), 0.00009999999747379f);
    float mode_0 = input_0.v_ExtraParams_0.x;
    bool _S15;
    if(mode_0 < 0.5f)
    {
        float4 res_0 = texColor_0 * input_0.v_Color_0;
        float4 res_1;
        if((input_0.v_ExtraParams_0.y) > 0.5f)
        {
            float cov_0 = texColor_0.w;
            if(cov_0 <= 0.0f)
            {
                discard;
            }
            if(cov_0 < 0.99900001287460327f)
            {
                _S15 = (res_0.w) > 0.00000999999974738f;
            }
            else
            {
                _S15 = false;
            }
            if(_S15)
            {
                res_1 = res_0 * (lerp(1.0f - pow(1.0f - cov_0, 0.60606062412261963f), pow(cov_0, 0.60606062412261963f), dot(clamp(res_0.xyz / res_0.w, float3(0.0f, 0.0f, 0.0f), float3(1.0f, 1.0f, 1.0f)), float3(0.2125999927520752f, 0.71520000696182251f, 0.07220000028610229f))) / cov_0);
            }
            else
            {
                res_1 = res_0;
            }
        }
        else
        {
            res_1 = res_0;
        }
        return res_1;
    }
    float cov_1;
    if(mode_0 > 6.5f)
    {
        float cov_2 = texColor_0.w;
        if(cov_2 <= 0.0f)
        {
            discard;
        }
        if(cov_2 < 1.0f)
        {
            cov_1 = lerp(1.0f - pow(1.0f - cov_2, 0.60606062412261963f), pow(cov_2, 0.60606062412261963f), dot(input_0.v_Color_0.xyz, float3(0.2125999927520752f, 0.71520000696182251f, 0.07220000028610229f)));
        }
        else
        {
            cov_1 = cov_2;
        }
        return float4(input_0.v_Color_0.xyz, input_0.v_Color_0.w * cov_1);
    }
    if(mode_0 > 5.5f)
    {
        return input_0.v_Color_0;
    }
    if(mode_0 < 1.5f)
    {
        float cov_3 = clamp(0.5f - sdRoundedBox4_0(input_0.v_UV_0, input_0.v_RectParams_0.xy, float4(input_0.v_RectParams_0.z, input_0.v_ExtraParams_0.yzw)) / _S14, 0.0f, 1.0f);
        if(cov_3 <= 0.0f)
        {
            discard;
        }
        return float4(input_0.v_Color_0.xyz, input_0.v_Color_0.w * cov_3);
    }
    if(mode_0 < 2.5f)
    {
        float2 halfSize_2 = input_0.v_RectParams_0.xy;
        float4 rOuter_0 = float4(input_0.v_RectParams_0.z, input_0.v_ExtraParams_0.yzw);
        float thickness_0 = input_0.v_RectParams_0.w;
        float covOuter_0 = clamp(0.5f - sdRoundedBox4_0(input_0.v_UV_0, halfSize_2, rOuter_0) / _S14, 0.0f, 1.0f);
        if(thickness_0 < (min(halfSize_2.x, halfSize_2.y)))
        {
            cov_1 = clamp(covOuter_0 - clamp(0.5f - sdRoundedBox4_0(input_0.v_UV_0, max(halfSize_2 - float2(thickness_0, thickness_0), float2(0.0f, 0.0f)), max(rOuter_0 - float4(thickness_0, thickness_0, thickness_0, thickness_0), float4(0.0f, 0.0f, 0.0f, 0.0f))) / _S14, 0.0f, 1.0f), 0.0f, 1.0f);
        }
        else
        {
            cov_1 = covOuter_0;
        }
        if(cov_1 <= 0.0f)
        {
            discard;
        }
        return float4(input_0.v_Color_0.xyz, input_0.v_Color_0.w * cov_1);
    }
    if(mode_0 < 3.5f)
    {
        float cov_4 = clamp(0.5f - (length(input_0.v_UV_0) - input_0.v_RectParams_0.x) / _S14, 0.0f, 1.0f);
        if(cov_4 <= 0.0f)
        {
            discard;
        }
        return float4(input_0.v_Color_0.xyz, input_0.v_Color_0.w * cov_4);
    }
    if(mode_0 < 4.5f)
    {
        float cov_5 = roundedBoxShadow_0(input_0.v_UV_0, input_0.v_RectParams_0.xy, float4(input_0.v_RectParams_0.z, input_0.v_ExtraParams_0.yzw), input_0.v_RectParams_0.w, _S14);
        if(cov_5 <= 0.0f)
        {
            discard;
        }
        return float4(input_0.v_Color_0.xyz, input_0.v_Color_0.w * cov_5);
    }
    float2 halfSize_3 = input_0.v_RectParams_0.xy;
    float2 qo_0 = abs(input_0.v_UV_0) - halfSize_3;
    float covOuter_1 = clamp(0.5f - max(qo_0.x, qo_0.y) / _S14, 0.0f, 1.0f);
    float _S16 = halfSize_3.x;
    float inMinX_0 = - _S16 + input_0.v_ExtraParams_0.z;
    float inMaxX_0 = _S16 - input_0.v_RectParams_0.w;
    float _S17 = halfSize_3.y;
    float inMinY_0 = - _S17 + input_0.v_RectParams_0.z;
    float inMaxY_0 = _S17 - input_0.v_ExtraParams_0.y;
    if(inMaxX_0 > inMinX_0)
    {
        _S15 = inMaxY_0 > inMinY_0;
    }
    else
    {
        _S15 = false;
    }
    if(_S15)
    {
        float2 qi_0 = abs(input_0.v_UV_0 - 0.5f * float2(inMinX_0 + inMaxX_0, inMinY_0 + inMaxY_0)) - 0.5f * float2(inMaxX_0 - inMinX_0, inMaxY_0 - inMinY_0);
        cov_1 = clamp(covOuter_1 - clamp(0.5f - max(qi_0.x, qi_0.y) / _S14, 0.0f, 1.0f), 0.0f, 1.0f);
    }
    else
    {
        cov_1 = covOuter_1;
    }
    if(cov_1 <= 0.0f)
    {
        discard;
    }
    return float4(input_0.v_Color_0.xyz, input_0.v_Color_0.w * cov_1);
}

)HLSL";

	inline constexpr const char *kCanonicalEffectVsHlsl = R"HLSL(
#pragma pack_matrix(column_major)
#ifdef SLANG_HLSL_ENABLE_NVAPI
#include "nvHLSLExtns.h"
#endif

#ifndef __DXC_VERSION_MAJOR
// warning X3557: loop doesn't seem to do anything, forcing loop to unroll
#pragma warning(disable : 3557)
#endif

struct SLANG_ParameterGroup_FrameConstants_0
{
    float4x4 u_Projection;
};

cbuffer FrameConstants : register(b0)
{
    SLANG_ParameterGroup_FrameConstants_0 FrameConstants;
}
float4 zenitProject_0(float2 pos_0)
{
    return mul(FrameConstants.u_Projection, float4(pos_0, 0.0f, 1.0f));
}

struct EffectVaryings_0
{
    float4 pos_1 : SV_Position;
    float2 v_UV_0 : TEXCOORD0;
    float4 v_Color_0 : COLOR0;
};

struct EffectVSIn_0
{
    float2 a_Pos_0 : POSITION;
    float2 a_UVOrLocal_0 : TEXCOORD0;
    float4 a_Color_0 : COLOR0;
};

EffectVaryings_0 main(EffectVSIn_0 input_0)
{
    EffectVaryings_0 o_0;
    o_0.pos_1 = zenitProject_0(input_0.a_Pos_0);
    o_0.v_UV_0 = input_0.a_UVOrLocal_0;
    o_0.v_Color_0 = input_0.a_Color_0;
    return o_0;
}

)HLSL";
} // namespace ZenitUI::D3D12Shaders
