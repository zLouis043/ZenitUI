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

#include "RaylibRenderer.hpp"
#include "Geometry2D.hpp"
#include "Logger.hpp"

#include <raylib.h>
#include <rlgl.h>

#include <algorithm>
#include <cmath>
#include <functional>
#include <string>
#include <unordered_map>

namespace ZenitUI
{
	namespace
	{
		constexpr int kRoundedCornerSegments = 12;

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

		::Color toRl(const Color &c) { return {c.r, c.g, c.b, c.a}; }
		::Vector2 toRl(const Vec2 &v) { return {v.x, v.y}; }
		::Rectangle toRl(const Rect &r) { return {r.x, r.y, r.width, r.height}; }

		Rect intersectRect(const Rect &a, const Rect &b)
		{
			const float x1 = std::max(a.x, b.x);
			const float y1 = std::max(a.y, b.y);
			const float x2 = std::min(a.x + a.width, b.x + b.width);
			const float y2 = std::min(a.y + a.height, b.y + b.height);
			return {x1, y1, std::max(0.0f, x2 - x1), std::max(0.0f, y2 - y1)};
		}

		void pushRlTransform(const Transform2D &t)
		{
			rlPushMatrix();
			rlTranslatef(t.pivot.x + t.translate.x, t.pivot.y + t.translate.y, 0.0f);
			rlRotatef(t.rotationDeg, 0.0f, 0.0f, 1.0f);
			rlScalef(t.scale, t.scale, 1.0f);
			rlTranslatef(-t.pivot.x, -t.pivot.y, 0.0f);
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
				logWarn("RaylibRenderer", "", 0, 0,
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

		bool isLegacyRaylibFragment(std::string_view fs)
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
	} // namespace

	struct RaylibRenderer::Resources
	{
		using UniformCache = std::unordered_map<
			std::string, int, TransparentStringHash, std::equal_to<>>;

		std::unordered_map<uint32_t, ::RenderTexture2D> targets;
		std::unordered_map<uint32_t, ::Texture2D> textures;
		std::unordered_map<uint32_t, ::Shader> shaders;
		std::unordered_map<uint32_t, UniformCache> shaderUniforms;
		uint32_t nextId{1};

		int uniformLocation(EffectHandle e, const char *name)
		{
			auto it = shaders.find(e.id);
			if (it == shaders.end())
				return -1;

			auto &cache = shaderUniforms[e.id];
			if (auto lit = cache.find(std::string_view(name)); lit != cache.end())
				return lit->second;

			const int loc = GetShaderLocation(it->second, name);
			cache.emplace(name, loc);
			return loc;
		}
	};

	RaylibRenderer::RaylibRenderer() : res_(std::make_unique<Resources>()) {}
	RaylibRenderer::~RaylibRenderer() = default;

	void RaylibRenderer::setDpiScale(float scale)
	{
		dpiScale_ = (scale > 0.01f) ? scale : 1.0f;
	}

	void RaylibRenderer::beginFrame()
	{
		if (dpiScale_ != 1.0f)
		{
			rlPushMatrix();
			rlScalef(dpiScale_, dpiScale_, 1.0f);
		}

		blendMode_ = BlendMode::Alpha;
		rlEnableColorBlend();
		rlSetBlendFactorsSeparate(RL_SRC_ALPHA, RL_ONE_MINUS_SRC_ALPHA,
								  RL_ONE, RL_ONE_MINUS_SRC_ALPHA,
								  RL_FUNC_ADD, RL_FUNC_ADD);
		rlSetBlendMode(RL_BLEND_CUSTOM_SEPARATE);
	}

	void RaylibRenderer::endFrame()
	{
		if (dpiScale_ != 1.0f)
			rlPopMatrix();

		rlDrawRenderBatchActive();
		blendMode_ = BlendMode::Alpha;
		rlEnableColorBlend();
		rlSetBlendMode(RL_BLEND_ALPHA);
	}

	void RaylibRenderer::fillRect(Rect r, Color c)
	{
		DrawRectangleRec(toRl(r), toRl(c));
	}

	void RaylibRenderer::fillRoundedRect(Rect r, float radiusPx, Color c)
	{
		const float maxR = std::min(r.width, r.height) * 0.5f;
		if (maxR <= 0.0f)
			return;
		const float roundness = std::clamp(radiusPx / maxR, 0.0f, 1.0f);
		DrawRectangleRounded(toRl(r), roundness, kRoundedCornerSegments, toRl(c));
	}

	void RaylibRenderer::fillCircle(Vec2 center, float radius, Color c)
	{
		DrawCircleV(toRl(center), radius, toRl(c));
	}

	void RaylibRenderer::strokeRect(Rect r, float thickness, Color c)
	{
		if (thickness <= 0.0f || r.width <= 0.0f || r.height <= 0.0f)
			return;
		DrawRectangleLinesEx(toRl(r), thickness, toRl(c));
	}

	void RaylibRenderer::drawGeometry(std::span<const Vertex2D> vertices,
									  std::span<const uint32_t> indices,
									  TextureHandle tex)
	{
		if (vertices.empty() || indices.size() < 3)
			return;

		unsigned int glTexId = 0;
		if (tex.valid() && res_)
		{
			if (auto it = res_->textures.find(tex.id); it != res_->textures.end())
				glTexId = it->second.id;
			else
				return;
		}

		constexpr size_t kMaxChunkIndices = 3072;
		const size_t totalIndices = indices.size() - (indices.size() % 3);

		for (size_t offset = 0; offset < totalIndices; offset += kMaxChunkIndices)
		{
			const size_t count = std::min(kMaxChunkIndices, totalIndices - offset);
			rlCheckRenderBatchLimit(static_cast<int>(count));
			rlBegin(RL_QUADS);
			rlEnd();
			rlBegin(RL_TRIANGLES);
			rlSetTexture(glTexId);

			for (size_t i = 0; i < count; ++i)
			{
				const uint32_t idx = indices[offset + i];
				if (idx >= vertices.size())
					continue;
				const Vertex2D &v = vertices[idx];
				rlColor4ub(v.color.r, v.color.g, v.color.b, v.color.a);
				rlTexCoord2f(v.uv.x, v.uv.y);
				rlVertex2f(v.pos.x, v.pos.y);
			}

			rlEnd();
			rlSetTexture(0);
		}
	}

	void RaylibRenderer::drawTexture(TextureHandle t, Rect src, Rect dst, Color tint)
	{
		if (auto it = res_->textures.find(t.id); it != res_->textures.end())
			DrawTexturePro(it->second, toRl(src), toRl(dst), {0.0f, 0.0f}, 0.0f, toRl(tint));
	}

	void RaylibRenderer::drawNineSlice(TextureHandle t, NineSlice s, Rect dst, Color tint)
	{
		if (auto it = res_->textures.find(t.id); it != res_->textures.end())
		{
			const ::NPatchInfo np = {
				{0.0f, 0.0f, static_cast<float>(t.width), static_cast<float>(t.height)},
				s.left,
				s.top,
				s.right,
				s.bottom,
				NPATCH_NINE_PATCH};
			DrawTextureNPatch(it->second, np, toRl(dst), {0.0f, 0.0f}, 0.0f, toRl(tint));
		}
	}

	TextureHandle RaylibRenderer::createTexture(int w, int h, const uint8_t *rgbaPixels)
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

		const uint32_t id = res_->nextId++;
		res_->textures[id] = tex;
		return {id, tex.width, tex.height};
	}

