struct EffectIn {
    @builtin(position) position: vec4<f32>,
    @location(0) v_UV: vec2<f32>,
    @location(1) v_Color: vec4<f32>,
};

@group(0) @binding(1) var u_Sampler: sampler;
@group(0) @binding(2) var u_Texture: texture_2d<f32>;

@fragment
fn fs_main(in: EffectIn) -> @location(0) vec4<f32> {
    let texel = textureSample(u_Texture, u_Sampler, in.v_UV);
    let shifted = vec3<f32>(texel.b, texel.r, texel.g);
    return vec4<f32>(shifted, texel.a) * in.v_Color;
}