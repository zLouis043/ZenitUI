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

#include "RaylibBackend.hpp"

#include <raylib.h>

#include <algorithm>
#include <cstdio>

namespace ZenitUI
{
	namespace
	{
		void raylibLogToStderr(int logLevel, const char *text, va_list args)
		{
			if (logLevel < LOG_WARNING)
				return;
			std::vfprintf(stderr, text, args);
			std::fputc('\n', stderr);
		}
	} // namespace

	bool RaylibBackend::init(const WindowConfig &config)
	{
		if (initialized_)
			return true;

		unsigned int flags = 0;
		if (config.resizable)
			flags |= FLAG_WINDOW_RESIZABLE;
		if (config.msaa)
			flags |= FLAG_MSAA_4X_HINT;
		if (config.vsync)
			flags |= FLAG_VSYNC_HINT;

		SetConfigFlags(flags);
		SetTraceLogCallback(raylibLogToStderr);

		InitWindow(config.width, config.height, config.title.c_str());
		if (!IsWindowReady())
			return false;

		if (config.minWidth > 0 && config.minHeight > 0)
			SetWindowMinSize(config.minWidth, config.minHeight);
		if (config.targetFps > 0)
			SetTargetFPS(config.targetFps);

		platform_ = std::make_unique<RaylibPlatform>();
		gpu_ = std::make_unique<RaylibGpuBackend>();
		renderer_ = std::make_unique<Renderer>(*gpu_);
		renderer_->setFramebufferSize(std::max(1, GetRenderWidth()), std::max(1, GetRenderHeight()));
		assets_ = std::make_unique<DefaultAssetProvider>(*renderer_);

		initialized_ = true;
		return true;
	}

	void RaylibBackend::shutdown()
	{
		if (!initialized_)
			return;
		unbind();
		assets_.reset();
		renderer_.reset();
		gpu_.reset();
		platform_.reset();
		CloseWindow();
		initialized_ = false;
	}

	bool RaylibBackend::pollFrame()
	{
		if (!initialized_ || WindowShouldClose())
			return false;
		if (renderer_)
			renderer_->setFramebufferSize(std::max(1, GetRenderWidth()), std::max(1, GetRenderHeight()));
		return true;
	}

	float RaylibBackend::deltaTime() const
	{
		return GetFrameTime();
	}

	void RaylibBackend::beginDraw(Color clearColor)
	{
		BeginDrawing();
		ClearBackground(::Color{clearColor.r, clearColor.g, clearColor.b, clearColor.a});
		if (renderer_)
		{
			renderer_->setFramebufferSize(std::max(1, GetRenderWidth()), std::max(1, GetRenderHeight()));
			if (platform_)
				renderer_->setFrameTime(platform_->time());
		}
	}

	void RaylibBackend::endDraw()
	{
		EndDrawing();
	}
} // namespace ZenitUI