	void RaylibRenderer::updateTexture(TextureHandle t, Rect region, const uint8_t *rgbaPixels)
	{
		if (!t.valid() || !rgbaPixels || region.width <= 0.0f || region.height <= 0.0f)
			return;
		auto it = res_->textures.find(t.id);
		if (it == res_->textures.end())
			return;
		rlDrawRenderBatchActive();
		UpdateTextureRec(it->second, toRl(region), rgbaPixels);
	}

	void RaylibRenderer::destroyTexture(TextureHandle t)
	{
		if (auto it = res_->textures.find(t.id); it != res_->textures.end())
		{
			UnloadTexture(it->second);
			res_->textures.erase(it);
		}
	}

	std::string flattenEffectParamsForRaylib(std::string_view fs)
		{
			const size_t blockPos = fs.find("EffectParams");
			if (blockPos == std::string_view::npos)
				return std::string(fs);

			// Back up to start of `layout(...) uniform EffectParams` or `uniform EffectParams`
			size_t lineStart = fs.rfind('\n', blockPos);
			lineStart = (lineStart == std::string_view::npos) ? 0 : lineStart + 1;

			const size_t openBrace = fs.find('{', blockPos);
			const size_t closeBrace = (openBrace != std::string_view::npos) ? fs.find('}', openBrace) : std::string_view::npos;
			const size_t endSemi = (closeBrace != std::string_view::npos) ? fs.find(';', closeBrace) : std::string_view::npos;
			if (openBrace == std::string_view::npos || closeBrace == std::string_view::npos || endSemi == std::string_view::npos)
				return std::string(fs);

			std::string out(fs.substr(0, lineStart));
			std::string_view body = fs.substr(openBrace + 1, closeBrace - openBrace - 1);
			size_t pos = 0;
			while (pos < body.size())
			{
				const size_t semi = body.find(';', pos);
				if (semi == std::string_view::npos)
					break;
				std::string_view decl = body.substr(pos, semi - pos);
				while (!decl.empty() && (decl.front() == ' ' || decl.front() == '\t' || decl.front() == '\r' || decl.front() == '\n'))
					decl.remove_prefix(1);
				while (!decl.empty() && (decl.back() == ' ' || decl.back() == '\t' || decl.back() == '\r' || decl.back() == '\n'))
					decl.remove_suffix(1);
				if (!decl.empty())
				{
					out += "uniform ";
					out.append(decl);
					out += ";\n";
				}
				pos = semi + 1;
			}
			out.append(fs.substr(endSemi + 1));
			return out;
		}

