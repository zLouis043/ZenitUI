Texture2D    u_Texture : register(t0);
SamplerState u_Sampler : register(s0);

cbuffer EffectParams : register(b1) {
    float4 shadowColor;
};

struct PSIn {
    float4 pos   : SV_Position;
    float2 uv    : TEXCOORD0;
    float4 color : COLOR0;
};

float4 main(PSIn input) : SV_Target {
    float4 texel = u_Texture.Sample(u_Sampler, input.uv);
    return float4(shadowColor.rgb, texel.a * shadowColor.a) * input.color;
}