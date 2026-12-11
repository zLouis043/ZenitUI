#version 450

layout(push_constant) uniform FrameConstants {
    mat4 u_Projection;
};

layout(location = 0) in vec2 a_Pos;
layout(location = 1) in vec2 a_UVOrLocal;
layout(location = 2) in vec4 a_Color;
layout(location = 3) in vec4 a_RectParams;
layout(location = 4) in vec4 a_ExtraParams;

layout(location = 0) out vec2 v_UV;
layout(location = 1) out vec4 v_Color;
layout(location = 2) out vec4 v_RectParams;
layout(location = 3) out vec4 v_ExtraParams;

void main() {
    gl_Position = u_Projection * vec4(a_Pos, 0.0, 1.0);
    v_UV = a_UVOrLocal;
    v_Color = a_Color;
    v_RectParams = a_RectParams;
    v_ExtraParams = a_ExtraParams;
}