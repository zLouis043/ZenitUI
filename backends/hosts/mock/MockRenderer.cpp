#include "MockRenderer.hpp"

#include <algorithm>

namespace ZenitUI::Test
{
	void MockRenderer::reset()
	{
		fillRectCount = 0;
		drawTextCount = 0;
		pushClipCount = 0;
		popClipCount = 0;
		pushEffectCount = 0;
		createTargetCount = 0;
		destroyTargetCount = 0;
		pushTargetCount = 0;
		liveTargets = 0;
		activeTargetDepth = 0;
		lastCreatedTargetW = 0;
		lastCreatedTargetH = 0;
		drawGeometryCalls = 0;
		verticesSubmitted = 0;
		indicesSubmitted = 0;

		createTextureCount = 0;
		updateTextureCount = 0;
		destroyTextureCount = 0;
		liveTextures = 0;
		dynamicTextures.clear();

		lastPushedEffect = {};
		lastDrawTargetSrc = {};
		lastDrawTargetDst = {};

		supportsEffects = false;
		supportsNestedTargets = false;
		supportsTargetSubRect = false;

		drawnTexts.clear();
		clipStack.clear();
		currentClip = {0, 0, 1e9f, 1e9f};
		transformHistory.clear();

		capturedFloat.clear();
		capturedVec2.clear();
		capturedVec3.clear();
		capturedVec4f.clear();
		capturedColor.clear();
	}

	void MockRenderer::beginFrame() {}
	void MockRenderer::endFrame() {}
	void MockRenderer::setDpiScale(float) {}

	bool MockRenderer::supports(Feature f) const
	{
		switch (f)
		{
		case Feature::Effects:
			return supportsEffects;
		case Feature::NestedTargets:
			return supportsNestedTargets;
		case Feature::TargetSubRect:
			return supportsTargetSubRect;
		default:
			return false;
		}
	}

	void MockRenderer::fillRect(Rect, Color) { ++fillRectCount; }
	void MockRenderer::fillRoundedRect(Rect, float, Color) {}
	void MockRenderer::fillCircle(Vec2, float, Color) {}
	void MockRenderer::strokeRect(Rect, float, Color) {}
	void MockRenderer::strokeRoundedRect(Rect, float, float, Color) {}
	void MockRenderer::drawTexture(TextureHandle, Rect, Rect, Color) {}
	void MockRenderer::drawNineSlice(TextureHandle, NineSlice, Rect, Color) {}

	void MockRenderer::drawGeometry(std::span<const Vertex2D> vertices,
									std::span<const uint32_t> indices,
									TextureHandle)
	{
		++drawGeometryCalls;
		verticesSubmitted += vertices.size();
		indicesSubmitted += indices.size();
	}

	TextureHandle MockRenderer::createTexture(int w, int h, const uint8_t *rgbaPixels)
	{
		if (w <= 0 || h <= 0)
			return {};
		const uint32_t id = nextTextureId_++;
		DynamicTexture tex;
		tex.width = w;
		tex.height = h;
		const size_t bytes = static_cast<size_t>(w) * static_cast<size_t>(h) * 4u;
		if (rgbaPixels)
			tex.pixels.assign(rgbaPixels, rgbaPixels + bytes);
		else
			tex.pixels.assign(bytes, 0u);
		dynamicTextures[id] = std::move(tex);
		++createTextureCount;
		++liveTextures;
		return TextureHandle{id, w, h};
	}

	void MockRenderer::updateTexture(TextureHandle t, Rect region, const uint8_t *rgbaPixels)
	{
		if (!t.valid() || !rgbaPixels)
			return;
		auto it = dynamicTextures.find(t.id);
		if (it == dynamicTextures.end())
			return;
		auto &tex = it->second;
		const int rx = static_cast<int>(region.x);
		const int ry = static_cast<int>(region.y);
		const int rw = static_cast<int>(region.width);
		const int rh = static_cast<int>(region.height);
		if (rx < 0 || ry < 0 || rw <= 0 || rh <= 0 ||
			rx + rw > tex.width || ry + rh > tex.height)
			return;
		for (int row = 0; row < rh; ++row)
		{
			const uint8_t *src = rgbaPixels + static_cast<size_t>(row) * static_cast<size_t>(rw) * 4u;
			uint8_t *dst = tex.pixels.data() +
						   (static_cast<size_t>(ry + row) * static_cast<size_t>(tex.width) + static_cast<size_t>(rx)) * 4u;
			std::copy_n(src, static_cast<size_t>(rw) * 4u, dst);
		}
		++updateTextureCount;
	}

