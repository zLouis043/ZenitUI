#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>
#import <Foundation/Foundation.h>

#include "SDL3MetalHost.hpp"
#include "Logger.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_metal.h>

#include <algorithm>
#include <string>

namespace ZenitUI
{
	struct SDL3MetalHost::MetalState
	{
		SDL_MetalView metalView{nullptr};
		CAMetalLayer *layer{nil};
		id<MTLDevice> device{nil};
		id<MTLCommandQueue> commandQueue{nil};
		dispatch_semaphore_t inFlightSem{nil};
		id<CAMetalDrawable> currentDrawable{nil};
		id<MTLCommandBuffer> currentCmdBuf{nil};
		int lastDrawableW{0};
		int lastDrawableH{0};
	};

	SDL3MetalHost::SDL3MetalHost() = default;

	SDL3MetalHost::~SDL3MetalHost()
	{
		shutdown();
	}

	bool SDL3MetalHost::init(const WindowConfig &config)
	{
		if (initialized_)
			return true;

		if (!SDL_Init(SDL_INIT_VIDEO))
		{
			logError("SDL3MetalHost", "", 0, 0, std::string("SDL_Init failed: ") + SDL_GetError());
			return false;
		}

		SDL_WindowFlags flags = SDL_WINDOW_METAL | SDL_WINDOW_HIGH_PIXEL_DENSITY;
		if (config.resizable)
			flags |= SDL_WINDOW_RESIZABLE;

		window_ = SDL_CreateWindow(config.title.c_str(), config.width, config.height, flags);
		if (!window_)
		{
			logError("SDL3MetalHost", "", 0, 0, std::string("SDL_CreateWindow failed: ") + SDL_GetError());
			SDL_Quit();
			return false;
		}

		if (config.minWidth > 0 && config.minHeight > 0)
			SDL_SetWindowMinimumSize(window_, config.minWidth, config.minHeight);

		vsync_ = config.vsync;
		platform_ = std::make_unique<SDL3Platform>(window_);

		@autoreleasepool
		{
			mtl_ = std::make_unique<MetalState>();
			mtl_->device = MTLCreateSystemDefaultDevice();
			if (!mtl_->device)
			{
				logError("SDL3MetalHost", "", 0, 0, "MTLCreateSystemDefaultDevice returned nil");
				shutdown();
				return false;
			}

			mtl_->commandQueue = [mtl_->device newCommandQueue];
			if (!mtl_->commandQueue)
			{
				logError("SDL3MetalHost", "", 0, 0, "Failed to create MTLCommandQueue");
				shutdown();
				return false;
			}

			mtl_->metalView = SDL_Metal_CreateView(window_);
			if (!mtl_->metalView)
			{
				logError("SDL3MetalHost", "", 0, 0,
						 std::string("SDL_Metal_CreateView failed: ") + SDL_GetError());
				shutdown();
				return false;
			}

			mtl_->layer = (__bridge CAMetalLayer *)SDL_Metal_GetLayer(mtl_->metalView);
			if (!mtl_->layer)
			{
				logError("SDL3MetalHost", "", 0, 0, "SDL_Metal_GetLayer returned nil");
				shutdown();
				return false;
			}

			mtl_->layer.device = mtl_->device;
			mtl_->layer.pixelFormat = MTLPixelFormatBGRA8Unorm;
			mtl_->layer.framebufferOnly = YES;
			mtl_->layer.displaySyncEnabled = vsync_ ? YES : NO;

			int fbW = 1, fbH = 1;
			SDL_GetWindowSizeInPixels(window_, &fbW, &fbH);
			fbW = std::max(1, fbW);
			fbH = std::max(1, fbH);
			mtl_->layer.drawableSize = CGSizeMake(static_cast<CGFloat>(fbW), static_cast<CGFloat>(fbH));
			mtl_->lastDrawableW = fbW;
			mtl_->lastDrawableH = fbH;

			mtl_->inFlightSem = dispatch_semaphore_create(kFramesInFlight);

			MetalBackendInitInfo mtlInfo{};
			mtlInfo.device = (__bridge void *)mtl_->device;
			mtlInfo.commandQueue = (__bridge void *)mtl_->commandQueue;
			mtlInfo.swapchainPixelFormat = static_cast<uint32_t>(MTLPixelFormatBGRA8Unorm);
			mtlInfo.framesInFlight = kFramesInFlight;
			mtlInfo.msaaSamples = config.msaa ? 4 : 1;

			gpu_ = std::make_unique<MetalBackend>(mtlInfo);
			if (!gpu_->isReady())
			{
				logError("SDL3MetalHost", "", 0, 0, "MetalBackend initialization failed");
				shutdown();
				return false;
			}

			renderer_ = std::make_unique<Renderer>(*gpu_);
			renderer_->setGeometryMode(config.geometryMode);
			renderer_->setFramebufferSize(fbW, fbH);
			assets_ = std::make_unique<DefaultAssetProvider>(*renderer_);
		}

		lastTicksNs_ = SDL_GetTicksNS();
		deltaTime_ = 1.0f / 60.0f;
		frameIndex_ = 0;
		frameStarted_ = false;
		running_ = true;
		initialized_ = true;
		return true;
	}

