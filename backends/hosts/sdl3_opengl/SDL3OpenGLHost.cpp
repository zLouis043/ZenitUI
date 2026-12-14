#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#endif

#include "SDL3OpenGLHost.hpp"
#include "Logger.hpp"

#include <SDL3/SDL.h>
#if defined(__EMSCRIPTEN__)
#include <GLES3/gl3.h>
#else
#include <SDL3/SDL_opengl.h>
#endif

#include <algorithm>

namespace ZenitUI
{
	namespace
	{
		void *sdlGlProcLoader(const char *name)
		{
			return reinterpret_cast<void *>(SDL_GL_GetProcAddress(name));
		}
	} // namespace

	bool SDL3OpenGLHost::init(const WindowConfig &config)
	{
		if (initialized_)
			return true;

		if (!SDL_Init(SDL_INIT_VIDEO))
		{
			logError("SDL3OpenGLHost", "", 0, 0, std::string("SDL_Init failed: ") + SDL_GetError());
			return false;
		}

#if defined(__EMSCRIPTEN__)
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
#else
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
#endif
		SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
		SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
		SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
		SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
		SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 8);

		if (config.msaa)
		{
			SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);
			SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 4);
		}

		SDL_WindowFlags flags = SDL_WINDOW_OPENGL | SDL_WINDOW_HIGH_PIXEL_DENSITY;
		if (config.resizable)
			flags |= SDL_WINDOW_RESIZABLE;

		window_ = SDL_CreateWindow(config.title.c_str(), config.width, config.height, flags);
		if (!window_ && config.msaa)
		{
			SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 0);
			SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 0);
			window_ = SDL_CreateWindow(config.title.c_str(), config.width, config.height, flags);
		}
		if (!window_)
		{
			logError("SDL3OpenGLHost", "", 0, 0, std::string("SDL_CreateWindow failed: ") + SDL_GetError());
			SDL_Quit();
			return false;
		}

		if (config.minWidth > 0 && config.minHeight > 0)
			SDL_SetWindowMinimumSize(window_, config.minWidth, config.minHeight);

		glContext_ = SDL_GL_CreateContext(window_);
		if (!glContext_)
		{
			logError("SDL3OpenGLHost", "", 0, 0, std::string("SDL_GL_CreateContext failed: ") + SDL_GetError());
			SDL_DestroyWindow(window_);
			window_ = nullptr;
			SDL_Quit();
			return false;
		}

		SDL_GL_MakeCurrent(window_, glContext_);
#if !defined(__EMSCRIPTEN__)
		SDL_GL_SetSwapInterval(config.vsync ? 1 : 0);
#endif

		platform_ = std::make_unique<SDL3Platform>(window_);
		gpu_ = std::make_unique<OpenGLBackend>(&sdlGlProcLoader, config.msaa ? 4 : 1);
		if (!gpu_->isReady())
		{
			shutdown();
			return false;
		}
		renderer_ = std::make_unique<Renderer>(*gpu_);
		renderer_->setGeometryMode(config.geometryMode);
		assets_ = std::make_unique<DefaultAssetProvider>(*renderer_);

		int fbW = 1, fbH = 1;
		SDL_GetWindowSizeInPixels(window_, &fbW, &fbH);
		renderer_->setFramebufferSize(fbW, fbH);

		lastTicksNs_ = SDL_GetTicksNS();
		deltaTime_ = 1.0f / 60.0f;
		running_ = true;
		initialized_ = true;
		return true;
	}

	void SDL3OpenGLHost::shutdown()
	{
		if (!initialized_ && !window_ && !glContext_)
			return;
		unbind();
		assets_.reset();
		renderer_.reset();
		gpu_.reset();
		platform_.reset();

		if (glContext_)
		{
			SDL_GL_DestroyContext(glContext_);
			glContext_ = nullptr;
		}
		if (window_)
		{
			SDL_DestroyWindow(window_);
			window_ = nullptr;
		}
		SDL_Quit();
		running_ = false;
		initialized_ = false;
	}

	bool SDL3OpenGLHost::pollFrame()
	{
		if (!initialized_)
			return false;

		const uint64_t now = SDL_GetTicksNS();
		const double elapsed = static_cast<double>(now - lastTicksNs_) * 1e-9;
		lastTicksNs_ = now;
		deltaTime_ = static_cast<float>(std::clamp(elapsed, 0.0001, 0.1));

		SDL_Event ev;
		while (SDL_PollEvent(&ev))
		{
			if (ev.type == SDL_EVENT_QUIT)
				running_ = false;
		}

		if (window_ && renderer_)
		{
			int fbW = 1, fbH = 1;
			SDL_GetWindowSizeInPixels(window_, &fbW, &fbH);
			renderer_->setFramebufferSize(fbW, fbH);
		}
		return running_;
	}

	void SDL3OpenGLHost::beginDraw(Color clearColor)
	{
		int fbW = 1, fbH = 1;
		if (window_)
			SDL_GetWindowSizeInPixels(window_, &fbW, &fbH);
		if (renderer_)
		{
			renderer_->setFramebufferSize(fbW, fbH);
			if (platform_)
				renderer_->setFrameTime(platform_->time());
		}

		glViewport(0, 0, fbW, fbH);
		glDisable(GL_SCISSOR_TEST);
		glClearColor(clearColor.r / 255.0f, clearColor.g / 255.0f,
					 clearColor.b / 255.0f, clearColor.a / 255.0f);
		glClear(GL_COLOR_BUFFER_BIT);
	}

	void SDL3OpenGLHost::endDraw()
	{
		if (window_)
			SDL_GL_SwapWindow(window_);
	}
} // namespace ZenitUI