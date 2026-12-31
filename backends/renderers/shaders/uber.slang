// Unified 2D SDF uber-shader and canonical effect vertex shader for ZenitUI.
// Compiled offline by tools/compile_shaders.cmake into each renderer's *BuiltInShaders.hpp.

#if defined(ZENIT_TARGET_HLSL)
    #define ZENIT_UBER_VS_ENTRY   main
    #define ZENIT_UBER_FS_ENTRY   main
    #define ZENIT_EFFECT_VS_ENTRY main
    #define ZENIT_SEM(idx, hlslSem) hlslSem
    cbuffer FrameConstants : register(b0) {
        float4x4 u_Projection;
    };
    Texture2D    u_Texture : register(t0);
    SamplerState u_Sampler : register(s0);
    float4 zenitProject(float2 pos) { return mul(u_Projection, float4(pos, 0.0, 1.0)); }
    float4 zenitSampleTex(float2 uv) { return u_Texture.Sample(u_Sampler, uv); }

#elif defined(ZENIT_TARGET_METAL)
    #define ZENIT_UBER_VS_ENTRY   uber_vs
    #define ZENIT_UBER_FS_ENTRY   uber_fs
    #define ZENIT_EFFECT_VS_ENTRY canonical_effect_vs
    #define ZENIT_SEM(idx, hlslSem) hlslSem
    cbuffer FrameConstants : register(b1) {
        float4x4 u_Projection;
    };
    Texture2D    u_Texture : register(t0);
    SamplerState u_Sampler : register(s0);
    float4 zenitProject(float2 pos) { return mul(u_Projection, float4(pos, 0.0, 1.0)); }
    float4 zenitSampleTex(float2 uv) { return u_Texture.Sample(u_Sampler, uv); }

#elif defined(ZENIT_TARGET_WGSL)
    #define ZENIT_UBER_VS_ENTRY   uber_vs
    #define ZENIT_UBER_FS_ENTRY   uber_fs
    #define ZENIT_EFFECT_VS_ENTRY canonical_effect_vs
    #define ZENIT_SEM(idx, hlslSem) LOC##idx
    [[vk::binding(0, 0)]] cbuffer FrameConstants {
        float4x4 u_Projection;
    };
    [[vk::binding(1, 0)]] SamplerState u_Sampler;
    [[vk::binding(2, 0)]] Texture2D    u_Texture;
    float4 zenitProject(float2 pos) { return mul(u_Projection, float4(pos, 0.0, 1.0)); }
    float4 zenitSampleTex(float2 uv) { return u_Texture.Sample(u_Sampler, uv); }

#elif defined(ZENIT_TARGET_SPIRV)
    #define ZENIT_UBER_VS_ENTRY   main
    #define ZENIT_UBER_FS_ENTRY   main
    #define ZENIT_EFFECT_VS_ENTRY main
    #define ZENIT_SEM(idx, hlslSem) hlslSem
    struct FrameConstants {
        float4x4 u_Projection;
    };
    [[vk::push_constant]] ConstantBuffer<FrameConstants> u_Frame;
    [[vk::binding(0, 0)]] Sampler2D u_Texture;
    float4 zenitProject(float2 pos) { return mul(u_Frame.u_Projection, float4(pos, 0.0, 1.0)); }
    float4 zenitSampleTex(float2 uv) { return u_Texture.Sample(uv); }

#else
    // OpenGL 3.3 Core (GLSL)
    #define ZENIT_UBER_VS_ENTRY   uber_vs
    #define ZENIT_UBER_FS_ENTRY   uber_fs
    #define ZENIT_EFFECT_VS_ENTRY canonical_effect_vs
    #define ZENIT_SEM(idx, hlslSem) hlslSem
    cbuffer FrameConstants {
        float4x4 u_Projection;
    };
    [[vk::binding(0, 0)]] Sampler2D u_Texture;
    float4 zenitProject(float2 pos) { return mul(u_Projection, float4(pos, 0.0, 1.0)); }
    float4 zenitSampleTex(float2 uv) { return u_Texture.Sample(uv); }
