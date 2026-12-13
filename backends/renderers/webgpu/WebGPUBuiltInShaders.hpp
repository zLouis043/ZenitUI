#pragma once

namespace ZenitUI::WebGPUShaders
{
	inline constexpr const char *kBuiltInWgslSource = R"WGSL(
struct FrameConstants {
    u_Projection: mat4x4<f32>,
};

@group(0) @binding(0) var<uniform> u_Frame: FrameConstants;
@group(0) @binding(1) var u_Sampler: sampler;
@group(0) @binding(2) var u_Texture: texture_2d<f32>;

struct UberVertexIn {
    @location(0) a_Pos: vec2<f32>,
    @location(1) a_UVOrLocal: vec2<f32>,
    @location(2) a_Color: vec4<f32>,
    @location(3) a_RectParams: vec4<f32>,
    @location(4) a_ExtraParams: vec4<f32>,
};

struct UberVaryings {
    @builtin(position) position: vec4<f32>,
    @location(0) v_UV: vec2<f32>,
    @location(1) v_Color: vec4<f32>,
    @location(2) v_RectParams: vec4<f32>,
    @location(3) v_ExtraParams: vec4<f32>,
};

@vertex
fn uber_vs(in: UberVertexIn) -> UberVaryings {
    var out: UberVaryings;
    out.position      = u_Frame.u_Projection * vec4<f32>(in.a_Pos, 0.0, 1.0);
    out.v_UV          = in.a_UVOrLocal;
    out.v_Color       = in.a_Color;
    out.v_RectParams  = in.a_RectParams;
    out.v_ExtraParams = in.a_ExtraParams;
    return out;
}

fn sdRoundedBox(p: vec2<f32>, b: vec2<f32>, r: f32) -> f32 {
    let q = abs(p) - b + vec2<f32>(r, r);
    return min(max(q.x, q.y), 0.0) + length(max(q, vec2<f32>(0.0, 0.0))) - r;
}

fn erfApprox(x_in: vec4<f32>) -> vec4<f32> {
    let s = sign(x_in);
    let a = abs(x_in);
    var x = 1.0 + (0.278393 + (0.230389 + 0.078108 * (a * a)) * a) * a;
    x = x * x;
    return s - s / (x * x);
}

fn roundedBoxShadowX(x: f32, y: f32, sigma: f32, corner: f32, halfSize: vec2<f32>) -> f32 {
    let delta = min(halfSize.y - corner - abs(y), 0.0);
    let curved = halfSize.x - corner + sqrt(max(0.0, corner * corner - delta * delta));
    let integral = 0.5 + 0.5 * erfApprox(vec4<f32>(x + curved, x - curved, 0.0, 0.0) * (0.70710678 / sigma)).xy;
    return integral.x - integral.y;
}

fn roundedBoxShadow(p: vec2<f32>, halfSize: vec2<f32>, radius: f32, sigma: f32, pxWidth: f32) -> f32 {
    if (sigma < 0.25) {
        let d = sdRoundedBox(p, halfSize, radius);
        return clamp(0.5 - d / pxWidth, 0.0, 1.0);
    }
    let corner = min(radius, min(halfSize.x, halfSize.y));
    let low = p.y - halfSize.y;
    let high = p.y + halfSize.y;
    let start = clamp(-3.0 * sigma, low, high);
    let end = clamp(3.0 * sigma, low, high);

    let stepY = (end - start) * 0.25;
    var y = start + stepY * 0.5;
    var value: f32 = 0.0;
    let invTwoSigmaSq = 1.0 / (2.0 * sigma * sigma);
    let norm = stepY / (2.50662827 * sigma);

    for (var i: i32 = 0; i < 4; i = i + 1) {
        value = value + roundedBoxShadowX(p.x, p.y - y, sigma, corner, halfSize)
              * exp(-(y * y) * invTwoSigmaSq) * norm;
        y = y + stepY;
    }
    return clamp(value, 0.0, 1.0);
}

@fragment
fn uber_fs(in: UberVaryings) -> @location(0) vec4<f32> {
    // Sample & derivatives in uniform control flow for strict WGSL uniformity analysis
    let texColor = textureSample(u_Texture, u_Sampler, in.v_UV);
    let pxWidth = max(0.5 * (length(dpdx(in.v_UV)) + length(dpdy(in.v_UV))), 1e-4);

    let mode = in.v_ExtraParams.x;

    if (mode < 0.5) {
        return texColor * in.v_Color;
    }
    if (mode > 5.5) {
        return in.v_Color;
    }
    if (mode < 1.5) {
        let d = sdRoundedBox(in.v_UV, in.v_RectParams.xy, in.v_RectParams.z);
        let cov = clamp(0.5 - d / pxWidth, 0.0, 1.0);
        if (cov <= 0.0) { discard; }
        return vec4<f32>(in.v_Color.rgb, in.v_Color.a * cov);
    }
    if (mode < 2.5) {
        let halfSize = in.v_RectParams.xy;
        let rOuter = in.v_RectParams.z;
        let thickness = in.v_RectParams.w;

        let dOuter = sdRoundedBox(in.v_UV, halfSize, rOuter);
        let covOuter = clamp(0.5 - dOuter / pxWidth, 0.0, 1.0);
        var cov = covOuter;
        if (thickness < min(halfSize.x, halfSize.y)) {
            let halfInner = max(halfSize - vec2<f32>(thickness, thickness), vec2<f32>(0.0, 0.0));
            let rInner = max(rOuter - thickness, 0.0);
            let dInner = sdRoundedBox(in.v_UV, halfInner, rInner);
            let covInner = clamp(0.5 - dInner / pxWidth, 0.0, 1.0);
            cov = clamp(covOuter - covInner, 0.0, 1.0);
        }
        if (cov <= 0.0) { discard; }
        return vec4<f32>(in.v_Color.rgb, in.v_Color.a * cov);
    }
    if (mode < 3.5) {
        let d = length(in.v_UV) - in.v_RectParams.x;
        let cov = clamp(0.5 - d / pxWidth, 0.0, 1.0);
        if (cov <= 0.0) { discard; }
        return vec4<f32>(in.v_Color.rgb, in.v_Color.a * cov);
    }
    if (mode < 4.5) {
        let cov = roundedBoxShadow(in.v_UV, in.v_RectParams.xy, in.v_RectParams.z, in.v_RectParams.w, pxWidth);
        if (cov <= 0.0) { discard; }
        return vec4<f32>(in.v_Color.rgb, in.v_Color.a * cov);
    }

    let halfSize = in.v_RectParams.xy;
    let topW = in.v_RectParams.z;
    let rightW = in.v_RectParams.w;
    let botW = in.v_ExtraParams.y;
    let leftW = in.v_ExtraParams.z;

    let qo = abs(in.v_UV) - halfSize;
    let dOuter = max(qo.x, qo.y);
    let covOuter = clamp(0.5 - dOuter / pxWidth, 0.0, 1.0);

    let inMinX = -halfSize.x + leftW;
    let inMaxX =  halfSize.x - rightW;
    let inMinY = -halfSize.y + topW;
    let inMaxY =  halfSize.y - botW;

    var cov = covOuter;
    if (inMaxX > inMinX && inMaxY > inMinY) {
        let inCenter = 0.5 * vec2<f32>(inMinX + inMaxX, inMinY + inMaxY);
        let inHalf   = 0.5 * vec2<f32>(inMaxX - inMinX, inMaxY - inMinY);
        let qi = abs(in.v_UV - inCenter) - inHalf;
        let dInner = max(qi.x, qi.y);
        let covInner = clamp(0.5 - dInner / pxWidth, 0.0, 1.0);
        cov = clamp(covOuter - covInner, 0.0, 1.0);
    }
    if (cov <= 0.0) { discard; }
    return vec4<f32>(in.v_Color.rgb, in.v_Color.a * cov);
}

struct EffectVertexIn {
    @location(0) a_Pos: vec2<f32>,
    @location(1) a_UVOrLocal: vec2<f32>,
    @location(2) a_Color: vec4<f32>,
};

struct EffectVaryings {
    @builtin(position) position: vec4<f32>,
    @location(0) v_UV: vec2<f32>,
    @location(1) v_Color: vec4<f32>,
};

@vertex
fn canonical_effect_vs(in: EffectVertexIn) -> EffectVaryings {
    var out: EffectVaryings;
    out.position = u_Frame.u_Projection * vec4<f32>(in.a_Pos, 0.0, 1.0);
    out.v_UV     = in.a_UVOrLocal;
    out.v_Color  = in.a_Color;
    return out;
}
)WGSL";
} // namespace ZenitUI::WebGPUShaders