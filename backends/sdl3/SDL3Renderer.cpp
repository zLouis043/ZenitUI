#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#endif

#include "SDL3Renderer.hpp"
#include "Geometry2D.hpp"
#include "Logger.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_opengl.h>
#include <SDL3/SDL_opengl_glext.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <vector>

namespace ZenitUI
{
	namespace
	{
		constexpr size_t kMaxBatchVertices = 16384;
		constexpr size_t kMaxBatchIndices = 49152;
		constexpr size_t kVboRingVertices = 65536;
		constexpr size_t kEboRingIndices = 196608;

		// Mode IDs encoded in UberVertex::extraParams.x
		constexpr float kModeTextured      = 0.0f;
		constexpr float kModeRoundedFill   = 1.0f;
		constexpr float kModeRoundedStroke = 2.0f;
		constexpr float kModeCircleFill    = 3.0f;
		constexpr float kModeBoxShadow     = 4.0f;
		constexpr float kModePerSideBorder = 5.0f;
		constexpr float kModeSolid         = 6.0f;

		struct UberVertex
		{
			Vec2 pos;          // loc 0: transformed logical coordinates
			Vec2 uvOrLocal;    // loc 1: texture UV (mode 0) or centered local px (modes 1..5)
			Color color;       // loc 2: RGBA8 normalized
			Vec4 rectParams;   // loc 3: shape-dependent parameters
			Vec4 extraParams;  // loc 4: (mode, borderBottom, borderLeft, 0)
		};

		static_assert(std::is_trivially_copyable_v<UberVertex>,
					  "UberVertex must be trivially copyable for fast batch upload");

		struct TransparentStringHash
		{
			using is_transparent = void;

			size_t operator()(std::string_view sv) const noexcept
			{
				return std::hash<std::string_view>{}(sv);
			}
			size_t operator()(const std::string &s) const noexcept
			{
				return std::hash<std::string_view>{}(s);
			}
			size_t operator()(const char *s) const noexcept
			{
				return std::hash<std::string_view>{}(s);
			}
		};

		bool isLegacyRaylibFragment(std::string_view fs)
		{
			return fs.find("fragTexCoord") != std::string_view::npos ||
				   fs.find("texture0") != std::string_view::npos ||
				   fs.find("colDiffuse") != std::string_view::npos;
		}

		struct GLProcs
		{
			PFNGLGENVERTEXARRAYSPROC GenVertexArrays{nullptr};
			PFNGLDELETEVERTEXARRAYSPROC DeleteVertexArrays{nullptr};
			PFNGLBINDVERTEXARRAYPROC BindVertexArray{nullptr};
			PFNGLGENBUFFERSPROC GenBuffers{nullptr};
			PFNGLDELETEBUFFERSPROC DeleteBuffers{nullptr};
			PFNGLBINDBUFFERPROC BindBuffer{nullptr};
			PFNGLBUFFERDATAPROC BufferData{nullptr};
			PFNGLBUFFERSUBDATAPROC BufferSubData{nullptr};
			PFNGLENABLEVERTEXATTRIBARRAYPROC EnableVertexAttribArray{nullptr};
			PFNGLVERTEXATTRIBPOINTERPROC VertexAttribPointer{nullptr};

			PFNGLCREATESHADERPROC CreateShader{nullptr};
			PFNGLSHADERSOURCEPROC ShaderSource{nullptr};
			PFNGLCOMPILESHADERPROC CompileShader{nullptr};
			PFNGLGETSHADERIVPROC GetShaderiv{nullptr};
			PFNGLGETSHADERINFOLOGPROC GetShaderInfoLog{nullptr};
			PFNGLDELETESHADERPROC DeleteShader{nullptr};

			PFNGLCREATEPROGRAMPROC CreateProgram{nullptr};
			PFNGLATTACHSHADERPROC AttachShader{nullptr};
			PFNGLLINKPROGRAMPROC LinkProgram{nullptr};
			PFNGLGETPROGRAMIVPROC GetProgramiv{nullptr};
			PFNGLGETPROGRAMINFOLOGPROC GetProgramInfoLog{nullptr};
			PFNGLDELETEPROGRAMPROC DeleteProgram{nullptr};
			PFNGLUSEPROGRAMPROC UseProgram{nullptr};
			PFNGLGETUNIFORMLOCATIONPROC GetUniformLocation{nullptr};
			PFNGLUNIFORM1IPROC Uniform1i{nullptr};
			PFNGLUNIFORM1FPROC Uniform1f{nullptr};
			PFNGLUNIFORM2FVPROC Uniform2fv{nullptr};
			PFNGLUNIFORM3FVPROC Uniform3fv{nullptr};
			PFNGLUNIFORM4FVPROC Uniform4fv{nullptr};
			PFNGLUNIFORMMATRIX4FVPROC UniformMatrix4fv{nullptr};

			PFNGLACTIVETEXTUREPROC ActiveTexture{nullptr};
			PFNGLBLENDFUNCSEPARATEPROC BlendFuncSeparate{nullptr};

			PFNGLGENFRAMEBUFFERSPROC GenFramebuffers{nullptr};
			PFNGLDELETEFRAMEBUFFERSPROC DeleteFramebuffers{nullptr};
			PFNGLBINDFRAMEBUFFERPROC BindFramebuffer{nullptr};
			PFNGLFRAMEBUFFERTEXTURE2DPROC FramebufferTexture2D{nullptr};
			PFNGLCHECKFRAMEBUFFERSTATUSPROC CheckFramebufferStatus{nullptr};
			PFNGLDRAWELEMENTSBASEVERTEXPROC DrawElementsBaseVertex{nullptr};

			PFNGLGENRENDERBUFFERSPROC GenRenderbuffers{nullptr};
			PFNGLDELETERENDERBUFFERSPROC DeleteRenderbuffers{nullptr};
			PFNGLBINDRENDERBUFFERPROC BindRenderbuffer{nullptr};
			PFNGLRENDERBUFFERSTORAGEMULTISAMPLEPROC RenderbufferStorageMultisample{nullptr};
			PFNGLFRAMEBUFFERRENDERBUFFERPROC FramebufferRenderbuffer{nullptr};
			PFNGLBLITFRAMEBUFFERPROC BlitFramebuffer{nullptr};
			bool hasMsaa{false};

			template <typename Fn>
			static bool loadOne(Fn &out, const char *name)
			{
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wcast-function-type"
#endif
				out = reinterpret_cast<Fn>(SDL_GL_GetProcAddress(name));
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif
				if (!out)
					logError("SDL3Renderer", "", 0, 0, std::string("Missing GL entry point: ") + name);
				return out != nullptr;
			}

