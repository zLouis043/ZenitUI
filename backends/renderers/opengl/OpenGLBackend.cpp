#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#if defined(__APPLE__)
#define GL_SILENCE_DEPRECATION
#include <OpenGL/gl3.h>
#else
#include <GL/gl.h>
#endif

#include "OpenGLBackend.hpp"
#include "Logger.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#ifndef APIENTRY
#if defined(_WIN32)
#define APIENTRY __stdcall
#else
#define APIENTRY
#endif
#endif

// ---- Minimal GL 3.3 Core constants (guarded so they never clash with system headers) ----
#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif
#ifndef GL_MULTISAMPLE
#define GL_MULTISAMPLE 0x809D
#endif
#ifndef GL_TEXTURE0
#define GL_TEXTURE0 0x84C0
#endif
#ifndef GL_ARRAY_BUFFER
#define GL_ARRAY_BUFFER 0x8892
#endif
#ifndef GL_ELEMENT_ARRAY_BUFFER
#define GL_ELEMENT_ARRAY_BUFFER 0x8893
#endif
#ifndef GL_UNIFORM_BUFFER
#define GL_UNIFORM_BUFFER 0x8A11
#endif
#ifndef GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT
#define GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT 0x8A34
#endif
#ifndef GL_STREAM_DRAW
#define GL_STREAM_DRAW 0x88E0
#endif
#ifndef GL_FRAGMENT_SHADER
#define GL_FRAGMENT_SHADER 0x8B30
#endif
#ifndef GL_VERTEX_SHADER
#define GL_VERTEX_SHADER 0x8B31
#endif
#ifndef GL_COMPILE_STATUS
#define GL_COMPILE_STATUS 0x8B81
#endif
#ifndef GL_LINK_STATUS
#define GL_LINK_STATUS 0x8B82
#endif
#ifndef GL_ACTIVE_UNIFORMS
#define GL_ACTIVE_UNIFORMS 0x8B86
#endif
#ifndef GL_FLOAT_VEC2
#define GL_FLOAT_VEC2 0x8B50
#endif
#ifndef GL_FLOAT_VEC3
#define GL_FLOAT_VEC3 0x8B51
#endif
#ifndef GL_FLOAT_VEC4
#define GL_FLOAT_VEC4 0x8B52
#endif
#ifndef GL_FLOAT_MAT4
#define GL_FLOAT_MAT4 0x8B5C
#endif
#ifndef GL_SAMPLER_2D
#define GL_SAMPLER_2D 0x8B5E
#endif
#ifndef GL_INVALID_INDEX
#define GL_INVALID_INDEX 0xFFFFFFFFu
#endif
#ifndef GL_UNIFORM_TYPE
#define GL_UNIFORM_TYPE 0x8A37
#endif
#ifndef GL_UNIFORM_NAME_LENGTH
#define GL_UNIFORM_NAME_LENGTH 0x8A39
#endif
#ifndef GL_UNIFORM_OFFSET
#define GL_UNIFORM_OFFSET 0x8A3B
#endif
#ifndef GL_UNIFORM_BLOCK_DATA_SIZE
#define GL_UNIFORM_BLOCK_DATA_SIZE 0x8A40
#endif
#ifndef GL_UNIFORM_BLOCK_ACTIVE_UNIFORMS
#define GL_UNIFORM_BLOCK_ACTIVE_UNIFORMS 0x8A42
#endif
#ifndef GL_UNIFORM_BLOCK_ACTIVE_UNIFORM_INDICES
#define GL_UNIFORM_BLOCK_ACTIVE_UNIFORM_INDICES 0x8A43
#endif
#ifndef GL_FRAMEBUFFER
#define GL_FRAMEBUFFER 0x8D40
#endif
#ifndef GL_READ_FRAMEBUFFER
#define GL_READ_FRAMEBUFFER 0x8CA8
#endif
#ifndef GL_DRAW_FRAMEBUFFER
#define GL_DRAW_FRAMEBUFFER 0x8CA9
#endif
#ifndef GL_RENDERBUFFER
#define GL_RENDERBUFFER 0x8D41
#endif
#ifndef GL_COLOR_ATTACHMENT0
#define GL_COLOR_ATTACHMENT0 0x8CE0
#endif
#ifndef GL_FRAMEBUFFER_COMPLETE
#define GL_FRAMEBUFFER_COMPLETE 0x8CD5
#endif
#ifndef GL_MAX_SAMPLES
#define GL_MAX_SAMPLES 0x8D57
#endif

namespace ZenitUI
{
	namespace
	{
		using ZenitGLchar = char;
		using ZenitGLintptr = std::ptrdiff_t;
		using ZenitGLsizeiptr = std::ptrdiff_t;

		using PFN_GenVertexArrays = void(APIENTRY *)(GLsizei, GLuint *);
		using PFN_DeleteVertexArrays = void(APIENTRY *)(GLsizei, const GLuint *);
		using PFN_BindVertexArray = void(APIENTRY *)(GLuint);
		using PFN_GenBuffers = void(APIENTRY *)(GLsizei, GLuint *);
		using PFN_DeleteBuffers = void(APIENTRY *)(GLsizei, const GLuint *);
		using PFN_BindBuffer = void(APIENTRY *)(GLenum, GLuint);
		using PFN_BindBufferRange = void(APIENTRY *)(GLenum, GLuint, GLuint, ZenitGLintptr, ZenitGLsizeiptr);
		using PFN_BufferData = void(APIENTRY *)(GLenum, ZenitGLsizeiptr, const void *, GLenum);
		using PFN_BufferSubData = void(APIENTRY *)(GLenum, ZenitGLintptr, ZenitGLsizeiptr, const void *);
		using PFN_EnableVertexAttribArray = void(APIENTRY *)(GLuint);
		using PFN_VertexAttribPointer = void(APIENTRY *)(GLuint, GLint, GLenum, GLboolean, GLsizei, const void *);

		using PFN_CreateShader = GLuint(APIENTRY *)(GLenum);
		using PFN_ShaderSource = void(APIENTRY *)(GLuint, GLsizei, const ZenitGLchar *const *, const GLint *);
		using PFN_CompileShader = void(APIENTRY *)(GLuint);
		using PFN_GetShaderiv = void(APIENTRY *)(GLuint, GLenum, GLint *);
		using PFN_GetShaderInfoLog = void(APIENTRY *)(GLuint, GLsizei, GLsizei *, ZenitGLchar *);
		using PFN_DeleteShader = void(APIENTRY *)(GLuint);

		using PFN_CreateProgram = GLuint(APIENTRY *)(void);
		using PFN_AttachShader = void(APIENTRY *)(GLuint, GLuint);
		using PFN_LinkProgram = void(APIENTRY *)(GLuint);
		using PFN_GetProgramiv = void(APIENTRY *)(GLuint, GLenum, GLint *);
		using PFN_GetProgramInfoLog = void(APIENTRY *)(GLuint, GLsizei, GLsizei *, ZenitGLchar *);
		using PFN_DeleteProgram = void(APIENTRY *)(GLuint);
		using PFN_UseProgram = void(APIENTRY *)(GLuint);
		using PFN_GetUniformLocation = GLint(APIENTRY *)(GLuint, const ZenitGLchar *);
		using PFN_Uniform1i = void(APIENTRY *)(GLint, GLint);
		using PFN_UniformMatrix4fv = void(APIENTRY *)(GLint, GLsizei, GLboolean, const GLfloat *);

