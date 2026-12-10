#version 330 core

in vec2 v_UV;
in vec4 v_Color;

uniform sampler2D u_Texture;

layout(std140) uniform EffectParams {
    vec2 u_TexSize;
    float amount;
};

out vec4 o_Color;

void main() {
    vec4 texel = texture(u_Texture, v_UV);
    float r = texel.r;
    float g = texel.g;
    float b = texel.b;
    float sr = 0.393 * r + 0.769 * g + 0.189 * b;
    float sg = 0.349 * r + 0.686 * g + 0.168 * b;
    float sb = 0.272 * r + 0.534 * g + 0.131 * b;
    vec3 sepia = min(vec3(sr, sg, sb), vec3(texel.a));
    vec3 mixed = mix(texel.rgb, sepia, amount);
    o_Color = vec4(mixed, texel.a) * v_Color;
}