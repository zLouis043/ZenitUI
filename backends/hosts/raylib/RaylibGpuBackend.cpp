#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOGDI
#define NOGDI
#endif
#ifndef NOUSER
#define NOUSER
#endif
#endif

#include "RaylibGpuBackend.hpp"
#include "Logger.hpp"

#include <raylib.h>
#include <rlgl.h>

#include <algorithm>
#include <array>
#include <cctype>
#include <cstring>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace ZenitUI
{
	namespace
	{
		constexpr size_t kMaxChunkIndices = 3072;

		::Color toRl(const Color &c) { return {c.r, c.g, c.b, c.a}; }
		::Rectangle toRl(const Rect &r) { return {r.x, r.y, r.width, r.height}; }

		uint32_t alignUp(uint32_t v, uint32_t a) noexcept
		{
			return ((v + a - 1u) / a) * a;
		}

		std::string_view trimWs(std::string_view s) noexcept
		{
			while (!s.empty() && std::isspace(static_cast<unsigned char>(s.front())))
				s.remove_prefix(1);
			while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back())))
				s.remove_suffix(1);
			return s;
		}

		::RenderTexture2D loadColorOnlyRenderTexture(int w, int h)
		{
			::RenderTexture2D target = {0};
#if defined(RAYLIB_VERSION_MAJOR) && ((RAYLIB_VERSION_MAJOR > 5) || (RAYLIB_VERSION_MAJOR == 5 && RAYLIB_VERSION_MINOR >= 5))
			target.id = rlLoadFramebuffer();
#else
			target.id = rlLoadFramebuffer(w, h);
#endif
			if (target.id == 0)
				return LoadRenderTexture(w, h);

			rlEnableFramebuffer(target.id);
			target.texture.id = rlLoadTexture(nullptr, w, h, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8, 1);
			target.texture.width = w;
			target.texture.height = h;
			target.texture.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
			target.texture.mipmaps = 1;

			rlFramebufferAttach(target.id, target.texture.id,
								RL_ATTACHMENT_COLOR_CHANNEL0, RL_ATTACHMENT_TEXTURE2D, 0);

			if (!rlFramebufferComplete(target.id))
			{
				logWarn("RaylibGpuBackend", "", 0, 0,
						"color-only framebuffer incomplete, falling back to LoadRenderTexture");
				rlDisableFramebuffer();
				rlUnloadTexture(target.texture.id);
				rlUnloadFramebuffer(target.id);
				return LoadRenderTexture(w, h);
			}

			rlDisableFramebuffer();
			SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);
			SetTextureWrap(target.texture, TEXTURE_WRAP_CLAMP);
			return target;
		}

		bool isLegacyRaylibFragment(std::string_view fs) noexcept
		{
			return fs.find("fragTexCoord") != std::string_view::npos ||
				   fs.find("texture0") != std::string_view::npos ||
				   fs.find("colDiffuse") != std::string_view::npos;
		}

		constexpr const char *kRaylibCanonicalBridgeVS = R"glsl(
#version 330 core
in vec3 vertexPosition;
in vec2 vertexTexCoord;
in vec4 vertexColor;

uniform mat4 mvp;

out vec2 v_UV;
out vec4 v_Color;