		using PFN_GetUniformBlockIndex = GLuint(APIENTRY *)(GLuint, const ZenitGLchar *);
		using PFN_UniformBlockBinding = void(APIENTRY *)(GLuint, GLuint, GLuint);
		using PFN_GetActiveUniformBlockiv = void(APIENTRY *)(GLuint, GLuint, GLenum, GLint *);
		using PFN_GetActiveUniformsiv = void(APIENTRY *)(GLuint, GLsizei, const GLuint *, GLenum, GLint *);
		using PFN_GetActiveUniformName = void(APIENTRY *)(GLuint, GLuint, GLsizei, GLsizei *, ZenitGLchar *);
		using PFN_GetActiveUniform = void(APIENTRY *)(GLuint, GLuint, GLsizei, GLsizei *, GLint *, GLenum *, ZenitGLchar *);

		using PFN_ActiveTexture = void(APIENTRY *)(GLenum);
		using PFN_BlendFuncSeparate = void(APIENTRY *)(GLenum, GLenum, GLenum, GLenum);

		using PFN_GenFramebuffers = void(APIENTRY *)(GLsizei, GLuint *);
		using PFN_DeleteFramebuffers = void(APIENTRY *)(GLsizei, const GLuint *);
		using PFN_BindFramebuffer = void(APIENTRY *)(GLenum, GLuint);
		using PFN_FramebufferTexture2D = void(APIENTRY *)(GLenum, GLenum, GLenum, GLuint, GLint);
		using PFN_CheckFramebufferStatus = GLenum(APIENTRY *)(GLenum);
		using PFN_DrawElementsBaseVertex = void(APIENTRY *)(GLenum, GLsizei, GLenum, const void *, GLint);

		using PFN_GenRenderbuffers = void(APIENTRY *)(GLsizei, GLuint *);
		using PFN_DeleteRenderbuffers = void(APIENTRY *)(GLsizei, const GLuint *);
		using PFN_BindRenderbuffer = void(APIENTRY *)(GLenum, GLuint);
		using PFN_RenderbufferStorageMultisample = void(APIENTRY *)(GLenum, GLsizei, GLenum, GLsizei, GLsizei);
		using PFN_FramebufferRenderbuffer = void(APIENTRY *)(GLenum, GLenum, GLenum, GLuint);
		using PFN_BlitFramebuffer = void(APIENTRY *)(GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLbitfield, GLenum);

		constexpr size_t kInitialVboVertices = 65536;
		constexpr size_t kInitialEboIndices = 196608;
		constexpr size_t kInitialUboBytes = 65536;
		constexpr GLuint kEffectParamsBinding = 1;

		struct GLProcs
		{
			PFN_GenVertexArrays GenVertexArrays{nullptr};
			PFN_DeleteVertexArrays DeleteVertexArrays{nullptr};
			PFN_BindVertexArray BindVertexArray{nullptr};
			PFN_GenBuffers GenBuffers{nullptr};
			PFN_DeleteBuffers DeleteBuffers{nullptr};
			PFN_BindBuffer BindBuffer{nullptr};
			PFN_BindBufferRange BindBufferRange{nullptr};
			PFN_BufferData BufferData{nullptr};
			PFN_BufferSubData BufferSubData{nullptr};
			PFN_EnableVertexAttribArray EnableVertexAttribArray{nullptr};
			PFN_VertexAttribPointer VertexAttribPointer{nullptr};

			PFN_CreateShader CreateShader{nullptr};
			PFN_ShaderSource ShaderSource{nullptr};
			PFN_CompileShader CompileShader{nullptr};
			PFN_GetShaderiv GetShaderiv{nullptr};
			PFN_GetShaderInfoLog GetShaderInfoLog{nullptr};
			PFN_DeleteShader DeleteShader{nullptr};

			PFN_CreateProgram CreateProgram{nullptr};
			PFN_AttachShader AttachShader{nullptr};
			PFN_LinkProgram LinkProgram{nullptr};
			PFN_GetProgramiv GetProgramiv{nullptr};
			PFN_GetProgramInfoLog GetProgramInfoLog{nullptr};
			PFN_DeleteProgram DeleteProgram{nullptr};
			PFN_UseProgram UseProgram{nullptr};
			PFN_GetUniformLocation GetUniformLocation{nullptr};
			PFN_Uniform1i Uniform1i{nullptr};
			PFN_UniformMatrix4fv UniformMatrix4fv{nullptr};

			PFN_GetUniformBlockIndex GetUniformBlockIndex{nullptr};
			PFN_UniformBlockBinding UniformBlockBinding{nullptr};
			PFN_GetActiveUniformBlockiv GetActiveUniformBlockiv{nullptr};
			PFN_GetActiveUniformsiv GetActiveUniformsiv{nullptr};
			PFN_GetActiveUniformName GetActiveUniformName{nullptr};
			PFN_GetActiveUniform GetActiveUniform{nullptr};

			PFN_ActiveTexture ActiveTexture{nullptr};
			PFN_BlendFuncSeparate BlendFuncSeparate{nullptr};

			PFN_GenFramebuffers GenFramebuffers{nullptr};
			PFN_DeleteFramebuffers DeleteFramebuffers{nullptr};
			PFN_BindFramebuffer BindFramebuffer{nullptr};
			PFN_FramebufferTexture2D FramebufferTexture2D{nullptr};
			PFN_CheckFramebufferStatus CheckFramebufferStatus{nullptr};
			PFN_DrawElementsBaseVertex DrawElementsBaseVertex{nullptr};

			PFN_GenRenderbuffers GenRenderbuffers{nullptr};
			PFN_DeleteRenderbuffers DeleteRenderbuffers{nullptr};
			PFN_BindRenderbuffer BindRenderbuffer{nullptr};
			PFN_RenderbufferStorageMultisample RenderbufferStorageMultisample{nullptr};
			PFN_FramebufferRenderbuffer FramebufferRenderbuffer{nullptr};
			PFN_BlitFramebuffer BlitFramebuffer{nullptr};
			bool hasMsaa{false};

			template <typename Fn>
			static bool loadOne(GLProcLoader loader, Fn &out, const char *name, bool required = true)
			{
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wcast-function-type"
#endif
				out = reinterpret_cast<Fn>(loader(name));
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif
				if (!out && required)
					logError("OpenGLBackend", "", 0, 0, std::string("Missing GL entry point: ") + name);
				return out != nullptr;
			}

