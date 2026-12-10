#version 330 core

in vec2 v_UV;
in vec4 v_Color;

uniform sampler2D u_Texture;

layout(std140) uniform EffectParams {
    vec4 shadowColor;
};

out vec4 o_Color;

void main() {
    vec4 texel = texture(u_Texture, v_UV);
    o_Color = vec4(shadowColor.rgb, texel.a * shadowColor.a) * v_Color;
}