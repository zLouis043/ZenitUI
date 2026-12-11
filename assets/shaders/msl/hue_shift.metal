#include <metal_stdlib>
using namespace metal;

struct EffectIn {
    float4 position [[position]];
    float2 v_UV;
    float4 v_Color;
};

fragment float4 fs_main(EffectIn in [[stage_in]],
                        texture2d<float> u_Texture [[texture(0)]],
                        sampler u_Sampler [[sampler(0)]]) {
    float4 texel = u_Texture.sample(u_Sampler, in.v_UV);
    float3 shifted = float3(texel.b, texel.r, texel.g);
    return float4(shifted, texel.a) * in.v_Color;
}