			bool loadAll()
			{
				bool ok = true;
				ok &= loadOne(GenVertexArrays, "glGenVertexArrays");
				ok &= loadOne(DeleteVertexArrays, "glDeleteVertexArrays");
				ok &= loadOne(BindVertexArray, "glBindVertexArray");
				ok &= loadOne(GenBuffers, "glGenBuffers");
				ok &= loadOne(DeleteBuffers, "glDeleteBuffers");
				ok &= loadOne(BindBuffer, "glBindBuffer");
				ok &= loadOne(BufferData, "glBufferData");
				ok &= loadOne(BufferSubData, "glBufferSubData");
				ok &= loadOne(EnableVertexAttribArray, "glEnableVertexAttribArray");
				ok &= loadOne(VertexAttribPointer, "glVertexAttribPointer");

				ok &= loadOne(CreateShader, "glCreateShader");
				ok &= loadOne(ShaderSource, "glShaderSource");
				ok &= loadOne(CompileShader, "glCompileShader");
				ok &= loadOne(GetShaderiv, "glGetShaderiv");
				ok &= loadOne(GetShaderInfoLog, "glGetShaderInfoLog");
				ok &= loadOne(DeleteShader, "glDeleteShader");

				ok &= loadOne(CreateProgram, "glCreateProgram");
				ok &= loadOne(AttachShader, "glAttachShader");
				ok &= loadOne(LinkProgram, "glLinkProgram");
				ok &= loadOne(GetProgramiv, "glGetProgramiv");
				ok &= loadOne(GetProgramInfoLog, "glGetProgramInfoLog");
				ok &= loadOne(DeleteProgram, "glDeleteProgram");
				ok &= loadOne(UseProgram, "glUseProgram");
				ok &= loadOne(GetUniformLocation, "glGetUniformLocation");
				ok &= loadOne(Uniform1i, "glUniform1i");
				ok &= loadOne(Uniform1f, "glUniform1f");
				ok &= loadOne(Uniform2fv, "glUniform2fv");
				ok &= loadOne(Uniform3fv, "glUniform3fv");
				ok &= loadOne(Uniform4fv, "glUniform4fv");
				ok &= loadOne(UniformMatrix4fv, "glUniformMatrix4fv");

				ok &= loadOne(ActiveTexture, "glActiveTexture");
				ok &= loadOne(BlendFuncSeparate, "glBlendFuncSeparate");

				ok &= loadOne(GenFramebuffers, "glGenFramebuffers");
				ok &= loadOne(DeleteFramebuffers, "glDeleteFramebuffers");
				ok &= loadOne(BindFramebuffer, "glBindFramebuffer");
				ok &= loadOne(FramebufferTexture2D, "glFramebufferTexture2D");
				ok &= loadOne(CheckFramebufferStatus, "glCheckFramebufferStatus");
				ok &= loadOne(DrawElementsBaseVertex, "glDrawElementsBaseVertex");

				hasMsaa = true;
				hasMsaa &= loadOne(GenRenderbuffers, "glGenRenderbuffers");
				hasMsaa &= loadOne(DeleteRenderbuffers, "glDeleteRenderbuffers");
				hasMsaa &= loadOne(BindRenderbuffer, "glBindRenderbuffer");
				hasMsaa &= loadOne(RenderbufferStorageMultisample, "glRenderbufferStorageMultisample");
				hasMsaa &= loadOne(FramebufferRenderbuffer, "glFramebufferRenderbuffer");
				hasMsaa &= loadOne(BlitFramebuffer, "glBlitFramebuffer");
				return ok;
			}
		};

		// ---- ZenitUI Core 2D Unified Uber-Shader (Text/Textures + SDF + Analytical Shadows) ----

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

    // Mode 0: Textured / Text glyph atlas
    if (mode < 0.5) {
        o_Color = texture(u_Texture, v_UV) * v_Color;
        return;
    }

    // Mode 6: Solid untextured geometry (zero texture dependency)
    if (mode > 5.5) {
        o_Color = v_Color;
        return;
    }

    // Mode 1: Rounded rectangle fill
    if (mode < 1.5) {
        float d = sdRoundedBox(v_UV, v_RectParams.xy, v_RectParams.z);
        float cov = clamp(0.5 - d / aaWidth(d), 0.0, 1.0);
        if (cov <= 0.0) discard;
        o_Color = vec4(v_Color.rgb, v_Color.a * cov);
        return;
    }

    // Mode 2: Rounded rectangle stroke (inward CSS border-box)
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

    // Mode 3: Circle fill
    if (mode < 3.5) {
        float d = length(v_UV) - v_RectParams.x;
        float cov = clamp(0.5 - d / aaWidth(d), 0.0, 1.0);
        if (cov <= 0.0) discard;
        o_Color = vec4(v_Color.rgb, v_Color.a * cov);
        return;
    }

    // Mode 4: Analytical Gaussian rounded box shadow
    if (mode < 4.5) {
        float cov = roundedBoxShadow(v_UV, v_RectParams.xy, v_RectParams.z, v_RectParams.w);
        if (cov <= 0.0) discard;
        o_Color = vec4(v_Color.rgb, v_Color.a * cov);
        return;
    }

    // Mode 5: Sharp per-side rectangular border (top, right, bottom, left)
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

		// ---- Default vertex shaders for custom / filter effects (share same VAO locations 0..2) ----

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

		constexpr const char *kLegacyEffectVertexShader = R"glsl(
#version 330 core
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aTexCoord;
layout(location = 2) in vec4 aColor;

uniform mat4 uProjection;

out vec2 fragTexCoord;
out vec4 fragColor;

void main() {
    fragTexCoord = aTexCoord;
    fragColor = aColor;
    gl_Position = uProjection * vec4(aPos, 0.0, 1.0);
}
)glsl";

