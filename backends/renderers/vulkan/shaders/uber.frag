#version 450

layout(set = 0, binding = 0) uniform sampler2D u_Texture;

layout(location = 0) in vec2 v_UV;
layout(location = 1) in vec4 v_Color;
layout(location = 2) in vec4 v_RectParams;
layout(location = 3) in vec4 v_ExtraParams;

layout(location = 0) out vec4 outColor;

float sdRoundedBox(vec2 p, vec2 b, float r) {
    vec2 q = abs(p) - b + vec2(r);
    return min(max(q.x, q.y), 0.0) + length(max(q, 0.0)) - r;
}

float aaWidth(float d) {
    return max(length(vec2(dFdx(d), dFdy(d))), 1e-4);
}

vec4 erfApprox(vec4 x) {
    vec4 s = sign(x);
    vec4 a = abs(x);
    x = 1.0 + (0.278393 + (0.230389 + 0.078108 * (a * a)) * a) * a;
    x *= x;
    return s - s / (x * x);
}

float roundedBoxShadowX(float x, float y, float sigma, float corner, vec2 halfSize) {
    float delta = min(halfSize.y - corner - abs(y), 0.0);
    float curved = halfSize.x - corner + sqrt(max(0.0, corner * corner - delta * delta));
    vec2 integral = 0.5 + 0.5 * erfApprox(vec4(x + curved, x - curved, 0.0, 0.0) * (0.70710678 / sigma)).xy;
    return integral.x - integral.y;
}

float roundedBoxShadow(vec2 p, vec2 halfSize, float radius, float sigma) {
    if (sigma < 0.25) {
        float d = sdRoundedBox(p, halfSize, radius);
        return clamp(0.5 - d / aaWidth(d), 0.0, 1.0);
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

    for (int i = 0; i < 4; ++i) {
        value += roundedBoxShadowX(p.x, p.y - y, sigma, corner, halfSize)
               * exp(-(y * y) * invTwoSigmaSq) * norm;
        y += step;
    }
    return clamp(value, 0.0, 1.0);
}

void main() {
    float mode = v_ExtraParams.x;

    if (mode < 0.5) {
        outColor = texture(u_Texture, v_UV) * v_Color;
        return;
    }
    if (mode > 5.5) {
        outColor = v_Color;
        return;
    }
    if (mode < 1.5) {
        float d = sdRoundedBox(v_UV, v_RectParams.xy, v_RectParams.z);
        float cov = clamp(0.5 - d / aaWidth(d), 0.0, 1.0);
        if (cov <= 0.0) discard;
        outColor = vec4(v_Color.rgb, v_Color.a * cov);
        return;
    }
    if (mode < 2.5) {
        vec2 halfSize = v_RectParams.xy;
        float rOuter = v_RectParams.z;
        float thickness = v_RectParams.w;

        float dOuter = sdRoundedBox(v_UV, halfSize, rOuter);
        float covOuter = clamp(0.5 - dOuter / aaWidth(dOuter), 0.0, 1.0);
        float cov = covOuter;
        if (thickness < min(halfSize.x, halfSize.y)) {
            vec2 halfInner = max(halfSize - vec2(thickness), vec2(0.0));
            float rInner = max(rOuter - thickness, 0.0);
            float dInner = sdRoundedBox(v_UV, halfInner, rInner);
            float covInner = clamp(0.5 - dInner / aaWidth(dInner), 0.0, 1.0);
            cov = clamp(covOuter - covInner, 0.0, 1.0);
        }
        if (cov <= 0.0) discard;
        outColor = vec4(v_Color.rgb, v_Color.a * cov);
        return;
    }
    if (mode < 3.5) {
        float d = length(v_UV) - v_RectParams.x;
        float cov = clamp(0.5 - d / aaWidth(d), 0.0, 1.0);
        if (cov <= 0.0) discard;
        outColor = vec4(v_Color.rgb, v_Color.a * cov);
        return;
    }
    if (mode < 4.5) {
        float cov = roundedBoxShadow(v_UV, v_RectParams.xy, v_RectParams.z, v_RectParams.w);
        if (cov <= 0.0) discard;
        outColor = vec4(v_Color.rgb, v_Color.a * cov);
        return;
    }

    vec2 halfSize = v_RectParams.xy;
    float topW = v_RectParams.z;
    float rightW = v_RectParams.w;
    float botW = v_ExtraParams.y;
    float leftW = v_ExtraParams.z;

    vec2 qo = abs(v_UV) - halfSize;
    float dOuter = max(qo.x, qo.y);
    float covOuter = clamp(0.5 - dOuter / aaWidth(dOuter), 0.0, 1.0);

    float inMinX = -halfSize.x + leftW;
    float inMaxX =  halfSize.x - rightW;
    float inMinY = -halfSize.y + topW;
    float inMaxY =  halfSize.y - botW;

    float cov = covOuter;
    if (inMaxX > inMinX && inMaxY > inMinY) {
        vec2 inCenter = 0.5 * vec2(inMinX + inMaxX, inMinY + inMaxY);
        vec2 inHalf   = 0.5 * vec2(inMaxX - inMinX, inMaxY - inMinY);
        vec2 qi = abs(v_UV - inCenter) - inHalf;
        float dInner = max(qi.x, qi.y);
        float covInner = clamp(0.5 - dInner / aaWidth(dInner), 0.0, 1.0);
        cov = clamp(covOuter - covInner, 0.0, 1.0);
    }
    if (cov <= 0.0) discard;
    outColor = vec4(v_Color.rgb, v_Color.a * cov);
}