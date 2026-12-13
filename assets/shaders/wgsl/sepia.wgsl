struct EffectIn {
    @builtin(position) position: vec4<f32>,
    @location(0) v_UV: vec2<f32>,
    @location(1) v_Color: vec4<f32>,
};

struct EffectParams {
    u_TexSize: vec2<f32>,
    amount: f32,
};

@group(0) @binding(1) var u_Sampler: sampler;
@group(0) @binding(2) var u_Texture: texture_2d<f32>;
@group(0) @binding(3) var<uniform> params: EffectParams;

@fragment
fn fs_main(in: EffectIn) -> @location(0) vec4<f32> {
    let texel = textureSample(u_Texture, u_Sampler, in.v_UV);
    let r = texel.r;
    let g = texel.g;
    let b = texel.b;
    let sr = 0.393 * r + 0.769 * g + 0.189 * b;
    let sg = 0.349 * r + 0.686 * g + 0.168 * b;
    let sb = 0.272 * r + 0.534 * g + 0.131 * b;
    let sepia = min(vec3<f32>(sr, sg, sb), vec3<f32>(texel.a, texel.a, texel.a));
    let mixed = mix(texel.rgb, sepia, params.amount);
    return vec4<f32>(mixed, texel.a) * in.v_Color;
}