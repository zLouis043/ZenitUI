Texture2D    u_Texture : register(t0);
SamplerState u_Sampler : register(s0);

cbuffer EffectParams : register(b1) {
    float2 u_TexSize;
    float2 direction;
    float  radius;
};

struct PSIn {
    float4 pos   : SV_Position;
    float2 uv    : TEXCOORD0;
    float4 color : COLOR0;
};

float4 main(PSIn input) : SV_Target {
    float2 step = direction * (radius * 0.25) / u_TexSize;

    const float w0 = 0.2270270270;
    const float w1 = 0.1945945946;
    const float w2 = 0.1216216216;
    const float w3 = 0.0540540541;
    const float w4 = 0.0162162162;

    float4 sum = u_Texture.Sample(u_Sampler, input.uv) * w0;
    sum += u_Texture.Sample(u_Sampler, input.uv + step * 1.0) * w1;
    sum += u_Texture.Sample(u_Sampler, input.uv - step * 1.0) * w1;
    sum += u_Texture.Sample(u_Sampler, input.uv + step * 2.0) * w2;
    sum += u_Texture.Sample(u_Sampler, input.uv - step * 2.0) * w2;
    sum += u_Texture.Sample(u_Sampler, input.uv + step * 3.0) * w3;
    sum += u_Texture.Sample(u_Sampler, input.uv - step * 3.0) * w3;
    sum += u_Texture.Sample(u_Sampler, input.uv + step * 4.0) * w4;
    sum += u_Texture.Sample(u_Sampler, input.uv - step * 4.0) * w4;

    return sum * input.color;
}