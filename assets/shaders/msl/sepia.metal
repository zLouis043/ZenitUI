#include <metal_stdlib>
using namespace metal;

struct EffectIn {
    float4 position [[position]];
    float2 v_UV;
    float4 v_Color;
};

struct EffectParams {
    float2 u_TexSize;
    float  amount;
};

fragment float4 fs_main(EffectIn in [[stage_in]],
                        texture2d<float> u_Texture [[texture(0)]],
                        sampler u_Sampler [[sampler(0)]],
                        constant EffectParams& params [[buffer(1)]]) {
    float4 texel = u_Texture.sample(u_Sampler, in.v_UV);
    float r = texel.r;
    float g = texel.g;
    float b = texel.b;
    float sr = 0.393f * r + 0.769f * g + 0.189f * b;
    float sg = 0.349f * r + 0.686f * g + 0.168f * b;
    float sb = 0.272f * r + 0.534f * g + 0.131f * b;
    float3 sepia = min(float3(sr, sg, sb), float3(texel.a));
    float3 mixed = mix(texel.rgb, sepia, params.amount);
    return float4(mixed, texel.a) * in.v_Color;
}