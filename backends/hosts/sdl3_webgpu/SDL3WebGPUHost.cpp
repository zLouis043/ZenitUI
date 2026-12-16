#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "SDL3WebGPUHost.hpp"
#include "WebGPUCommon.hpp"
#include "Logger.hpp"

#include <SDL3/SDL.h>
#if defined(__APPLE__)
#include <SDL3/SDL_metal.h>
#endif

#include <algorithm>
#include <cstring>
#include <string>

namespace ZenitUI
{
	WGPUSurface SDL3WebGPUHost::createNativeSurface()
	{
		if (!instance_ || !window_)
			return nullptr;

		WGPUSurfaceDescriptor desc{};
		desc.label = WebGPUDetail::makeStr("ZenitUI::SDL3Surface");

#if defined(_WIN32)
		void *hwnd = SDL_GetPointerProperty(
			SDL_GetWindowProperties(window_),
			SDL_PROP_WINDOW_WIN32_HWND_POINTER,
			nullptr);
		if (!hwnd)
		{
			logError("SDL3WebGPUHost", "", 0, 0, "Failed to retrieve Win32 HWND from SDL3 window");
			return nullptr;
		}
		WGPUSurfaceSourceWindowsHWND src{};
		src.chain.sType = WGPUSType_SurfaceSourceWindowsHWND;
		src.hinstance = GetModuleHandleW(nullptr);
		src.hwnd = hwnd;
		desc.nextInChain = &src.chain;
		return wgpuInstanceCreateSurface(instance_, &desc);

#elif defined(__APPLE__)
		metalView_ = SDL_Metal_CreateView(window_);
		if (!metalView_)
		{
			logError("SDL3WebGPUHost", "", 0, 0,
					 std::string("SDL_Metal_CreateView failed: ") + SDL_GetError());
			return nullptr;
		}
		void *layer = SDL_Metal_GetLayer(static_cast<SDL_MetalView>(metalView_));
		if (!layer)
		{
			logError("SDL3WebGPUHost", "", 0, 0, "SDL_Metal_GetLayer returned null");
			return nullptr;
		}
		WGPUSurfaceSourceMetalLayer src{};
		src.chain.sType = WGPUSType_SurfaceSourceMetalLayer;
		src.layer = layer;
		desc.nextInChain = &src.chain;
		return wgpuInstanceCreateSurface(instance_, &desc);

#elif defined(__linux__)
		SDL_PropertiesID props = SDL_GetWindowProperties(window_);
		const char *driver = SDL_GetCurrentVideoDriver();
		if (driver && std::strcmp(driver, "wayland") == 0)
		{
			void *wlDisplay = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WAYLAND_DISPLAY_POINTER, nullptr);
			void *wlSurface = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WAYLAND_SURFACE_POINTER, nullptr);
			if (wlDisplay && wlSurface)
			{
				WGPUSurfaceSourceWaylandSurface src{};
				src.chain.sType = WGPUSType_SurfaceSourceWaylandSurface;
				src.display = wlDisplay;
				src.surface = wlSurface;
				desc.nextInChain = &src.chain;
				return wgpuInstanceCreateSurface(instance_, &desc);
			}
		}

		void *x11Display = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_X11_DISPLAY_POINTER, nullptr);
		const uint64_t x11Window = static_cast<uint64_t>(
			SDL_GetNumberProperty(props, SDL_PROP_WINDOW_X11_WINDOW_NUMBER, 0));
		if (!x11Display || x11Window == 0)
		{
			logError("SDL3WebGPUHost", "", 0, 0, "Failed to retrieve X11/Wayland surface handles from SDL3");
			return nullptr;
		}
		WGPUSurfaceSourceXlibWindow src{};
		src.chain.sType = WGPUSType_SurfaceSourceXlibWindow;
		src.display = x11Display;
		src.window = x11Window;
		desc.nextInChain = &src.chain;
		return wgpuInstanceCreateSurface(instance_, &desc);
#else
		logError("SDL3WebGPUHost", "", 0, 0, "Unsupported platform for WebGPU surface creation");
		return nullptr;