	void SDL3MetalHost::shutdown()
	{
		if (!initialized_ && !window_ && !mtl_)
			return;

		unbind();

		@autoreleasepool
		{
			if (renderer_)
				renderer_->setNativeFrameContext(nullptr);

			if (mtl_)
			{
				if (frameStarted_)
				{
					frameStarted_ = false;
					mtl_->currentCmdBuf = nil;
					mtl_->currentDrawable = nil;
					if (mtl_->inFlightSem)
						dispatch_semaphore_signal(mtl_->inFlightSem);
				}

				if (mtl_->inFlightSem)
				{
					for (uint32_t i = 0; i < kFramesInFlight; ++i)
						dispatch_semaphore_wait(mtl_->inFlightSem, DISPATCH_TIME_FOREVER);
					for (uint32_t i = 0; i < kFramesInFlight; ++i)
						dispatch_semaphore_signal(mtl_->inFlightSem);
				}
			}

			assets_.reset();
			renderer_.reset();
			gpu_.reset();

			if (mtl_)
			{
				mtl_->layer = nil;
				if (mtl_->metalView)
				{
					SDL_Metal_DestroyView(mtl_->metalView);
					mtl_->metalView = nullptr;
				}
				mtl_.reset();
			}
		}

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

	bool SDL3MetalHost::pollFrame()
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
			int fbW = 0, fbH = 0;
			SDL_GetWindowSizeInPixels(window_, &fbW, &fbH);
			if (fbW > 0 && fbH > 0)
				renderer_->setFramebufferSize(fbW, fbH);
		}
		return running_;
	}

	void SDL3MetalHost::beginDraw(Color clearColor)
	{
		frameStarted_ = false;
		if (!initialized_ || !window_ || !mtl_ || !mtl_->layer || !gpu_ || !renderer_)
			return;

		int fbW = 0, fbH = 0;
		SDL_GetWindowSizeInPixels(window_, &fbW, &fbH);
		if (fbW <= 0 || fbH <= 0)
			return;

		@autoreleasepool
		{
			if (fbW != mtl_->lastDrawableW || fbH != mtl_->lastDrawableH)
			{
				mtl_->layer.drawableSize = CGSizeMake(static_cast<CGFloat>(fbW), static_cast<CGFloat>(fbH));
				mtl_->lastDrawableW = fbW;
				mtl_->lastDrawableH = fbH;
			}

			dispatch_semaphore_wait(mtl_->inFlightSem, DISPATCH_TIME_FOREVER);

			id<CAMetalDrawable> drawable = [mtl_->layer nextDrawable];
			if (!drawable || !drawable.texture)
			{
				dispatch_semaphore_signal(mtl_->inFlightSem);
				return;
			}

			id<MTLCommandBuffer> cmd = [mtl_->commandQueue commandBuffer];
			if (!cmd)
			{
				dispatch_semaphore_signal(mtl_->inFlightSem);
				return;
			}

			gpu_->beginHostFrame(frameIndex_);

			// Clear drawable once so subsequent submit() passes (app + Inspector) compose with LoadActionLoad
			MTLRenderPassDescriptor *rpd = [MTLRenderPassDescriptor renderPassDescriptor];
			rpd.colorAttachments[0].texture = drawable.texture;
			rpd.colorAttachments[0].loadAction = MTLLoadActionClear;
			rpd.colorAttachments[0].storeAction = MTLStoreActionStore;
			rpd.colorAttachments[0].clearColor = MTLClearColorMake(
				clearColor.r / 255.0,
				clearColor.g / 255.0,
				clearColor.b / 255.0,
				clearColor.a / 255.0);
			id<MTLRenderCommandEncoder> clearEnc = [cmd renderCommandEncoderWithDescriptor:rpd];
			[clearEnc endEncoding];

			mtl_->currentDrawable = drawable;
			mtl_->currentCmdBuf = cmd;

			activeFrameCtx_.commandBuffer = (__bridge void *)cmd;
			activeFrameCtx_.drawableTexture = (__bridge void *)drawable.texture;
			activeFrameCtx_.frameIndex = frameIndex_;

			renderer_->setFramebufferSize(
				static_cast<int>(drawable.texture.width),
				static_cast<int>(drawable.texture.height));
			if (platform_)
				renderer_->setFrameTime(platform_->time());
			renderer_->setNativeFrameContext(&activeFrameCtx_);
			frameStarted_ = true;
		}
	}

	void SDL3MetalHost::endDraw()
	{
		if (!frameStarted_ || !mtl_)
			return;
		frameStarted_ = false;

		if (renderer_)
			renderer_->setNativeFrameContext(nullptr);

		@autoreleasepool
		{
			id<MTLCommandBuffer> cmd = mtl_->currentCmdBuf;
			id<CAMetalDrawable> drawable = mtl_->currentDrawable;
			mtl_->currentCmdBuf = nil;
			mtl_->currentDrawable = nil;

			dispatch_semaphore_t sem = mtl_->inFlightSem;
			[cmd addCompletedHandler:^(id<MTLCommandBuffer> _Nonnull cb) {
				(void)cb;
				dispatch_semaphore_signal(sem);
			}];
			[cmd presentDrawable:drawable];
			[cmd commit];
		}

		++frameIndex_;
	}
} // namespace ZenitUI