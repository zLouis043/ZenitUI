#version 330 core

in vec2 v_UV;
in vec4 v_Color;

uniform sampler2D u_Texture;

layout(std140) uniform EffectParams {
    vec2 u_TexSize;
    vec2 direction;
    float radius;
};

out vec4 o_Color;

void main() {
    vec2 step = direction * (radius * 0.25) / u_TexSize;

    const float w0 = 0.2270270270;
    const float w1 = 0.1945945946;
    const float w2 = 0.1216216216;
    const float w3 = 0.0540540541;
    const float w4 = 0.0162162162;

    vec4 sum = texture(u_Texture, v_UV) * w0;
    sum += texture(u_Texture, v_UV + step * 1.0) * w1;
    sum += texture(u_Texture, v_UV - step * 1.0) * w1;
    sum += texture(u_Texture, v_UV + step * 2.0) * w2;
    sum += texture(u_Texture, v_UV - step * 2.0) * w2;
    sum += texture(u_Texture, v_UV + step * 3.0) * w3;
    sum += texture(u_Texture, v_UV - step * 3.0) * w3;
    sum += texture(u_Texture, v_UV + step * 4.0) * w4;
    sum += texture(u_Texture, v_UV - step * 4.0) * w4;

    o_Color = sum * v_Color;
}