		Rect intersectRect(const Rect &a, const Rect &b)
		{
			const float x1 = std::max(a.x, b.x);
			const float y1 = std::max(a.y, b.y);
			const float x2 = std::min(a.x + a.width, b.x + b.width);
			const float y2 = std::min(a.y + a.height, b.y + b.height);
			return {x1, y1, std::max(0.0f, x2 - x1), std::max(0.0f, y2 - y1)};
		}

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
	} // namespace

	struct SDL3Renderer::Impl
	{
		struct TextureObj
		{
			GLuint glId{0};
			int width{0};
			int height{0};
		};

		using UniformCache = std::unordered_map<
			std::string, GLint, TransparentStringHash, std::equal_to<>>;

		struct ShaderObj
		{
			GLuint program{0};
			GLint locProjection{-1};
			GLint locTexture{-1};
			GLint locColDiffuse{-1};
			uint64_t uploadedProjVersion{0};
			UniformCache uniforms;
		};

		struct TargetObj
		{
			GLuint fbo{0};		// Resolve FBO (colorTex)
			GLuint colorTex{0}; // Single-sample RGBA8 texture
			GLuint msaaFbo{0};	// Multisample FBO drawn into during pushTarget
			GLuint msaaRbo{0};	// Multisample RGBA8 renderbuffer
			int width{0};
			int height{0};
		};

		struct TargetState
		{
			TargetHandle target{};
			bool clipActive{false};
			Rect currentClip{0, 0, 0, 0};
			std::vector<Rect> clipStack;
			std::vector<Transform2D> transformStack;
			int targetW{0};
			int targetH{0};
		};

		SDL_Window *window{nullptr};
		GLProcs gl;
		bool ready{false};
		GeometryMode geoMode{GeometryMode::GpuSdf};

		GLuint vao{0};
		GLuint vbo{0};
		GLuint ebo{0};
		GLuint whiteTex{0};
		ShaderObj uberShader{};

		std::vector<UberVertex> vertexBatch;
		std::vector<uint32_t> indexBatch;
		GLuint batchTex{0}; // 0 means "no texture bound yet in this batch (only SDF/solid so far)"
		size_t vboWriteOffset{0};
		size_t eboWriteOffset{0};

		GLuint boundProgram{0};
		GLuint boundTexture{0};
		bool vaoBound{false};
		bool vboBound{false};
		bool activeTexUnit0{false};
		bool scissorEnabled{false};
		BlendMode blendMode{BlendMode::Alpha};
		int scissorBox[4]{0, 0, 0, 0};
		int cachedVpW{0};
		int cachedVpH{0};
		float cachedProjW{-1.0f};
		float cachedProjH{-1.0f};
		uint64_t projectionVersion{1};
		float activeProjection[16]{};

		uint32_t nextId{1};
		std::unordered_map<uint32_t, TextureObj> textures;
		std::unordered_map<uint32_t, ShaderObj> shaders;
		std::unordered_map<uint32_t, TargetObj> targets;

		std::vector<TargetState> targetStates;
		std::vector<Rect> clipStack;
		std::vector<Transform2D> transformStack;
		std::vector<EffectHandle> effectStack;

		bool clipActive{false};
		Rect currentClip{0, 0, 0, 0};
		float dpiScale{1.0f};
		int fbWidth{1};
		int fbHeight{1};

		bool insideTarget{false};
		TargetHandle currentTarget{};
		int currentTargetW{0};
		int currentTargetH{0};

		int targetSamples{1};

		static GLuint drawFbo(const TargetObj &t) noexcept
		{
			return t.msaaFbo ? t.msaaFbo : t.fbo;
		}

		bool canUseGpuSdf() const noexcept
		{
			return ready && geoMode == GeometryMode::GpuSdf && effectStack.empty();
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
				logError("SDL3Renderer", "", 0, 0, std::string("GLSL compile error: ") + log);
				gl.DeleteShader(s);
				return 0;
			}
			return s;
		}

		ShaderObj buildShaderProgram(const char *vsSrc, const char *fsSrc)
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
				logError("SDL3Renderer", "", 0, 0, std::string("GLSL link error: ") + log);
				gl.DeleteProgram(prog);
				return obj;
			}

			obj.program = prog;
			obj.locProjection = gl.GetUniformLocation(prog, "u_Projection");
			if (obj.locProjection < 0)
				obj.locProjection = gl.GetUniformLocation(prog, "uProjection");

			obj.locTexture = gl.GetUniformLocation(prog, "u_Texture");
			if (obj.locTexture < 0)
				obj.locTexture = gl.GetUniformLocation(prog, "texture0");

			obj.locColDiffuse = gl.GetUniformLocation(prog, "colDiffuse");

			gl.UseProgram(prog);
			boundProgram = prog;
			if (obj.locTexture >= 0)
				gl.Uniform1i(obj.locTexture, 0);
			if (obj.locColDiffuse >= 0)
			{
				constexpr float kWhite[4] = {1.0f, 1.0f, 1.0f, 1.0f};
				gl.Uniform4fv(obj.locColDiffuse, 1, kWhite);
			}
			return obj;
		}

		GLint uniformLoc(ShaderObj &sh, const char *name)
		{
			if (auto it = sh.uniforms.find(std::string_view(name)); it != sh.uniforms.end())
				return it->second;
			const GLint loc = gl.GetUniformLocation(sh.program, name);
			sh.uniforms.emplace(name, loc);
			return loc;
		}

		ShaderObj &currentShaderObj()
		{
			if (!effectStack.empty())
			{
				if (auto it = shaders.find(effectStack.back().id); it != shaders.end())
					return it->second;
			}
			return uberShader;
		}

		void bindActiveProgramUniforms()
		{
			ShaderObj &sh = currentShaderObj();
			if (boundProgram != sh.program)
			{
				gl.UseProgram(sh.program);
				boundProgram = sh.program;
			}
			if (sh.uploadedProjVersion != projectionVersion)
			{
				if (sh.locProjection >= 0)
					gl.UniformMatrix4fv(sh.locProjection, 1, GL_FALSE, activeProjection);
				sh.uploadedProjVersion = projectionVersion;
			}
		}

		void updateProjectionAndViewport()
		{
			const int vpW = insideTarget ? currentTargetW : fbWidth;
			const int vpH = insideTarget ? currentTargetH : fbHeight;
			const float projW = insideTarget ? static_cast<float>(currentTargetW)
											 : (static_cast<float>(fbWidth) / dpiScale);
			const float projH = insideTarget ? static_cast<float>(currentTargetH)
											 : (static_cast<float>(fbHeight) / dpiScale);

			if (cachedVpW != vpW || cachedVpH != vpH)
			{
				glViewport(0, 0, vpW, vpH);
				cachedVpW = vpW;
				cachedVpH = vpH;
			}
			if (cachedProjW != projW || cachedProjH != projH)
			{
				makeOrthoTopDown(projW, projH, activeProjection);
				cachedProjW = projW;
				cachedProjH = projH;
				++projectionVersion;
			}
		}

		void flush()
		{
			if (indexBatch.empty() || vertexBatch.empty() || !ready)
				return;

			bindActiveProgramUniforms();

			const GLuint targetTex = batchTex ? batchTex : whiteTex;
			if (!activeTexUnit0)
			{
				gl.ActiveTexture(GL_TEXTURE0);
				activeTexUnit0 = true;
			}
			if (boundTexture != targetTex)
			{
				glBindTexture(GL_TEXTURE_2D, targetTex);
				boundTexture = targetTex;
			}

			if (!vaoBound)
			{
				gl.BindVertexArray(vao);
				vaoBound = true;
			}
			if (!vboBound)
			{
				gl.BindBuffer(GL_ARRAY_BUFFER, vbo);
				vboBound = true;
			}

			const size_t vCount = vertexBatch.size();
			if (vboWriteOffset + vCount > kVboRingVertices)
			{
				gl.BufferData(GL_ARRAY_BUFFER,
							  static_cast<GLsizeiptr>(kVboRingVertices * sizeof(UberVertex)),
							  nullptr,
							  GL_STREAM_DRAW);
				vboWriteOffset = 0;
			}
			gl.BufferSubData(GL_ARRAY_BUFFER,
							 static_cast<GLsizeiptr>(vboWriteOffset * sizeof(UberVertex)),
							 static_cast<GLsizeiptr>(vCount * sizeof(UberVertex)),
							 vertexBatch.data());

			const size_t iCount = indexBatch.size();
			if (eboWriteOffset + iCount > kEboRingIndices)
			{
				gl.BufferData(GL_ELEMENT_ARRAY_BUFFER,
							  static_cast<GLsizeiptr>(kEboRingIndices * sizeof(uint32_t)),
							  nullptr,
							  GL_STREAM_DRAW);
				eboWriteOffset = 0;
			}
			gl.BufferSubData(GL_ELEMENT_ARRAY_BUFFER,
							 static_cast<GLsizeiptr>(eboWriteOffset * sizeof(uint32_t)),
							 static_cast<GLsizeiptr>(iCount * sizeof(uint32_t)),
							 indexBatch.data());

			gl.DrawElementsBaseVertex(
				GL_TRIANGLES,
				static_cast<GLsizei>(iCount),
				GL_UNSIGNED_INT,
				reinterpret_cast<const void *>(eboWriteOffset * sizeof(uint32_t)),
				static_cast<GLint>(vboWriteOffset));

			vboWriteOffset += vCount;
			eboWriteOffset += iCount;
			vertexBatch.clear();
			indexBatch.clear();
			batchTex = 0;
		}

		// Ensure capacity for texture-sampling draws (mode 0 / custom effects).
		// Adopts `tex` without flushing if the current batch only holds SDF/solid draws (`batchTex == 0`).
		void ensureBatch(GLuint tex, size_t addVerts, size_t addIndices)
		{
			const GLuint resolved = tex ? tex : whiteTex;
			if ((batchTex != 0 && batchTex != resolved) ||
				vertexBatch.size() + addVerts > kMaxBatchVertices ||
				indexBatch.size() + addIndices > kMaxBatchIndices)
			{
				flush();
			}
			batchTex = resolved;
		}

		// Ensure capacity for SDF/solid draws (modes 1..6): never breaks active texture batch!
		void ensureBatchNoTex(size_t addVerts, size_t addIndices)
		{
			if (vertexBatch.size() + addVerts > kMaxBatchVertices ||
				indexBatch.size() + addIndices > kMaxBatchIndices)
			{
				flush();
			}
		}

		Vec2 transformPoint(Vec2 p) const
		{
			for (auto it = transformStack.rbegin(); it != transformStack.rend(); ++it)
				p = applyTransform(*it, p);
			return p;
		}

		void pushUberVertex(Vec2 p, Vec2 uv, Color c, Vec4 rectParams, Vec4 extraParams)
		{
			if (!transformStack.empty())
				p = transformPoint(p);
			vertexBatch.push_back(UberVertex{p, uv, c, rectParams, extraParams});
		}

		void pushQuadIndices(uint32_t base)
		{
			indexBatch.push_back(base + 0);
			indexBatch.push_back(base + 3);
			indexBatch.push_back(base + 2);
			indexBatch.push_back(base + 0);
			indexBatch.push_back(base + 2);
			indexBatch.push_back(base + 1);
		}

		void pushTexturedQuad(Rect dst, float u0, float v0, float u1, float v1, Color c, GLuint tex)
		{
			if (dst.width <= 0.0f || dst.height <= 0.0f || c.a == 0)
				return;
			ensureBatch(tex, 4, 6);

			const uint32_t base = static_cast<uint32_t>(vertexBatch.size());
			constexpr Vec4 z4{0.0f, 0.0f, 0.0f, 0.0f};
			pushUberVertex({dst.x, dst.y}, {u0, v0}, c, z4, z4);
			pushUberVertex({dst.x + dst.width, dst.y}, {u1, v0}, c, z4, z4);
			pushUberVertex({dst.x + dst.width, dst.y + dst.height}, {u1, v1}, c, z4, z4);
			pushUberVertex({dst.x, dst.y + dst.height}, {u0, v1}, c, z4, z4);
			pushQuadIndices(base);
		}

		void pushSdfQuad(Rect logicalRect, float pad, Color c, Vec4 rectParams, Vec4 extraParams)
		{
			if (logicalRect.width <= 0.0f || logicalRect.height <= 0.0f || c.a == 0)
				return;
			ensureBatchNoTex(4, 6);

			const float hw = logicalRect.width * 0.5f;
			const float hh = logicalRect.height * 0.5f;
			const float cx = logicalRect.x + hw;
			const float cy = logicalRect.y + hh;
			const float ex = hw + pad;
			const float ey = hh + pad;

			const uint32_t base = static_cast<uint32_t>(vertexBatch.size());
			pushUberVertex({cx - ex, cy - ey}, {-ex, -ey}, c, rectParams, extraParams);
			pushUberVertex({cx + ex, cy - ey}, {+ex, -ey}, c, rectParams, extraParams);
			pushUberVertex({cx + ex, cy + ey}, {+ex, +ey}, c, rectParams, extraParams);
			pushUberVertex({cx - ex, cy + ey}, {-ex, +ey}, c, rectParams, extraParams);
			pushQuadIndices(base);
		}

		Rect transformClipToScreen(const Rect &local) const
		{
			if (transformStack.empty())
				return local;

			Vec2 corners[4] = {
				transformPoint({local.x, local.y}),
				transformPoint({local.x + local.width, local.y}),
				transformPoint({local.x, local.y + local.height}),
				transformPoint({local.x + local.width, local.y + local.height})};

			float minX = corners[0].x, maxX = corners[0].x;
			float minY = corners[0].y, maxY = corners[0].y;
			for (int i = 1; i < 4; ++i)
			{
				minX = std::min(minX, corners[i].x);
				maxX = std::max(maxX, corners[i].x);
				minY = std::min(minY, corners[i].y);
				maxY = std::max(maxY, corners[i].y);
			}
			return {minX, minY, maxX - minX, maxY - minY};
		}

		void disableScissor()
		{
			if (scissorEnabled)
			{
				glDisable(GL_SCISSOR_TEST);
				scissorEnabled = false;
			}
		}

		void applyScissor(const Rect &clip)
		{
			const float scale = insideTarget ? 1.0f : dpiScale;
			const int targetH = insideTarget ? currentTargetH : fbHeight;

			const int x = static_cast<int>(std::floor(clip.x * scale));
			const int y = static_cast<int>(std::floor(clip.y * scale));
			const int x2 = static_cast<int>(std::ceil((clip.x + clip.width) * scale));
			const int y2 = static_cast<int>(std::ceil((clip.y + clip.height) * scale));
			const int w = (clip.width <= 0.0f) ? 0 : std::max(0, x2 - x);
			const int h = (clip.height <= 0.0f) ? 0 : std::max(0, y2 - y);
			const int sx = (w <= 0 || h <= 0) ? 0 : x;
			const int sy = (w <= 0 || h <= 0) ? 0 : (targetH - (y + h));
			const int sw = (w <= 0 || h <= 0) ? 0 : w;
			const int sh = (w <= 0 || h <= 0) ? 0 : h;

			if (scissorEnabled &&
				scissorBox[0] == sx && scissorBox[1] == sy &&
				scissorBox[2] == sw && scissorBox[3] == sh)
				return;

			flush();
			if (!scissorEnabled)
			{
				glEnable(GL_SCISSOR_TEST);
				scissorEnabled = true;
			}
			glScissor(sx, sy, sw, sh);
			scissorBox[0] = sx;
			scissorBox[1] = sy;
			scissorBox[2] = sw;
			scissorBox[3] = sh;
		}
	};

	SDL3Renderer::SDL3Renderer(SDL_Window *window) : impl_(std::make_unique<Impl>())
	{
		impl_->window = window;
		if (!impl_->gl.loadAll())
			return;

		if (impl_->gl.hasMsaa)
		{
			GLint maxSamples = 1;
			glGetIntegerv(GL_MAX_SAMPLES, &maxSamples);
			impl_->targetSamples = std::min(4, static_cast<int>(maxSamples));
		}

		impl_->uberShader = impl_->buildShaderProgram(kUberVertexShader, kUberFragmentShader);
		if (impl_->uberShader.program == 0)
			return;

		impl_->gl.GenVertexArrays(1, &impl_->vao);
		impl_->gl.GenBuffers(1, &impl_->vbo);
		impl_->gl.GenBuffers(1, &impl_->ebo);

		impl_->gl.BindVertexArray(impl_->vao);
		impl_->gl.BindBuffer(GL_ARRAY_BUFFER, impl_->vbo);
		impl_->gl.BufferData(GL_ARRAY_BUFFER,
							 static_cast<GLsizeiptr>(kVboRingVertices * sizeof(UberVertex)),
							 nullptr,
							 GL_STREAM_DRAW);

		impl_->gl.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, impl_->ebo);
		impl_->gl.BufferData(GL_ELEMENT_ARRAY_BUFFER,
							 static_cast<GLsizeiptr>(kEboRingIndices * sizeof(uint32_t)),
							 nullptr,
							 GL_STREAM_DRAW);

		impl_->gl.EnableVertexAttribArray(0);
		impl_->gl.VertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(UberVertex),
									  reinterpret_cast<void *>(offsetof(UberVertex, pos)));
		impl_->gl.EnableVertexAttribArray(1);
		impl_->gl.VertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(UberVertex),
									  reinterpret_cast<void *>(offsetof(UberVertex, uvOrLocal)));
		impl_->gl.EnableVertexAttribArray(2);
		impl_->gl.VertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(UberVertex),
									  reinterpret_cast<void *>(offsetof(UberVertex, color)));
		impl_->gl.EnableVertexAttribArray(3);
		impl_->gl.VertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, sizeof(UberVertex),
									  reinterpret_cast<void *>(offsetof(UberVertex, rectParams)));
		impl_->gl.EnableVertexAttribArray(4);
		impl_->gl.VertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, sizeof(UberVertex),
									  reinterpret_cast<void *>(offsetof(UberVertex, extraParams)));
		impl_->gl.BindVertexArray(0);

		const uint8_t whitePixel[4] = {255, 255, 255, 255};
		glGenTextures(1, &impl_->whiteTex);
		glBindTexture(GL_TEXTURE_2D, impl_->whiteTex);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, whitePixel);
		glBindTexture(GL_TEXTURE_2D, 0);

		impl_->vertexBatch.reserve(kMaxBatchVertices);
		impl_->indexBatch.reserve(kMaxBatchIndices);
		impl_->ready = true;
	}

	SDL3Renderer::~SDL3Renderer()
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
			if (t.glId)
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
		if (impl_->ebo)
			impl_->gl.DeleteBuffers(1, &impl_->ebo);
		if (impl_->vbo)
			impl_->gl.DeleteBuffers(1, &impl_->vbo);
		if (impl_->vao)
			impl_->gl.DeleteVertexArrays(1, &impl_->vao);
	}

	void SDL3Renderer::setGeometryMode(GeometryMode mode)
	{
		if (impl_)
			impl_->geoMode = mode;
	}

	GeometryMode SDL3Renderer::geometryMode() const
	{
		return impl_ ? impl_->geoMode : GeometryMode::CpuTessellated;
	}

	ShaderLanguage SDL3Renderer::shaderLanguage() const
	{
		return (impl_ && impl_->ready) ? ShaderLanguage::GLSL330 : ShaderLanguage::None;
	}

	void SDL3Renderer::setDpiScale(float scale)
	{
		impl_->dpiScale = (scale > 0.01f) ? scale : 1.0f;
	}

	void SDL3Renderer::beginFrame()
	{
		if (!impl_->ready)
			return;

		if (impl_->window)
			SDL_GetWindowSizeInPixels(impl_->window, &impl_->fbWidth, &impl_->fbHeight);
		impl_->fbWidth = std::max(1, impl_->fbWidth);
		impl_->fbHeight = std::max(1, impl_->fbHeight);

		glDisable(GL_DEPTH_TEST);
		glDisable(GL_CULL_FACE);
		glDisable(GL_SCISSOR_TEST);
		glEnable(GL_BLEND);
		glEnable(GL_MULTISAMPLE);
		impl_->gl.BlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA,
									GL_ONE, GL_ONE_MINUS_SRC_ALPHA);

		impl_->boundProgram = 0;
		impl_->boundTexture = 0;
		impl_->batchTex = 0;
		impl_->vaoBound = false;
		impl_->vboBound = false;
		impl_->activeTexUnit0 = false;
		impl_->scissorEnabled = false;
		impl_->blendMode = BlendMode::Alpha;
		impl_->cachedVpW = 0;
		impl_->cachedVpH = 0;
		impl_->cachedProjW = -1.0f;
		impl_->cachedProjH = -1.0f;

		impl_->updateProjectionAndViewport();
	}

	void SDL3Renderer::endFrame()
	{
		if (!impl_->ready)
			return;
		impl_->flush();
		impl_->disableScissor();
		setBlendMode(BlendMode::Alpha);
	}

	// ---- GPU SDF Shape Primitives (fall back to CPU Geometry2D when CpuTessellated or custom effect active) ----

	void SDL3Renderer::fillRect(Rect r, Color c)
	{
		if (r.width <= 0.0f || r.height <= 0.0f || c.a == 0)
			return;
		if (!impl_->canUseGpuSdf())
		{
			IRenderer::fillRect(r, c);
			return;
		}
		if (impl_->transformStack.empty())
		{
			impl_->pushSdfQuad(r, 0.0f, c, {0.0f, 0.0f, 0.0f, 0.0f}, {kModeSolid, 0.0f, 0.0f, 0.0f});
		}
		else
		{
			impl_->pushSdfQuad(r, 1.0f, c,
							   {r.width * 0.5f, r.height * 0.5f, 0.0f, 0.0f},
							   {kModeRoundedFill, 0.0f, 0.0f, 0.0f});
		}
	}

	void SDL3Renderer::fillRoundedRect(Rect r, float radiusPx, Color c)
	{
		if (r.width <= 0.0f || r.height <= 0.0f || c.a == 0)
			return;
		if (radiusPx <= 0.0f)
		{
			fillRect(r, c);
			return;
		}
		if (!impl_->canUseGpuSdf())
		{
			IRenderer::fillRoundedRect(r, radiusPx, c);
			return;
		}
		const float hw = r.width * 0.5f;
		const float hh = r.height * 0.5f;
		const float clampedR = std::clamp(radiusPx, 0.0f, std::min(hw, hh));
		impl_->pushSdfQuad(r, 1.0f, c,
						   {hw, hh, clampedR, 0.0f},
						   {kModeRoundedFill, 0.0f, 0.0f, 0.0f});
	}

	void SDL3Renderer::fillCircle(Vec2 center, float radius, Color c)
	{
		if (radius <= 0.0f || c.a == 0)
			return;
		if (!impl_->canUseGpuSdf())
		{
			IRenderer::fillCircle(center, radius, c);
			return;
		}
		const Rect box{center.x - radius, center.y - radius, radius * 2.0f, radius * 2.0f};
		impl_->pushSdfQuad(box, 1.0f, c,
						   {radius, 0.0f, 0.0f, 0.0f},
						   {kModeCircleFill, 0.0f, 0.0f, 0.0f});
	}

	void SDL3Renderer::strokeRect(Rect r, float thickness, Color c)
	{
		if (thickness <= 0.0f || r.width <= 0.0f || r.height <= 0.0f || c.a == 0)
			return;
		if (!impl_->canUseGpuSdf())
		{
			IRenderer::strokeRect(r, thickness, c);
			return;
		}
		fillBorder(r, EdgeInsets{thickness, thickness, thickness, thickness}, c);
	}

	void SDL3Renderer::strokeRoundedRect(Rect r, float radiusPx, float thickness, Color c)
	{
		if (thickness <= 0.0f || r.width <= 0.0f || r.height <= 0.0f || c.a == 0)
			return;
		if (radiusPx <= 0.0f)
		{
			strokeRect(r, thickness, c);
			return;
		}
		if (!impl_->canUseGpuSdf())
		{
			IRenderer::strokeRoundedRect(r, radiusPx, thickness, c);
			return;
		}
		const float hw = r.width * 0.5f;
		const float hh = r.height * 0.5f;
		const float clampedR = std::clamp(radiusPx, 0.0f, std::min(hw, hh));
		impl_->pushSdfQuad(r, 1.0f, c,
						   {hw, hh, clampedR, thickness},
						   {kModeRoundedStroke, 0.0f, 0.0f, 0.0f});
	}

	void SDL3Renderer::fillBorder(Rect r, EdgeInsets sides, Color c)
	{
		if (r.width <= 0.0f || r.height <= 0.0f || c.a == 0 || sides.empty())
			return;
		if (!impl_->canUseGpuSdf())
		{
			IRenderer::fillBorder(r, sides, c);
			return;
		}
		const float hw = r.width * 0.5f;
		const float hh = r.height * 0.5f;
		const float pad = impl_->transformStack.empty() ? 0.5f : 1.0f;
		impl_->pushSdfQuad(r, pad, c,
						   {hw, hh, std::max(0.0f, sides.top), std::max(0.0f, sides.right)},
						   {kModePerSideBorder, std::max(0.0f, sides.bottom), std::max(0.0f, sides.left), 0.0f});
	}

	void SDL3Renderer::drawBoxShadow(Rect r, float radiusPx, Vec2 offset, float blurPx, Color c)
	{
		if (r.width <= 0.0f || r.height <= 0.0f || c.a == 0)
			return;
		if (!impl_->canUseGpuSdf())
		{
			IRenderer::drawBoxShadow(r, radiusPx, offset, blurPx, c);
			return;
		}
		const float hw = r.width * 0.5f;
		const float hh = r.height * 0.5f;
		const float clampedR = std::clamp(radiusPx, 0.0f, std::min(hw, hh));
		const float sigma = std::max(0.0f, blurPx) * 0.5f;
		const float pad = (sigma >= 0.25f) ? (std::ceil(3.0f * sigma) + 1.0f) : 1.0f;
		const Rect shifted{r.x + offset.x, r.y + offset.y, r.width, r.height};
		impl_->pushSdfQuad(shifted, pad, c,
						   {hw, hh, clampedR, sigma},
						   {kModeBoxShadow, 0.0f, 0.0f, 0.0f});
	}

	// ---- Low-Level Indexed Geometry (Text, Textures, Custom Meshes) ----

	void SDL3Renderer::drawGeometry(std::span<const Vertex2D> vertices,
									std::span<const uint32_t> indices,
									TextureHandle tex)
	{
		if (vertices.empty() || indices.size() < 3)
			return;

		const bool isSolidNoTex = !tex.valid() && impl_->effectStack.empty();
		GLuint glTex = impl_->whiteTex;
		if (tex.valid())
		{
			auto it = impl_->textures.find(tex.id);
			if (it == impl_->textures.end() || it->second.glId == 0 ||
				it->second.width <= 0 || it->second.height <= 0)
				return;
			glTex = it->second.glId;
		}

		const Vec4 extra{isSolidNoTex ? kModeSolid : kModeTextured, 0.0f, 0.0f, 0.0f};
		constexpr Vec4 z4{0.0f, 0.0f, 0.0f, 0.0f};
		const size_t totalIndices = indices.size() - (indices.size() % 3);

		if (vertices.size() <= kMaxBatchVertices && totalIndices <= kMaxBatchIndices)
		{
			if (isSolidNoTex)
				impl_->ensureBatchNoTex(vertices.size(), totalIndices);
			else
				impl_->ensureBatch(glTex, vertices.size(), totalIndices);

			const uint32_t base = static_cast<uint32_t>(impl_->vertexBatch.size());
			const bool hasTr = !impl_->transformStack.empty();
			for (const Vertex2D &v : vertices)
			{
				const Vec2 p = hasTr ? impl_->transformPoint(v.pos) : v.pos;
				impl_->vertexBatch.push_back(UberVertex{p, v.uv, v.color, z4, extra});
			}

			const uint32_t vCount = static_cast<uint32_t>(vertices.size());
			for (size_t i = 0; i < totalIndices; ++i)
			{
				const uint32_t idx = indices[i];
				impl_->indexBatch.push_back(base + (idx < vCount ? idx : 0u));
			}
			return;
		}

		constexpr size_t kChunk = kMaxBatchVertices - (kMaxBatchVertices % 3);
		for (size_t offset = 0; offset < totalIndices; offset += kChunk)
		{
			const size_t count = std::min(kChunk, totalIndices - offset);
			if (isSolidNoTex)
				impl_->ensureBatchNoTex(count, count);
			else
				impl_->ensureBatch(glTex, count, count);

			const uint32_t base = static_cast<uint32_t>(impl_->vertexBatch.size());
			for (size_t i = 0; i < count; ++i)
			{
				const uint32_t idx = indices[offset + i];
				const Vertex2D &v = (idx < vertices.size()) ? vertices[idx] : vertices[0];
				impl_->pushUberVertex(v.pos, v.uv, v.color, z4, extra);
				impl_->indexBatch.push_back(base + static_cast<uint32_t>(i));
			}
		}
	}

	TextureHandle SDL3Renderer::createTexture(int w, int h, const uint8_t *rgbaPixels)
	{
		if (!impl_->ready || w <= 0 || h <= 0)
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
		impl_->boundTexture = 0;

		const uint32_t id = impl_->nextId++;
		impl_->textures[id] = {tex, w, h};
		return {id, w, h};
	}

	void SDL3Renderer::updateTexture(TextureHandle t, Rect region, const uint8_t *rgbaPixels)
	{
		if (!impl_->ready || !t.valid() || !rgbaPixels)
			return;
		auto it = impl_->textures.find(t.id);
		if (it == impl_->textures.end() || it->second.glId == 0)
			return;
		const int rx = static_cast<int>(region.x);
		const int ry = static_cast<int>(region.y);
		const int rw = static_cast<int>(region.width);
		const int rh = static_cast<int>(region.height);
		if (rx < 0 || ry < 0 || rw <= 0 || rh <= 0 ||
			rx + rw > it->second.width || ry + rh > it->second.height)
			return;

		impl_->flush();

		if (!impl_->activeTexUnit0)
		{
			impl_->gl.ActiveTexture(GL_TEXTURE0);
			impl_->activeTexUnit0 = true;
		}

		glBindTexture(GL_TEXTURE_2D, it->second.glId);
		impl_->boundTexture = it->second.glId;
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		glTexSubImage2D(GL_TEXTURE_2D, 0, rx, ry, rw, rh, GL_RGBA, GL_UNSIGNED_BYTE, rgbaPixels);
	}

	void SDL3Renderer::destroyTexture(TextureHandle h)
	{
		if (auto it = impl_->textures.find(h.id); it != impl_->textures.end())
		{
			if (impl_->batchTex == it->second.glId)
			{
				impl_->flush();
				impl_->batchTex = 0;
			}
			if (impl_->boundTexture == it->second.glId)
				impl_->boundTexture = 0;
			if (it->second.glId)
				glDeleteTextures(1, &it->second.glId);
			impl_->textures.erase(it);
		}
	}

	EffectHandle SDL3Renderer::createEffect(std::string_view fsSource,
											std::string_view vsSource)
	{
		if (!impl_->ready || fsSource.empty())
			return {};

		const std::string fsStr(fsSource);
		const std::string vsStr(vsSource);
		const char *vsPtr = nullptr;
		if (!vsStr.empty())
		{
			vsPtr = vsStr.c_str();
		}
		else
		{
			vsPtr = isLegacyRaylibFragment(fsSource)
						? kLegacyEffectVertexShader
						: kCanonicalEffectVertexShader;
		}

		Impl::ShaderObj sh = impl_->buildShaderProgram(vsPtr, fsStr.c_str());
		if (sh.program == 0)
			return {};

		const uint32_t id = impl_->nextId++;
		impl_->shaders[id] = std::move(sh);
		return {id};
	}

	void SDL3Renderer::destroyEffect(EffectHandle e)
	{
		if (auto it = impl_->shaders.find(e.id); it != impl_->shaders.end())
		{
			if (impl_->boundProgram == it->second.program)
				impl_->boundProgram = 0;
			if (it->second.program)
				impl_->gl.DeleteProgram(it->second.program);
			impl_->shaders.erase(it);
		}
	}

	void SDL3Renderer::pushTransform(const Transform2D &t)
	{
		impl_->transformStack.push_back(t);
	}

	void SDL3Renderer::popTransform()
	{
		if (!impl_->transformStack.empty())
			impl_->transformStack.pop_back();
	}

	void SDL3Renderer::pushClip(Rect r)
	{
		const Rect screenRect = impl_->transformClipToScreen(r);
		if (impl_->clipActive)
		{
			impl_->clipStack.push_back(impl_->currentClip);
			impl_->currentClip = intersectRect(impl_->currentClip, screenRect);
		}
		else
		{
			const Rect bounds = impl_->insideTarget
									? Rect{0.0f, 0.0f, static_cast<float>(impl_->currentTargetW), static_cast<float>(impl_->currentTargetH)}
									: Rect{0.0f, 0.0f, static_cast<float>(impl_->fbWidth) / impl_->dpiScale, static_cast<float>(impl_->fbHeight) / impl_->dpiScale};
			impl_->clipStack.push_back(bounds);
			impl_->currentClip = intersectRect(bounds, screenRect);
			impl_->clipActive = true;
		}
		impl_->applyScissor(impl_->currentClip);
	}

	void SDL3Renderer::popClip()
	{
		if (impl_->clipStack.empty())
			return;
		impl_->currentClip = impl_->clipStack.back();
		impl_->clipStack.pop_back();

		if (impl_->clipStack.empty())
		{
			impl_->flush();
			impl_->clipActive = false;
			impl_->disableScissor();
			return;
		}
		impl_->applyScissor(impl_->currentClip);
	}

	Rect SDL3Renderer::getClipRect() const
	{
		const Rect fbBounds{
			0.0f, 0.0f,
			static_cast<float>(impl_->fbWidth) / impl_->dpiScale,
			static_cast<float>(impl_->fbHeight) / impl_->dpiScale};
		if (impl_->insideTarget && !impl_->targetStates.empty())
		{
			const auto &root = impl_->targetStates.front();
			return root.clipActive ? root.currentClip : fbBounds;
		}
		return impl_->clipActive ? impl_->currentClip : fbBounds;
	}

	void SDL3Renderer::pushEffect(EffectHandle e)
	{
		if (impl_->shaders.find(e.id) == impl_->shaders.end())
			return;
		impl_->flush();
		impl_->effectStack.push_back(e);
	}

	void SDL3Renderer::popEffect()
	{
		if (impl_->effectStack.empty())
			return;
		impl_->flush();
		impl_->effectStack.pop_back();
	}

	void SDL3Renderer::setBlendMode(BlendMode mode)
	{
		if (!impl_->ready || impl_->blendMode == mode)
			return;
		impl_->flush();
		impl_->blendMode = mode;
		switch (mode)
		{
		case BlendMode::Alpha:
			glEnable(GL_BLEND);
			impl_->gl.BlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA,
										GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
			break;
		case BlendMode::Premultiplied:
			glEnable(GL_BLEND);
			impl_->gl.BlendFuncSeparate(GL_ONE, GL_ONE_MINUS_SRC_ALPHA,
										GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
			break;
		case BlendMode::Replace:
			glDisable(GL_BLEND);
			break;
		}
	}

	void SDL3Renderer::setEffectFloat(EffectHandle e, const char *name, float value)
	{
		auto it = impl_->shaders.find(e.id);
		if (it == impl_->shaders.end())
			return;
		const GLint loc = impl_->uniformLoc(it->second, name);
		if (loc < 0)
			return;
		if (!impl_->effectStack.empty() && impl_->effectStack.back().id == e.id)
			impl_->flush();
		if (impl_->boundProgram != it->second.program)
		{
			impl_->gl.UseProgram(it->second.program);
			impl_->boundProgram = it->second.program;
		}
		impl_->gl.Uniform1f(loc, value);
	}

	void SDL3Renderer::setEffectVec2(EffectHandle e, const char *name, Vec2 value)
	{
		auto it = impl_->shaders.find(e.id);
		if (it == impl_->shaders.end())
			return;
		const GLint loc = impl_->uniformLoc(it->second, name);
		if (loc < 0)
			return;
		if (!impl_->effectStack.empty() && impl_->effectStack.back().id == e.id)
			impl_->flush();
		const float arr[2] = {value.x, value.y};
		if (impl_->boundProgram != it->second.program)
		{
			impl_->gl.UseProgram(it->second.program);
			impl_->boundProgram = it->second.program;
		}
		impl_->gl.Uniform2fv(loc, 1, arr);
	}

	void SDL3Renderer::setEffectVec3(EffectHandle e, const char *name, Vec3 value)
	{
		auto it = impl_->shaders.find(e.id);
		if (it == impl_->shaders.end())
			return;
		const GLint loc = impl_->uniformLoc(it->second, name);
		if (loc < 0)
			return;
		if (!impl_->effectStack.empty() && impl_->effectStack.back().id == e.id)
			impl_->flush();
		const float arr[3] = {value.x, value.y, value.z};
		if (impl_->boundProgram != it->second.program)
		{
			impl_->gl.UseProgram(it->second.program);
			impl_->boundProgram = it->second.program;
		}
		impl_->gl.Uniform3fv(loc, 1, arr);
	}

	void SDL3Renderer::setEffectVec4f(EffectHandle e, const char *name, Vec4 value)
	{
		auto it = impl_->shaders.find(e.id);
		if (it == impl_->shaders.end())
			return;
		const GLint loc = impl_->uniformLoc(it->second, name);
		if (loc < 0)
			return;
		if (!impl_->effectStack.empty() && impl_->effectStack.back().id == e.id)
			impl_->flush();
		const float arr[4] = {value.x, value.y, value.z, value.w};
		if (impl_->boundProgram != it->second.program)
		{
			impl_->gl.UseProgram(it->second.program);
			impl_->boundProgram = it->second.program;
		}
		impl_->gl.Uniform4fv(loc, 1, arr);
	}

	void SDL3Renderer::setEffectVec4(EffectHandle e, const char *name, Color value)
	{
		auto it = impl_->shaders.find(e.id);
		if (it == impl_->shaders.end())
			return;
		const GLint loc = impl_->uniformLoc(it->second, name);
		if (loc < 0)
			return;
		if (!impl_->effectStack.empty() && impl_->effectStack.back().id == e.id)
			impl_->flush();
		const float arr[4] = {
			value.r / 255.0f, value.g / 255.0f, value.b / 255.0f, value.a / 255.0f};
		if (impl_->boundProgram != it->second.program)
		{
			impl_->gl.UseProgram(it->second.program);
			impl_->boundProgram = it->second.program;
		}
		impl_->gl.Uniform4fv(loc, 1, arr);
	}

	TargetHandle SDL3Renderer::createTarget(int w, int h)
	{
		if (!impl_->ready || w <= 0 || h <= 0)
			return {};

		impl_->flush();

		GLuint tex = 0;
		glGenTextures(1, &tex);
		glBindTexture(GL_TEXTURE_2D, tex);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
		glBindTexture(GL_TEXTURE_2D, 0);
		impl_->boundTexture = 0;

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

		GLuint prevFbo = 0;
		if (impl_->insideTarget)
		{
			if (auto it = impl_->targets.find(impl_->currentTarget.id); it != impl_->targets.end())
				prevFbo = Impl::drawFbo(it->second);
		}
		impl_->gl.BindFramebuffer(GL_FRAMEBUFFER, prevFbo);

		if (status != GL_FRAMEBUFFER_COMPLETE)
		{
			logError("SDL3Renderer", "", 0, 0, "Failed to create off-screen FBO");
			impl_->gl.DeleteFramebuffers(1, &fbo);
			glDeleteTextures(1, &tex);
			return {};
		}

		const uint32_t id = impl_->nextId++;
		impl_->targets[id] = {fbo, tex, msaaFbo, msaaRbo, w, h};
		return {id, w, h};
	}

	void SDL3Renderer::destroyTarget(TargetHandle t)
	{
		if (auto it = impl_->targets.find(t.id); it != impl_->targets.end())
		{
			if (impl_->batchTex == it->second.colorTex)
			{
				impl_->flush();
				impl_->batchTex = 0;
			}
			if (impl_->boundTexture == it->second.colorTex)
				impl_->boundTexture = 0;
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

	void SDL3Renderer::pushTarget(TargetHandle t)
	{
		auto it = impl_->targets.find(t.id);
		if (it == impl_->targets.end())
			return;

		impl_->flush();
		impl_->disableScissor();

		Impl::TargetState prevState{};
		prevState.target = impl_->currentTarget;
		prevState.clipActive = impl_->clipActive;
		prevState.currentClip = impl_->currentClip;
		prevState.clipStack = std::move(impl_->clipStack);
		prevState.transformStack = std::move(impl_->transformStack);
		prevState.targetW = impl_->currentTargetW;
		prevState.targetH = impl_->currentTargetH;
		impl_->targetStates.push_back(std::move(prevState));

		impl_->clipActive = false;
		impl_->clipStack.clear();
		impl_->currentClip = {0.0f, 0.0f, static_cast<float>(t.width), static_cast<float>(t.height)};
		impl_->transformStack.clear();

		impl_->currentTarget = t;
		impl_->currentTargetW = t.width;
		impl_->currentTargetH = t.height;
		impl_->insideTarget = true;

		impl_->gl.BindFramebuffer(GL_FRAMEBUFFER, Impl::drawFbo(it->second));
		impl_->updateProjectionAndViewport();
		glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
		glClear(GL_COLOR_BUFFER_BIT);
	}

	void SDL3Renderer::popTarget()
	{
		impl_->flush();
		impl_->disableScissor();

		if (auto cur = impl_->targets.find(impl_->currentTarget.id); cur != impl_->targets.end())
		{
			const auto &tObj = cur->second;
			if (tObj.msaaFbo != 0)
			{
				impl_->gl.BindFramebuffer(GL_READ_FRAMEBUFFER, tObj.msaaFbo);
				impl_->gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, tObj.fbo);
				impl_->gl.BlitFramebuffer(0, 0, tObj.width, tObj.height,
										  0, 0, tObj.width, tObj.height,
										  GL_COLOR_BUFFER_BIT, GL_NEAREST);
			}
		}

		if (!impl_->targetStates.empty())
		{
			auto prev = std::move(impl_->targetStates.back());
			impl_->targetStates.pop_back();
			impl_->currentTarget = prev.target;
			impl_->clipActive = prev.clipActive;
			impl_->currentClip = prev.currentClip;
			impl_->clipStack = std::move(prev.clipStack);
			impl_->transformStack = std::move(prev.transformStack);
			impl_->currentTargetW = prev.targetW;
			impl_->currentTargetH = prev.targetH;
		}
		else
		{
			impl_->currentTarget = {};
			impl_->clipActive = false;
			impl_->clipStack.clear();
			impl_->currentClip = {0.0f, 0.0f,
								  static_cast<float>(impl_->fbWidth) / impl_->dpiScale,
								  static_cast<float>(impl_->fbHeight) / impl_->dpiScale};
			impl_->transformStack.clear();
			impl_->currentTargetW = 0;
			impl_->currentTargetH = 0;
		}

		impl_->insideTarget = impl_->currentTarget.valid();

		GLuint fbo = 0;
		if (impl_->insideTarget)
		{
			if (auto it = impl_->targets.find(impl_->currentTarget.id); it != impl_->targets.end())
				fbo = Impl::drawFbo(it->second);
		}
		impl_->gl.BindFramebuffer(GL_FRAMEBUFFER, fbo);
		impl_->updateProjectionAndViewport();

		if (impl_->clipActive)
			impl_->applyScissor(impl_->currentClip);
	}

	void SDL3Renderer::drawTarget(TargetHandle t, Rect dst, Color tint)
	{
		auto it = impl_->targets.find(t.id);
		if (it == impl_->targets.end())
			return;
		impl_->pushTexturedQuad(dst, 0.0f, 1.0f, 1.0f, 0.0f, tint, it->second.colorTex);
	}

	void SDL3Renderer::drawTarget(TargetHandle t, Rect src, Rect dst, Color tint)
	{
		auto it = impl_->targets.find(t.id);
		if (it == impl_->targets.end() || it->second.width <= 0 || it->second.height <= 0)
			return;
		const float tw = static_cast<float>(it->second.width);
		const float th = static_cast<float>(it->second.height);
		const float u0 = src.x / tw;
		const float u1 = (src.x + src.width) / tw;
		const float vTop = 1.0f - (src.y / th);
		const float vBot = 1.0f - ((src.y + src.height) / th);
		impl_->pushTexturedQuad(dst, u0, vTop, u1, vBot, tint, it->second.colorTex);
	}

	bool SDL3Renderer::inTarget() const
	{
		return impl_->insideTarget;
	}

	void SDL3Renderer::clearTarget(TargetHandle t, Color c)
	{
		auto it = impl_->targets.find(t.id);
		if (it == impl_->targets.end())
			return;

		impl_->flush();
		const bool wasScissor = impl_->clipActive;
		impl_->disableScissor();

		glClearColor(c.r / 255.0f, c.g / 255.0f, c.b / 255.0f, c.a / 255.0f);

		impl_->gl.BindFramebuffer(GL_FRAMEBUFFER, it->second.fbo);
		glClear(GL_COLOR_BUFFER_BIT);

		if (it->second.msaaFbo != 0)
		{
			impl_->gl.BindFramebuffer(GL_FRAMEBUFFER, it->second.msaaFbo);
			glClear(GL_COLOR_BUFFER_BIT);
		}

		GLuint prevFbo = 0;
		if (impl_->insideTarget)
		{
			if (auto cur = impl_->targets.find(impl_->currentTarget.id); cur != impl_->targets.end())
				prevFbo = Impl::drawFbo(cur->second);
		}
		impl_->gl.BindFramebuffer(GL_FRAMEBUFFER, prevFbo);

		if (wasScissor)
			impl_->applyScissor(impl_->currentClip);
	}
} // namespace ZenitUI