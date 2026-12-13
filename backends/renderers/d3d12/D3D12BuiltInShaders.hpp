#pragma once

namespace ZenitUI::D3D12Shaders
{
	inline constexpr const char *kUberVsHlsl = R"HLSL(
cbuffer FrameConstants : register(b0) {
    float4x4 u_Projection;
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
    o.pos         = mul(u_Projection, float4(input.pos, 0.0, 1.0));
    o.uv          = input.uvOrLocal;
    o.color       = input.color;
    o.rectParams  = input.rectParams;
    o.extraParams = input.extraParams;
    return o;
}
)HLSL";

	inline constexpr const char *kUberPsHlsl = R"HLSL(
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
    return min(max(q.x, q.y), 0.0) + length(max(q, float2(0.0, 0.0))) - r;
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
        return clamp(0.5 - d / aaWidth(d), 0.0, 1.0);
    }
    float corner = min(radius, min(halfSize.x, halfSize.y));
    float low = p.y - halfSize.y;
    float high = p.y + halfSize.y;
    float start = clamp(-3.0 * sigma, low, high);
    float end = clamp(3.0 * sigma, low, high);

    float stepY = (end - start) * 0.25;
    float y = start + stepY * 0.5;
    float value = 0.0;
    float invTwoSigmaSq = 1.0 / (2.0 * sigma * sigma);
    float norm = stepY / (2.50662827 * sigma);

    [unroll]
    for (int i = 0; i < 4; ++i) {
        value += roundedBoxShadowX(p.x, p.y - y, sigma, corner, halfSize)
               * exp(-(y * y) * invTwoSigmaSq) * norm;
        y += stepY;
    }
    return clamp(value, 0.0, 1.0);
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
        float cov = clamp(0.5 - d / aaWidth(d), 0.0, 1.0);
        if (cov <= 0.0) discard;
        return float4(input.color.rgb, input.color.a * cov);
    }
    if (mode < 2.5) {
        float2 halfSize = input.rectParams.xy;
        float rOuter = input.rectParams.z;
        float thickness = input.rectParams.w;

        float dOuter = sdRoundedBox(input.uv, halfSize, rOuter);
        float covOuter = clamp(0.5 - dOuter / aaWidth(dOuter), 0.0, 1.0);
        float cov = covOuter;
        if (thickness < min(halfSize.x, halfSize.y)) {
            float2 halfInner = max(halfSize - float2(thickness, thickness), float2(0.0, 0.0));
            float rInner = max(rOuter - thickness, 0.0);
            float dInner = sdRoundedBox(input.uv, halfInner, rInner);
            float covInner = clamp(0.5 - dInner / aaWidth(dInner), 0.0, 1.0);
            cov = clamp(covOuter - covInner, 0.0, 1.0);
        }
        if (cov <= 0.0) discard;
        return float4(input.color.rgb, input.color.a * cov);
    }
    if (mode < 3.5) {
        float d = length(input.uv) - input.rectParams.x;
        float cov = clamp(0.5 - d / aaWidth(d), 0.0, 1.0);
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
    float covOuter = clamp(0.5 - dOuter / aaWidth(dOuter), 0.0, 1.0);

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
        float covInner = clamp(0.5 - dInner / aaWidth(dInner), 0.0, 1.0);
        cov = clamp(covOuter - covInner, 0.0, 1.0);
    }
    if (cov <= 0.0) discard;
    return float4(input.color.rgb, input.color.a * cov);
}
)HLSL";

	inline constexpr const char *kCanonicalEffectVsHlsl = R"HLSL(
cbuffer FrameConstants : register(b0) {
    float4x4 u_Projection;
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
    o.pos   = mul(u_Projection, float4(input.pos, 0.0, 1.0));
    o.uv    = input.uvOrLocal;
    o.color = input.color;
    return o;
}
)HLSL";
} // namespace ZenitUI::D3D12Shaders