#endif

#if defined(ZENIT_TARGET_HLSL)
    #define ZENIT_UNROLL [unroll]
#else
    #define ZENIT_UNROLL
#endif

struct UberVSIn
{
    [[vk::location(0)]] float2 a_Pos         : ZENIT_SEM(0, POSITION);
    [[vk::location(1)]] float2 a_UVOrLocal   : ZENIT_SEM(1, TEXCOORD0);
    [[vk::location(2)]] float4 a_Color       : ZENIT_SEM(2, COLOR0);
    [[vk::location(3)]] float4 a_RectParams  : ZENIT_SEM(3, TEXCOORD1);
    [[vk::location(4)]] float4 a_ExtraParams : ZENIT_SEM(4, TEXCOORD2);
};

struct UberVaryings
{
    float4 pos : SV_Position;
    [[vk::location(0)]] float2 v_UV          : ZENIT_SEM(0, TEXCOORD0);
    [[vk::location(1)]] float4 v_Color       : ZENIT_SEM(1, COLOR0);
    [[vk::location(2)]] float4 v_RectParams  : ZENIT_SEM(2, TEXCOORD1);
    [[vk::location(3)]] float4 v_ExtraParams : ZENIT_SEM(3, TEXCOORD2);
};

struct EffectVSIn
{
    [[vk::location(0)]] float2 a_Pos       : ZENIT_SEM(0, POSITION);
    [[vk::location(1)]] float2 a_UVOrLocal : ZENIT_SEM(1, TEXCOORD0);
    [[vk::location(2)]] float4 a_Color     : ZENIT_SEM(2, COLOR0);
};

struct EffectVaryings
{
    float4 pos : SV_Position;
    [[vk::location(0)]] float2 v_UV    : ZENIT_SEM(0, TEXCOORD0);
    [[vk::location(1)]] float4 v_Color : ZENIT_SEM(1, COLOR0);
};

static float sdRoundedBox4(float2 p, float2 b, float4 radii)
{
    // radii = (topLeft, topRight, bottomRight, bottomLeft) in Y-down local space
    float2 rPair = (p.x > 0.0) ? radii.yz : radii.xw;
    float r = (p.y > 0.0) ? rPair.y : rPair.x;
    float2 q = abs(p) - b + float2(r, r);
    return min(max(q.x, q.y), 0.0) + length(max(q, float2(0.0, 0.0))) - r;
}

static float4 erfApprox(float4 xIn)
{
    float4 s = sign(xIn);
    float4 a = abs(xIn);
    float4 x = 1.0 + (0.278393 + (0.230389 + 0.078108 * (a * a)) * a) * a;
    x *= x;
    return s - s / (x * x);
}

static float roundedBoxShadowX(float x, float y, float sigma, float4 radii, float2 halfSize)
{
    // y is box-local Y-down: y <= 0 uses (TL, TR), y > 0 uses (BL, BR)
    float2 c = (y > 0.0) ? radii.wz : radii.xy;
    float ay = abs(y);
    float deltaL = min(halfSize.y - c.x - ay, 0.0);
    float deltaR = min(halfSize.y - c.y - ay, 0.0);
    float curvedL = halfSize.x - c.x + sqrt(max(0.0, c.x * c.x - deltaL * deltaL));
    float curvedR = halfSize.x - c.y + sqrt(max(0.0, c.y * c.y - deltaR * deltaR));
    float2 integral = 0.5 + 0.5 * erfApprox(float4(x + curvedL, x - curvedR, 0.0, 0.0) * (0.70710678 / sigma)).xy;
    return integral.x - integral.y;
}