	EffectHandle RaylibRenderer::createEffect(std::string_view fsSource,
											  std::string_view vsSource)
	{
		if (fsSource.empty())
			return {};

		const bool useBridge = vsSource.empty() && !isLegacyRaylibFragment(fsSource);
		const std::string fsStr = useBridge ? flattenEffectParamsForRaylib(fsSource) : std::string(fsSource);
		const std::string vsStr(vsSource);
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

		const uint32_t id = res_->nextId++;
		res_->shaders[id] = s;
		return {id};
	}

	void RaylibRenderer::destroyEffect(EffectHandle e)
	{
		if (auto it = res_->shaders.find(e.id); it != res_->shaders.end())
		{
			UnloadShader(it->second);
			res_->shaders.erase(it);
			res_->shaderUniforms.erase(e.id);
		}
	}

	void RaylibRenderer::pushTransform(const Transform2D &t)
	{
		transformStack_.push_back(t);
		pushRlTransform(t);
	}

	void RaylibRenderer::popTransform()
	{
		rlPopMatrix();
		if (!transformStack_.empty())
			transformStack_.pop_back();
	}

	Rect RaylibRenderer::transformClipToScreen(const Rect &local) const
	{
		if (transformStack_.empty())
			return local;

		Vec2 corners[4] = {
			{local.x, local.y},
			{local.x + local.width, local.y},
			{local.x, local.y + local.height},
			{local.x + local.width, local.y + local.height}};

		for (auto it = transformStack_.rbegin(); it != transformStack_.rend(); ++it)
		{
			for (auto &corner : corners)
				corner = applyTransform(*it, corner);
		}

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

	void RaylibRenderer::applyScissor(const Rect &clip)
	{
		const float scale = insideTarget_ ? 1.0f : dpiScale_;
		const int x = static_cast<int>(std::floor(clip.x * scale));
		const int y = static_cast<int>(std::floor(clip.y * scale));
		const int x2 = static_cast<int>(std::ceil((clip.x + clip.width) * scale));
		const int y2 = static_cast<int>(std::ceil((clip.y + clip.height) * scale));
		const int w = (clip.width <= 0.0f) ? 0 : std::max(0, x2 - x);
		const int h = (clip.height <= 0.0f) ? 0 : std::max(0, y2 - y);

		if (!insideTarget_)
		{
			if (w <= 0 || h <= 0)
				BeginScissorMode(0, 0, 0, 0);
			else
				BeginScissorMode(x, y, w, h);
			return;
		}

		rlDrawRenderBatchActive();
		rlEnableScissorTest();
		if (w <= 0 || h <= 0)
			rlScissor(0, 0, 0, 0);
		else
			rlScissor(x, currentTargetH_ - (y + h), w, h);
	}

	void RaylibRenderer::pushClip(Rect r)
	{
		const Rect screenRect = transformClipToScreen(r);

		if (clipActive_)
		{
			clipStack_.push_back(currentClip_);
			currentClip_ = intersectRect(currentClip_, screenRect);
		}
		else
		{
			const Rect bounds = insideTarget_
									? Rect{0.0f, 0.0f, static_cast<float>(currentTargetW_), static_cast<float>(currentTargetH_)}
									: Rect{0.0f, 0.0f, static_cast<float>(GetScreenWidth()) / dpiScale_, static_cast<float>(GetScreenHeight()) / dpiScale_};
			clipStack_.push_back(bounds);
			currentClip_ = intersectRect(bounds, screenRect);
			clipActive_ = true;
		}

		applyScissor(currentClip_);
	}

	void RaylibRenderer::popClip()
	{
		if (clipStack_.empty())
			return;

		currentClip_ = clipStack_.back();
		clipStack_.pop_back();

		if (clipStack_.empty())
		{
			clipActive_ = false;
			EndScissorMode();
			return;
		}

		applyScissor(currentClip_);
	}

	Rect RaylibRenderer::getClipRect() const
	{
		const Rect screenBounds{
			0.0f, 0.0f,
			static_cast<float>(GetScreenWidth()) / dpiScale_,
			static_cast<float>(GetScreenHeight()) / dpiScale_};
		if (insideTarget_ && !targetStates_.empty())
		{
			const auto &root = targetStates_.front();
			return root.clipActive ? root.currentClip : screenBounds;
		}
		return clipActive_ ? currentClip_ : screenBounds;
	}

	void RaylibRenderer::pushEffect(EffectHandle e)
	{
		auto it = res_->shaders.find(e.id);
		if (it == res_->shaders.end())
			return;
		effectStack_.push_back(e);
		BeginShaderMode(it->second);
	}

	void RaylibRenderer::popEffect()
	{
		if (effectStack_.empty())
			return;
		effectStack_.pop_back();
		EndShaderMode();

		if (!effectStack_.empty())
		{
			if (auto it = res_->shaders.find(effectStack_.back().id); it != res_->shaders.end())
				BeginShaderMode(it->second);
		}
	}

	void RaylibRenderer::setBlendMode(BlendMode mode)
	{
		if (blendMode_ == mode)
			return;
		rlDrawRenderBatchActive();
		blendMode_ = mode;
		switch (mode)
		{
		case BlendMode::Alpha:
			rlEnableColorBlend();
			rlSetBlendMode(RL_BLEND_ALPHA);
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
	}

	void RaylibRenderer::setEffectFloat(EffectHandle e, const char *name, float value)
	{
		const int loc = res_->uniformLocation(e, name);
		if (loc >= 0)
			SetShaderValue(res_->shaders[e.id], loc, &value, SHADER_UNIFORM_FLOAT);
	}

	void RaylibRenderer::setEffectVec2(EffectHandle e, const char *name, Vec2 value)
	{
		const int loc = res_->uniformLocation(e, name);
		if (loc >= 0)
		{
			const float arr[2] = {value.x, value.y};
			SetShaderValue(res_->shaders[e.id], loc, arr, SHADER_UNIFORM_VEC2);
		}
	}

	void RaylibRenderer::setEffectVec3(EffectHandle e, const char *name, Vec3 value)
	{
		const int loc = res_->uniformLocation(e, name);
		if (loc >= 0)
		{
			const float arr[3] = {value.x, value.y, value.z};
			SetShaderValue(res_->shaders[e.id], loc, arr, SHADER_UNIFORM_VEC3);
		}
	}

	void RaylibRenderer::setEffectVec4f(EffectHandle e, const char *name, Vec4 value)
	{
		const int loc = res_->uniformLocation(e, name);
		if (loc >= 0)
		{
			const float arr[4] = {value.x, value.y, value.z, value.w};
			SetShaderValue(res_->shaders[e.id], loc, arr, SHADER_UNIFORM_VEC4);
		}
	}

	void RaylibRenderer::setEffectVec4(EffectHandle e, const char *name, Color value)
	{
		const int loc = res_->uniformLocation(e, name);
		if (loc >= 0)
		{
			const float arr[4] = {
				value.r / 255.0f, value.g / 255.0f, value.b / 255.0f, value.a / 255.0f};
			SetShaderValue(res_->shaders[e.id], loc, arr, SHADER_UNIFORM_VEC4);
		}
	}

	void RaylibRenderer::suspendRenderState()
	{
		if (clipActive_)
			EndScissorMode();
		rlDrawRenderBatchActive();
		for (size_t i = 0; i < transformStack_.size(); ++i)
			rlPopMatrix();
	}

	void RaylibRenderer::restoreRenderState()
	{
		for (const auto &tr : transformStack_)
			pushRlTransform(tr);
		if (clipActive_)
			applyScissor(currentClip_);
	}

	TargetHandle RaylibRenderer::createTarget(int w, int h)
	{
		if (insideTarget_)
		{
			suspendRenderState();
			EndTextureMode();
		}

		const uint32_t id = res_->nextId++;
		res_->targets[id] = loadColorOnlyRenderTexture(w, h);

		if (insideTarget_)
		{
			if (auto it = res_->targets.find(currentTarget_.id); it != res_->targets.end())
				BeginTextureMode(it->second);
			restoreRenderState();
		}

		return {id, w, h};
	}

	void RaylibRenderer::destroyTarget(TargetHandle t)
	{
		if (auto it = res_->targets.find(t.id); it != res_->targets.end())
		{
			UnloadRenderTexture(it->second);
			res_->targets.erase(it);
		}
	}

	void RaylibRenderer::pushTarget(TargetHandle t)
	{
		auto it = res_->targets.find(t.id);
		if (it == res_->targets.end())
			return;

		suspendRenderState();
		if (insideTarget_)
			EndTextureMode();

		targetStates_.push_back({currentTarget_,
								 clipActive_,
								 currentClip_,
								 std::move(clipStack_),
								 std::move(transformStack_),
								 currentTargetW_,
								 currentTargetH_});

		clipActive_ = false;
		clipStack_.clear();
		currentClip_ = {0.0f, 0.0f, static_cast<float>(t.width), static_cast<float>(t.height)};
		transformStack_.clear();

		currentTarget_ = t;
		currentTargetW_ = t.width;
		currentTargetH_ = t.height;
		insideTarget_ = true;

		BeginTextureMode(it->second);
		ClearBackground(::BLANK);
	}

	void RaylibRenderer::popTarget()
	{
		suspendRenderState();
		EndTextureMode();

		if (!targetStates_.empty())
		{
			auto prev = std::move(targetStates_.back());
			targetStates_.pop_back();
			currentTarget_ = prev.target;
			clipActive_ = prev.clipActive;
			currentClip_ = prev.currentClip;
			clipStack_ = std::move(prev.clipStack);
			transformStack_ = std::move(prev.transformStack);
			currentTargetW_ = prev.targetW;
			currentTargetH_ = prev.targetH;
		}
		else
		{
			currentTarget_ = {};
			clipActive_ = false;
			clipStack_.clear();
			currentClip_ = {0.0f, 0.0f,
							static_cast<float>(GetScreenWidth()) / dpiScale_,
							static_cast<float>(GetScreenHeight()) / dpiScale_};
			transformStack_.clear();
			currentTargetW_ = 0;
			currentTargetH_ = 0;
		}

		insideTarget_ = currentTarget_.valid();

		if (insideTarget_)
		{
			if (auto it = res_->targets.find(currentTarget_.id); it != res_->targets.end())
				BeginTextureMode(it->second);
		}

		restoreRenderState();
	}

	void RaylibRenderer::drawTarget(TargetHandle t, Rect dst, Color tint)
	{
		auto it = res_->targets.find(t.id);
		if (it == res_->targets.end())
			return;
		const ::Texture2D tex = it->second.texture;
		const ::Rectangle src = {0.0f, 0.0f, static_cast<float>(tex.width), -static_cast<float>(tex.height)};
		DrawTexturePro(tex, src, toRl(dst), {0.0f, 0.0f}, 0.0f, toRl(tint));
	}

	void RaylibRenderer::drawTarget(TargetHandle t, Rect src, Rect dst, Color tint)
	{
		auto it = res_->targets.find(t.id);
		if (it == res_->targets.end())
			return;
		const ::Texture2D tex = it->second.texture;
		const ::Rectangle rlSrc = {
			src.x,
			static_cast<float>(tex.height) - src.y - src.height,
			src.width,
			-src.height};
		DrawTexturePro(tex, rlSrc, toRl(dst), {0.0f, 0.0f}, 0.0f, toRl(tint));
	}

	bool RaylibRenderer::inTarget() const
	{
		return insideTarget_;
	}

	void RaylibRenderer::clearTarget(TargetHandle t, Color c)
	{
		auto it = res_->targets.find(t.id);
		if (it == res_->targets.end())
			return;

		if (insideTarget_)
		{
			suspendRenderState();
			EndTextureMode();
		}

		BeginTextureMode(it->second);
		ClearBackground(toRl(c));
		EndTextureMode();

		if (insideTarget_)
		{
			if (auto cur = res_->targets.find(currentTarget_.id); cur != res_->targets.end())
				BeginTextureMode(cur->second);
			restoreRenderState();
		}
	}
} // namespace ZenitUI