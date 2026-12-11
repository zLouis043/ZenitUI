#version 450

layout(set = 0, binding = 0) uniform sampler2D u_Texture;

layout(location = 0) in vec2 v_UV;
layout(location = 1) in vec4 v_Color;

layout(location = 0) out vec4 outColor;

void main() {
    vec4 texel = texture(u_Texture, v_UV);
    vec3 shifted = vec3(texel.b, texel.r, texel.g);
    outColor = vec4(shifted, texel.a) * v_Color;
}