static float roundedBoxShadow(float2 p, float2 halfSize, float4 radii, float sigma, float pxWidth)
{
    float maxR = min(halfSize.x, halfSize.y);
    float4 clamped = min(radii, float4(maxR, maxR, maxR, maxR));

    if (sigma < 0.25)
    {
        float d = sdRoundedBox4(p, halfSize, clamped);
        return clamp(0.5 - d / pxWidth, 0.0, 1.0);
    }

    float low = p.y - halfSize.y;
    float high = p.y + halfSize.y;
    float start = clamp(-3.0 * sigma, low, high);
    float end = clamp(3.0 * sigma, low, high);

    float stepY = (end - start) * 0.25;
    float y = start + stepY * 0.5;
    float value = 0.0;
    float invTwoSigmaSq = 1.0 / (2.0 * sigma * sigma);
    float norm = stepY / (2.50662827 * sigma);

    ZENIT_UNROLL
    for (int i = 0; i < 4; ++i)
    {
        value += roundedBoxShadowX(p.x, p.y - y, sigma, clamped, halfSize)
               * exp(-(y * y) * invTwoSigmaSq) * norm;
        y += stepY;
    }
    return clamp(value, 0.0, 1.0);
}

#if !defined(ZENIT_STAGE_ONLY) || defined(ZENIT_STAGE_UBER_VS)
[shader("vertex")]
UberVaryings ZENIT_UBER_VS_ENTRY(UberVSIn input)
{
    UberVaryings o;
    o.pos           = zenitProject(input.a_Pos);
    o.v_UV          = input.a_UVOrLocal;
    o.v_Color       = input.a_Color;
    o.v_RectParams  = input.a_RectParams;
    o.v_ExtraParams = input.a_ExtraParams;
    return o;
}
#endif