#endif
	}

	bool SDL3WebGPUHost::initWebGPU(const WindowConfig &config)
	{
		WGPUInstanceDescriptor idesc{};
		instance_ = wgpuCreateInstance(&idesc);
		if (!instance_)
		{
			logError("SDL3WebGPUHost", "", 0, 0, "wgpuCreateInstance failed");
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
			logError("SDL3WebGPUHost", "", 0, 0, "wgpuDeviceGetQueue returned null");
			return false;
		}

		surfaceFormat_ = WebGPUDetail::pickSurfaceFormat(surface_, adapter_);

		int fbW = 1, fbH = 1;
		SDL_GetWindowSizeInPixels(window_, &fbW, &fbH);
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
			logError("SDL3WebGPUHost", "", 0, 0, "WebGPUBackend initialization failed");
			return false;
		}
		return true;
	}

	void SDL3WebGPUHost::destroyWebGPU()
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
		if (metalView_)
		{
			SDL_Metal_DestroyView(static_cast<SDL_MetalView>(metalView_));
			metalView_ = nullptr;
		}
#endif
	}

	bool SDL3WebGPUHost::init(const WindowConfig &config)
	{
		if (initialized_)
			return true;

		if (!SDL_Init(SDL_INIT_VIDEO))
		{
			logError("SDL3WebGPUHost", "", 0, 0, std::string("SDL_Init failed: ") + SDL_GetError());
			return false;
		}

		SDL_WindowFlags flags = SDL_WINDOW_HIGH_PIXEL_DENSITY;
#if defined(__APPLE__)
		flags |= SDL_WINDOW_METAL;
#endif
		if (config.resizable)
			flags |= SDL_WINDOW_RESIZABLE;

		window_ = SDL_CreateWindow(config.title.c_str(), config.width, config.height, flags);
		if (!window_)
		{
			logError("SDL3WebGPUHost", "", 0, 0, std::string("SDL_CreateWindow failed: ") + SDL_GetError());
			SDL_Quit();
			return false;
		}

		if (config.minWidth > 0 && config.minHeight > 0)
			SDL_SetWindowMinimumSize(window_, config.minWidth, config.minHeight);

		vsync_ = config.vsync;
		platform_ = std::make_unique<SDL3Platform>(window_);

		if (!initWebGPU(config))
		{
			shutdown();
			return false;
		}

		renderer_ = std::make_unique<Renderer>(*gpu_);
		renderer_->setGeometryMode(config.geometryMode);
		renderer_->setFramebufferSize(surfaceWidth_, surfaceHeight_);
		assets_ = std::make_unique<DefaultAssetProvider>(*renderer_);

		lastTicksNs_ = SDL_GetTicksNS();
		deltaTime_ = 1.0f / 60.0f;
		frameStarted_ = false;
		running_ = true;
		initialized_ = true;
		return true;
	}

	void SDL3WebGPUHost::shutdown()
	{
		if (!initialized_ && !window_ && !instance_)
			return;

		unbind();
		destroyWebGPU();
		platform_.reset();

		if (window_)
		{
			SDL_DestroyWindow(window_);
			window_ = nullptr;
		}
		SDL_Quit();
		running_ = false;
		initialized_ = false;
	}

	bool SDL3WebGPUHost::pollFrame()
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
			else if (ev.type == SDL_EVENT_WINDOW_RESIZED ||
					 ev.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED)
				surfaceDirty_ = true;
		}

		if (window_ && renderer_)
		{
			int fbW = 0, fbH = 0;
			SDL_GetWindowSizeInPixels(window_, &fbW, &fbH);
			if (fbW > 0 && fbH > 0)
				renderer_->setFramebufferSize(fbW, fbH);
		}
		return running_;
	}

	void SDL3WebGPUHost::beginDraw(Color clearColor)
	{
		frameStarted_ = false;
		if (!initialized_ || !window_ || !surface_ || !device_ || !gpu_ || !renderer_)
			return;

		int fbW = 0, fbH = 0;
		SDL_GetWindowSizeInPixels(window_, &fbW, &fbH);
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

	void SDL3WebGPUHost::endDraw()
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