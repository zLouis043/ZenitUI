#include <metal_stdlib>
using namespace metal;

struct EffectIn {
    float4 position [[position]];
    float2 v_UV;
    float4 v_Color;
};

struct EffectParams {
    float2 u_TexSize;
    float2 direction;
    float  radius;
};

fragment float4 fs_main(EffectIn in [[stage_in]],
                        texture2d<float> u_Texture [[texture(0)]],
                        sampler u_Sampler [[sampler(0)]],
                        constant EffectParams& params [[buffer(1)]]) {
    float2 texelStep = params.direction * (params.radius * 0.25f) / params.u_TexSize;

    constexpr float w0 = 0.2270270270f;
    constexpr float w1 = 0.1945945946f;
    constexpr float w2 = 0.1216216216f;
    constexpr float w3 = 0.0540540541f;
    constexpr float w4 = 0.0162162162f;

    float4 sum = u_Texture.sample(u_Sampler, in.v_UV) * w0;
    sum += u_Texture.sample(u_Sampler, in.v_UV + texelStep * 1.0f) * w1;
    sum += u_Texture.sample(u_Sampler, in.v_UV - texelStep * 1.0f) * w1;
    sum += u_Texture.sample(u_Sampler, in.v_UV + texelStep * 2.0f) * w2;
    sum += u_Texture.sample(u_Sampler, in.v_UV - texelStep * 2.0f) * w2;
    sum += u_Texture.sample(u_Sampler, in.v_UV + texelStep * 3.0f) * w3;
    sum += u_Texture.sample(u_Sampler, in.v_UV - texelStep * 3.0f) * w3;
    sum += u_Texture.sample(u_Sampler, in.v_UV + texelStep * 4.0f) * w4;
    sum += u_Texture.sample(u_Sampler, in.v_UV - texelStep * 4.0f) * w4;

    return sum * in.v_Color;
}