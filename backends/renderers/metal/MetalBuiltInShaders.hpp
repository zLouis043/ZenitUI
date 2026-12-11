#pragma once

namespace ZenitUI::MetalShaders
{
	inline constexpr const char *kBuiltInMslSource = R"MSL(
#include <metal_stdlib>
using namespace metal;

struct FrameConstants {
    float4x4 u_Projection;
};

struct UberVertexIn {
    float2 a_Pos         [[attribute(0)]];
    float2 a_UVOrLocal   [[attribute(1)]];
    float4 a_Color       [[attribute(2)]];
    float4 a_RectParams  [[attribute(3)]];
    float4 a_ExtraParams [[attribute(4)]];
};

struct UberVaryings {
    float4 position [[position]];
    float2 v_UV;
    float4 v_Color;
    float4 v_RectParams;
    float4 v_ExtraParams;
};

vertex UberVaryings uber_vs(UberVertexIn in [[stage_in]],
                            constant FrameConstants& frame [[buffer(1)]]) {
    UberVaryings out;
    out.position      = frame.u_Projection * float4(in.a_Pos, 0.0f, 1.0f);
    out.v_UV          = in.a_UVOrLocal;
    out.v_Color       = in.a_Color;
    out.v_RectParams  = in.a_RectParams;
    out.v_ExtraParams = in.a_ExtraParams;
    return out;
}

static inline float sdRoundedBox(float2 p, float2 b, float r) {
    float2 q = abs(p) - b + float2(r);
    return min(max(q.x, q.y), 0.0f) + length(max(q, float2(0.0f))) - r;
}

static inline float aaWidth(float d) {
    return max(length(float2(dfdx(d), dfdy(d))), 1e-4f);
}

static inline float4 erfApprox(float4 x) {
    float4 s = sign(x);
    float4 a = abs(x);
    x = 1.0f + (0.278393f + (0.230389f + 0.078108f * (a * a)) * a) * a;
    x *= x;
    return s - s / (x * x);
}

static inline float roundedBoxShadowX(float x, float y, float sigma, float corner, float2 halfSize) {
    float delta = min(halfSize.y - corner - abs(y), 0.0f);
    float curved = halfSize.x - corner + sqrt(max(0.0f, corner * corner - delta * delta));
    float2 integral = 0.5f + 0.5f * erfApprox(float4(x + curved, x - curved, 0.0f, 0.0f) * (0.70710678f / sigma)).xy;
    return integral.x - integral.y;
}

static inline float roundedBoxShadow(float2 p, float2 halfSize, float radius, float sigma) {
    if (sigma < 0.25f) {
        float d = sdRoundedBox(p, halfSize, radius);
        return clamp(0.5f - d / aaWidth(d), 0.0f, 1.0f);
    }
    float corner = min(radius, min(halfSize.x, halfSize.y));
    float low = p.y - halfSize.y;
    float high = p.y + halfSize.y;
    float start = clamp(-3.0f * sigma, low, high);
    float end = clamp(3.0f * sigma, low, high);

    float stepY = (end - start) * 0.25f;
    float y = start + stepY * 0.5f;
    float value = 0.0f;
    float invTwoSigmaSq = 1.0f / (2.0f * sigma * sigma);
    float norm = stepY / (2.50662827f * sigma);

    for (int i = 0; i < 4; ++i) {
        value += roundedBoxShadowX(p.x, p.y - y, sigma, corner, halfSize)
               * exp(-(y * y) * invTwoSigmaSq) * norm;
        y += stepY;
    }
    return clamp(value, 0.0f, 1.0f);
}

fragment float4 uber_fs(UberVaryings in [[stage_in]],
                        texture2d<float> u_Texture [[texture(0)]],
                        sampler u_Sampler [[sampler(0)]]) {
    float mode = in.v_ExtraParams.x;

    if (mode < 0.5f) {
        return u_Texture.sample(u_Sampler, in.v_UV) * in.v_Color;
    }
    if (mode > 5.5f) {
        return in.v_Color;
    }
    if (mode < 1.5f) {
        float d = sdRoundedBox(in.v_UV, in.v_RectParams.xy, in.v_RectParams.z);
        float cov = clamp(0.5f - d / aaWidth(d), 0.0f, 1.0f);
        if (cov <= 0.0f) discard_fragment();
        return float4(in.v_Color.rgb, in.v_Color.a * cov);
    }
    if (mode < 2.5f) {
        float2 halfSize = in.v_RectParams.xy;
        float rOuter = in.v_RectParams.z;
        float thickness = in.v_RectParams.w;

        float dOuter = sdRoundedBox(in.v_UV, halfSize, rOuter);
        float covOuter = clamp(0.5f - dOuter / aaWidth(dOuter), 0.0f, 1.0f);
        float cov = covOuter;
        if (thickness < min(halfSize.x, halfSize.y)) {
            float2 halfInner = max(halfSize - float2(thickness), float2(0.0f));
            float rInner = max(rOuter - thickness, 0.0f);
            float dInner = sdRoundedBox(in.v_UV, halfInner, rInner);
            float covInner = clamp(0.5f - dInner / aaWidth(dInner), 0.0f, 1.0f);
            cov = clamp(covOuter - covInner, 0.0f, 1.0f);
        }
        if (cov <= 0.0f) discard_fragment();
        return float4(in.v_Color.rgb, in.v_Color.a * cov);
    }
    if (mode < 3.5f) {
        float d = length(in.v_UV) - in.v_RectParams.x;
        float cov = clamp(0.5f - d / aaWidth(d), 0.0f, 1.0f);
        if (cov <= 0.0f) discard_fragment();
        return float4(in.v_Color.rgb, in.v_Color.a * cov);
    }
    if (mode < 4.5f) {
        float cov = roundedBoxShadow(in.v_UV, in.v_RectParams.xy, in.v_RectParams.z, in.v_RectParams.w);
        if (cov <= 0.0f) discard_fragment();
        return float4(in.v_Color.rgb, in.v_Color.a * cov);
    }

    float2 halfSize = in.v_RectParams.xy;
    float topW = in.v_RectParams.z;
    float rightW = in.v_RectParams.w;
    float botW = in.v_ExtraParams.y;
    float leftW = in.v_ExtraParams.z;

    float2 qo = abs(in.v_UV) - halfSize;
    float dOuter = max(qo.x, qo.y);
    float covOuter = clamp(0.5f - dOuter / aaWidth(dOuter), 0.0f, 1.0f);

    float inMinX = -halfSize.x + leftW;
    float inMaxX =  halfSize.x - rightW;
    float inMinY = -halfSize.y + topW;
    float inMaxY =  halfSize.y - botW;

    float cov = covOuter;
    if (inMaxX > inMinX && inMaxY > inMinY) {
        float2 inCenter = 0.5f * float2(inMinX + inMaxX, inMinY + inMaxY);
        float2 inHalf   = 0.5f * float2(inMaxX - inMinX, inMaxY - inMinY);
        float2 qi = abs(in.v_UV - inCenter) - inHalf;
        float dInner = max(qi.x, qi.y);
        float covInner = clamp(0.5f - dInner / aaWidth(dInner), 0.0f, 1.0f);
        cov = clamp(covOuter - covInner, 0.0f, 1.0f);
    }
    if (cov <= 0.0f) discard_fragment();
    return float4(in.v_Color.rgb, in.v_Color.a * cov);
}

struct EffectVertexIn {
    float2 a_Pos       [[attribute(0)]];
    float2 a_UVOrLocal [[attribute(1)]];
    float4 a_Color     [[attribute(2)]];
};

struct EffectVaryings {
    float4 position [[position]];
    float2 v_UV;
    float4 v_Color;
};

vertex EffectVaryings canonical_effect_vs(EffectVertexIn in [[stage_in]],
                                          constant FrameConstants& frame [[buffer(1)]]) {
    EffectVaryings out;
    out.position = frame.u_Projection * float4(in.a_Pos, 0.0f, 1.0f);
    out.v_UV     = in.a_UVOrLocal;
    out.v_Color  = in.a_Color;
    return out;
}
)MSL";
} // namespace ZenitUI::MetalShaders