#include "../zenit_common.slang"

[shader("fragment")]
float4 ZENIT_FS_ENTRY(ZenitEffectIn input) : SV_Target
{
    float4 texel = zenitSampleMain(input.v_UV);
    float3 shifted = float3(texel.b, texel.r, texel.g);
    return float4(shifted, texel.a) * input.v_Color;
}