	void MockRenderer::destroyTexture(TextureHandle t)
	{
		if (!t.valid())
			return;
		if (dynamicTextures.erase(t.id) > 0)
		{
			++destroyTextureCount;
			if (liveTextures > 0)
				--liveTextures;
		}
	}

	EffectHandle MockRenderer::createEffect(std::string_view fsSource, std::string_view)
	{
		if (fsSource.empty())
			return {};
		return EffectHandle{nextEffectId_++};
	}

	void MockRenderer::destroyEffect(EffectHandle) {}

	void MockRenderer::pushTransform(const Transform2D &t) { transformHistory.push_back(t); }
	void MockRenderer::popTransform() {}

	void MockRenderer::pushEffect(EffectHandle e)
	{
		++pushEffectCount;
		lastPushedEffect = e;
	}

	void MockRenderer::popEffect() {}

	void MockRenderer::pushClip(Rect r)
	{
		++pushClipCount;
		clipStack.push_back(currentClip);
		const float x1 = std::max(currentClip.x, r.x);
		const float y1 = std::max(currentClip.y, r.y);
		const float x2 = std::min(currentClip.x + currentClip.width, r.x + r.width);
		const float y2 = std::min(currentClip.y + currentClip.height, r.y + r.height);
		currentClip = {x1, y1, std::max(0.0f, x2 - x1), std::max(0.0f, y2 - y1)};
	}

	void MockRenderer::popClip()
	{
		++popClipCount;
		if (!clipStack.empty())
		{
			currentClip = clipStack.back();
			clipStack.pop_back();
		}
	}

	Rect MockRenderer::getClipRect() const { return currentClip; }

	TargetHandle MockRenderer::createTarget(int w, int h)
	{
		++createTargetCount;
		++liveTargets;
		lastCreatedTargetW = w;
		lastCreatedTargetH = h;
		return TargetHandle{nextTargetId_++, w, h};
	}

	void MockRenderer::destroyTarget(TargetHandle t)
	{
		if (t.valid())
		{
			++destroyTargetCount;
			if (liveTargets > 0)
				--liveTargets;
		}
	}

	void MockRenderer::pushTarget(TargetHandle)
	{
		++pushTargetCount;
		++activeTargetDepth;
	}

	void MockRenderer::popTarget()
	{
		if (activeTargetDepth > 0)
			--activeTargetDepth;
	}

	void MockRenderer::drawTarget(TargetHandle t, Rect dst, Color)
	{
		lastDrawTargetSrc = {0.0f, 0.0f, static_cast<float>(t.width), static_cast<float>(t.height)};
		lastDrawTargetDst = dst;
	}

	void MockRenderer::drawTarget(TargetHandle t, Rect src, Rect dst, Color)
	{
		if (supportsTargetSubRect)
		{
			lastDrawTargetSrc = src;
			lastDrawTargetDst = dst;
		}
		else
		{
			drawTarget(t, dst, Colors::White);
		}
	}

	bool MockRenderer::inTarget() const { return activeTargetDepth > 0; }
	void MockRenderer::clearTarget(TargetHandle, Color) {}

	void MockRenderer::setEffectFloat(EffectHandle, const char *name, float value)
	{
		capturedFloat.push_back({name, value});
	}

	void MockRenderer::setEffectVec2(EffectHandle, const char *name, Vec2 value)
	{
		capturedVec2.push_back({name, value});
	}

	void MockRenderer::setEffectVec3(EffectHandle, const char *name, Vec3 value)
	{
		capturedVec3.push_back({name, value});
	}

	void MockRenderer::setEffectVec4f(EffectHandle, const char *name, Vec4 value)
	{
		capturedVec4f.push_back({name, value});
	}

	void MockRenderer::setEffectVec4(EffectHandle, const char *name, Color value)
	{
		capturedColor.push_back({name, value});
	}
} // namespace ZenitUI::Test