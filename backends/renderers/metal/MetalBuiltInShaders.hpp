#pragma once
// Generated from backends/renderers/shaders/uber.slang by tools/compile_shaders.cmake - do not edit manually.

namespace ZenitUI::MetalShaders
{
	inline constexpr const char *kBuiltInMslSource = R"MSL(
#include <metal_stdlib>
#include <metal_math>
#include <metal_texture>
using namespace metal;
struct _MatrixStorage_float4x4_ColMajornatural_0
{
    array<float4, int(4)> data_0;
};

struct SLANG_ParameterGroup_FrameConstants_natural_0
{
    _MatrixStorage_float4x4_ColMajornatural_0 u_Projection;
};

struct KernelContext_0
{
    SLANG_ParameterGroup_FrameConstants_natural_0 constant* FrameConstants;
    texture2d<float, access::sample> u_Texture;
    sampler u_Sampler;
};

float4 zenitProject_0(float2 pos_0, KernelContext_0 thread* kernelContext_0)
{
    return (((float4(pos_0, 0.0f, 1.0f)) * (matrix<float,int(4),int(4)> (kernelContext_0->FrameConstants->u_Projection.data_0[int(0)][int(0)], kernelContext_0->FrameConstants->u_Projection.data_0[int(1)][int(0)], kernelContext_0->FrameConstants->u_Projection.data_0[int(2)][int(0)], kernelContext_0->FrameConstants->u_Projection.data_0[int(3)][int(0)], kernelContext_0->FrameConstants->u_Projection.data_0[int(0)][int(1)], kernelContext_0->FrameConstants->u_Projection.data_0[int(1)][int(1)], kernelContext_0->FrameConstants->u_Projection.data_0[int(2)][int(1)], kernelContext_0->FrameConstants->u_Projection.data_0[int(3)][int(1)], kernelContext_0->FrameConstants->u_Projection.data_0[int(0)][int(2)], kernelContext_0->FrameConstants->u_Projection.data_0[int(1)][int(2)], kernelContext_0->FrameConstants->u_Projection.data_0[int(2)][int(2)], kernelContext_0->FrameConstants->u_Projection.data_0[int(3)][int(2)], kernelContext_0->FrameConstants->u_Projection.data_0[int(0)][int(3)], kernelContext_0->FrameConstants->u_Projection.data_0[int(1)][int(3)], kernelContext_0->FrameConstants->u_Projection.data_0[int(2)][int(3)], kernelContext_0->FrameConstants->u_Projection.data_0[int(3)][int(3)]))));
}

float4 zenitSampleTex_0(float2 uv_0, KernelContext_0 thread* kernelContext_1)
{
    return ((kernelContext_1->u_Texture).sample((kernelContext_1->u_Sampler), (uv_0)));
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
    float4 _S1 = float4((vec<int,4>(sign((xIn_0)))));
    float4 a_0 = abs(xIn_0);
    float4 x_0 = float4(1.0f)  + (float4(0.27839300036430359f)  + (float4(0.23038899898529053f)  + float4(0.07810799777507782f)  * (a_0 * a_0)) * a_0) * a_0;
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
    float2 _S8 = float2(0.5f) ;
    float2 integral_0 = _S8 + _S8 * erfApprox_0(float4(x_2 + (_S7 - _S3 + sqrt(max(0.0f, _S3 * _S3 - _S4 * _S4))), x_2 - (_S7 - _S5 + sqrt(max(0.0f, _S5 * _S5 - _S6 * _S6))), 0.0f, 0.0f) * float4((0.70710676908493042f / sigma_0)) ).xy;
    return integral_0.x - integral_0.y;
}

float roundedBoxShadow_0(float2 p_1, float2 halfSize_1, float4 radii_2, float sigma_1, float pxWidth_0)
{
    float _S9 = halfSize_1.y;
    float _S10 = min(halfSize_1.x, _S9);
    float4 clamped_0 = min(radii_2, float4(_S10, _S10, _S10, _S10));
    if(sigma_1 < 0.25f)
    {
        return clamp(0.5f - sdRoundedBox4_0(p_1, halfSize_1, clamped_0) / pxWidth_0, 0.0f, 1.0f);
    }
    float _S11 = p_1.y;
    float low_0 = _S11 - _S9;
    float high_0 = _S11 + _S9;
    float start_0 = clamp(-3.0f * sigma_1, low_0, high_0);
    float stepY_0 = (clamp(3.0f * sigma_1, low_0, high_0) - start_0) * 0.25f;
    float _S12 = start_0 + stepY_0 * 0.5f;
    float _S13 = 1.0f / (2.0f * sigma_1 * sigma_1);
    float _S14 = stepY_0 / (2.50662827491760254f * sigma_1);
    int i_0 = int(0);
    float y_1 = _S12;
    float value_0 = 0.0f;
    for(;;)
    {
        if(i_0 < int(4))
        {
        }
        else
        {
            break;
        }
        float value_1 = value_0 + roundedBoxShadowX_0(p_1.x, _S11 - y_1, sigma_1, clamped_0, halfSize_1) * exp(- (y_1 * y_1) * _S13) * _S14;
        float y_2 = y_1 + stepY_0;
        i_0 = i_0 + int(1);
        y_1 = y_2;
        value_0 = value_1;
    }
    return clamp(value_0, 0.0f, 1.0f);
}

struct pixelOutput_0
{
    float4 output_0 [[color(0)]];
};

struct pixelInput_0
{
    float2 v_UV_0 [[user(TEXCOORD)]];
    float4 v_Color_0 [[user(COLOR)]];
    float4 v_RectParams_0 [[user(TEXCOORD_1)]];
    float4 v_ExtraParams_0 [[user(TEXCOORD_2)]];
};

[[fragment]] pixelOutput_0 uber_fs(pixelInput_0 _S15 [[stage_in]], float4 pos_1 [[position]], SLANG_ParameterGroup_FrameConstants_natural_0 constant* FrameConstants [[buffer(1)]], texture2d<float, access::sample> u_Texture [[texture(0)]], sampler u_Sampler [[sampler(0)]])
{
    thread KernelContext_0 kernelContext_2;
    (&kernelContext_2)->FrameConstants = FrameConstants;
    (&kernelContext_2)->u_Texture = u_Texture;
    (&kernelContext_2)->u_Sampler = u_Sampler;
    float4 _S16 = zenitSampleTex_0(_S15.v_UV_0, &kernelContext_2);
    float _S17 = max(0.5f * (length(dfdx(_S15.v_UV_0)) + length(dfdy(_S15.v_UV_0))), 0.00009999999747379f);
    float mode_0 = _S15.v_ExtraParams_0.x;
    bool _S18;
    if(mode_0 < 0.5f)
    {
        float4 res_0 = _S16 * _S15.v_Color_0;
        float4 res_1;
        if((_S15.v_ExtraParams_0.y) > 0.5f)
        {
            float cov_0 = _S16.w;
            if(cov_0 <= 0.0f)
            {
                discard_fragment();
            }
            if(cov_0 < 0.99900001287460327f)
            {
                _S18 = (res_0.w) > 0.00000999999974738f;
            }
            else
            {
                _S18 = false;
            }
            if(_S18)
            {
                res_1 = res_0 * float4((mix(1.0f - pow(1.0f - cov_0, 0.60606062412261963f), pow(cov_0, 0.60606062412261963f), dot(clamp(res_0.xyz / float3(res_0.w) , float3(0.0f, 0.0f, 0.0f), float3(1.0f, 1.0f, 1.0f)), float3(0.2125999927520752f, 0.71520000696182251f, 0.07220000028610229f))) / cov_0)) ;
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
        pixelOutput_0 _S19 = { res_1 };
        return _S19;
    }
    float cov_1;
    if(mode_0 > 6.5f)
    {
        float cov_2 = _S16.w;
        if(cov_2 <= 0.0f)
        {
            discard_fragment();
        }
        if(cov_2 < 1.0f)
        {
            cov_1 = mix(1.0f - pow(1.0f - cov_2, 0.60606062412261963f), pow(cov_2, 0.60606062412261963f), dot(_S15.v_Color_0.xyz, float3(0.2125999927520752f, 0.71520000696182251f, 0.07220000028610229f)));
        }
        else
        {
            cov_1 = cov_2;
        }
        pixelOutput_0 _S20 = { float4(_S15.v_Color_0.xyz, _S15.v_Color_0.w * cov_1) };
        return _S20;
    }
    if(mode_0 > 5.5f)
    {
        pixelOutput_0 _S21 = { _S15.v_Color_0 };
        return _S21;
    }
    if(mode_0 < 1.5f)
    {
        float cov_3 = clamp(0.5f - sdRoundedBox4_0(_S15.v_UV_0, _S15.v_RectParams_0.xy, float4(_S15.v_RectParams_0.z, _S15.v_ExtraParams_0.yzw)) / _S17, 0.0f, 1.0f);
        if(cov_3 <= 0.0f)
        {
            discard_fragment();
        }
        pixelOutput_0 _S22 = { float4(_S15.v_Color_0.xyz, _S15.v_Color_0.w * cov_3) };
        return _S22;
    }
    if(mode_0 < 2.5f)
    {
        float2 halfSize_2 = _S15.v_RectParams_0.xy;
        float4 rOuter_0 = float4(_S15.v_RectParams_0.z, _S15.v_ExtraParams_0.yzw);
        float thickness_0 = _S15.v_RectParams_0.w;
        float covOuter_0 = clamp(0.5f - sdRoundedBox4_0(_S15.v_UV_0, halfSize_2, rOuter_0) / _S17, 0.0f, 1.0f);
        if(thickness_0 < (min(halfSize_2.x, halfSize_2.y)))
        {
            cov_1 = clamp(covOuter_0 - clamp(0.5f - sdRoundedBox4_0(_S15.v_UV_0, max(halfSize_2 - float2(thickness_0, thickness_0), float2(0.0f, 0.0f)), max(rOuter_0 - float4(thickness_0, thickness_0, thickness_0, thickness_0), float4(0.0f, 0.0f, 0.0f, 0.0f))) / _S17, 0.0f, 1.0f), 0.0f, 1.0f);
        }
        else
        {
            cov_1 = covOuter_0;
        }
        if(cov_1 <= 0.0f)
        {
            discard_fragment();
        }
        pixelOutput_0 _S23 = { float4(_S15.v_Color_0.xyz, _S15.v_Color_0.w * cov_1) };
        return _S23;
    }
    if(mode_0 < 3.5f)
    {
        float cov_4 = clamp(0.5f - (length(_S15.v_UV_0) - _S15.v_RectParams_0.x) / _S17, 0.0f, 1.0f);
        if(cov_4 <= 0.0f)
        {
            discard_fragment();
        }
        pixelOutput_0 _S24 = { float4(_S15.v_Color_0.xyz, _S15.v_Color_0.w * cov_4) };
        return _S24;
    }
    if(mode_0 < 4.5f)
    {
        float cov_5 = roundedBoxShadow_0(_S15.v_UV_0, _S15.v_RectParams_0.xy, float4(_S15.v_RectParams_0.z, _S15.v_ExtraParams_0.yzw), _S15.v_RectParams_0.w, _S17);
        if(cov_5 <= 0.0f)
        {
            discard_fragment();
        }
        pixelOutput_0 _S25 = { float4(_S15.v_Color_0.xyz, _S15.v_Color_0.w * cov_5) };
        return _S25;
    }
    float2 halfSize_3 = _S15.v_RectParams_0.xy;
    float2 qo_0 = abs(_S15.v_UV_0) - halfSize_3;
    float covOuter_1 = clamp(0.5f - max(qo_0.x, qo_0.y) / _S17, 0.0f, 1.0f);
    float _S26 = halfSize_3.x;
    float inMinX_0 = - _S26 + _S15.v_ExtraParams_0.z;
    float inMaxX_0 = _S26 - _S15.v_RectParams_0.w;
    float _S27 = halfSize_3.y;
    float inMinY_0 = - _S27 + _S15.v_RectParams_0.z;
    float inMaxY_0 = _S27 - _S15.v_ExtraParams_0.y;
    if(inMaxX_0 > inMinX_0)
    {
        _S18 = inMaxY_0 > inMinY_0;
    }
    else
    {
        _S18 = false;
    }
    if(_S18)
    {
        float2 _S28 = float2(0.5f) ;
        float2 qi_0 = abs(_S15.v_UV_0 - _S28 * float2(inMinX_0 + inMaxX_0, inMinY_0 + inMaxY_0)) - _S28 * float2(inMaxX_0 - inMinX_0, inMaxY_0 - inMinY_0);
        cov_1 = clamp(covOuter_1 - clamp(0.5f - max(qi_0.x, qi_0.y) / _S17, 0.0f, 1.0f), 0.0f, 1.0f);
    }
    else
    {
        cov_1 = covOuter_1;
    }
    if(cov_1 <= 0.0f)
    {
        discard_fragment();
    }
    pixelOutput_0 _S29 = { float4(_S15.v_Color_0.xyz, _S15.v_Color_0.w * cov_1) };
    return _S29;
}

struct uber_vs_Result_0
{
    float4 pos_2 [[position]];
    float2 v_UV_1 [[user(TEXCOORD)]];
    float4 v_Color_1 [[user(COLOR)]];
    float4 v_RectParams_1 [[user(TEXCOORD_1)]];
    float4 v_ExtraParams_1 [[user(TEXCOORD_2)]];
};

struct vertexInput_0
{
    float2 a_Pos_0 [[attribute(0)]];
    float2 a_UVOrLocal_0 [[attribute(1)]];
    float4 a_Color_0 [[attribute(2)]];
    float4 a_RectParams_0 [[attribute(3)]];
    float4 a_ExtraParams_0 [[attribute(4)]];
};

struct UberVaryings_0
{
    float4 pos_3;
    float2 v_UV_2;
    float4 v_Color_2;
    float4 v_RectParams_2;
    float4 v_ExtraParams_2;
};

[[vertex]] uber_vs_Result_0 uber_vs(vertexInput_0 _S30 [[stage_in]], SLANG_ParameterGroup_FrameConstants_natural_0 constant* FrameConstants [[buffer(1)]], texture2d<float, access::sample> u_Texture [[texture(0)]], sampler u_Sampler [[sampler(0)]])
{
    thread KernelContext_0 kernelContext_3;
    (&kernelContext_3)->FrameConstants = FrameConstants;
    (&kernelContext_3)->u_Texture = u_Texture;
    (&kernelContext_3)->u_Sampler = u_Sampler;
    thread UberVaryings_0 o_0;
    float4 _S31 = zenitProject_0(_S30.a_Pos_0, &kernelContext_3);
    (&o_0)->pos_3 = _S31;
    (&o_0)->v_UV_2 = _S30.a_UVOrLocal_0;
    (&o_0)->v_Color_2 = _S30.a_Color_0;
    (&o_0)->v_RectParams_2 = _S30.a_RectParams_0;
    (&o_0)->v_ExtraParams_2 = _S30.a_ExtraParams_0;
    thread uber_vs_Result_0 _S32;
    (&_S32)->pos_2 = o_0.pos_3;
    (&_S32)->v_UV_1 = o_0.v_UV_2;
    (&_S32)->v_Color_1 = o_0.v_Color_2;
    (&_S32)->v_RectParams_1 = o_0.v_RectParams_2;
    (&_S32)->v_ExtraParams_1 = o_0.v_ExtraParams_2;
    return _S32;
}

struct canonical_effect_vs_Result_0
{
    float4 pos_4 [[position]];
    float2 v_UV_3 [[user(TEXCOORD)]];
    float4 v_Color_3 [[user(COLOR)]];
};

struct vertexInput_1
{
    float2 a_Pos_1 [[attribute(0)]];
    float2 a_UVOrLocal_1 [[attribute(1)]];
    float4 a_Color_1 [[attribute(2)]];
};

struct EffectVaryings_0
{
    float4 pos_5;
    float2 v_UV_4;
    float4 v_Color_4;
};

[[vertex]] canonical_effect_vs_Result_0 canonical_effect_vs(vertexInput_1 _S33 [[stage_in]], SLANG_ParameterGroup_FrameConstants_natural_0 constant* FrameConstants [[buffer(1)]], texture2d<float, access::sample> u_Texture [[texture(0)]], sampler u_Sampler [[sampler(0)]])
{
    thread KernelContext_0 kernelContext_4;
    (&kernelContext_4)->FrameConstants = FrameConstants;
    (&kernelContext_4)->u_Texture = u_Texture;
    (&kernelContext_4)->u_Sampler = u_Sampler;
    thread EffectVaryings_0 o_1;
    float4 _S34 = zenitProject_0(_S33.a_Pos_1, &kernelContext_4);
    (&o_1)->pos_5 = _S34;
    (&o_1)->v_UV_4 = _S33.a_UVOrLocal_1;
    (&o_1)->v_Color_4 = _S33.a_Color_1;
    thread canonical_effect_vs_Result_0 _S35;
    (&_S35)->pos_4 = o_1.pos_5;
    (&_S35)->v_UV_3 = o_1.v_UV_4;
    (&_S35)->v_Color_3 = o_1.v_Color_4;
    return _S35;
}

)MSL";
} // namespace ZenitUI::MetalShaders
