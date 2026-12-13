#include "../zenit_common.slang"

ZENIT_EFFECT_PARAMS_BEGIN
    float2 u_TexSize;
    float2 direction;
    float  radius;
ZENIT_EFFECT_PARAMS_END

[shader("fragment")]
float4 ZENIT_FS_ENTRY(ZenitEffectIn input) : SV_Target
{
    float2 texelStep = direction * (radius * 0.25) / u_TexSize;

    const float w0 = 0.2270270270;
    const float w1 = 0.1945945946;
    const float w2 = 0.1216216216;
    const float w3 = 0.0540540541;
    const float w4 = 0.0162162162;

    float4 sum = zenitSampleMain(input.v_UV) * w0;
    sum += zenitSampleMain(input.v_UV + texelStep * 1.0) * w1;
    sum += zenitSampleMain(input.v_UV - texelStep * 1.0) * w1;
    sum += zenitSampleMain(input.v_UV + texelStep * 2.0) * w2;
    sum += zenitSampleMain(input.v_UV - texelStep * 2.0) * w2;
    sum += zenitSampleMain(input.v_UV + texelStep * 3.0) * w3;
    sum += zenitSampleMain(input.v_UV - texelStep * 3.0) * w3;
    sum += zenitSampleMain(input.v_UV + texelStep * 4.0) * w4;
    sum += zenitSampleMain(input.v_UV - texelStep * 4.0) * w4;

    return sum * input.v_Color;
}