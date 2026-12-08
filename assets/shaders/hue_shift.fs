#version 330 core

in vec2 v_UV;
in vec4 v_Color;

uniform sampler2D u_Texture;

out vec4 o_Color;

void main() {
    vec4 base = texture(u_Texture, v_UV) * v_Color;
    o_Color = vec4(base.b, base.g, base.r, base.a);
}