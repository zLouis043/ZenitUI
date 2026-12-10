#include "MockRenderer.hpp"

#include <algorithm>

namespace ZenitUI::Test
{
	void MockGpuBackend::reset()
	{
		supportsEffects = false;
		supportsNestedTargets = false;
		supportsTargetSubRect = false;
		supportsGpuSdf = false;

		createTargetCount = 0;
		destroyTargetCount = 0;
		liveTargets = 0;
		lastCreatedTargetW = 0;
		lastCreatedTargetH = 0;

		createTextureCount = 0;
		updateTextureCount = 0;
		destroyTextureCount = 0;
		liveTextures = 0;
		dynamicTextures.clear();
		targetTextures.clear();

		submitCount = 0;
		lastSubmitted.clear();
	}

	GpuCapabilities MockGpuBackend::capabilities() const
	{
		GpuCapabilities c{};
		c.shaderLanguage = ShaderLanguage::None;
		c.supportsEffects = supportsEffects;
		c.supportsNestedTargets = supportsNestedTargets;
		c.supportsTargetSubRect = supportsTargetSubRect;
		c.supportsNativeReflection = false;
		c.supportsGpuSdf = supportsGpuSdf;
		c.maxTextureSize = 4096;
		c.maxUniformBlockSize = 4096;
		c.uniformAlignment = 16;
		return c;
	}

	TextureHandle MockGpuBackend::createTexture(int w, int h, const uint8_t *rgbaPixels)
	{
		if (w <= 0 || h <= 0)
			return {};

		const uint32_t id = nextId_++;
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

	void MockGpuBackend::applyTextureUpdate(TextureHandle t, Rect region, const uint8_t *rgbaPixels)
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

	void MockGpuBackend::destroyTexture(TextureHandle t)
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

	TargetHandle MockGpuBackend::createTarget(int w, int h)
	{
		if (w <= 0 || h <= 0)
			return {};

		const uint32_t targetId = nextId_++;
		const uint32_t texId = nextId_++;
		targetTextures[targetId] = TextureHandle{texId, w, h};
		++createTargetCount;
		++liveTargets;
		lastCreatedTargetW = w;
		lastCreatedTargetH = h;
		return TargetHandle{targetId, w, h};
	}

	void MockGpuBackend::destroyTarget(TargetHandle t)
	{
		if (!t.valid())
			return;
		targetTextures.erase(t.id);
		++destroyTargetCount;
		if (liveTargets > 0)
			--liveTargets;
	}

	TextureHandle MockGpuBackend::targetTexture(TargetHandle t) const
	{
		if (auto it = targetTextures.find(t.id); it != targetTextures.end())
			return it->second;
		return {};
	}

	EffectHandle MockGpuBackend::createEffect(const EffectDesc &desc, UniformLayout * /*outReflected*/)
	{
		if (!desc.valid())
			return {};
		return EffectHandle{nextId_++};
	}

	void MockGpuBackend::destroyEffect(EffectHandle) {}

	void MockGpuBackend::submit(const RenderFrameData &frame, void * /*nativeFrameContext*/)
	{
		++submitCount;
		lastSubmitted = frame;
	}

	// ---- MockRenderer ----

	MockRenderer::MockRenderer()
		: MockGpuStorage{},
		  Renderer(gpu)
	{
		setObserver(this);
		reset();
	}

	MockRenderer::~MockRenderer()
	{
		setObserver(nullptr);
	}

	void MockRenderer::reset()
	{
		setObserver(nullptr);

		for (int i = 0; i < pushClipCount; ++i)
			popClip();

		setDpiScale(1.0f);
		setFramebufferSize(1000000, 1000000);
		gpu.reset();

		fillRectCount = 0;
		drawTextCount = 0;
		pushClipCount = 0;
		popClipCount = 0;
		pushEffectCount = 0;
		pushTargetCount = 0;
		activeTargetDepth = 0;
		drawGeometryCalls = 0;
		verticesSubmitted = 0;
		indicesSubmitted = 0;

		lastPushedEffect = {};
		lastDrawTargetSrc = {};
		lastDrawTargetDst = {};

		drawnTexts.clear();
		transformHistory.clear();
		capturedFloat.clear();
		capturedVec2.clear();
		capturedVec3.clear();
		capturedVec4f.clear();
		capturedColor.clear();

		setObserver(this);
	}
} // namespace ZenitUI::Test