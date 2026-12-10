Texture2D    u_Texture : register(t0);
SamplerState u_Sampler : register(s0);

cbuffer EffectParams : register(b1) {
    float2 u_TexSize;
    float  amount;
};

struct PSIn {
    float4 pos   : SV_Position;
    float2 uv    : TEXCOORD0;
    float4 color : COLOR0;
};

float4 main(PSIn input) : SV_Target {
    float4 texel = u_Texture.Sample(u_Sampler, input.uv);
    float r = texel.r;
    float g = texel.g;
    float b = texel.b;
    float sr = 0.393 * r + 0.769 * g + 0.189 * b;
    float sg = 0.349 * r + 0.686 * g + 0.168 * b;
    float sb = 0.272 * r + 0.534 * g + 0.131 * b;
    float3 sepia = min(float3(sr, sg, sb), float3(texel.a, texel.a, texel.a));
    float3 mixed = lerp(texel.rgb, sepia, amount);
    return float4(mixed, texel.a) * input.color;
}