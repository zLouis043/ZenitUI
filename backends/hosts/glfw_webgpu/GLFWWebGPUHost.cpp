#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "GLFWWebGPUHost.hpp"
#include "WebGPUCommon.hpp"
#include "Logger.hpp"

#if defined(_WIN32)
#define GLFW_EXPOSE_NATIVE_WIN32
#elif defined(__linux__)
#define GLFW_EXPOSE_NATIVE_X11
#if defined(ZENITUI_GLFW_HAS_WAYLAND)
#define GLFW_EXPOSE_NATIVE_WAYLAND
#endif
#endif


#include <GLFW/glfw3.h>
#if defined(_WIN32) || defined(__linux__)
#include <GLFW/glfw3native.h>
#endif

#if defined(__linux__)
#ifdef None
#undef None
#endif
#ifdef Status
#undef Status
#endif
#ifdef Bool
#undef Bool
#endif
#ifdef True
#undef True
#endif
#ifdef False
#undef False
#endif
#endif

#include <algorithm>

namespace ZenitUI
{
#if defined(__APPLE__)
	namespace WebGPUDetail
	{
		void *glfwCreateMetalLayer(GLFWwindow *window);
		void glfwDestroyMetalLayer(GLFWwindow *window, void *layerPtr);
	} // namespace WebGPUDetail
#endif

	WGPUSurface GLFWWebGPUHost::createNativeSurface()
	{
		if (!instance_ || !window_)
			return nullptr;

		WGPUSurfaceDescriptor desc{};
		desc.label = WebGPUDetail::makeStr("ZenitUI::GLFWSurface");

#if defined(_WIN32)
		HWND hwnd = glfwGetWin32Window(window_);
		if (!hwnd)
		{
			logError("GLFWWebGPUHost", "", 0, 0, "glfwGetWin32Window returned null");
			return nullptr;
		}
		WGPUSurfaceSourceWindowsHWND src{};
		src.chain.sType = WGPUSType_SurfaceSourceWindowsHWND;
		src.hinstance = GetModuleHandleW(nullptr);
		src.hwnd = hwnd;
		desc.nextInChain = &src.chain;
		return wgpuInstanceCreateSurface(instance_, &desc);

#elif defined(__APPLE__)
		metalLayer_ = WebGPUDetail::glfwCreateMetalLayer(window_);
		if (!metalLayer_)
		{
			logError("GLFWWebGPUHost", "", 0, 0, "Failed to attach CAMetalLayer to GLFW NSWindow");
			return nullptr;
		}
		WGPUSurfaceSourceMetalLayer src{};
		src.chain.sType = WGPUSType_SurfaceSourceMetalLayer;
		src.layer = metalLayer_;
		desc.nextInChain = &src.chain;
		return wgpuInstanceCreateSurface(instance_, &desc);

#elif defined(__linux__)
#if defined(ZENITUI_GLFW_HAS_WAYLAND) && defined(GLFW_PLATFORM_WAYLAND)
		if (glfwGetPlatform() == GLFW_PLATFORM_WAYLAND)
		{
			wl_display *wlDisplay = glfwGetWaylandDisplay();
			wl_surface *wlSurface = glfwGetWaylandWindow(window_);
			if (!wlDisplay || !wlSurface)
			{
				logError("GLFWWebGPUHost", "", 0, 0, "Failed to retrieve Wayland handles from GLFW window");
				return nullptr;
			}
			WGPUSurfaceSourceWaylandSurface src{};
			src.chain.sType = WGPUSType_SurfaceSourceWaylandSurface;
			src.display = wlDisplay;
			src.surface = wlSurface;
			desc.nextInChain = &src.chain;
			return wgpuInstanceCreateSurface(instance_, &desc);
		}
#endif
		Display *x11Display = glfwGetX11Display();
		Window x11Window = glfwGetX11Window(window_);
		if (!x11Display || !x11Window)
		{
			logError("GLFWWebGPUHost", "", 0, 0, "Failed to retrieve X11 handles from GLFW window");
			return nullptr;
		}
		WGPUSurfaceSourceXlibWindow src{};
		src.chain.sType = WGPUSType_SurfaceSourceXlibWindow;
		src.display = x11Display;
		src.window = static_cast<uint64_t>(x11Window);
		desc.nextInChain = &src.chain;
		return wgpuInstanceCreateSurface(instance_, &desc);
#else
		logError("GLFWWebGPUHost", "", 0, 0, "Unsupported platform for WebGPU surface creation");
		return nullptr;
#endif
	}

