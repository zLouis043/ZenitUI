#pragma once
// Generated from backends/renderers/shaders/uber.slang by tools/compile_shaders.cmake - do not edit manually.

namespace ZenitUI::WebGPUShaders
{
	inline constexpr const char *kBuiltInWgslSource = R"WGSL(
struct _MatrixStorage_float4x4_ColMajorstd140_0
{
    @align(16) data_0 : array<vec4<f32>, i32(4)>,
};

struct SLANG_ParameterGroup_FrameConstants_std140_0
{
    @align(16) u_Projection : _MatrixStorage_float4x4_ColMajorstd140_0,
};

@binding(0) @group(0) var<uniform> FrameConstants : SLANG_ParameterGroup_FrameConstants_std140_0;
@binding(2) @group(0) var u_Texture : texture_2d<f32>;

@binding(1) @group(0) var u_Sampler : sampler;

fn zenitProject_0( pos_0 : vec2<f32>) -> vec4<f32>
{
    return (((vec4<f32>(pos_0, 0.0f, 1.0f)) * (mat4x4<f32>(FrameConstants.u_Projection.data_0[i32(0)][i32(0)], FrameConstants.u_Projection.data_0[i32(1)][i32(0)], FrameConstants.u_Projection.data_0[i32(2)][i32(0)], FrameConstants.u_Projection.data_0[i32(3)][i32(0)], FrameConstants.u_Projection.data_0[i32(0)][i32(1)], FrameConstants.u_Projection.data_0[i32(1)][i32(1)], FrameConstants.u_Projection.data_0[i32(2)][i32(1)], FrameConstants.u_Projection.data_0[i32(3)][i32(1)], FrameConstants.u_Projection.data_0[i32(0)][i32(2)], FrameConstants.u_Projection.data_0[i32(1)][i32(2)], FrameConstants.u_Projection.data_0[i32(2)][i32(2)], FrameConstants.u_Projection.data_0[i32(3)][i32(2)], FrameConstants.u_Projection.data_0[i32(0)][i32(3)], FrameConstants.u_Projection.data_0[i32(1)][i32(3)], FrameConstants.u_Projection.data_0[i32(2)][i32(3)], FrameConstants.u_Projection.data_0[i32(3)][i32(3)]))));
}

struct UberVaryings_0
{
    @builtin(position) pos_1 : vec4<f32>,
    @location(0) v_UV_0 : vec2<f32>,
    @location(1) v_Color_0 : vec4<f32>,
    @location(2) v_RectParams_0 : vec4<f32>,
    @location(3) v_ExtraParams_0 : vec4<f32>,
};

struct vertexInput_0
{
    @location(0) a_Pos_0 : vec2<f32>,
    @location(1) a_UVOrLocal_0 : vec2<f32>,
    @location(2) a_Color_0 : vec4<f32>,
    @location(3) a_RectParams_0 : vec4<f32>,
    @location(4) a_ExtraParams_0 : vec4<f32>,
};

@vertex
fn uber_vs( _S1 : vertexInput_0) -> UberVaryings_0
{
    var o_0 : UberVaryings_0;
    o_0.pos_1 = zenitProject_0(_S1.a_Pos_0);
    o_0.v_UV_0 = _S1.a_UVOrLocal_0;
    o_0.v_Color_0 = _S1.a_Color_0;
    o_0.v_RectParams_0 = _S1.a_RectParams_0;
    o_0.v_ExtraParams_0 = _S1.a_ExtraParams_0;
    return o_0;
}

fn zenitSampleTex_0( uv_0 : vec2<f32>) -> vec4<f32>
{
    return (textureSample((u_Texture), (u_Sampler), (uv_0)));
}

fn sdRoundedBox4_0( p_0 : vec2<f32>,  b_0 : vec2<f32>,  radii_0 : vec4<f32>) -> f32
{
    var rPair_0 : vec2<f32>;
    if((p_0.x) > 0.0f)
    {
        rPair_0 = radii_0.yz;
    }
    else
    {
        rPair_0 = radii_0.xw;
    }
    var r_0 : f32;
    if((p_0.y) > 0.0f)
    {
        r_0 = rPair_0.y;
    }
    else
    {
        r_0 = rPair_0.x;
    }
    var q_0 : vec2<f32> = abs(p_0) - b_0 + vec2<f32>(r_0, r_0);
    return min(max(q_0.x, q_0.y), 0.0f) + length(max(q_0, vec2<f32>(0.0f, 0.0f))) - r_0;
}

fn erfApprox_0( xIn_0 : vec4<f32>) -> vec4<f32>
{
    var _S2 : vec4<f32> = vec4<f32>((vec4<i32>(sign((xIn_0)))));
    var a_0 : vec4<f32> = abs(xIn_0);
    var x_0 : vec4<f32> = vec4<f32>(1.0f) + (vec4<f32>(0.27839300036430359f) + (vec4<f32>(0.23038899898529053f) + vec4<f32>(0.07810799777507782f) * (a_0 * a_0)) * a_0) * a_0;
    var x_1 : vec4<f32> = x_0 * x_0;
    return _S2 - _S2 / (x_1 * x_1);
}

fn roundedBoxShadowX_0( x_2 : f32,  y_0 : f32,  sigma_0 : f32,  radii_1 : vec4<f32>,  halfSize_0 : vec2<f32>) -> f32
{
    var c_0 : vec2<f32>;
    if(y_0 > 0.0f)
    {
        c_0 = radii_1.wz;
    }
    else
    {
        c_0 = radii_1.xy;
    }
    var ay_0 : f32 = abs(y_0);
    var _S3 : f32 = halfSize_0.y;
    var _S4 : f32 = c_0.x;
    var _S5 : f32 = min(_S3 - _S4 - ay_0, 0.0f);
    var _S6 : f32 = c_0.y;
    var _S7 : f32 = min(_S3 - _S6 - ay_0, 0.0f);
    var _S8 : f32 = halfSize_0.x;
    var _S9 : vec2<f32> = vec2<f32>(0.5f);
    var integral_0 : vec2<f32> = _S9 + _S9 * erfApprox_0(vec4<f32>(x_2 + (_S8 - _S4 + sqrt(max(0.0f, _S4 * _S4 - _S5 * _S5))), x_2 - (_S8 - _S6 + sqrt(max(0.0f, _S6 * _S6 - _S7 * _S7))), 0.0f, 0.0f) * vec4<f32>((0.70710676908493042f / sigma_0))).xy;
    return integral_0.x - integral_0.y;
}

fn roundedBoxShadow_0( p_1 : vec2<f32>,  halfSize_1 : vec2<f32>,  radii_2 : vec4<f32>,  sigma_1 : f32,  pxWidth_0 : f32) -> f32
{
    var _S10 : f32 = halfSize_1.y;
    var _S11 : f32 = min(halfSize_1.x, _S10);
    var clamped_0 : vec4<f32> = min(radii_2, vec4<f32>(_S11, _S11, _S11, _S11));
    if(sigma_1 < 0.25f)
    {
        return clamp(0.5f - sdRoundedBox4_0(p_1, halfSize_1, clamped_0) / pxWidth_0, 0.0f, 1.0f);
    }
    var _S12 : f32 = p_1.y;
    var low_0 : f32 = _S12 - _S10;
    var high_0 : f32 = _S12 + _S10;
    var start_0 : f32 = clamp(-3.0f * sigma_1, low_0, high_0);
    var stepY_0 : f32 = (clamp(3.0f * sigma_1, low_0, high_0) - start_0) * 0.25f;
    var _S13 : f32 = start_0 + stepY_0 * 0.5f;
    var _S14 : f32 = 1.0f / (2.0f * sigma_1 * sigma_1);
    var _S15 : f32 = stepY_0 / (2.50662827491760254f * sigma_1);
    var i_0 : i32 = i32(0);
    var y_1 : f32 = _S13;
    var value_0 : f32 = 0.0f;
    for(;;)
    {
        if(i_0 < i32(4))
        {
        }
        else
        {
            break;
        }
        var value_1 : f32 = value_0 + roundedBoxShadowX_0(p_1.x, _S12 - y_1, sigma_1, clamped_0, halfSize_1) * exp(- (y_1 * y_1) * _S14) * _S15;
        var y_2 : f32 = y_1 + stepY_0;
        i_0 = i_0 + i32(1);
        y_1 = y_2;
        value_0 = value_1;
    }
    return clamp(value_0, 0.0f, 1.0f);
}

struct pixelOutput_0
{
    @location(0) output_0 : vec4<f32>,
};

struct pixelInput_0
{
    @location(0) v_UV_1 : vec2<f32>,
    @location(1) v_Color_1 : vec4<f32>,
    @location(2) v_RectParams_1 : vec4<f32>,
    @location(3) v_ExtraParams_1 : vec4<f32>,
};

@fragment
fn uber_fs( _S16 : pixelInput_0, @builtin(position) pos_2 : vec4<f32>) -> pixelOutput_0
{
    var texColor_0 : vec4<f32> = zenitSampleTex_0(_S16.v_UV_1);
    var _S17 : f32 = max(0.5f * (length(dpdx(_S16.v_UV_1)) + length(dpdy(_S16.v_UV_1))), 0.00009999999747379f);
    var mode_0 : f32 = _S16.v_ExtraParams_1.x;
    var _S18 : bool;
    if(mode_0 < 0.5f)
    {
        var res_0 : vec4<f32> = texColor_0 * _S16.v_Color_1;
        var res_1 : vec4<f32>;
        if((_S16.v_ExtraParams_1.y) > 0.5f)
        {
            var cov_0 : f32 = texColor_0.w;
            if(cov_0 <= 0.0f)
            {
                discard;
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
                res_1 = res_0 * vec4<f32>((mix(1.0f - pow(1.0f - cov_0, 0.60606062412261963f), pow(cov_0, 0.60606062412261963f), dot(clamp(res_0.xyz / vec3<f32>(res_0.w), vec3<f32>(0.0f, 0.0f, 0.0f), vec3<f32>(1.0f, 1.0f, 1.0f)), vec3<f32>(0.2125999927520752f, 0.71520000696182251f, 0.07220000028610229f))) / cov_0));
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
        var _S19 : pixelOutput_0 = pixelOutput_0( res_1 );
        return _S19;
    }
    var cov_1 : f32;
    if(mode_0 > 6.5f)
    {
        var cov_2 : f32 = texColor_0.w;
        if(cov_2 <= 0.0f)
        {
            discard;
        }
        if(cov_2 < 1.0f)
        {
            cov_1 = mix(1.0f - pow(1.0f - cov_2, 0.60606062412261963f), pow(cov_2, 0.60606062412261963f), dot(_S16.v_Color_1.xyz, vec3<f32>(0.2125999927520752f, 0.71520000696182251f, 0.07220000028610229f)));
        }
        else
        {
            cov_1 = cov_2;
        }
        var _S20 : pixelOutput_0 = pixelOutput_0( vec4<f32>(_S16.v_Color_1.xyz, _S16.v_Color_1.w * cov_1) );
        return _S20;
    }
    if(mode_0 > 5.5f)
    {
        var _S21 : pixelOutput_0 = pixelOutput_0( _S16.v_Color_1 );
        return _S21;
    }
    if(mode_0 < 1.5f)
    {
        var cov_3 : f32 = clamp(0.5f - sdRoundedBox4_0(_S16.v_UV_1, _S16.v_RectParams_1.xy, vec4<f32>(_S16.v_RectParams_1.z, _S16.v_ExtraParams_1.yzw)) / _S17, 0.0f, 1.0f);
        if(cov_3 <= 0.0f)
        {
            discard;
        }
        var _S22 : pixelOutput_0 = pixelOutput_0( vec4<f32>(_S16.v_Color_1.xyz, _S16.v_Color_1.w * cov_3) );
        return _S22;
    }
    if(mode_0 < 2.5f)
    {
        var halfSize_2 : vec2<f32> = _S16.v_RectParams_1.xy;
        var rOuter_0 : vec4<f32> = vec4<f32>(_S16.v_RectParams_1.z, _S16.v_ExtraParams_1.yzw);
        var thickness_0 : f32 = _S16.v_RectParams_1.w;
        var covOuter_0 : f32 = clamp(0.5f - sdRoundedBox4_0(_S16.v_UV_1, halfSize_2, rOuter_0) / _S17, 0.0f, 1.0f);
        if(thickness_0 < (min(halfSize_2.x, halfSize_2.y)))
        {
            cov_1 = clamp(covOuter_0 - clamp(0.5f - sdRoundedBox4_0(_S16.v_UV_1, max(halfSize_2 - vec2<f32>(thickness_0, thickness_0), vec2<f32>(0.0f, 0.0f)), max(rOuter_0 - vec4<f32>(thickness_0, thickness_0, thickness_0, thickness_0), vec4<f32>(0.0f, 0.0f, 0.0f, 0.0f))) / _S17, 0.0f, 1.0f), 0.0f, 1.0f);
        }
        else
        {
            cov_1 = covOuter_0;
        }
        if(cov_1 <= 0.0f)
        {
            discard;
        }
        var _S23 : pixelOutput_0 = pixelOutput_0( vec4<f32>(_S16.v_Color_1.xyz, _S16.v_Color_1.w * cov_1) );
        return _S23;
    }
    if(mode_0 < 3.5f)
    {
        var cov_4 : f32 = clamp(0.5f - (length(_S16.v_UV_1) - _S16.v_RectParams_1.x) / _S17, 0.0f, 1.0f);
        if(cov_4 <= 0.0f)
        {
            discard;
        }
        var _S24 : pixelOutput_0 = pixelOutput_0( vec4<f32>(_S16.v_Color_1.xyz, _S16.v_Color_1.w * cov_4) );
        return _S24;
    }
    if(mode_0 < 4.5f)
    {
        var cov_5 : f32 = roundedBoxShadow_0(_S16.v_UV_1, _S16.v_RectParams_1.xy, vec4<f32>(_S16.v_RectParams_1.z, _S16.v_ExtraParams_1.yzw), _S16.v_RectParams_1.w, _S17);
        if(cov_5 <= 0.0f)
        {
            discard;
        }
        var _S25 : pixelOutput_0 = pixelOutput_0( vec4<f32>(_S16.v_Color_1.xyz, _S16.v_Color_1.w * cov_5) );
        return _S25;
    }
    var halfSize_3 : vec2<f32> = _S16.v_RectParams_1.xy;
    var qo_0 : vec2<f32> = abs(_S16.v_UV_1) - halfSize_3;
    var covOuter_1 : f32 = clamp(0.5f - max(qo_0.x, qo_0.y) / _S17, 0.0f, 1.0f);
    var _S26 : f32 = halfSize_3.x;
    var inMinX_0 : f32 = - _S26 + _S16.v_ExtraParams_1.z;
    var inMaxX_0 : f32 = _S26 - _S16.v_RectParams_1.w;
    var _S27 : f32 = halfSize_3.y;
    var inMinY_0 : f32 = - _S27 + _S16.v_RectParams_1.z;
    var inMaxY_0 : f32 = _S27 - _S16.v_ExtraParams_1.y;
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
        var _S28 : vec2<f32> = vec2<f32>(0.5f);
        var qi_0 : vec2<f32> = abs(_S16.v_UV_1 - _S28 * vec2<f32>(inMinX_0 + inMaxX_0, inMinY_0 + inMaxY_0)) - _S28 * vec2<f32>(inMaxX_0 - inMinX_0, inMaxY_0 - inMinY_0);
        cov_1 = clamp(covOuter_1 - clamp(0.5f - max(qi_0.x, qi_0.y) / _S17, 0.0f, 1.0f), 0.0f, 1.0f);
    }
    else
    {
        cov_1 = covOuter_1;
    }
    if(cov_1 <= 0.0f)
    {
        discard;
    }
    var _S29 : pixelOutput_0 = pixelOutput_0( vec4<f32>(_S16.v_Color_1.xyz, _S16.v_Color_1.w * cov_1) );
    return _S29;
}

struct EffectVaryings_0
{
    @builtin(position) pos_3 : vec4<f32>,
    @location(0) v_UV_2 : vec2<f32>,
    @location(1) v_Color_2 : vec4<f32>,
};

struct vertexInput_1
{
    @location(0) a_Pos_1 : vec2<f32>,
    @location(1) a_UVOrLocal_1 : vec2<f32>,
    @location(2) a_Color_1 : vec4<f32>,
};

@vertex
fn canonical_effect_vs( _S30 : vertexInput_1) -> EffectVaryings_0
{
    var o_1 : EffectVaryings_0;
    o_1.pos_3 = zenitProject_0(_S30.a_Pos_1);
    o_1.v_UV_2 = _S30.a_UVOrLocal_1;
    o_1.v_Color_2 = _S30.a_Color_1;
    return o_1;
}

)WGSL";
} // namespace ZenitUI::WebGPUShaders
