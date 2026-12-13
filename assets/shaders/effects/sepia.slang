#include "../zenit_common.slang"

ZENIT_EFFECT_PARAMS_BEGIN
    float2 u_TexSize;
    float  amount;
ZENIT_EFFECT_PARAMS_END

[shader("fragment")]
float4 ZENIT_FS_ENTRY(ZenitEffectIn input) : SV_Target
{
    float4 texel = zenitSampleMain(input.v_UV);
    float r = texel.r;
    float g = texel.g;
    float b = texel.b;
    float sr = 0.393 * r + 0.769 * g + 0.189 * b;
    float sg = 0.349 * r + 0.686 * g + 0.168 * b;
    float sb = 0.272 * r + 0.534 * g + 0.131 * b;
    float3 sepia = min(float3(sr, sg, sb), float3(texel.a, texel.a, texel.a));
    float3 mixed = lerp(texel.rgb, sepia, amount);
    return float4(mixed, texel.a) * input.v_Color;
}