	bool GLFWWebGPUHost::initWebGPU(const WindowConfig &config)
	{
		WGPUInstanceDescriptor idesc{};
		instance_ = wgpuCreateInstance(&idesc);
		if (!instance_)
		{
			logError("GLFWWebGPUHost", "", 0, 0, "wgpuCreateInstance failed");
			return false;
		}

		surface_ = createNativeSurface();
		if (!surface_)
			return false;

		adapter_ = WebGPUDetail::requestAdapterSync(instance_, surface_);
		if (!adapter_)
			return false;

		device_ = WebGPUDetail::requestDeviceSync(instance_, adapter_);
		if (!device_)
			return false;

		queue_ = wgpuDeviceGetQueue(device_);
		if (!queue_)
		{
			logError("GLFWWebGPUHost", "", 0, 0, "wgpuDeviceGetQueue returned null");
			return false;
		}

		surfaceFormat_ = WebGPUDetail::pickSurfaceFormat(surface_, adapter_);

		int fbW = 1, fbH = 1;
		glfwGetFramebufferSize(window_, &fbW, &fbH);
		surfaceWidth_ = std::max(1, fbW);
		surfaceHeight_ = std::max(1, fbH);

		WebGPUDetail::configureSurface(
			surface_, adapter_, device_, surfaceFormat_,
			static_cast<uint32_t>(surfaceWidth_),
			static_cast<uint32_t>(surfaceHeight_),
			vsync_);
		surfaceDirty_ = false;

		WebGPUBackendInitInfo info{};
		info.device = device_;
		info.queue = queue_;
		info.swapchainFormat = surfaceFormat_;
		info.msaaSamples = config.msaa ? 4 : 1;

		gpu_ = std::make_unique<WebGPUBackend>(info);
		if (!gpu_->isReady())
		{
			logError("GLFWWebGPUHost", "", 0, 0, "WebGPUBackend initialization failed");
			return false;
		}
		return true;
	}

	void GLFWWebGPUHost::destroyWebGPU()
	{
		if (renderer_)
			renderer_->setNativeFrameContext(nullptr);

		if (frameStarted_)
		{
			frameStarted_ = false;
			if (currentEncoder_)
			{
				wgpuCommandEncoderRelease(currentEncoder_);
				currentEncoder_ = nullptr;
			}
			if (currentView_)
			{
				wgpuTextureViewRelease(currentView_);
				currentView_ = nullptr;
			}
			if (currentSurfTex_.texture)
			{
				wgpuTextureRelease(currentSurfTex_.texture);
				currentSurfTex_.texture = nullptr;
			}
		}

		assets_.reset();
		renderer_.reset();
		gpu_.reset();

		if (queue_)
		{
			wgpuQueueRelease(queue_);
			queue_ = nullptr;
		}
		if (device_)
		{
			wgpuDeviceRelease(device_);
			device_ = nullptr;
		}
		if (adapter_)
		{
			wgpuAdapterRelease(adapter_);
			adapter_ = nullptr;
		}
		if (surface_)
		{
			wgpuSurfaceRelease(surface_);
			surface_ = nullptr;
		}
		if (instance_)
		{
			wgpuInstanceRelease(instance_);
			instance_ = nullptr;
		}
#if defined(__APPLE__)
		if (metalLayer_)
		{
			WebGPUDetail::glfwDestroyMetalLayer(window_, metalLayer_);
			metalLayer_ = nullptr;
		}
#endif
	}

	bool GLFWWebGPUHost::init(const WindowConfig &config)
	{
		if (initialized_)
			return true;

		if (!glfwInit())
		{
			logError("GLFWWebGPUHost", "", 0, 0, "glfwInit failed");
			return false;
		}
		glfwInitialized_ = true;

		glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
		glfwWindowHint(GLFW_RESIZABLE, config.resizable ? GLFW_TRUE : GLFW_FALSE);
#if defined(__APPLE__)
		glfwWindowHint(GLFW_COCOA_RETINA_FRAMEBUFFER, GLFW_TRUE);
#endif

		window_ = glfwCreateWindow(config.width, config.height, config.title.c_str(), nullptr, nullptr);
		if (!window_)
		{
			logError("GLFWWebGPUHost", "", 0, 0, "glfwCreateWindow failed");
			shutdown();
			return false;
		}

		if (config.minWidth > 0 && config.minHeight > 0)
			glfwSetWindowSizeLimits(window_, config.minWidth, config.minHeight, GLFW_DONT_CARE, GLFW_DONT_CARE);

		vsync_ = config.vsync;
		platform_ = std::make_unique<GLFWPlatform>(window_);

		if (!initWebGPU(config))
		{
			shutdown();
			return false;
		}

		renderer_ = std::make_unique<Renderer>(*gpu_);
		renderer_->setGeometryMode(config.geometryMode);
		renderer_->setFramebufferSize(surfaceWidth_, surfaceHeight_);
		assets_ = std::make_unique<DefaultAssetProvider>(*renderer_);

		lastTimeSec_ = glfwGetTime();
		deltaTime_ = 1.0f / 60.0f;
		frameStarted_ = false;
		initialized_ = true;
		return true;
	}

