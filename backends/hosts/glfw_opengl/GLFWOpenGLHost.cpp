#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#if defined(__EMSCRIPTEN__)
#include <GLES3/gl3.h>
#elif defined(__APPLE__)
#define GL_SILENCE_DEPRECATION
#include <OpenGL/gl3.h>
#else
#include <GL/gl.h>
#endif

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#if defined(__EMSCRIPTEN__)
#include <GLFW/emscripten_glfw3.h>
#endif

#include "GLFWOpenGLHost.hpp"
#include "Logger.hpp"

#include <algorithm>

namespace ZenitUI
{
	namespace
	{
		void *glfwGlProcLoader(const char *name)
		{
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wcast-function-type"
#endif
			return reinterpret_cast<void *>(glfwGetProcAddress(name));
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif
		}
	} // namespace

	bool GLFWOpenGLHost::init(const WindowConfig &config)
	{
		if (initialized_)
			return true;

		if (!glfwInit())
		{
			logError("GLFWOpenGLHost", "", 0, 0, "glfwInit failed");
			return false;
		}
		glfwInitialized_ = true;

		glfwDefaultWindowHints();
#if defined(__EMSCRIPTEN__)
		glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
		glfwWindowHint(GLFW_SCALE_FRAMEBUFFER, GLFW_TRUE);
		emscripten_glfw_set_next_window_canvas_selector("#canvas");
#else
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#if defined(__APPLE__)
		glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif
		glfwWindowHint(GLFW_SCALE_TO_MONITOR, GLFW_TRUE);
#endif
		glfwWindowHint(GLFW_RESIZABLE, config.resizable ? GLFW_TRUE : GLFW_FALSE);
		glfwWindowHint(GLFW_SAMPLES, config.msaa ? 4 : 0);

		window_ = glfwCreateWindow(config.width, config.height, config.title.c_str(), nullptr, nullptr);
		if (!window_ && config.msaa)
		{
			glfwWindowHint(GLFW_SAMPLES, 0);
			window_ = glfwCreateWindow(config.width, config.height, config.title.c_str(), nullptr, nullptr);
		}
		if (!window_)
		{
			logError("GLFWOpenGLHost", "", 0, 0, "glfwCreateWindow failed");
			shutdown();
			return false;
		}

#if defined(__EMSCRIPTEN__)
		if (config.resizable)
			emscripten_glfw_make_canvas_resizable(window_, "window", nullptr);
#else
		if (config.minWidth > 0 && config.minHeight > 0)
			glfwSetWindowSizeLimits(window_, config.minWidth, config.minHeight, GLFW_DONT_CARE, GLFW_DONT_CARE);
#endif

		glfwMakeContextCurrent(window_);
#if !defined(__EMSCRIPTEN__)
		glfwSwapInterval(config.vsync ? 1 : 0);
#endif

		platform_ = std::make_unique<GLFWPlatform>(window_);
		gpu_ = std::make_unique<OpenGLBackend>(&glfwGlProcLoader, config.msaa ? 4 : 1);
		if (!gpu_->isReady())
		{
			shutdown();
			return false;
		}

		renderer_ = std::make_unique<Renderer>(*gpu_);
		renderer_->setGeometryMode(config.geometryMode);
		assets_ = std::make_unique<DefaultAssetProvider>(*renderer_);

		int fbW = 1, fbH = 1;
		glfwGetFramebufferSize(window_, &fbW, &fbH);
		renderer_->setFramebufferSize(std::max(1, fbW), std::max(1, fbH));

		lastTimeSec_ = glfwGetTime();
		deltaTime_ = 1.0f / 60.0f;
		initialized_ = true;
		return true;
	}

	void GLFWOpenGLHost::shutdown()
	{
		if (!initialized_ && !window_ && !glfwInitialized_)
			return;

		unbind();
		assets_.reset();
		renderer_.reset();
		gpu_.reset();
		platform_.reset();

		if (window_)
		{
			glfwDestroyWindow(window_);
			window_ = nullptr;
		}
		if (glfwInitialized_)
		{
			glfwTerminate();
			glfwInitialized_ = false;
		}
		initialized_ = false;
	}

	bool GLFWOpenGLHost::pollFrame()
	{
		if (!initialized_ || !window_)
			return false;

		glfwPollEvents();

		const double now = glfwGetTime();
		const double elapsed = now - lastTimeSec_;
		lastTimeSec_ = now;
		deltaTime_ = static_cast<float>(std::clamp(elapsed, 0.0001, 0.1));

		if (renderer_)
		{
			int fbW = 0, fbH = 0;
			glfwGetFramebufferSize(window_, &fbW, &fbH);
			if (fbW > 0 && fbH > 0)
				renderer_->setFramebufferSize(fbW, fbH);
		}

		return !glfwWindowShouldClose(window_);
	}

	void GLFWOpenGLHost::beginDraw(Color clearColor)
	{
		int fbW = 1, fbH = 1;
		if (window_)
			glfwGetFramebufferSize(window_, &fbW, &fbH);
		fbW = std::max(1, fbW);
		fbH = std::max(1, fbH);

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

	void GLFWOpenGLHost::endDraw()
	{
		if (window_)
			glfwSwapBuffers(window_);
	}
} // namespace ZenitUI