void main() {
    v_UV = vertexTexCoord;
    v_Color = vertexColor;
    gl_Position = mvp * vec4(vertexPosition, 1.0);
}
)glsl";

		// Flatten `layout(std140) uniform EffectParams { ... };` into discrete GLSL uniforms
		// for Raylib's SetShaderValue, simultaneously computing the exact std140 UniformLayout.
		std::string flattenEffectParamsAndReflect(std::string_view fs, UniformLayout &outLayout)
		{
			const size_t blockPos = fs.find("EffectParams");
			if (blockPos == std::string_view::npos)
				return std::string(fs);

			size_t lineStart = fs.rfind('\n', blockPos);
			lineStart = (lineStart == std::string_view::npos) ? 0 : lineStart + 1;

			const size_t openBrace = fs.find('{', blockPos);
			const size_t closeBrace = (openBrace != std::string_view::npos) ? fs.find('}', openBrace) : std::string_view::npos;
			const size_t endSemi = (closeBrace != std::string_view::npos) ? fs.find(';', closeBrace) : std::string_view::npos;
			if (openBrace == std::string_view::npos || closeBrace == std::string_view::npos || endSemi == std::string_view::npos)
				return std::string(fs);

			std::string out(fs.substr(0, lineStart));
			std::string_view body = fs.substr(openBrace + 1, closeBrace - openBrace - 1);

			uint32_t offset = 0;
			size_t pos = 0;
			while (pos < body.size())
			{
				const size_t semi = body.find(';', pos);
				if (semi == std::string_view::npos)
					break;
				std::string_view decl = body.substr(pos, semi - pos);
				pos = semi + 1;

				while (true)
				{
					decl = trimWs(decl);
					if (decl.size() >= 2 && decl[0] == '/' && decl[1] == '/')
					{
						const size_t nl = decl.find('\n');
						if (nl == std::string_view::npos)
						{
							decl = {};
							break;
						}
						decl.remove_prefix(nl + 1);
					}
					else
					{
						break;
					}
				}
				decl = trimWs(decl);
				if (decl.empty())
					continue;

				out += "uniform ";
				out.append(decl);
				out += ";\n";

				size_t sp = 0;
				while (sp < decl.size() && !std::isspace(static_cast<unsigned char>(decl[sp])))
					++sp;
				const std::string_view typeTok = decl.substr(0, sp);
				const std::string_view nameTok = trimWs(decl.substr(sp));
				if (nameTok.empty())
					continue;

				UniformFieldType ftype{};
				uint32_t fsize = 0;
				uint32_t falign = 4;
				if (typeTok == "float")
				{
					ftype = UniformFieldType::Float;
					fsize = 4;
					falign = 4;
				}
				else if (typeTok == "int")
				{
					ftype = UniformFieldType::Int;
					fsize = 4;
					falign = 4;
				}
				else if (typeTok == "vec2")
				{
					ftype = UniformFieldType::Vec2;
					fsize = 8;
					falign = 8;
				}
				else if (typeTok == "vec3")
				{
					ftype = UniformFieldType::Vec3;
					fsize = 12;
					falign = 16;
				}
				else if (typeTok == "vec4")
				{
					ftype = UniformFieldType::Vec4;
					fsize = 16;
					falign = 16;
				}
				else if (typeTok == "mat4")
				{
					ftype = UniformFieldType::Mat4;
					fsize = 64;
					falign = 16;
				}
				else
				{
					continue;
				}

				offset = alignUp(offset, falign);
				outLayout.fields.push_back(UniformFieldDesc{std::string(nameTok), offset, fsize, ftype});
				offset += fsize;
			}

			outLayout.blockSize = (offset > 0) ? alignUp(offset, 16u) : 0u;
			out.append(fs.substr(endSemi + 1));
			return out;
		}
	} // namespace

	struct RaylibGpuBackend::Impl
	{
		struct TextureObj
		{
			::Texture2D tex{};
			bool ownedByTarget{false};
		};

		struct TargetObj
		{
			::RenderTexture2D rt{};
			uint32_t textureHandleId{0};
		};

		struct UniformBinding
		{
			int loc{-1};
			uint32_t offset{0};
			uint32_t size{0};
			UniformFieldType type{UniformFieldType::Float};
		};

		struct ShaderObj
		{
			::Shader shader{};
			std::vector<UniformBinding> uniforms;
			std::array<int, kMaxExtraEffectTextures> extraSamplerLocs{-1, -1};
		};

		uint32_t nextId{1};
		std::unordered_map<uint32_t, TextureObj> textures;
		std::unordered_map<uint32_t, TargetObj> targets;
		std::unordered_map<uint32_t, ShaderObj> shaders;
		::Shader svgGammaShader{};
		bool svgGammaInit{false};
	};

	RaylibGpuBackend::RaylibGpuBackend() : impl_(std::make_unique<Impl>()) {}

	RaylibGpuBackend::~RaylibGpuBackend()
	{
		if (!impl_)
			return;
		for (auto &[id, sh] : impl_->shaders)
			if (sh.shader.id != 0)
				UnloadShader(sh.shader);
		for (auto &[id, tg] : impl_->targets)
			if (tg.rt.id != 0)
				UnloadRenderTexture(tg.rt);
		for (auto &[id, tx] : impl_->textures)
			if (!tx.ownedByTarget && tx.tex.id != 0)
				UnloadTexture(tx.tex);
		if (impl_->svgGammaShader.id != 0)
			UnloadShader(impl_->svgGammaShader);
	}

	GpuCapabilities RaylibGpuBackend::capabilities() const
	{
		GpuCapabilities c{};
		c.shaderLanguage = ShaderLanguage::GLSL330;
		c.supportsEffects = true;
		c.supportsNestedTargets = true;
		c.supportsTargetSubRect = true;
		c.supportsNativeReflection = true;
		c.supportsGpuSdf = false; // CPU tessellation via Geometry2D -> rlgl triangles
		c.maxTextureSize = 4096;
		c.maxUniformBlockSize = 4096;
		c.uniformAlignment = 16;
		return c;
	}

	TextureHandle RaylibGpuBackend::createTexture(int w, int h, const uint8_t *rgbaPixels)
	{
		if (w <= 0 || h <= 0)
			return {};

		std::vector<uint8_t> zeros;
		const void *data = rgbaPixels;
		if (!data)
		{
			zeros.assign(static_cast<size_t>(w) * static_cast<size_t>(h) * 4u, 0u);
			data = zeros.data();
		}

		::Texture2D tex{};
		tex.id = rlLoadTexture(data, w, h, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8, 1);
		if (tex.id == 0)
			return {};
		tex.width = w;
		tex.height = h;
		tex.mipmaps = 1;
		tex.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
		SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);
		SetTextureWrap(tex, TEXTURE_WRAP_CLAMP);

		const uint32_t id = impl_->nextId++;
		impl_->textures[id] = {tex, false};
		return {id, w, h};
	}

	void RaylibGpuBackend::destroyTexture(TextureHandle t)
	{
		if (auto it = impl_->textures.find(t.id); it != impl_->textures.end())
		{
			if (!it->second.ownedByTarget && it->second.tex.id != 0)
				UnloadTexture(it->second.tex);
			impl_->textures.erase(it);
		}
	}

	TargetHandle RaylibGpuBackend::createTarget(int w, int h)
	{
		if (w <= 0 || h <= 0)
			return {};

		::RenderTexture2D rt = loadColorOnlyRenderTexture(w, h);
		if (rt.id == 0)
			return {};

		const uint32_t targetId = impl_->nextId++;
		const uint32_t texId = impl_->nextId++;
		impl_->textures[texId] = {rt.texture, true};
		impl_->targets[targetId] = {rt, texId};
		return {targetId, w, h};
	}

	void RaylibGpuBackend::destroyTarget(TargetHandle t)
	{
		if (auto it = impl_->targets.find(t.id); it != impl_->targets.end())
		{
			impl_->textures.erase(it->second.textureHandleId);
			UnloadRenderTexture(it->second.rt);
			impl_->targets.erase(it);
		}
	}

	TextureHandle RaylibGpuBackend::targetTexture(TargetHandle t) const
	{
		if (auto it = impl_->targets.find(t.id); it != impl_->targets.end())
			return {it->second.textureHandleId, it->second.rt.texture.width, it->second.rt.texture.height};
		return {};
	}

	EffectHandle RaylibGpuBackend::createEffect(const EffectDesc &desc,
												UniformLayout *outReflectedLayout)
	{
		if (desc.isBinary() || desc.fragmentSource.empty())
			return {};

		UniformLayout reflected{};
		const bool useBridge = desc.vertexSource.empty() && !isLegacyRaylibFragment(desc.fragmentSource);
		const std::string fsStr = useBridge
									  ? flattenEffectParamsAndReflect(desc.fragmentSource, reflected)
									  : std::string(desc.fragmentSource);
		const std::string vsStr(desc.vertexSource);
		const char *vsPtr = useBridge
								? kRaylibCanonicalBridgeVS
								: (vsStr.empty() ? nullptr : vsStr.c_str());

		::Shader s = LoadShaderFromMemory(vsPtr, fsStr.c_str());
		if (s.id == 0 || s.id == rlGetShaderIdDefault())
			return {};

		if (s.locs)
		{
			const int texLoc = GetShaderLocation(s, "u_Texture");
			if (texLoc >= 0)
				s.locs[SHADER_LOC_MAP_DIFFUSE] = texLoc;
		}

		const UniformLayout &activeLayout = (!desc.layout.fields.empty()) ? desc.layout : reflected;
		Impl::ShaderObj obj{};
		obj.shader = s;
		for (const auto &f : activeLayout.fields)
		{
			const int loc = GetShaderLocation(s, f.name.c_str());
			if (loc >= 0)
				obj.uniforms.push_back({loc, f.offset, f.size, f.type});
		}
		for (const auto &t : activeLayout.extraTextures)
		{
			if (t.slot < kMaxExtraEffectTextures)
				obj.extraSamplerLocs[t.slot] = GetShaderLocation(s, t.name.c_str());
		}

		if (outReflectedLayout)
			*outReflectedLayout = std::move(reflected);

		const uint32_t id = impl_->nextId++;
		impl_->shaders[id] = std::move(obj);
		return {id};
	}

	void RaylibGpuBackend::destroyEffect(EffectHandle e)
	{
		if (auto it = impl_->shaders.find(e.id); it != impl_->shaders.end())
		{
			UnloadShader(it->second.shader);
			impl_->shaders.erase(it);
		}
	}

	void RaylibGpuBackend::submit(const RenderFrameData &frame, void * /*nativeFrameContext*/)
	{
		if (frame.empty())
			return;

		// 1. Dynamic texture uploads before opening render passes
		if (!frame.uploads.empty())
		{
			rlDrawRenderBatchActive();
			for (const TextureUploadCmd &u : frame.uploads)
			{
				auto it = impl_->textures.find(u.texture.id);
				if (it == impl_->textures.end() || it->second.tex.id == 0)
					continue;
				if (static_cast<size_t>(u.dataOffset) + u.dataSize > frame.uploadPixels.size())
					continue;
				UpdateTextureRec(it->second.tex, toRl(u.region),
								 frame.uploadPixels.data() + u.dataOffset);
			}
		}

		auto applyBlend = [](BlendMode mode)
		{
			rlDrawRenderBatchActive();
			switch (mode)
			{
			case BlendMode::Alpha:
				rlEnableColorBlend();
				rlSetBlendFactorsSeparate(RL_SRC_ALPHA, RL_ONE_MINUS_SRC_ALPHA,
										  RL_ONE, RL_ONE_MINUS_SRC_ALPHA,
										  RL_FUNC_ADD, RL_FUNC_ADD);
				rlSetBlendMode(RL_BLEND_CUSTOM_SEPARATE);
				break;
			case BlendMode::Premultiplied:
				rlEnableColorBlend();
				rlSetBlendMode(RL_BLEND_ALPHA_PREMULTIPLY);
				break;
			case BlendMode::Replace:
				rlDisableColorBlend();
				break;
			}
		};

		// 2. Render passes in topological order
		for (const RenderPassCmd &pass : frame.passes)
		{
			const bool isOffscreen = pass.target.valid();
			if (isOffscreen)
			{
				auto it = impl_->targets.find(pass.target.id);
				if (it == impl_->targets.end())
					continue;
				BeginTextureMode(it->second.rt);
				if (pass.clear)
					ClearBackground(toRl(pass.clearColor));
			}
			else if (frame.dpiScale != 1.0f)
			{
				rlPushMatrix();
				rlScalef(frame.dpiScale, frame.dpiScale, 1.0f);
			}

			BlendMode curBlend = BlendMode::Alpha;
			applyBlend(BlendMode::Alpha);

			bool curScissorEn = false;
			int curScissor[4]{0, 0, 0, 0};
			uint32_t curEffectId = 0;
			uint32_t lastUniFx = 0;
			uint32_t lastUniOff = 0xFFFFFFFFu;
			uint32_t lastUniSize = 0;

			const uint32_t endDraw = pass.firstDraw + pass.drawCount;
			for (uint32_t di = pass.firstDraw; di < endDraw && di < frame.draws.size(); ++di)
			{
				const DrawCmd &d = frame.draws[di];
				if (d.indexCount < 3)
					continue;

				if (d.blendMode != curBlend)
				{
					curBlend = d.blendMode;
					applyBlend(curBlend);
				}

				if (d.scissorEnabled)
				{
					const int sx = static_cast<int>(d.scissorPx.x);
					const int sw = static_cast<int>(d.scissorPx.width);
					const int sh = static_cast<int>(d.scissorPx.height);
					const int sy = (sw <= 0 || sh <= 0)
									   ? 0
									   : (pass.viewportH - (static_cast<int>(d.scissorPx.y) + sh));
					const int fx = (sw <= 0 || sh <= 0) ? 0 : sx;
					const int fw = (sw <= 0 || sh <= 0) ? 0 : sw;
					const int fh = (sw <= 0 || sh <= 0) ? 0 : sh;

					if (!curScissorEn || curScissor[0] != fx || curScissor[1] != sy ||
						curScissor[2] != fw || curScissor[3] != fh)
					{
						rlDrawRenderBatchActive();
						rlEnableScissorTest();
						rlScissor(fx, sy, fw, fh);
						curScissorEn = true;
						curScissor[0] = fx;
						curScissor[1] = sy;
						curScissor[2] = fw;
						curScissor[3] = fh;
					}
				}
				else if (curScissorEn)
				{
					rlDrawRenderBatchActive();
					rlDisableScissorTest();
					curScissorEn = false;
				}

				constexpr uint32_t kSvgGammaFxId = 0xFFFFFFFFu;
                        const uint32_t wantFx = d.effect.valid() ? d.effect.id : 0u;
                        Impl::ShaderObj *activeShader = nullptr;
                        ::Shader *rawShader = nullptr;
                        uint32_t resolvedFx = 0u;

                        if (wantFx != 0)
                        {
                                if (auto sit = impl_->shaders.find(wantFx); sit != impl_->shaders.end())
                                {
                                        activeShader = &sit->second;
                                        rawShader = &activeShader->shader;
                                        resolvedFx = wantFx;
                                }
                        }
                        else if (d.indexCount > 0 && d.firstIndex < frame.indices.size())
                        {
                                const uint32_t vIdx = frame.indices[d.firstIndex];
                                if (vIdx < frame.vertices.size() && frame.vertices[vIdx].extraParams.y > 0.5f)
                                {
                                        if (!impl_->svgGammaInit)
                                        {
                                                static constexpr const char *kSvgGammaFs = R"GLSL(
#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
uniform vec4 colDiffuse;
out vec4 finalColor;
void main() {
    vec4 texColor = texture(texture0, fragTexCoord);
    vec4 res = texColor * (fragColor * colDiffuse);
    if (texColor.a <= 0.0) discard;
    if (texColor.a < 0.999 && res.a > 1e-5) {
        float cov = texColor.a;
        vec3 fg = clamp(res.rgb / res.a, vec3(0.0), vec3(1.0));
        float lum = dot(fg, vec3(0.2126, 0.7152, 0.0722));
        float invGamma = 1.0 / 1.65;
        float covLight = pow(cov, invGamma);
        float covDark  = 1.0 - pow(1.0 - cov, invGamma);
        float newCov   = mix(covDark, covLight, lum);
        res *= (newCov / cov);
    }
    finalColor = res;
}
)GLSL";
                                                impl_->svgGammaShader = LoadShaderFromMemory(nullptr, kSvgGammaFs);
                                                impl_->svgGammaInit = true;
                                        }
                                        if (impl_->svgGammaShader.id != 0)
                                        {
                                                rawShader = &impl_->svgGammaShader;
                                                resolvedFx = kSvgGammaFxId;
                                        }
                                }
                        }

                        if (resolvedFx != curEffectId)
                        {
                                if (curEffectId != 0)
                                        EndShaderMode();
                                if (rawShader)
                                        BeginShaderMode(*rawShader);
                                curEffectId = resolvedFx;
                                lastUniFx = 0;
                        }

				if (activeShader && d.uniformSize > 0 &&
					static_cast<size_t>(d.uniformOffset) + d.uniformSize <= frame.uniformData.size() &&
					(lastUniFx != resolvedFx || lastUniOff != d.uniformOffset || lastUniSize != d.uniformSize))
				{
					rlDrawRenderBatchActive();
					const uint8_t *base = frame.uniformData.data() + d.uniformOffset;
					for (const auto &u : activeShader->uniforms)
					{
						if (u.offset + u.size > d.uniformSize)
							continue;
						switch (u.type)
						{
						case UniformFieldType::Float:
							SetShaderValue(activeShader->shader, u.loc, base + u.offset, SHADER_UNIFORM_FLOAT);
							break;
						case UniformFieldType::Vec2:
							SetShaderValue(activeShader->shader, u.loc, base + u.offset, SHADER_UNIFORM_VEC2);
							break;
						case UniformFieldType::Vec3:
							SetShaderValue(activeShader->shader, u.loc, base + u.offset, SHADER_UNIFORM_VEC3);
							break;
						case UniformFieldType::Vec4:
							SetShaderValue(activeShader->shader, u.loc, base + u.offset, SHADER_UNIFORM_VEC4);
							break;
						case UniformFieldType::Int:
							SetShaderValue(activeShader->shader, u.loc, base + u.offset, SHADER_UNIFORM_INT);
							break;
						case UniformFieldType::Mat4:
							break;
						}
					}
					lastUniFx = resolvedFx;
					lastUniOff = d.uniformOffset;
					lastUniSize = d.uniformSize;
				}

				if (activeShader)
				{
					for (size_t s = 0; s < kMaxExtraEffectTextures; ++s)
					{
						if (d.extraTextures[s].valid() && activeShader->extraSamplerLocs[s] >= 0)
						{
							if (auto tit = impl_->textures.find(d.extraTextures[s].id); tit != impl_->textures.end())
								SetShaderValueTexture(activeShader->shader, activeShader->extraSamplerLocs[s], tit->second.tex);
						}
					}
				}

				unsigned int glTexId = 0;
				if (d.texture.valid())
				{
					if (auto tit = impl_->textures.find(d.texture.id); tit != impl_->textures.end())
						glTexId = tit->second.tex.id;
					else
						continue;
				}

				const size_t totalIndices = d.indexCount - (d.indexCount % 3);
				for (size_t off = 0; off < totalIndices; off += kMaxChunkIndices)
				{
					const size_t count = std::min(kMaxChunkIndices, totalIndices - off);
					rlCheckRenderBatchLimit(static_cast<int>(count));
					rlBegin(RL_QUADS);
					rlEnd();
					rlBegin(RL_TRIANGLES);
					rlSetTexture(glTexId);

					for (size_t i = 0; i < count; ++i)
					{
						const uint32_t idx = frame.indices[d.firstIndex + off + i];
						if (idx >= frame.vertices.size())
							continue;
						const UberVertex &v = frame.vertices[idx];
						rlColor4ub(v.color.r, v.color.g, v.color.b, v.color.a);
						rlTexCoord2f(v.uvOrLocal.x, v.uvOrLocal.y);
						rlVertex2f(v.pos.x, v.pos.y);
					}

					rlEnd();
					rlSetTexture(0);
				}
			}

			if (curEffectId != 0)
				EndShaderMode();
			if (curScissorEn)
			{
				rlDrawRenderBatchActive();
				rlDisableScissorTest();
			}
			rlDrawRenderBatchActive();

			if (isOffscreen)
				EndTextureMode();
			else if (frame.dpiScale != 1.0f)
				rlPopMatrix();
		}

		rlEnableColorBlend();
		rlSetBlendMode(RL_BLEND_ALPHA);
	}
} // namespace ZenitUI