			bool loadAll(GLProcLoader loader)
			{
				if (!loader)
					return false;

				bool ok = true;
				ok &= loadOne(loader, GenVertexArrays, "glGenVertexArrays");
				ok &= loadOne(loader, DeleteVertexArrays, "glDeleteVertexArrays");
				ok &= loadOne(loader, BindVertexArray, "glBindVertexArray");
				ok &= loadOne(loader, GenBuffers, "glGenBuffers");
				ok &= loadOne(loader, DeleteBuffers, "glDeleteBuffers");
				ok &= loadOne(loader, BindBuffer, "glBindBuffer");
				ok &= loadOne(loader, BindBufferRange, "glBindBufferRange");
				ok &= loadOne(loader, BufferData, "glBufferData");
				ok &= loadOne(loader, BufferSubData, "glBufferSubData");
				ok &= loadOne(loader, EnableVertexAttribArray, "glEnableVertexAttribArray");
				ok &= loadOne(loader, VertexAttribPointer, "glVertexAttribPointer");

				ok &= loadOne(loader, CreateShader, "glCreateShader");
				ok &= loadOne(loader, ShaderSource, "glShaderSource");
				ok &= loadOne(loader, CompileShader, "glCompileShader");
				ok &= loadOne(loader, GetShaderiv, "glGetShaderiv");
				ok &= loadOne(loader, GetShaderInfoLog, "glGetShaderInfoLog");
				ok &= loadOne(loader, DeleteShader, "glDeleteShader");

				ok &= loadOne(loader, CreateProgram, "glCreateProgram");
				ok &= loadOne(loader, AttachShader, "glAttachShader");
				ok &= loadOne(loader, LinkProgram, "glLinkProgram");
				ok &= loadOne(loader, GetProgramiv, "glGetProgramiv");
				ok &= loadOne(loader, GetProgramInfoLog, "glGetProgramInfoLog");
				ok &= loadOne(loader, DeleteProgram, "glDeleteProgram");
				ok &= loadOne(loader, UseProgram, "glUseProgram");
				ok &= loadOne(loader, GetUniformLocation, "glGetUniformLocation");
				ok &= loadOne(loader, Uniform1i, "glUniform1i");
				ok &= loadOne(loader, UniformMatrix4fv, "glUniformMatrix4fv");

				ok &= loadOne(loader, GetUniformBlockIndex, "glGetUniformBlockIndex");
				ok &= loadOne(loader, UniformBlockBinding, "glUniformBlockBinding");
				ok &= loadOne(loader, GetActiveUniformBlockiv, "glGetActiveUniformBlockiv");
				ok &= loadOne(loader, GetActiveUniformsiv, "glGetActiveUniformsiv");
				ok &= loadOne(loader, GetActiveUniformName, "glGetActiveUniformName");
				ok &= loadOne(loader, GetActiveUniform, "glGetActiveUniform");

				ok &= loadOne(loader, ActiveTexture, "glActiveTexture");
				ok &= loadOne(loader, BlendFuncSeparate, "glBlendFuncSeparate");

				ok &= loadOne(loader, GenFramebuffers, "glGenFramebuffers");
				ok &= loadOne(loader, DeleteFramebuffers, "glDeleteFramebuffers");
				ok &= loadOne(loader, BindFramebuffer, "glBindFramebuffer");
				ok &= loadOne(loader, FramebufferTexture2D, "glFramebufferTexture2D");
				ok &= loadOne(loader, CheckFramebufferStatus, "glCheckFramebufferStatus");
				ok &= loadOne(loader, DrawElementsBaseVertex, "glDrawElementsBaseVertex");

				hasMsaa = true;
				hasMsaa &= loadOne(loader, GenRenderbuffers, "glGenRenderbuffers", false);
				hasMsaa &= loadOne(loader, DeleteRenderbuffers, "glDeleteRenderbuffers", false);
				hasMsaa &= loadOne(loader, BindRenderbuffer, "glBindRenderbuffer", false);
				hasMsaa &= loadOne(loader, RenderbufferStorageMultisample, "glRenderbufferStorageMultisample", false);
				hasMsaa &= loadOne(loader, FramebufferRenderbuffer, "glFramebufferRenderbuffer", false);
				hasMsaa &= loadOne(loader, BlitFramebuffer, "glBlitFramebuffer", false);
				return ok;
			}
		};

		// ---- ZenitUI Core 2D Unified Uber-Shader (GLSL 330 Core) ----

		constexpr const char *kUberVertexShader = R"glsl(
#version 330 core
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aUV;
layout(location = 2) in vec4 aColor;
layout(location = 3) in vec4 aRectParams;
layout(location = 4) in vec4 aExtraParams;

uniform mat4 u_Projection;

out vec2 v_UV;
out vec4 v_Color;
out vec4 v_RectParams;
out vec4 v_ExtraParams;

void main() {
    v_UV = aUV;
    v_Color = aColor;
    v_RectParams = aRectParams;
    v_ExtraParams = aExtraParams;
    gl_Position = u_Projection * vec4(aPos, 0.0, 1.0);
}
)glsl";

