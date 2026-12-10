Texture2D    u_Texture : register(t0);
SamplerState u_Sampler : register(s0);

struct PSIn {
    float4 pos   : SV_Position;
    float2 uv    : TEXCOORD0;
    float4 color : COLOR0;
};

float4 main(PSIn input) : SV_Target {
    float4 texel = u_Texture.Sample(u_Sampler, input.uv);
    // Warm-to-cool RGB channel rotation matching assets/shaders/hue_shift.fs
    float3 shifted = float3(texel.b, texel.r, texel.g);
    return float4(shifted, texel.a) * input.color;
}