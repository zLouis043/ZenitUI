#include "MockBackend.hpp"

#include <algorithm>
#include <cmath>

namespace ZenitUI::Test
{
	Env::Env()
	{
		ctx.attachBackend(&renderer, &platform, &assets);
		ctx.textEngine.setSyntheticDrawCallback([this](std::string_view s)
												{
			++renderer.drawTextCount;
			renderer.drawnTexts.emplace_back(s); });
		reset();
	}

	Env::~Env()
	{
		ctx.detachAllRoots();
		ctx.detachBackend();
	}

	void Env::reset()
	{
		ctx.detachAllRoots();
		ctx.focusedNode.reset();
		ctx.pointerCapture.reset();
		ctx.clearDragState();
		ctx.resetImeRectState();
		ctx.dragThreshold = 5.0f;
		ctx.dragGhostFactory = nullptr;
		ctx.topmostConsumer = nullptr;
		ctx.hoverTarget = nullptr;
		ctx.pressTarget = nullptr;
		ctx.releaseTarget = nullptr;
		ctx.buttonConsumed.fill(false);
		ctx.wheelConsumedThisFrame = false;
		ctx.pointer = {};
		ctx.inputEvents = {};
		ctx.dt = 0.0f;
		ctx.time = 0.0;
		ctx.activePortals.clear();
		ctx.framePortals.clear();
		ctx.cullingClipStack.clear();
		ctx.targetPool.clear(renderer, &ctx.renderStats);
		ctx.renderStats.resetAll();

		ctx.viewport = {1920.0f, 1080.0f};
		ctx.filters.reset();
		ctx.theme.clear();
		ctx.textEngine.clearAtlas(renderer);
		ctx.textEngine.clearLayoutCache();
		ctx.textEngine.setFallbackCharWidth(renderer.charWidth);

		platform.reset();
		renderer.reset();
	}

	void Env::frame(std::shared_ptr<Layout> root, float dt)
	{
		if (root && root->context() != &ctx)
			root->attachContext(&ctx);

		const float dpi = (platform.dpiScale() > 0.01f) ? platform.dpiScale() : 1.0f;
		renderer.setDpiScale(dpi);
		renderer.setFramebufferSize(
			std::max(1, static_cast<int>(std::lround(platform.viewport.x * dpi))),
			std::max(1, static_cast<int>(std::lround(platform.viewport.y * dpi))));

		ctx.beginFrame(dt);
		root->updateTree(dt);
		root->measure(platform.viewport.x, platform.viewport.y);
		root->arrange({0.0f, 0.0f, platform.viewport.x, platform.viewport.y});
		renderer.beginFrame();
		root->draw();
		renderer.endFrame();
		ctx.endFrame();
	}

	void Env::click(std::shared_ptr<Layout> root, Vec2 pos)
	{
		platform.pressLeft(pos);
		frame(root);
		platform.releaseLeft(pos);
		frame(root);
	}

	bool MockBackend::init(const WindowConfig &config)
	{
		mockPlatform.viewport = {static_cast<float>(config.width), static_cast<float>(config.height)};
		mockRenderer.setFramebufferSize(std::max(1, config.width), std::max(1, config.height));
		framesPolled_ = 0;
		running_ = true;
		return true;
	}

	void MockBackend::shutdown()
	{
		unbind();
		running_ = false;
	}

	bool MockBackend::pollFrame()
	{
		if (!running_ || (maxFrames >= 0 && framesPolled_ >= maxFrames))
			return false;
		++framesPolled_;
		return true;
	}

	float MockBackend::deltaTime() const { return fixedDt; }
	void MockBackend::beginDraw(Color) {}
	void MockBackend::endDraw() {}
	std::string_view MockBackend::name() const { return "Mock (Headless)"; }

	IPlatform &MockBackend::platform() { return mockPlatform; }
	IGpuBackend &MockBackend::gpuBackend() { return mockRenderer.gpuBackend(); }
	Renderer &MockBackend::renderer() { return mockRenderer; }
	IAssetProvider &MockBackend::assets() { return mockAssets; }
} // namespace ZenitUI::Test