		constexpr const char *kUberFragmentShader = R"glsl(
#version 330 core
in vec2 v_UV;
in vec4 v_Color;
in vec4 v_RectParams;
in vec4 v_ExtraParams;

uniform sampler2D u_Texture;

out vec4 o_Color;

float sdRoundedBox(vec2 p, vec2 b, float r) {
    vec2 q = abs(p) - b + vec2(r);
    return min(max(q.x, q.y), 0.0) + length(max(q, 0.0)) - r;
}

float aaWidth(float d) {
    return max(length(vec2(dFdx(d), dFdy(d))), 1e-4);
}

vec4 erfApprox(vec4 x) {
    vec4 s = sign(x), a = abs(x);
    x = 1.0 + (0.278393 + (0.230389 + 0.078108 * (a * a)) * a) * a;
    x *= x;
    return s - s / (x * x);
}

float roundedBoxShadowX(float x, float y, float sigma, float corner, vec2 halfSize) {
    float delta = min(halfSize.y - corner - abs(y), 0.0);
    float curved = halfSize.x - corner + sqrt(max(0.0, corner * corner - delta * delta));
    vec2 integral = 0.5 + 0.5 * erfApprox(vec4(x + curved, x - curved, 0.0, 0.0) * (0.70710678 / sigma)).xy;
    return integral.x - integral.y;
}

float roundedBoxShadow(vec2 p, vec2 halfSize, float radius, float sigma) {
    if (sigma < 0.25) {
        float d = sdRoundedBox(p, halfSize, radius);
        return clamp(0.5 - d / aaWidth(d), 0.0, 1.0);
    }
    float corner = min(radius, min(halfSize.x, halfSize.y));
    float low = p.y - halfSize.y;
    float high = p.y + halfSize.y;
    float start = clamp(-3.0 * sigma, low, high);
    float end = clamp(3.0 * sigma, low, high);

    float step = (end - start) * 0.25;
    float y = start + step * 0.5;
    float value = 0.0;
    float invTwoSigmaSq = 1.0 / (2.0 * sigma * sigma);
    float norm = step / (2.50662827 * sigma);

    for (int i = 0; i < 4; ++i) {
        value += roundedBoxShadowX(p.x, p.y - y, sigma, corner, halfSize)
               * exp(-(y * y) * invTwoSigmaSq) * norm;
        y += step;
    }
    return clamp(value, 0.0, 1.0);
}

void main() {
    float mode = v_ExtraParams.x;

    if (mode < 0.5) {
        o_Color = texture(u_Texture, v_UV) * v_Color;
        return;
    }
    if (mode > 5.5) {
        o_Color = v_Color;
        return;
    }
    if (mode < 1.5) {
        float d = sdRoundedBox(v_UV, v_RectParams.xy, v_RectParams.z);
        float cov = clamp(0.5 - d / aaWidth(d), 0.0, 1.0);
        if (cov <= 0.0) discard;
        o_Color = vec4(v_Color.rgb, v_Color.a * cov);
        return;
    }
    if (mode < 2.5) {
        vec2 halfSize = v_RectParams.xy;
        float rOuter = v_RectParams.z;
        float thickness = v_RectParams.w;

        float dOuter = sdRoundedBox(v_UV, halfSize, rOuter);
        float covOuter = clamp(0.5 - dOuter / aaWidth(dOuter), 0.0, 1.0);
        float cov = covOuter;
        if (thickness < min(halfSize.x, halfSize.y)) {
            vec2 halfInner = max(halfSize - vec2(thickness), vec2(0.0));
            float rInner = max(rOuter - thickness, 0.0);
            float dInner = sdRoundedBox(v_UV, halfInner, rInner);
            float covInner = clamp(0.5 - dInner / aaWidth(dInner), 0.0, 1.0);
            cov = clamp(covOuter - covInner, 0.0, 1.0);
        }
        if (cov <= 0.0) discard;
        o_Color = vec4(v_Color.rgb, v_Color.a * cov);
        return;
    }
    if (mode < 3.5) {
        float d = length(v_UV) - v_RectParams.x;
        float cov = clamp(0.5 - d / aaWidth(d), 0.0, 1.0);
        if (cov <= 0.0) discard;
        o_Color = vec4(v_Color.rgb, v_Color.a * cov);
        return;
    }
    if (mode < 4.5) {
        float cov = roundedBoxShadow(v_UV, v_RectParams.xy, v_RectParams.z, v_RectParams.w);
        if (cov <= 0.0) discard;
        o_Color = vec4(v_Color.rgb, v_Color.a * cov);
        return;
    }

    vec2 halfSize = v_RectParams.xy;
    float topW = v_RectParams.z;
    float rightW = v_RectParams.w;
    float botW = v_ExtraParams.y;
    float leftW = v_ExtraParams.z;

    vec2 qo = abs(v_UV) - halfSize;
    float dOuter = max(qo.x, qo.y);
    float covOuter = clamp(0.5 - dOuter / aaWidth(dOuter), 0.0, 1.0);

    float inMinX = -halfSize.x + leftW;
    float inMaxX =  halfSize.x - rightW;
    float inMinY = -halfSize.y + topW;
    float inMaxY =  halfSize.y - botW;

    float cov = covOuter;
    if (inMaxX > inMinX && inMaxY > inMinY) {
        vec2 inCenter = 0.5 * vec2(inMinX + inMaxX, inMinY + inMaxY);
        vec2 inHalf   = 0.5 * vec2(inMaxX - inMinX, inMaxY - inMinY);
        vec2 qi = abs(v_UV - inCenter) - inHalf;
        float dInner = max(qi.x, qi.y);
        float covInner = clamp(0.5 - dInner / aaWidth(dInner), 0.0, 1.0);
        cov = clamp(covOuter - covInner, 0.0, 1.0);
    }
    if (cov <= 0.0) discard;
    o_Color = vec4(v_Color.rgb, v_Color.a * cov);
}
)glsl";

		constexpr const char *kCanonicalEffectVertexShader = R"glsl(
#version 330 core
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aUV;
layout(location = 2) in vec4 aColor;

uniform mat4 u_Projection;

out vec2 v_UV;
out vec4 v_Color;

