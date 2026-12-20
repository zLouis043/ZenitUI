#include "render/Renderer.hpp"
#include "Geometry2D.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace ZenitUI
{
	namespace
	{
		Rect intersectRect(const Rect &a, const Rect &b)
		{
			const float x1 = std::max(a.x, b.x);
			const float y1 = std::max(a.y, b.y);
			const float x2 = std::min(a.x + a.width, b.x + b.width);
			const float y2 = std::min(a.y + a.height, b.y + b.height);
			return {x1, y1, std::max(0.0f, x2 - x1), std::max(0.0f, y2 - y1)};
		}

		bool rectExactEqual(const Rect &a, const Rect &b) noexcept
		{
			return a.x == b.x && a.y == b.y && a.width == b.width && a.height == b.height;
		}

		bool extraTexturesEqual(const std::array<TextureHandle, kMaxExtraEffectTextures> &a,
								const std::array<TextureHandle, kMaxExtraEffectTextures> &b) noexcept
		{
			for (size_t i = 0; i < kMaxExtraEffectTextures; ++i)
				if (a[i].id != b[i].id)
					return false;
			return true;
		}

		uint32_t alignUp(uint32_t value, uint32_t alignment) noexcept
		{
			const uint32_t a = (alignment > 1u) ? alignment : 1u;
			return ((value + a - 1u) / a) * a;
		}
	} // namespace

	Renderer::Renderer(IGpuBackend &backend)
		: backend_(backend),
		  caps_(backend.capabilities()),
		  geoMode_(caps_.supportsGpuSdf ? GeometryMode::GpuSdf : GeometryMode::CpuTessellated)
	{
	}

	Renderer::~Renderer() = default;

	void Renderer::setFramebufferSize(int widthPx, int heightPx) noexcept
	{
		fbWidth_ = std::max(1, widthPx);
		fbHeight_ = std::max(1, heightPx);
	}

	void Renderer::setFrameTime(double seconds) noexcept
	{
		frameTime_ = seconds;
	}

	void Renderer::setNativeFrameContext(void *nativeCtx) noexcept
	{
		nativeFrameCtx_ = nativeCtx;
	}

	bool Renderer::supports(Feature f) const
	{
		const GpuCapabilities c = backend_.capabilities();
		switch (f)
		{
		case Feature::Effects:
			return c.supportsEffects;
		case Feature::NestedTargets:
			return c.supportsNestedTargets;
		case Feature::TargetSubRect:
			return c.supportsTargetSubRect;
		}
		return false;
	}

	ShaderLanguage Renderer::shaderLanguage() const
	{
		return caps_.shaderLanguage;
	}

	void Renderer::setGeometryMode(GeometryMode mode)
	{
		if (mode == GeometryMode::GpuSdf && !caps_.supportsGpuSdf)
			geoMode_ = GeometryMode::CpuTessellated;
		else
			geoMode_ = mode;
	}

	GeometryMode Renderer::geometryMode() const
	{
		return geoMode_;
	}

	void Renderer::setDpiScale(float scale)
	{
		dpiScale_ = (scale > 0.01f) ? scale : 1.0f;
	}

	bool Renderer::canUseGpuSdf() const noexcept
	{
		return geoMode_ == GeometryMode::GpuSdf && caps_.supportsGpuSdf && effectStack_.empty();
	}

	void Renderer::beginFrame()
	{
		++frameCounter_;
		frame_.clear();
		frame_.framebufferSize = {static_cast<float>(fbWidth_), static_cast<float>(fbHeight_)};
		frame_.dpiScale = dpiScale_;
		frame_.time = frameTime_;

		passStack_.clear();
		clipStack_.clear();
		transformStack_.clear();
		effectStack_.clear();
		clipActive_ = false;
		blendMode_ = BlendMode::Alpha;

		const float projW = static_cast<float>(fbWidth_) / dpiScale_;
		const float projH = static_cast<float>(fbHeight_) / dpiScale_;
		currentClip_ = {0.0f, 0.0f, projW, projH};

		OpenPass mainPass{};
		mainPass.target = {};
		mainPass.viewportW = fbWidth_;
		mainPass.viewportH = fbHeight_;
		mainPass.projectionW = projW;
		mainPass.projectionH = projH;
		mainPass.clear = false;
		passStack_.push_back(std::move(mainPass));
	}

	void Renderer::endFrame()
	{
		while (!passStack_.empty())
		{
			OpenPass &top = passStack_.back();
			finalizePassSegment(top);
			passStack_.pop_back();
		}

		clipStack_.clear();
		transformStack_.clear();
		effectStack_.clear();
		clipActive_ = false;
		blendMode_ = BlendMode::Alpha;

		backend_.submit(frame_, nativeFrameCtx_);
	}

	void Renderer::closeOpenDraw(OpenPass &pass)
	{
		if (!pass.hasOpenDraw)
			return;
		if (pass.openDraw.indexCount > 0)
			pass.draws.push_back(pass.openDraw);
		pass.hasOpenDraw = false;
		pass.openDrawHasTexture = false;
		pass.openDraw = DrawCmd{};
	}

	void Renderer::finalizePassSegment(OpenPass &pass)
	{
		closeOpenDraw(pass);
		if (pass.draws.empty() && !pass.clear)
			return;

		const uint32_t firstDraw = static_cast<uint32_t>(frame_.draws.size());
		const uint32_t drawCount = static_cast<uint32_t>(pass.draws.size());
		frame_.draws.insert(frame_.draws.end(), pass.draws.begin(), pass.draws.end());

		RenderPassCmd cmd{};
		cmd.target = pass.target;
		cmd.viewportW = pass.viewportW;
		cmd.viewportH = pass.viewportH;
		cmd.projectionW = pass.projectionW;
		cmd.projectionH = pass.projectionH;
		cmd.clear = pass.clear;
		cmd.clearColor = pass.clearColor;
		cmd.firstDraw = firstDraw;
		cmd.drawCount = drawCount;
		frame_.passes.push_back(cmd);

		pass.draws.clear();
		pass.sampledTargetIds.clear();
		pass.clear = false;
	}

	void Renderer::splitOpenPassesIfTargetSampled(TargetHandle target)
	{
		if (!target.valid())
			return;
		for (auto &open : passStack_)
		{
			auto it = std::find(open.sampledTargetIds.begin(), open.sampledTargetIds.end(), target.id);
			if (it != open.sampledTargetIds.end())
				finalizePassSegment(open);
		}
	}

	void Renderer::snapshotActiveUniforms(EffectHandle fx,
										  uint32_t &outOffset,
										  uint32_t &outSize)
	{
		outOffset = 0;
		outSize = 0;
		if (!fx.valid())
			return;

		auto it = effects_.find(fx.id);
		if (it == effects_.end() || it->second.staging.empty())
			return;

		EffectState &es = it->second;
		if (es.lastSnapFrame == frameCounter_ && es.lastSnapVersion == es.version)
		{
			outOffset = es.lastSnapOffset;
			outSize = es.lastSnapSize;
			return;
		}

		const uint32_t align = std::max<uint32_t>(16u, caps_.uniformAlignment);
		const uint32_t curSize = static_cast<uint32_t>(frame_.uniformData.size());
		const uint32_t alignedOffset = alignUp(curSize, align);
		const uint32_t byteSize = static_cast<uint32_t>(es.staging.size());

		frame_.uniformData.resize(static_cast<size_t>(alignedOffset) + byteSize, 0u);
		std::memcpy(frame_.uniformData.data() + alignedOffset, es.staging.data(), byteSize);

		es.lastSnapOffset = alignedOffset;
		es.lastSnapSize = byteSize;
		es.lastSnapVersion = es.version;
		es.lastSnapFrame = frameCounter_;

		outOffset = alignedOffset;
		outSize = byteSize;
	}

	void Renderer::ensureDrawBatch(TextureHandle tex, bool requiresTexture)
	{
		if (!hasActivePass())
			return;

		OpenPass &pass = activePass();
		const EffectHandle curFx = effectStack_.empty() ? EffectHandle{} : effectStack_.back();

		std::array<TextureHandle, kMaxExtraEffectTextures> curExtra{};
		uint32_t curUniOff = 0;
		uint32_t curUniSize = 0;
		if (curFx.valid())
		{
			if (auto it = effects_.find(curFx.id); it != effects_.end())
				curExtra = it->second.extraTextures;
			snapshotActiveUniforms(curFx, curUniOff, curUniSize);
		}

		const bool curScissorEn = clipActive_;
		const Rect curScissorPx = curScissorEn ? computePhysicalScissor(currentClip_, pass) : Rect{};

		bool canCoalesce = false;
		if (pass.hasOpenDraw)
		{
			const DrawCmd &d = pass.openDraw;
			const bool stateMatches =
				d.effect.id == curFx.id &&
				d.blendMode == blendMode_ &&
				d.scissorEnabled == curScissorEn &&
				(!curScissorEn || rectExactEqual(d.scissorPx, curScissorPx)) &&
				d.uniformOffset == curUniOff &&
				d.uniformSize == curUniSize &&
				extraTexturesEqual(d.extraTextures, curExtra);

			if (stateMatches)
			{
				if (!requiresTexture)
				{
					canCoalesce = true;
				}
				else if (!pass.openDrawHasTexture)
				{
					pass.openDraw.texture = tex;
					pass.openDrawHasTexture = true;
					canCoalesce = true;
				}
				else if (d.texture.id == tex.id)
				{
					canCoalesce = true;
				}
			}
		}

		if (!canCoalesce)
		{
			closeOpenDraw(pass);
			DrawCmd next{};
			next.firstIndex = static_cast<uint32_t>(frame_.indices.size());
			next.indexCount = 0;
			next.scissorEnabled = curScissorEn;
			next.scissorPx = curScissorPx;
			next.texture = requiresTexture ? tex : TextureHandle{};
			next.extraTextures = curExtra;
			next.effect = curFx;
			next.blendMode = blendMode_;
			next.uniformOffset = curUniOff;
			next.uniformSize = curUniSize;

			pass.openDraw = next;
			pass.hasOpenDraw = true;
			pass.openDrawHasTexture = requiresTexture;
		}
	}

	Vec2 Renderer::transformPoint(Vec2 p) const
	{
		for (auto it = transformStack_.rbegin(); it != transformStack_.rend(); ++it)
			p = applyTransform(*it, p);
		return p;
	}

	Rect Renderer::transformClipToScreen(const Rect &local) const
	{
		if (transformStack_.empty())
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

	Rect Renderer::computePhysicalScissor(const Rect &clip, const OpenPass &pass) const
	{
		const float scale = pass.target.valid() ? 1.0f : dpiScale_;
		const float x = std::floor(clip.x * scale);
		const float y = std::floor(clip.y * scale);
		const float x2 = std::ceil((clip.x + clip.width) * scale);
		const float y2 = std::ceil((clip.y + clip.height) * scale);
		const float w = (clip.width <= 0.0f) ? 0.0f : std::max(0.0f, x2 - x);
		const float h = (clip.height <= 0.0f) ? 0.0f : std::max(0.0f, y2 - y);
		if (w <= 0.0f || h <= 0.0f)
			return {0.0f, 0.0f, 0.0f, 0.0f};
		return {x, y, w, h};
	}

	void Renderer::emitGeometry(std::span<const Vertex2D> vertices,
								std::span<const uint32_t> indices,
								TextureHandle tex,
								bool isTextGlyph)
	{
		if (!hasActivePass() || vertices.empty() || indices.size() < 3)
			return;

		const size_t totalIndices = indices.size() - (indices.size() % 3);
		const bool hasEffect = !effectStack_.empty();
		const bool isSolidNoTex = !tex.valid() && !hasEffect && caps_.supportsGpuSdf;
		const UberMode mode = isSolidNoTex
								  ? UberMode::Solid
								  : ((isTextGlyph && tex.valid() && !hasEffect && caps_.supportsGpuSdf)
										 ? UberMode::TextGlyph
										 : UberMode::Textured);
		const float modeF = static_cast<float>(mode);

		ensureDrawBatch(tex, /*requiresTexture=*/!isSolidNoTex);

		const uint32_t base = static_cast<uint32_t>(frame_.vertices.size());
		const bool hasTr = !transformStack_.empty();
		constexpr Vec4 z4{0.0f, 0.0f, 0.0f, 0.0f};
		const Vec4 extra{modeF, 0.0f, 0.0f, 0.0f};

		frame_.vertices.reserve(frame_.vertices.size() + vertices.size());
		for (const Vertex2D &v : vertices)
		{
			const Vec2 p = hasTr ? transformPoint(v.pos) : v.pos;
			frame_.vertices.push_back(UberVertex{p, v.uv, v.color, z4, extra});
		}

		const uint32_t vCount = static_cast<uint32_t>(vertices.size());
		frame_.indices.reserve(frame_.indices.size() + totalIndices);
		for (size_t i = 0; i < totalIndices; ++i)
		{
			const uint32_t idx = indices[i];
			frame_.indices.push_back(base + (idx < vCount ? idx : 0u));
		}
		activePass().openDraw.indexCount += static_cast<uint32_t>(totalIndices);
	}

	void Renderer::pushQuadIndices(uint32_t base)
	{
		frame_.indices.push_back(base + 0);
		frame_.indices.push_back(base + 3);
		frame_.indices.push_back(base + 2);
		frame_.indices.push_back(base + 0);
		frame_.indices.push_back(base + 2);
		frame_.indices.push_back(base + 1);
		activePass().openDraw.indexCount += 6;
	}

	void Renderer::pushSdfQuad(Rect logicalRect, float pad, Color c,
							   Vec4 rectParams, Vec4 extraParams)
	{
		if (!hasActivePass() || logicalRect.width <= 0.0f || logicalRect.height <= 0.0f || c.a == 0)
			return;

		ensureDrawBatch({}, /*requiresTexture=*/false);

		const float hw = logicalRect.width * 0.5f;
		const float hh = logicalRect.height * 0.5f;
		const float cx = logicalRect.x + hw;
		const float cy = logicalRect.y + hh;
		const float ex = hw + pad;
		const float ey = hh + pad;

		const bool hasTr = !transformStack_.empty();
		auto xform = [&](Vec2 p) -> Vec2
		{ return hasTr ? transformPoint(p) : p; };

		const uint32_t base = static_cast<uint32_t>(frame_.vertices.size());
		frame_.vertices.push_back(UberVertex{xform({cx - ex, cy - ey}), {-ex, -ey}, c, rectParams, extraParams});
		frame_.vertices.push_back(UberVertex{xform({cx + ex, cy - ey}), {+ex, -ey}, c, rectParams, extraParams});
		frame_.vertices.push_back(UberVertex{xform({cx + ex, cy + ey}), {+ex, +ey}, c, rectParams, extraParams});
		frame_.vertices.push_back(UberVertex{xform({cx - ex, cy + ey}), {-ex, +ey}, c, rectParams, extraParams});
		pushQuadIndices(base);
	}

	void Renderer::pushTexturedQuad(Rect dst, float u0, float v0, float u1, float v1,
									Color c, TextureHandle tex)
	{
		if (!hasActivePass() || dst.width <= 0.0f || dst.height <= 0.0f || c.a == 0)
			return;

		ensureDrawBatch(tex, /*requiresTexture=*/true);

		const bool hasTr = !transformStack_.empty();
		auto xform = [&](Vec2 p) -> Vec2
		{ return hasTr ? transformPoint(p) : p; };

		constexpr Vec4 z4{0.0f, 0.0f, 0.0f, 0.0f};
		const uint32_t base = static_cast<uint32_t>(frame_.vertices.size());
		frame_.vertices.push_back(UberVertex{xform({dst.x, dst.y}), {u0, v0}, c, z4, z4});
		frame_.vertices.push_back(UberVertex{xform({dst.x + dst.width, dst.y}), {u1, v0}, c, z4, z4});
		frame_.vertices.push_back(UberVertex{xform({dst.x + dst.width, dst.y + dst.height}), {u1, v1}, c, z4, z4});
		frame_.vertices.push_back(UberVertex{xform({dst.x, dst.y + dst.height}), {u0, v1}, c, z4, z4});
		pushQuadIndices(base);
	}

	// ---- Geometry & SDF Shape Primitives ----

	void Renderer::drawGeometry(std::span<const Vertex2D> vertices,
								std::span<const uint32_t> indices,
								TextureHandle tex)
	{
		if (observer_)
			observer_->onDrawGeometry(vertices.size(), indices.size(), tex);
		emitGeometry(vertices, indices, tex);
	}

	void Renderer::drawTextGeometry(std::span<const Vertex2D> vertices,
									std::span<const uint32_t> indices,
									TextureHandle atlasTex)
	{
		if (observer_)
			observer_->onDrawGeometry(vertices.size(), indices.size(), atlasTex);
		emitGeometry(vertices, indices, atlasTex, /*isTextGlyph=*/true);
	}

	void Renderer::fillRect(Rect r, Color c)
	{
		if (observer_)
			observer_->onFillRect(r, c);
		if (r.width <= 0.0f || r.height <= 0.0f || c.a == 0)
			return;
		if (!canUseGpuSdf())
		{
			const auto m = Geometry2D::buildQuad(r, c);
			if (!m.empty())
				emitGeometry(m.vertexSpan(), m.indexSpan(), {});
			return;
		}
		if (transformStack_.empty())
		{
			pushSdfQuad(r, 0.0f, c, {0.0f, 0.0f, 0.0f, 0.0f},
						{static_cast<float>(UberMode::Solid), 0.0f, 0.0f, 0.0f});
		}
		else
		{
			pushSdfQuad(r, 1.0f, c,
						{r.width * 0.5f, r.height * 0.5f, 0.0f, 0.0f},
						{static_cast<float>(UberMode::RoundedFill), 0.0f, 0.0f, 0.0f});
		}
	}

	void Renderer::fillRoundedRect(Rect r, float radiusPx, Color c)
	{
		if (r.width <= 0.0f || r.height <= 0.0f || c.a == 0)
			return;
		if (radiusPx <= 0.0f)
		{
			fillRect(r, c);
			return;
		}
		if (!canUseGpuSdf())
		{
			const auto m = Geometry2D::buildRoundedRectFill(r, radiusPx, c);
			if (!m.empty())
				emitGeometry(m.vertexSpan(), m.indexSpan(), {});
			return;
		}
		const float hw = r.width * 0.5f;
		const float hh = r.height * 0.5f;
		const float clampedR = std::clamp(radiusPx, 0.0f, std::min(hw, hh));
		pushSdfQuad(r, 1.0f, c,
					{hw, hh, clampedR, 0.0f},
					{static_cast<float>(UberMode::RoundedFill), 0.0f, 0.0f, 0.0f});
	}

	void Renderer::fillCircle(Vec2 center, float radius, Color c)
	{
		if (radius <= 0.0f || c.a == 0)
			return;
		if (!canUseGpuSdf())
		{
			const auto m = Geometry2D::buildCircle(center, radius, c);
			if (!m.empty())
				emitGeometry(m.vertexSpan(), m.indexSpan(), {});
			return;
		}
		const Rect box{center.x - radius, center.y - radius, radius * 2.0f, radius * 2.0f};
		pushSdfQuad(box, 1.0f, c,
					{radius, 0.0f, 0.0f, 0.0f},
					{static_cast<float>(UberMode::CircleFill), 0.0f, 0.0f, 0.0f});
	}

	void Renderer::strokeRect(Rect r, float thickness, Color c)
	{
		if (thickness <= 0.0f || r.width <= 0.0f || r.height <= 0.0f || c.a == 0)
			return;
		if (!canUseGpuSdf())
		{
			const auto m = Geometry2D::buildRectStroke(r, thickness, c);
			if (!m.empty())
				emitGeometry(m.vertexSpan(), m.indexSpan(), {});
			return;
		}
		fillBorder(r, EdgeInsets{thickness, thickness, thickness, thickness}, c);
	}

	void Renderer::strokeRoundedRect(Rect r, float radiusPx, float thickness, Color c)
	{
		if (thickness <= 0.0f || r.width <= 0.0f || r.height <= 0.0f || c.a == 0)
			return;
		if (radiusPx <= 0.0f)
		{
			strokeRect(r, thickness, c);
			return;
		}
		if (!canUseGpuSdf())
		{
			const auto m = Geometry2D::buildRoundedRectStroke(r, radiusPx, thickness, c);
			if (!m.empty())
				emitGeometry(m.vertexSpan(), m.indexSpan(), {});
			return;
		}
		const float hw = r.width * 0.5f;
		const float hh = r.height * 0.5f;
		const float clampedR = std::clamp(radiusPx, 0.0f, std::min(hw, hh));
		pushSdfQuad(r, 1.0f, c,
					{hw, hh, clampedR, thickness},
					{static_cast<float>(UberMode::RoundedStroke), 0.0f, 0.0f, 0.0f});
	}

	void Renderer::fillBorder(Rect r, EdgeInsets sides, Color c)
	{
		if (r.width <= 0.0f || r.height <= 0.0f || c.a == 0 || sides.empty())
			return;
		if (!canUseGpuSdf())
		{
			const auto m = Geometry2D::buildBorder(r, sides, c);
			if (!m.empty())
				emitGeometry(m.vertexSpan(), m.indexSpan(), {});
			return;
		}
		const float hw = r.width * 0.5f;
		const float hh = r.height * 0.5f;
		const float pad = transformStack_.empty() ? 0.5f : 1.0f;
		pushSdfQuad(r, pad, c,
					{hw, hh, std::max(0.0f, sides.top), std::max(0.0f, sides.right)},
					{static_cast<float>(UberMode::PerSideBorder),
					 std::max(0.0f, sides.bottom), std::max(0.0f, sides.left), 0.0f});
	}

	void Renderer::drawBoxShadow(Rect r, float radiusPx, Vec2 offset, float blurPx, Color c)
	{
		if (r.width <= 0.0f || r.height <= 0.0f || c.a == 0)
			return;
		if (!canUseGpuSdf())
		{
			const float blur = std::max(0.0f, blurPx);
			const int layers = (blur > 0.5f)
								   ? std::clamp(static_cast<int>(std::ceil(blur * 0.5f)), 2, 12)
								   : 1;

			for (int i = layers - 1; i >= 0; --i)
			{
				const float t = (layers > 1)
									? (static_cast<float>(i) / static_cast<float>(layers - 1))
									: 0.0f;
				const float expand = blur * t;
				const float alphaFactor = (layers > 1)
											  ? ((1.0f - t * 0.85f) / static_cast<float>(layers))
											  : 1.0f;
				Color lc = c;
				lc.a = static_cast<uint8_t>(std::clamp(
					std::lround(static_cast<float>(c.a) * alphaFactor), 0L, 255L));
				if (lc.a == 0)
					continue;

				const Rect sr{
					r.x + offset.x - expand,
					r.y + offset.y - expand,
					r.width + expand * 2.0f,
					r.height + expand * 2.0f};
				if (radiusPx > 0.0f || expand > 0.0f)
					fillRoundedRect(sr, radiusPx + expand, lc);
				else
					fillRect(sr, lc);
			}
			return;
		}
		const float hw = r.width * 0.5f;
		const float hh = r.height * 0.5f;
		const float clampedR = std::clamp(radiusPx, 0.0f, std::min(hw, hh));
		const float sigma = std::max(0.0f, blurPx) * 0.5f;
		const float pad = (sigma >= 0.25f) ? (std::ceil(3.0f * sigma) + 1.0f) : 1.0f;
		const Rect shifted{r.x + offset.x, r.y + offset.y, r.width, r.height};
		pushSdfQuad(shifted, pad, c,
					{hw, hh, clampedR, sigma},
					{static_cast<float>(UberMode::BoxShadow), 0.0f, 0.0f, 0.0f});
	}

	// ---- Textures ----

	TextureHandle Renderer::createTexture(int w, int h, const uint8_t *rgbaPixels)
	{
		return backend_.createTexture(w, h, rgbaPixels);
	}

	void Renderer::updateTexture(TextureHandle t, Rect region, const uint8_t *rgbaPixels)
	{
		if (!t.valid() || !rgbaPixels)
			return;
		const int rw = static_cast<int>(region.width);
		const int rh = static_cast<int>(region.height);
		if (rw <= 0 || rh <= 0)
			return;

		if (observer_)
			observer_->onUpdateTexture(t, region, rgbaPixels);

		const uint32_t dataSize = static_cast<uint32_t>(rw) * static_cast<uint32_t>(rh) * 4u;
		const uint32_t dataOffset = static_cast<uint32_t>(frame_.uploadPixels.size());
		frame_.uploadPixels.resize(static_cast<size_t>(dataOffset) + dataSize);
		std::memcpy(frame_.uploadPixels.data() + dataOffset, rgbaPixels, dataSize);

		frame_.uploads.push_back(TextureUploadCmd{t, region, dataOffset, dataSize});
	}

	void Renderer::destroyTexture(TextureHandle t)
	{
		backend_.destroyTexture(t);
	}

	void Renderer::drawTexture(TextureHandle t, Rect src, Rect dst, Color tint)
	{
		if (!t.valid() || t.width <= 0 || t.height <= 0)
			return;
		const float tw = static_cast<float>(t.width);
		const float th = static_cast<float>(t.height);
		pushTexturedQuad(dst,
						 src.x / tw, src.y / th,
						 (src.x + src.width) / tw, (src.y + src.height) / th,
						 tint, t);
	}

	void Renderer::drawNineSlice(TextureHandle t, NineSlice s, Rect dst, Color tint)
	{
		if (!t.valid() || t.width <= 0 || t.height <= 0 || dst.width <= 0.0f || dst.height <= 0.0f)
			return;
		const float tw = static_cast<float>(t.width);
		const float th = static_cast<float>(t.height);
		const float sl = std::min(static_cast<float>(s.left), dst.width * 0.5f);
		const float sr = std::min(static_cast<float>(s.right), dst.width * 0.5f);
		const float st = std::min(static_cast<float>(s.top), dst.height * 0.5f);
		const float sb = std::min(static_cast<float>(s.bottom), dst.height * 0.5f);

		const float xs[4] = {dst.x, dst.x + sl, dst.x + dst.width - sr, dst.x + dst.width};
		const float ys[4] = {dst.y, dst.y + st, dst.y + dst.height - sb, dst.y + dst.height};
		const float us[4] = {0.0f, static_cast<float>(s.left) / tw, (tw - static_cast<float>(s.right)) / tw, 1.0f};
		const float vs[4] = {0.0f, static_cast<float>(s.top) / th, (th - static_cast<float>(s.bottom)) / th, 1.0f};

		for (int row = 0; row < 3; ++row)
		{
			for (int col = 0; col < 3; ++col)
			{
				const Rect cell{xs[col], ys[row], xs[col + 1] - xs[col], ys[row + 1] - ys[row]};
				if (cell.width > 0.0f && cell.height > 0.0f)
					pushTexturedQuad(cell, us[col], vs[row], us[col + 1], vs[row + 1], tint, t);
			}
		}
	}

	// ---- State Stacks ----

	void Renderer::pushTransform(const Transform2D &t)
	{
		if (observer_)
			observer_->onPushTransform(t);
		transformStack_.push_back(t);
	}

	void Renderer::popTransform()
	{
		if (!transformStack_.empty())
			transformStack_.pop_back();
	}

	void Renderer::pushClip(Rect r)
	{
		if (observer_)
			observer_->onPushClip(r);
		const Rect screenRect = transformClipToScreen(r);
		if (clipActive_)
		{
			clipStack_.push_back(currentClip_);
			currentClip_ = intersectRect(currentClip_, screenRect);
		}
		else
		{
			const Rect bounds = hasActivePass()
									? Rect{0.0f, 0.0f, activePass().projectionW, activePass().projectionH}
									: Rect{0.0f, 0.0f, static_cast<float>(fbWidth_) / dpiScale_, static_cast<float>(fbHeight_) / dpiScale_};
			clipStack_.push_back(bounds);
			currentClip_ = intersectRect(bounds, screenRect);
			clipActive_ = true;
		}
	}

	void Renderer::popClip()
	{
		if (observer_)
			observer_->onPopClip();
		if (clipStack_.empty())
			return;
		currentClip_ = clipStack_.back();
		clipStack_.pop_back();
		if (clipStack_.empty())
			clipActive_ = false;
	}

	Rect Renderer::getClipRect() const
	{
		const Rect fbBounds{
			0.0f, 0.0f,
			static_cast<float>(fbWidth_) / dpiScale_,
			static_cast<float>(fbHeight_) / dpiScale_};
		if (passStack_.size() > 1)
		{
			const OpenPass &firstChild = passStack_[1];
			return firstChild.savedClipActive ? firstChild.savedCurrentClip : fbBounds;
		}
		return clipActive_ ? currentClip_ : fbBounds;
	}

	Rect Renderer::transformRectToPass(const Rect &r) const
	{
		return transformClipToScreen(r);
	}

	Rect Renderer::currentPassClip() const
	{
		if (clipActive_)
			return currentClip_;
		if (hasActivePass())
			return {0.0f, 0.0f, passStack_.back().projectionW, passStack_.back().projectionH};
		return {0.0f, 0.0f,
				static_cast<float>(fbWidth_) / dpiScale_,
				static_cast<float>(fbHeight_) / dpiScale_};
	}

	void Renderer::pushEffect(EffectHandle e)
	{
		if (observer_)
			observer_->onPushEffect(e);
		if (!e.valid() || effects_.find(e.id) == effects_.end())
			return;
		effectStack_.push_back(e);
	}

	void Renderer::popEffect()
	{
		if (!effectStack_.empty())
			effectStack_.pop_back();
	}

	void Renderer::setBlendMode(BlendMode mode)
	{
		blendMode_ = mode;
	}

	// ---- Off-Screen Render Targets ----

	TargetHandle Renderer::createTarget(int w, int h)
	{
		TargetHandle t = backend_.createTarget(w, h);
		if (t.valid())
			targetTextures_[t.id] = backend_.targetTexture(t);
		return t;
	}

	void Renderer::destroyTarget(TargetHandle t)
	{
		targetTextures_.erase(t.id);
		backend_.destroyTarget(t);
	}

	void Renderer::pushTarget(TargetHandle t)
	{
		if (!t.valid())
			return;
		if (observer_)
			observer_->onPushTarget(t);
		if (!hasActivePass())
			return;

		closeOpenDraw(activePass());
		splitOpenPassesIfTargetSampled(t);

		OpenPass child{};
		child.target = t;
		child.viewportW = t.width;
		child.viewportH = t.height;
		child.projectionW = static_cast<float>(t.width);
		child.projectionH = static_cast<float>(t.height);
		child.clear = true;
		child.clearColor = {0, 0, 0, 0};

		child.savedClipActive = clipActive_;
		child.savedCurrentClip = currentClip_;
		child.savedClipStack = std::move(clipStack_);
		child.savedTransformStack = std::move(transformStack_);

		clipActive_ = false;
		clipStack_.clear();
		currentClip_ = {0.0f, 0.0f, child.projectionW, child.projectionH};
		transformStack_.clear();

		passStack_.push_back(std::move(child));
	}

	void Renderer::popTarget()
	{
		if (observer_)
			observer_->onPopTarget();
		if (passStack_.size() <= 1)
			return;

		OpenPass finished = std::move(passStack_.back());
		passStack_.pop_back();

		finalizePassSegment(finished);

		clipActive_ = finished.savedClipActive;
		currentClip_ = finished.savedCurrentClip;
		clipStack_ = std::move(finished.savedClipStack);
		transformStack_ = std::move(finished.savedTransformStack);
	}

	void Renderer::drawTarget(TargetHandle t, Rect dst, Color tint)
	{
		if (!t.valid())
			return;
		drawTarget(t, {0.0f, 0.0f, static_cast<float>(t.width), static_cast<float>(t.height)}, dst, tint);
	}

	void Renderer::drawTarget(TargetHandle t, Rect src, Rect dst, Color tint)
	{
		if (!t.valid() || t.width <= 0 || t.height <= 0)
			return;
		if (observer_)
			observer_->onDrawTarget(t, src, dst);
		if (!hasActivePass())
			return;

		TextureHandle tex{};
		if (auto it = targetTextures_.find(t.id); it != targetTextures_.end())
			tex = it->second;
		else
			tex = backend_.targetTexture(t);
		if (!tex.valid())
			return;

		const float tw = static_cast<float>(t.width);
		const float th = static_cast<float>(t.height);
		const float u0 = src.x / tw;
		const float u1 = (src.x + src.width) / tw;
		float vTop = src.y / th;
		float vBot = (src.y + src.height) / th;
		if (backend_.targetsOriginBottomLeft())
		{
			vTop = 1.0f - vTop;
			vBot = 1.0f - vBot;
		}

		OpenPass &pass = activePass();
		if (std::find(pass.sampledTargetIds.begin(), pass.sampledTargetIds.end(), t.id) ==
			pass.sampledTargetIds.end())
		{
			pass.sampledTargetIds.push_back(t.id);
		}

		pushTexturedQuad(dst, u0, vTop, u1, vBot, tint, tex);
	}

	void Renderer::clearTarget(TargetHandle t, Color c)
	{
		if (!t.valid())
			return;
		if (hasActivePass())
		{
			closeOpenDraw(activePass());
			splitOpenPassesIfTargetSampled(t);
		}
		RenderPassCmd cmd{};
		cmd.target = t;
		cmd.viewportW = t.width;
		cmd.viewportH = t.height;
		cmd.projectionW = static_cast<float>(t.width);
		cmd.projectionH = static_cast<float>(t.height);
		cmd.clear = true;
		cmd.clearColor = c;
		cmd.firstDraw = 0;
		cmd.drawCount = 0;
		frame_.passes.push_back(cmd);
	}

	bool Renderer::inTarget() const
	{
		return passStack_.size() > 1;
	}

	// ---- Shader Effects & Uniforms ----

	EffectHandle Renderer::createEffect(std::string_view fsSource,
										std::string_view vsSource)
	{
		EffectDesc desc{};
		desc.language = caps_.shaderLanguage;
		desc.fragmentSource = fsSource;
		desc.vertexSource = vsSource;
		return createEffect(desc);
	}

	EffectHandle Renderer::createEffect(const EffectDesc &desc)
	{
		if (!desc.valid())
			return {};

		UniformLayout reflected{};
		EffectHandle h = backend_.createEffect(desc, &reflected);
		if (!h.valid())
			return {};

		EffectState state{};
		const bool hasExplicitLayout =
			desc.layout.blockSize > 0 || !desc.layout.fields.empty() || !desc.layout.extraTextures.empty();
		state.layout = hasExplicitLayout ? desc.layout : std::move(reflected);

		uint32_t blockBytes = state.layout.blockSize;
		for (const auto &f : state.layout.fields)
			blockBytes = std::max(blockBytes, f.offset + f.size);
		if (blockBytes > 0)
			state.staging.assign(alignUp(blockBytes, 16u), 0u);

		effects_[h.id] = std::move(state);
		return h;
	}

	void Renderer::destroyEffect(EffectHandle e)
	{
		effects_.erase(e.id);
		backend_.destroyEffect(e);
	}

	void Renderer::writeUniformBytes(EffectHandle e, const char *name,
									 const void *data, size_t size)
	{
		if (!e.valid() || !name || !data || size == 0)
			return;
		auto it = effects_.find(e.id);
		if (it == effects_.end())
			return;

		EffectState &es = it->second;
		const UniformFieldDesc *field = es.layout.findField(name);
		if (!field)
			return;

		const size_t copySize = (field->size > 0) ? std::min<size_t>(size, field->size) : size;
		const size_t endByte = static_cast<size_t>(field->offset) + copySize;
		if (endByte > caps_.maxUniformBlockSize)
			return;

		if (es.staging.size() < endByte)
			es.staging.resize(alignUp(static_cast<uint32_t>(endByte), 16u), 0u);

		if (std::memcmp(es.staging.data() + field->offset, data, copySize) != 0)
		{
			std::memcpy(es.staging.data() + field->offset, data, copySize);
			++es.version;
		}
	}

	void Renderer::setEffectFloat(EffectHandle e, const char *name, float value)
	{
		if (observer_)
			observer_->onSetEffectFloat(e, name, value);
		writeUniformBytes(e, name, &value, sizeof(float));
	}

	void Renderer::setEffectVec2(EffectHandle e, const char *name, Vec2 value)
	{
		if (observer_)
			observer_->onSetEffectVec2(e, name, value);
		const float arr[2] = {value.x, value.y};
		writeUniformBytes(e, name, arr, sizeof(arr));
	}

	void Renderer::setEffectVec3(EffectHandle e, const char *name, Vec3 value)
	{
		if (observer_)
			observer_->onSetEffectVec3(e, name, value);
		const float arr[3] = {value.x, value.y, value.z};
		writeUniformBytes(e, name, arr, sizeof(arr));
	}

	void Renderer::setEffectVec4f(EffectHandle e, const char *name, Vec4 value)
	{
		if (observer_)
			observer_->onSetEffectVec4f(e, name, value);
		const float arr[4] = {value.x, value.y, value.z, value.w};
		writeUniformBytes(e, name, arr, sizeof(arr));
	}

	void Renderer::setEffectVec4(EffectHandle e, const char *name, Color value)
	{
		if (observer_)
			observer_->onSetEffectVec4(e, name, value);
		const float arr[4] = {
			value.r / 255.0f, value.g / 255.0f, value.b / 255.0f, value.a / 255.0f};
		writeUniformBytes(e, name, arr, sizeof(arr));
	}

	void Renderer::setEffectBlock(EffectHandle e, std::span<const uint8_t> bytes)
	{
		if (!e.valid() || bytes.empty())
			return;
		auto it = effects_.find(e.id);
		if (it == effects_.end())
			return;

		EffectState &es = it->second;
		const size_t clampedSize = std::min<size_t>(bytes.size(), caps_.maxUniformBlockSize);
		const size_t alignedSize = alignUp(static_cast<uint32_t>(clampedSize), 16u);
		if (es.staging.size() < alignedSize)
			es.staging.resize(alignedSize, 0u);

		if (std::memcmp(es.staging.data(), bytes.data(), clampedSize) != 0)
		{
			std::memcpy(es.staging.data(), bytes.data(), clampedSize);
			++es.version;
		}
	}

	void Renderer::setEffectTexture(EffectHandle e, uint32_t slot, TextureHandle tex)
	{
		if (!e.valid() || slot >= kMaxExtraEffectTextures)
			return;
		auto it = effects_.find(e.id);
		if (it == effects_.end())
			return;
		it->second.extraTextures[slot] = tex;
	}

	void Renderer::setEffectTexture(EffectHandle e, std::string_view name, TextureHandle tex)
	{
		if (!e.valid() || name.empty())
			return;
		auto it = effects_.find(e.id);
		if (it == effects_.end())
			return;
		const int slot = it->second.layout.findTextureSlot(name);
		if (slot >= 0 && static_cast<size_t>(slot) < kMaxExtraEffectTextures)
			it->second.extraTextures[static_cast<size_t>(slot)] = tex;
	}
} // namespace ZenitUI