	void GLFWWebGPUHost::shutdown()
	{
		if (!initialized_ && !window_ && !glfwInitialized_ && !instance_)
			return;

		unbind();
		destroyWebGPU();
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

	bool GLFWWebGPUHost::pollFrame()
	{
		if (!initialized_ || !window_)
			return false;

		glfwPollEvents();
		if (glfwWindowShouldClose(window_))
			return false;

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
		return true;
	}

	void GLFWWebGPUHost::beginDraw(Color clearColor)
	{
		frameStarted_ = false;
		if (!initialized_ || !window_ || !surface_ || !device_ || !gpu_ || !renderer_)
			return;

		int fbW = 0, fbH = 0;
		glfwGetFramebufferSize(window_, &fbW, &fbH);
		if (fbW <= 0 || fbH <= 0)
			return;

		if (surfaceDirty_ || fbW != surfaceWidth_ || fbH != surfaceHeight_)
		{
			surfaceWidth_ = fbW;
			surfaceHeight_ = fbH;
			WebGPUDetail::configureSurface(
				surface_, adapter_, device_, surfaceFormat_,
				static_cast<uint32_t>(surfaceWidth_),
				static_cast<uint32_t>(surfaceHeight_),
				vsync_);
			surfaceDirty_ = false;
		}

		currentSurfTex_ = {};
		wgpuSurfaceGetCurrentTexture(surface_, &currentSurfTex_);
		if (currentSurfTex_.status == WGPUSurfaceGetCurrentTextureStatus_Outdated ||
			currentSurfTex_.status == WGPUSurfaceGetCurrentTextureStatus_Lost)
		{
			if (currentSurfTex_.texture)
			{
				wgpuTextureRelease(currentSurfTex_.texture);
				currentSurfTex_.texture = nullptr;
			}
			WebGPUDetail::configureSurface(
				surface_, adapter_, device_, surfaceFormat_,
				static_cast<uint32_t>(surfaceWidth_),
				static_cast<uint32_t>(surfaceHeight_),
				vsync_);
			wgpuSurfaceGetCurrentTexture(surface_, &currentSurfTex_);
		}

		if (currentSurfTex_.status == WGPUSurfaceGetCurrentTextureStatus_SuccessSuboptimal)
		{
			surfaceDirty_ = true;
		}
		else if (currentSurfTex_.status != WGPUSurfaceGetCurrentTextureStatus_SuccessOptimal)
		{
			if (currentSurfTex_.texture)
			{
				wgpuTextureRelease(currentSurfTex_.texture);
				currentSurfTex_.texture = nullptr;
			}
			return;
		}

		if (!currentSurfTex_.texture)
			return;

		currentView_ = wgpuTextureCreateView(currentSurfTex_.texture, nullptr);
		if (!currentView_)
		{
			wgpuTextureRelease(currentSurfTex_.texture);
			currentSurfTex_.texture = nullptr;
			return;
		}

		WGPUCommandEncoderDescriptor encDesc{};
		encDesc.label = WebGPUDetail::makeStr("ZenitUI::FrameEncoder");
		currentEncoder_ = wgpuDeviceCreateCommandEncoder(device_, &encDesc);
		if (!currentEncoder_)
		{
			wgpuTextureViewRelease(currentView_);
			currentView_ = nullptr;
			wgpuTextureRelease(currentSurfTex_.texture);
			currentSurfTex_.texture = nullptr;
			return;
		}

		gpu_->beginHostFrame();
		WebGPUDetail::encodeClearPass(currentEncoder_, currentView_, clearColor);

		const uint32_t texW = wgpuTextureGetWidth(currentSurfTex_.texture);
		const uint32_t texH = wgpuTextureGetHeight(currentSurfTex_.texture);

		activeFrameCtx_.encoder = currentEncoder_;
		activeFrameCtx_.swapchainView = currentView_;
		activeFrameCtx_.swapchainWidth = std::max(1u, texW);
		activeFrameCtx_.swapchainHeight = std::max(1u, texH);

		renderer_->setFramebufferSize(static_cast<int>(activeFrameCtx_.swapchainWidth),
									  static_cast<int>(activeFrameCtx_.swapchainHeight));
		if (platform_)
			renderer_->setFrameTime(platform_->time());
		renderer_->setNativeFrameContext(&activeFrameCtx_);
		frameStarted_ = true;
	}

	void GLFWWebGPUHost::endDraw()
	{
		if (!frameStarted_)
			return;
		frameStarted_ = false;

		if (renderer_)
			renderer_->setNativeFrameContext(nullptr);

		WGPUCommandBufferDescriptor cbd{};
		cbd.label = WebGPUDetail::makeStr("ZenitUI::FrameCmdBuf");
		WGPUCommandBuffer cmdBuf = wgpuCommandEncoderFinish(currentEncoder_, &cbd);
		wgpuCommandEncoderRelease(currentEncoder_);
		currentEncoder_ = nullptr;

		if (cmdBuf)
		{
			wgpuQueueSubmit(queue_, 1, &cmdBuf);
			wgpuCommandBufferRelease(cmdBuf);
		}

		wgpuSurfacePresent(surface_);

		if (currentView_)
		{
			wgpuTextureViewRelease(currentView_);
			currentView_ = nullptr;
		}
		if (currentSurfTex_.texture)
		{
			wgpuTextureRelease(currentSurfTex_.texture);
			currentSurfTex_.texture = nullptr;
		}

		if (instance_)
			wgpuInstanceProcessEvents(instance_);
	}
} // namespace ZenitUI