void main() {
    v_UV = aUV;
    v_Color = aColor;
    gl_Position = u_Projection * vec4(aPos, 0.0, 1.0);
}
)glsl";

		void makeOrthoTopDown(float w, float h, float out[16])
		{
			const float safeW = (w > 0.0f) ? w : 1.0f;
			const float safeH = (h > 0.0f) ? h : 1.0f;
			std::fill(out, out + 16, 0.0f);
			out[0] = 2.0f / safeW;
			out[5] = -2.0f / safeH;
			out[10] = -1.0f;
			out[12] = -1.0f;
			out[13] = 1.0f;
			out[15] = 1.0f;
		}

		bool mapGlUniformType(GLenum glType, UniformFieldType &outType, uint32_t &outSize) noexcept
		{
			switch (glType)
			{
			case GL_FLOAT:
				outType = UniformFieldType::Float;
				outSize = 4;
				return true;
			case GL_FLOAT_VEC2:
				outType = UniformFieldType::Vec2;
				outSize = 8;
				return true;
			case GL_FLOAT_VEC3:
				outType = UniformFieldType::Vec3;
				outSize = 12;
				return true;
			case GL_FLOAT_VEC4:
				outType = UniformFieldType::Vec4;
				outSize = 16;
				return true;
			case GL_INT:
				outType = UniformFieldType::Int;
				outSize = 4;
				return true;
			case GL_FLOAT_MAT4:
				outType = UniformFieldType::Mat4;
				outSize = 64;
				return true;
			default:
				return false;
			}
		}
	} // namespace

	struct OpenGLBackend::Impl
	{
		struct TextureObj
		{
			GLuint glId{0};
			int width{0};
			int height{0};
			bool ownedByTarget{false};
		};

		struct ShaderObj
		{
			GLuint program{0};
			GLint locProjection{-1};
			GLuint effectParamsBlock{GL_INVALID_INDEX};
			uint64_t uploadedProjVersion{0};
		};

		struct TargetObj
		{
			GLuint fbo{0};
			GLuint colorTex{0};
			uint32_t textureHandleId{0};
			GLuint msaaFbo{0};
			GLuint msaaRbo{0};
			int width{0};
			int height{0};
		};

		GLProcs gl;
		bool ready{false};
		GpuCapabilities caps{};
		int targetSamples{1};
		uint64_t projVersion{1};

		GLuint vao{0};
		GLuint vbo{0};
		GLuint ebo{0};
		GLuint effectUbo{0};
		GLuint whiteTex{0};
		ShaderObj uberShader{};

		size_t vboCapacity{kInitialVboVertices};
		size_t eboCapacity{kInitialEboIndices};
		size_t uboCapacity{kInitialUboBytes};
		size_t vboWriteOffset{0};
		size_t eboWriteOffset{0};

		uint32_t nextId{1};
		std::unordered_map<uint32_t, TextureObj> textures;
		std::unordered_map<uint32_t, ShaderObj> shaders;
		std::unordered_map<uint32_t, TargetObj> targets;

		static GLuint drawFbo(const TargetObj &t) noexcept
		{
			return t.msaaFbo ? t.msaaFbo : t.fbo;
		}

		GLuint compileStage(GLenum type, const char *src)
		{
			GLuint s = gl.CreateShader(type);
			gl.ShaderSource(s, 1, &src, nullptr);
			gl.CompileShader(s);
			GLint ok = 0;
			gl.GetShaderiv(s, GL_COMPILE_STATUS, &ok);
			if (!ok)
			{
				char log[1024];
				gl.GetShaderInfoLog(s, sizeof(log), nullptr, log);
				logError("OpenGLBackend", "", 0, 0, std::string("GLSL compile error: ") + log);
				gl.DeleteShader(s);
				return 0;
			}
			return s;
		}

		ShaderObj buildProgram(const char *vsSrc, const char *fsSrc, UniformLayout *outLayout)
		{
			ShaderObj obj;
			GLuint vs = compileStage(GL_VERTEX_SHADER, vsSrc);
			if (!vs)
				return obj;
			GLuint fs = compileStage(GL_FRAGMENT_SHADER, fsSrc);
			if (!fs)
			{
				gl.DeleteShader(vs);
				return obj;
			}

			GLuint prog = gl.CreateProgram();
			gl.AttachShader(prog, vs);
			gl.AttachShader(prog, fs);
			gl.LinkProgram(prog);
			gl.DeleteShader(vs);
			gl.DeleteShader(fs);

			GLint ok = 0;
			gl.GetProgramiv(prog, GL_LINK_STATUS, &ok);
			if (!ok)
			{
				char log[1024];
				gl.GetProgramInfoLog(prog, sizeof(log), nullptr, log);
				logError("OpenGLBackend", "", 0, 0, std::string("GLSL link error: ") + log);
				gl.DeleteProgram(prog);
				return obj;
			}

			obj.program = prog;
			obj.locProjection = gl.GetUniformLocation(prog, "u_Projection");
			obj.effectParamsBlock = gl.GetUniformBlockIndex(prog, "EffectParams");

			gl.UseProgram(prog);

			const GLint locTex0 = gl.GetUniformLocation(prog, "u_Texture");
			if (locTex0 >= 0)
				gl.Uniform1i(locTex0, 0);

			if (obj.effectParamsBlock != GL_INVALID_INDEX)
			{
				gl.UniformBlockBinding(prog, obj.effectParamsBlock, kEffectParamsBinding);

				if (outLayout)
				{
					GLint blockSize = 0;
					gl.GetActiveUniformBlockiv(prog, obj.effectParamsBlock, GL_UNIFORM_BLOCK_DATA_SIZE, &blockSize);
					outLayout->blockSize = static_cast<uint32_t>(std::max(0, blockSize));

					GLint activeCount = 0;
					gl.GetActiveUniformBlockiv(prog, obj.effectParamsBlock, GL_UNIFORM_BLOCK_ACTIVE_UNIFORMS, &activeCount);
					if (activeCount > 0)
					{
						std::vector<GLint> rawIndices(static_cast<size_t>(activeCount), 0);
						gl.GetActiveUniformBlockiv(prog, obj.effectParamsBlock,
												   GL_UNIFORM_BLOCK_ACTIVE_UNIFORM_INDICES, rawIndices.data());

						std::vector<GLuint> uIndices(static_cast<size_t>(activeCount));
						for (int i = 0; i < activeCount; ++i)
							uIndices[static_cast<size_t>(i)] = static_cast<GLuint>(rawIndices[static_cast<size_t>(i)]);

						std::vector<GLint> offsets(static_cast<size_t>(activeCount), 0);
						std::vector<GLint> types(static_cast<size_t>(activeCount), 0);
						std::vector<GLint> nameLens(static_cast<size_t>(activeCount), 0);
						gl.GetActiveUniformsiv(prog, activeCount, uIndices.data(), GL_UNIFORM_OFFSET, offsets.data());
						gl.GetActiveUniformsiv(prog, activeCount, uIndices.data(), GL_UNIFORM_TYPE, types.data());
						gl.GetActiveUniformsiv(prog, activeCount, uIndices.data(), GL_UNIFORM_NAME_LENGTH, nameLens.data());

						for (int i = 0; i < activeCount; ++i)
						{
							const size_t idx = static_cast<size_t>(i);
							UniformFieldType ftype{};
							uint32_t fsize = 0;
							if (!mapGlUniformType(static_cast<GLenum>(types[idx]), ftype, fsize))
								continue;

							std::string uname(static_cast<size_t>(std::max(1, nameLens[idx])), '\0');
							GLsizei written = 0;
							gl.GetActiveUniformName(prog, uIndices[idx],
													static_cast<GLsizei>(uname.size()), &written, uname.data());
							uname.resize(static_cast<size_t>(std::max(0, written)));

							// Strip optional instance block prefix ("EffectParams.field" -> "field")
							if (const size_t dot = uname.find('.'); dot != std::string::npos)
								uname.erase(0, dot + 1);

							outLayout->fields.push_back(UniformFieldDesc{
								std::move(uname),
								static_cast<uint32_t>(std::max(0, offsets[idx])),
								fsize,
								ftype});
						}
					}
				}
			}

			// Reflect extra sampler2D bindings beyond u_Texture (assigned to texture units 1..kMaxExtraEffectTextures)
			GLint totalUniforms = 0;
			gl.GetProgramiv(prog, GL_ACTIVE_UNIFORMS, &totalUniforms);
			uint32_t nextExtraSlot = 0;
			for (GLint i = 0; i < totalUniforms && nextExtraSlot < kMaxExtraEffectTextures; ++i)
			{
				char nameBuf[128];
				GLsizei len = 0;
				GLint size = 0;
				GLenum type = 0;
				gl.GetActiveUniform(prog, static_cast<GLuint>(i), sizeof(nameBuf), &len, &size, &type, nameBuf);
				if (type != GL_SAMPLER_2D || len <= 0)
					continue;
				std::string_view sv(nameBuf, static_cast<size_t>(len));
				if (sv == "u_Texture")
					continue;

				const GLint loc = gl.GetUniformLocation(prog, nameBuf);
				if (loc >= 0)
				{
					gl.Uniform1i(loc, static_cast<GLint>(1u + nextExtraSlot));
					if (outLayout)
						outLayout->extraTextures.push_back(TextureSlotDesc{std::string(sv), nextExtraSlot});
					++nextExtraSlot;
				}
			}

			return obj;
		}
	};

	OpenGLBackend::OpenGLBackend(GLProcLoader loader, int msaaSamples)
		: impl_(std::make_unique<Impl>())
	{
		if (!impl_->gl.loadAll(loader))
			return;

		GLint maxTexSize = 4096;
		glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxTexSize);

		GLint uboAlign = 256;
		glGetIntegerv(GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT, &uboAlign);

		if (impl_->gl.hasMsaa && msaaSamples >= 2)
		{
			GLint maxSamples = 1;
			glGetIntegerv(GL_MAX_SAMPLES, &maxSamples);
			impl_->targetSamples = std::min(msaaSamples, static_cast<int>(maxSamples));
		}

		impl_->uberShader = impl_->buildProgram(kUberVertexShader, kUberFragmentShader, nullptr);
		if (impl_->uberShader.program == 0)
			return;

		impl_->gl.GenVertexArrays(1, &impl_->vao);
		impl_->gl.GenBuffers(1, &impl_->vbo);
		impl_->gl.GenBuffers(1, &impl_->ebo);
		impl_->gl.GenBuffers(1, &impl_->effectUbo);

		impl_->gl.BindVertexArray(impl_->vao);

		impl_->gl.BindBuffer(GL_ARRAY_BUFFER, impl_->vbo);
		impl_->gl.BufferData(GL_ARRAY_BUFFER,
							 static_cast<ZenitGLsizeiptr>(impl_->vboCapacity * sizeof(UberVertex)),
							 nullptr, GL_STREAM_DRAW);

		impl_->gl.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, impl_->ebo);
		impl_->gl.BufferData(GL_ELEMENT_ARRAY_BUFFER,
							 static_cast<ZenitGLsizeiptr>(impl_->eboCapacity * sizeof(uint32_t)),
							 nullptr, GL_STREAM_DRAW);

		impl_->gl.EnableVertexAttribArray(0);
		impl_->gl.VertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(UberVertex),
									  reinterpret_cast<const void *>(offsetof(UberVertex, pos)));
		impl_->gl.EnableVertexAttribArray(1);
		impl_->gl.VertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(UberVertex),
									  reinterpret_cast<const void *>(offsetof(UberVertex, uvOrLocal)));
		impl_->gl.EnableVertexAttribArray(2);
		impl_->gl.VertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(UberVertex),
									  reinterpret_cast<const void *>(offsetof(UberVertex, color)));
		impl_->gl.EnableVertexAttribArray(3);
		impl_->gl.VertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, sizeof(UberVertex),
									  reinterpret_cast<const void *>(offsetof(UberVertex, rectParams)));
		impl_->gl.EnableVertexAttribArray(4);
		impl_->gl.VertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, sizeof(UberVertex),
									  reinterpret_cast<const void *>(offsetof(UberVertex, extraParams)));
		impl_->gl.BindVertexArray(0);

		impl_->gl.BindBuffer(GL_UNIFORM_BUFFER, impl_->effectUbo);
		impl_->gl.BufferData(GL_UNIFORM_BUFFER,
							 static_cast<ZenitGLsizeiptr>(impl_->uboCapacity),
							 nullptr, GL_STREAM_DRAW);
		impl_->gl.BindBuffer(GL_UNIFORM_BUFFER, 0);

		const uint8_t whitePixel[4] = {255, 255, 255, 255};
		glGenTextures(1, &impl_->whiteTex);
		glBindTexture(GL_TEXTURE_2D, impl_->whiteTex);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, whitePixel);
		glBindTexture(GL_TEXTURE_2D, 0);

		impl_->caps.shaderLanguage = ShaderLanguage::GLSL330;
		impl_->caps.supportsEffects = true;
		impl_->caps.supportsNestedTargets = true;
		impl_->caps.supportsTargetSubRect = true;
		impl_->caps.supportsNativeReflection = true;
		impl_->caps.supportsGpuSdf = true;
		impl_->caps.maxTextureSize = static_cast<uint32_t>(std::max(1024, maxTexSize));
		impl_->caps.maxUniformBlockSize = 4096;
		impl_->caps.uniformAlignment = static_cast<uint32_t>(std::max(16, uboAlign));
		impl_->ready = true;
	}

	OpenGLBackend::~OpenGLBackend()
	{
		if (!impl_ || !impl_->ready)
			return;

		for (auto &[id, t] : impl_->targets)
		{
			if (t.colorTex)
				glDeleteTextures(1, &t.colorTex);
			if (t.fbo)
				impl_->gl.DeleteFramebuffers(1, &t.fbo);
			if (t.msaaRbo)
				impl_->gl.DeleteRenderbuffers(1, &t.msaaRbo);
			if (t.msaaFbo)
				impl_->gl.DeleteFramebuffers(1, &t.msaaFbo);
		}
		for (auto &[id, t] : impl_->textures)
		{
			if (!t.ownedByTarget && t.glId)
				glDeleteTextures(1, &t.glId);
		}
		for (auto &[id, s] : impl_->shaders)
		{
			if (s.program)
				impl_->gl.DeleteProgram(s.program);
		}
		if (impl_->whiteTex)
			glDeleteTextures(1, &impl_->whiteTex);
		if (impl_->uberShader.program)
			impl_->gl.DeleteProgram(impl_->uberShader.program);
		if (impl_->effectUbo)
			impl_->gl.DeleteBuffers(1, &impl_->effectUbo);
		if (impl_->ebo)
			impl_->gl.DeleteBuffers(1, &impl_->ebo);
		if (impl_->vbo)
			impl_->gl.DeleteBuffers(1, &impl_->vbo);
		if (impl_->vao)
			impl_->gl.DeleteVertexArrays(1, &impl_->vao);
	}

	bool OpenGLBackend::isReady() const noexcept
	{
		return impl_ && impl_->ready;
	}

	GpuCapabilities OpenGLBackend::capabilities() const
	{
		return impl_ ? impl_->caps : GpuCapabilities{};
	}

	TextureHandle OpenGLBackend::createTexture(int w, int h, const uint8_t *rgbaPixels)
	{
		if (!isReady() || w <= 0 || h <= 0)
			return {};

		std::vector<uint8_t> zeros;
		const uint8_t *data = rgbaPixels;
		if (!data)
		{
			zeros.assign(static_cast<size_t>(w) * static_cast<size_t>(h) * 4u, 0u);
			data = zeros.data();
		}

		GLuint tex = 0;
		glGenTextures(1, &tex);
		glBindTexture(GL_TEXTURE_2D, tex);
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
		glBindTexture(GL_TEXTURE_2D, 0);

		const uint32_t id = impl_->nextId++;
		impl_->textures[id] = {tex, w, h, false};
		return {id, w, h};
	}

	void OpenGLBackend::destroyTexture(TextureHandle t)
	{
		if (!isReady())
			return;
		if (auto it = impl_->textures.find(t.id); it != impl_->textures.end())
		{
			if (!it->second.ownedByTarget && it->second.glId)
				glDeleteTextures(1, &it->second.glId);
			impl_->textures.erase(it);
		}
	}

	TargetHandle OpenGLBackend::createTarget(int w, int h)
	{
		if (!isReady() || w <= 0 || h <= 0)
			return {};

		GLuint tex = 0;
		glGenTextures(1, &tex);
		glBindTexture(GL_TEXTURE_2D, tex);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
		glBindTexture(GL_TEXTURE_2D, 0);

		GLuint fbo = 0;
		impl_->gl.GenFramebuffers(1, &fbo);
		impl_->gl.BindFramebuffer(GL_FRAMEBUFFER, fbo);
		impl_->gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);
		const GLenum status = impl_->gl.CheckFramebufferStatus(GL_FRAMEBUFFER);

		GLuint msaaFbo = 0;
		GLuint msaaRbo = 0;
		if (status == GL_FRAMEBUFFER_COMPLETE && impl_->gl.hasMsaa && impl_->targetSamples >= 2)
		{
			impl_->gl.GenRenderbuffers(1, &msaaRbo);
			impl_->gl.BindRenderbuffer(GL_RENDERBUFFER, msaaRbo);
			impl_->gl.RenderbufferStorageMultisample(GL_RENDERBUFFER, impl_->targetSamples, GL_RGBA8, w, h);
			impl_->gl.BindRenderbuffer(GL_RENDERBUFFER, 0);

			impl_->gl.GenFramebuffers(1, &msaaFbo);
			impl_->gl.BindFramebuffer(GL_FRAMEBUFFER, msaaFbo);
			impl_->gl.FramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, msaaRbo);

			if (impl_->gl.CheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
			{
				impl_->gl.DeleteFramebuffers(1, &msaaFbo);
				impl_->gl.DeleteRenderbuffers(1, &msaaRbo);
				msaaFbo = 0;
				msaaRbo = 0;
			}
		}

		impl_->gl.BindFramebuffer(GL_FRAMEBUFFER, 0);

		if (status != GL_FRAMEBUFFER_COMPLETE)
		{
			logError("OpenGLBackend", "", 0, 0, "Failed to create off-screen FBO");
			impl_->gl.DeleteFramebuffers(1, &fbo);
			glDeleteTextures(1, &tex);
			return {};
		}

		const uint32_t targetId = impl_->nextId++;
		const uint32_t texId = impl_->nextId++;
		impl_->textures[texId] = {tex, w, h, true};
		impl_->targets[targetId] = {fbo, tex, texId, msaaFbo, msaaRbo, w, h};
		return {targetId, w, h};
	}

	void OpenGLBackend::destroyTarget(TargetHandle t)
	{
		if (!isReady())
			return;
		if (auto it = impl_->targets.find(t.id); it != impl_->targets.end())
		{
			impl_->textures.erase(it->second.textureHandleId);
			if (it->second.colorTex)
				glDeleteTextures(1, &it->second.colorTex);
			if (it->second.fbo)
				impl_->gl.DeleteFramebuffers(1, &it->second.fbo);
			if (it->second.msaaRbo)
				impl_->gl.DeleteRenderbuffers(1, &it->second.msaaRbo);
			if (it->second.msaaFbo)
				impl_->gl.DeleteFramebuffers(1, &it->second.msaaFbo);
			impl_->targets.erase(it);
		}
	}

	TextureHandle OpenGLBackend::targetTexture(TargetHandle t) const
	{
		if (!impl_)
			return {};
		if (auto it = impl_->targets.find(t.id); it != impl_->targets.end())
			return {it->second.textureHandleId, it->second.width, it->second.height};
		return {};
	}

	EffectHandle OpenGLBackend::createEffect(const EffectDesc &desc,
											 UniformLayout *outReflectedLayout)
	{
		if (!isReady() || desc.isBinary() || desc.fragmentSource.empty())
			return {};

		const std::string fsStr(desc.fragmentSource);
		const std::string vsStr(desc.vertexSource);
		const char *vsPtr = vsStr.empty() ? kCanonicalEffectVertexShader : vsStr.c_str();

		Impl::ShaderObj sh = impl_->buildProgram(vsPtr, fsStr.c_str(), outReflectedLayout);
		if (sh.program == 0)
			return {};

		const uint32_t id = impl_->nextId++;
		impl_->shaders[id] = std::move(sh);
		return {id};
	}

	void OpenGLBackend::destroyEffect(EffectHandle e)
	{
		if (!isReady())
			return;
		if (auto it = impl_->shaders.find(e.id); it != impl_->shaders.end())
		{
			if (it->second.program)
				impl_->gl.DeleteProgram(it->second.program);
			impl_->shaders.erase(it);
		}
	}

	void OpenGLBackend::submit(const RenderFrameData &frame, void * /*nativeFrameContext*/)
	{
		if (!isReady() || frame.empty())
			return;

		auto &gl = impl_->gl;

		// 1. Upload queued dynamic texture sub-rects before opening any render pass
		if (!frame.uploads.empty())
		{
			gl.ActiveTexture(GL_TEXTURE0);
			glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
			for (const TextureUploadCmd &u : frame.uploads)
			{
				auto it = impl_->textures.find(u.texture.id);
				if (it == impl_->textures.end() || it->second.glId == 0)
					continue;
				const int rx = static_cast<int>(u.region.x);
				const int ry = static_cast<int>(u.region.y);
				const int rw = static_cast<int>(u.region.width);
				const int rh = static_cast<int>(u.region.height);
				if (rx < 0 || ry < 0 || rw <= 0 || rh <= 0 ||
					rx + rw > it->second.width || ry + rh > it->second.height ||
					static_cast<size_t>(u.dataOffset) + u.dataSize > frame.uploadPixels.size())
					continue;

				glBindTexture(GL_TEXTURE_2D, it->second.glId);
				glTexSubImage2D(GL_TEXTURE_2D, 0, rx, ry, rw, rh, GL_RGBA, GL_UNSIGNED_BYTE,
								frame.uploadPixels.data() + u.dataOffset);
			}
		}

		if (frame.passes.empty())
			return;

		// 2. Upload frame vertex, index, and uniform buffers once
		gl.BindVertexArray(impl_->vao);

		size_t vboBase = 0;
		if (!frame.vertices.empty())
		{
			gl.BindBuffer(GL_ARRAY_BUFFER, impl_->vbo);
			const size_t vCount = frame.vertices.size();
			if (vCount > impl_->vboCapacity)
			{
				impl_->vboCapacity = std::max(vCount, impl_->vboCapacity * 2u);
				gl.BufferData(GL_ARRAY_BUFFER,
							  static_cast<ZenitGLsizeiptr>(impl_->vboCapacity * sizeof(UberVertex)),
							  nullptr, GL_STREAM_DRAW);
				impl_->vboWriteOffset = 0;
			}
			else if (impl_->vboWriteOffset + vCount > impl_->vboCapacity)
			{
				gl.BufferData(GL_ARRAY_BUFFER,
							  static_cast<ZenitGLsizeiptr>(impl_->vboCapacity * sizeof(UberVertex)),
							  nullptr, GL_STREAM_DRAW);
				impl_->vboWriteOffset = 0;
			}
			vboBase = impl_->vboWriteOffset;
			gl.BufferSubData(GL_ARRAY_BUFFER,
							 static_cast<ZenitGLsizeiptr>(vboBase * sizeof(UberVertex)),
							 static_cast<ZenitGLsizeiptr>(vCount * sizeof(UberVertex)),
							 frame.vertices.data());
			impl_->vboWriteOffset += vCount;
		}

		size_t eboBase = 0;
		if (!frame.indices.empty())
		{
			gl.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, impl_->ebo);
			const size_t iCount = frame.indices.size();
			if (iCount > impl_->eboCapacity)
			{
				impl_->eboCapacity = std::max(iCount, impl_->eboCapacity * 2u);
				gl.BufferData(GL_ELEMENT_ARRAY_BUFFER,
							  static_cast<ZenitGLsizeiptr>(impl_->eboCapacity * sizeof(uint32_t)),
							  nullptr, GL_STREAM_DRAW);
				impl_->eboWriteOffset = 0;
			}
			else if (impl_->eboWriteOffset + iCount > impl_->eboCapacity)
			{
				gl.BufferData(GL_ELEMENT_ARRAY_BUFFER,
							  static_cast<ZenitGLsizeiptr>(impl_->eboCapacity * sizeof(uint32_t)),
							  nullptr, GL_STREAM_DRAW);
				impl_->eboWriteOffset = 0;
			}
			eboBase = impl_->eboWriteOffset;
			gl.BufferSubData(GL_ELEMENT_ARRAY_BUFFER,
							 static_cast<ZenitGLsizeiptr>(eboBase * sizeof(uint32_t)),
							 static_cast<ZenitGLsizeiptr>(iCount * sizeof(uint32_t)),
							 frame.indices.data());
			impl_->eboWriteOffset += iCount;
		}

		if (!frame.uniformData.empty())
		{
			gl.BindBuffer(GL_UNIFORM_BUFFER, impl_->effectUbo);
			if (frame.uniformData.size() > impl_->uboCapacity)
				impl_->uboCapacity = std::max(frame.uniformData.size(), impl_->uboCapacity * 2u);
			gl.BufferData(GL_UNIFORM_BUFFER,
						  static_cast<ZenitGLsizeiptr>(impl_->uboCapacity),
						  nullptr, GL_STREAM_DRAW);
			gl.BufferSubData(GL_UNIFORM_BUFFER, 0,
							 static_cast<ZenitGLsizeiptr>(frame.uniformData.size()),
							 frame.uniformData.data());
		}

		// 3. Set baseline pipeline state
		glDisable(GL_DEPTH_TEST);
		glDisable(GL_CULL_FACE);
		glDisable(GL_SCISSOR_TEST);
		glEnable(GL_BLEND);
		glEnable(GL_MULTISAMPLE);
		gl.BlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);

		BlendMode curBlend = BlendMode::Alpha;
		bool curScissorEn = false;
		int curScissor[4]{0, 0, 0, 0};
		GLuint curProgram = 0;
		GLuint curTex[1 + kMaxExtraEffectTextures]{};
		int activeUnit = -1;
		float projection[16]{};

		auto bindTexUnit = [&](int unit, GLuint texId)
		{
			if (curTex[unit] == texId)
				return;
			if (activeUnit != unit)
			{
				gl.ActiveTexture(static_cast<GLenum>(GL_TEXTURE0 + unit));
				activeUnit = unit;
			}
			glBindTexture(GL_TEXTURE_2D, texId);
			curTex[unit] = texId;
		};

		auto resolveTex = [&](TextureHandle h) -> GLuint
		{
			if (!h.valid())
				return impl_->whiteTex;
			if (auto it = impl_->textures.find(h.id); it != impl_->textures.end() && it->second.glId != 0)
				return it->second.glId;
			return impl_->whiteTex;
		};

		auto applyBlend = [&](BlendMode mode)
		{
			if (curBlend == mode)
				return;
			curBlend = mode;
			switch (mode)
			{
			case BlendMode::Alpha:
				glEnable(GL_BLEND);
				gl.BlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
				break;
			case BlendMode::Premultiplied:
				glEnable(GL_BLEND);
				gl.BlendFuncSeparate(GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
				break;
			case BlendMode::Replace:
				glDisable(GL_BLEND);
				break;
			}
		};

		// 4. Execute render passes in topological order
		for (const RenderPassCmd &pass : frame.passes)
		{
			const Impl::TargetObj *targetObj = nullptr;
			GLuint fbo = 0;
			if (pass.target.valid())
			{
				auto it = impl_->targets.find(pass.target.id);
				if (it == impl_->targets.end())
					continue;
				targetObj = &it->second;
				fbo = Impl::drawFbo(*targetObj);
			}

			gl.BindFramebuffer(GL_FRAMEBUFFER, fbo);
			glViewport(0, 0, pass.viewportW, pass.viewportH);

			makeOrthoTopDown(pass.projectionW, pass.projectionH, projection);
			++impl_->projVersion;

			if (pass.clear)
			{
				if (curScissorEn)
				{
					glDisable(GL_SCISSOR_TEST);
					curScissorEn = false;
				}
				glClearColor(pass.clearColor.r / 255.0f,
							 pass.clearColor.g / 255.0f,
							 pass.clearColor.b / 255.0f,
							 pass.clearColor.a / 255.0f);
				glClear(GL_COLOR_BUFFER_BIT);
			}

			const uint32_t endDraw = pass.firstDraw + pass.drawCount;
			for (uint32_t di = pass.firstDraw; di < endDraw && di < frame.draws.size(); ++di)
			{
				const DrawCmd &d = frame.draws[di];
				if (d.indexCount == 0)
					continue;

				applyBlend(d.blendMode);

				if (d.scissorEnabled)
				{
					const int sx = static_cast<int>(d.scissorPx.x);
					const int sw = static_cast<int>(d.scissorPx.width);
					const int sh = static_cast<int>(d.scissorPx.height);
					const int sy = (sw <= 0 || sh <= 0)
									   ? 0
									   : (pass.viewportH - (static_cast<int>(d.scissorPx.y) + sh));
					const int finalX = (sw <= 0 || sh <= 0) ? 0 : sx;
					const int finalW = (sw <= 0 || sh <= 0) ? 0 : sw;
					const int finalH = (sw <= 0 || sh <= 0) ? 0 : sh;

					if (!curScissorEn)
					{
						glEnable(GL_SCISSOR_TEST);
						curScissorEn = true;
					}
					if (curScissor[0] != finalX || curScissor[1] != sy ||
						curScissor[2] != finalW || curScissor[3] != finalH)
					{
						glScissor(finalX, sy, finalW, finalH);
						curScissor[0] = finalX;
						curScissor[1] = sy;
						curScissor[2] = finalW;
						curScissor[3] = finalH;
					}
				}
				else if (curScissorEn)
				{
					glDisable(GL_SCISSOR_TEST);
					curScissorEn = false;
				}

				Impl::ShaderObj *sh = &impl_->uberShader;
				if (d.effect.valid())
				{
					if (auto sit = impl_->shaders.find(d.effect.id); sit != impl_->shaders.end())
						sh = &sit->second;
				}

				if (curProgram != sh->program)
				{
					gl.UseProgram(sh->program);
					curProgram = sh->program;
				}
				if (sh->uploadedProjVersion != impl_->projVersion)
				{
					if (sh->locProjection >= 0)
						gl.UniformMatrix4fv(sh->locProjection, 1, GL_FALSE, projection);
					sh->uploadedProjVersion = impl_->projVersion;
				}

				bindTexUnit(0, resolveTex(d.texture));
				for (size_t s = 0; s < kMaxExtraEffectTextures; ++s)
				{
					if (d.extraTextures[s].valid())
						bindTexUnit(static_cast<int>(1 + s), resolveTex(d.extraTextures[s]));
				}

				if (d.effect.valid() && d.uniformSize > 0 &&
					sh->effectParamsBlock != GL_INVALID_INDEX &&
					static_cast<size_t>(d.uniformOffset) + d.uniformSize <= frame.uniformData.size())
				{
					gl.BindBufferRange(GL_UNIFORM_BUFFER, kEffectParamsBinding, impl_->effectUbo,
									   static_cast<ZenitGLintptr>(d.uniformOffset),
									   static_cast<ZenitGLsizeiptr>(d.uniformSize));
				}

				gl.DrawElementsBaseVertex(
					GL_TRIANGLES,
					static_cast<GLsizei>(d.indexCount),
					GL_UNSIGNED_INT,
					reinterpret_cast<const void *>((eboBase + d.firstIndex) * sizeof(uint32_t)),
					static_cast<GLint>(vboBase));
			}

			// Resolve MSAA off-screen FBO into sampleable color texture before next pass reads it
			if (targetObj && targetObj->msaaFbo != 0)
			{
				if (curScissorEn)
				{
					glDisable(GL_SCISSOR_TEST);
					curScissorEn = false;
				}
				gl.BindFramebuffer(GL_READ_FRAMEBUFFER, targetObj->msaaFbo);
				gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, targetObj->fbo);
				gl.BlitFramebuffer(0, 0, targetObj->width, targetObj->height,
								   0, 0, targetObj->width, targetObj->height,
								   GL_COLOR_BUFFER_BIT, GL_NEAREST);
			}
		}

		// 5. Restore clean default GL state
		gl.BindFramebuffer(GL_FRAMEBUFFER, 0);
		if (curScissorEn)
			glDisable(GL_SCISSOR_TEST);
		applyBlend(BlendMode::Alpha);
		gl.BindVertexArray(0);
	}
} // namespace ZenitUI