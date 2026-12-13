struct EffectIn {
    @builtin(position) position: vec4<f32>,
    @location(0) v_UV: vec2<f32>,
    @location(1) v_Color: vec4<f32>,
};

struct EffectParams {
    u_TexSize: vec2<f32>,
    direction: vec2<f32>,
    radius: f32,
};

@group(0) @binding(1) var u_Sampler: sampler;
@group(0) @binding(2) var u_Texture: texture_2d<f32>;
@group(0) @binding(3) var<uniform> params: EffectParams;

@fragment
fn fs_main(in: EffectIn) -> @location(0) vec4<f32> {
    let texelStep = params.direction * (params.radius * 0.25) / params.u_TexSize;

    const w0: f32 = 0.2270270270;
    const w1: f32 = 0.1945945946;
    const w2: f32 = 0.1216216216;
    const w3: f32 = 0.0540540541;
    const w4: f32 = 0.0162162162;

    var sum = textureSample(u_Texture, u_Sampler, in.v_UV) * w0;
    sum = sum + textureSample(u_Texture, u_Sampler, in.v_UV + texelStep * 1.0) * w1;
    sum = sum + textureSample(u_Texture, u_Sampler, in.v_UV - texelStep * 1.0) * w1;
    sum = sum + textureSample(u_Texture, u_Sampler, in.v_UV + texelStep * 2.0) * w2;
    sum = sum + textureSample(u_Texture, u_Sampler, in.v_UV - texelStep * 2.0) * w2;
    sum = sum + textureSample(u_Texture, u_Sampler, in.v_UV + texelStep * 3.0) * w3;
    sum = sum + textureSample(u_Texture, u_Sampler, in.v_UV - texelStep * 3.0) * w3;
    sum = sum + textureSample(u_Texture, u_Sampler, in.v_UV + texelStep * 4.0) * w4;
    sum = sum + textureSample(u_Texture, u_Sampler, in.v_UV - texelStep * 4.0) * w4;

    return sum * in.v_Color;
}