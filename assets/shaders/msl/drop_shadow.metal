#include <metal_stdlib>
using namespace metal;

struct EffectIn {
    float4 position [[position]];
    float2 v_UV;
    float4 v_Color;
};

struct EffectParams {
    float4 shadowColor;
};

fragment float4 fs_main(EffectIn in [[stage_in]],
                        texture2d<float> u_Texture [[texture(0)]],
                        sampler u_Sampler [[sampler(0)]],
                        constant EffectParams& params [[buffer(1)]]) {
    float4 texel = u_Texture.sample(u_Sampler, in.v_UV);
    return float4(params.shadowColor.rgb, texel.a * params.shadowColor.a) * in.v_Color;
}