#if !defined(ZENIT_STAGE_ONLY) || defined(ZENIT_STAGE_UBER_FS)
[shader("fragment")]
float4 ZENIT_UBER_FS_ENTRY(UberVaryings input) : SV_Target
{
    // Sample & screen-space derivatives in uniform control flow (required by WGSL/Naga)
    float4 texColor = zenitSampleTex(input.v_UV);
    float pxWidth = max(0.5 * (length(ddx(input.v_UV)) + length(ddy(input.v_UV))), 1e-4);

    float mode = input.v_ExtraParams.x;

    if (mode < 0.5)
    {
        float4 res = texColor * input.v_Color;
        if (input.v_ExtraParams.y > 0.5)
        {
            float cov = texColor.a;
            if (cov <= 0.0)
                discard;
            if (cov < 0.999 && res.a > 1e-5)
            {
                float3 fg = clamp(res.rgb / res.a, float3(0.0, 0.0, 0.0), float3(1.0, 1.0, 1.0));
                float lum = dot(fg, float3(0.2126, 0.7152, 0.0722));
                float invGamma = 1.0 / 1.65;
                float covLight = pow(cov, invGamma);
                float covDark  = 1.0 - pow(1.0 - cov, invGamma);
                float newCov   = lerp(covDark, covLight, lum);
                res *= (newCov / cov);
            }
        }
        return res;
    }
    if (mode > 6.5)
    {
        float cov = texColor.a;
        if (cov <= 0.0)
            discard;
        if (cov < 1.0)
        {
            float lum = dot(input.v_Color.rgb, float3(0.2126, 0.7152, 0.0722));
            float invGamma = 1.0 / 1.65;
            float covLight = pow(cov, invGamma);
            float covDark  = 1.0 - pow(1.0 - cov, invGamma);
            cov = lerp(covDark, covLight, lum);
        }
        return float4(input.v_Color.rgb, input.v_Color.a * cov);
    }
    if (mode > 5.5)
    {
        return input.v_Color;
    }
    if (mode < 1.5)
    {
        float4 radii = float4(input.v_RectParams.z, input.v_ExtraParams.yzw);
        float d = sdRoundedBox4(input.v_UV, input.v_RectParams.xy, radii);
        float cov = clamp(0.5 - d / pxWidth, 0.0, 1.0);
        if (cov <= 0.0)
            discard;
        return float4(input.v_Color.rgb, input.v_Color.a * cov);
    }
    if (mode < 2.5)
    {
        float2 halfSize = input.v_RectParams.xy;
        float4 rOuter = float4(input.v_RectParams.z, input.v_ExtraParams.yzw);
        float thickness = input.v_RectParams.w;

        float dOuter = sdRoundedBox4(input.v_UV, halfSize, rOuter);
        float covOuter = clamp(0.5 - dOuter / pxWidth, 0.0, 1.0);
        float cov = covOuter;
        if (thickness < min(halfSize.x, halfSize.y))
        {
            float2 halfInner = max(halfSize - float2(thickness, thickness), float2(0.0, 0.0));
            float4 rInner = max(rOuter - float4(thickness, thickness, thickness, thickness), float4(0.0, 0.0, 0.0, 0.0));
            float dInner = sdRoundedBox4(input.v_UV, halfInner, rInner);
            float covInner = clamp(0.5 - dInner / pxWidth, 0.0, 1.0);
            cov = clamp(covOuter - covInner, 0.0, 1.0);
        }
        if (cov <= 0.0)
            discard;
        return float4(input.v_Color.rgb, input.v_Color.a * cov);
    }
    if (mode < 3.5)
    {
        float d = length(input.v_UV) - input.v_RectParams.x;
        float cov = clamp(0.5 - d / pxWidth, 0.0, 1.0);
        if (cov <= 0.0)
            discard;
        return float4(input.v_Color.rgb, input.v_Color.a * cov);
    }
    if (mode < 4.5)
    {
        float4 radii = float4(input.v_RectParams.z, input.v_ExtraParams.yzw);
        float cov = roundedBoxShadow(input.v_UV, input.v_RectParams.xy, radii, input.v_RectParams.w, pxWidth);
        if (cov <= 0.0)
            discard;
        return float4(input.v_Color.rgb, input.v_Color.a * cov);
    }

    float2 halfSize = input.v_RectParams.xy;
    float topW = input.v_RectParams.z;
    float rightW = input.v_RectParams.w;
    float botW = input.v_ExtraParams.y;
    float leftW = input.v_ExtraParams.z;

    float2 qo = abs(input.v_UV) - halfSize;
    float dOuter = max(qo.x, qo.y);
    float covOuter = clamp(0.5 - dOuter / pxWidth, 0.0, 1.0);

    float inMinX = -halfSize.x + leftW;
    float inMaxX =  halfSize.x - rightW;
    float inMinY = -halfSize.y + topW;
    float inMaxY =  halfSize.y - botW;

    float cov = covOuter;
    if (inMaxX > inMinX && inMaxY > inMinY)
    {
        float2 inCenter = 0.5 * float2(inMinX + inMaxX, inMinY + inMaxY);
        float2 inHalf   = 0.5 * float2(inMaxX - inMinX, inMaxY - inMinY);
        float2 qi = abs(input.v_UV - inCenter) - inHalf;
        float dInner = max(qi.x, qi.y);
        float covInner = clamp(0.5 - dInner / pxWidth, 0.0, 1.0);
        cov = clamp(covOuter - covInner, 0.0, 1.0);
    }
    if (cov <= 0.0)
        discard;
    return float4(input.v_Color.rgb, input.v_Color.a * cov);
}
#endif

#if !defined(ZENIT_STAGE_ONLY) || defined(ZENIT_STAGE_EFFECT_VS)
[shader("vertex")]
EffectVaryings ZENIT_EFFECT_VS_ENTRY(EffectVSIn input)
{
    EffectVaryings o;
    o.pos     = zenitProject(input.a_Pos);
    o.v_UV    = input.a_UVOrLocal;
    o.v_Color = input.a_Color;
    return o;
}
#endif