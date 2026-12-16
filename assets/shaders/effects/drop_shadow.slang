#include "../zenit_common.slang"

ZENIT_EFFECT_PARAMS_BEGIN
    float4 shadowColor;
ZENIT_EFFECT_PARAMS_END

[shader("fragment")]
float4 ZENIT_FS_ENTRY(ZenitEffectIn input) : SV_Target
{
    float4 texel = zenitSampleMain(input.v_UV);
    return float4(shadowColor.rgb, texel.a * shadowColor.a) * input.v_Color;
}