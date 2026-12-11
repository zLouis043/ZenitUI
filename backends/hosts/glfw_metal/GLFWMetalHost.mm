#import <Cocoa/Cocoa.h>
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>

#define GLFW_EXPOSE_NATIVE_COCOA
#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>

#include "GLFWMetalHost.hpp"
#include "Logger.hpp"

#include <algorithm>

namespace ZenitUI
{
	struct GLFWMetalHost::MetalState
	{
		NSWindow *nsWindow{nil};
		CAMetalLayer *layer{nil};
		id<MTLDevice> device{nil};
		id<MTLCommandQueue> commandQueue{nil};
		dispatch_semaphore_t inFlightSem{nil};
		id<CAMetalDrawable> currentDrawable{nil};
		id<MTLCommandBuffer> currentCmdBuf{nil};
		int lastDrawableW{0};
		int lastDrawableH{0};
	};

	GLFWMetalHost::GLFWMetalHost() = default;

	GLFWMetalHost::~GLFWMetalHost()
	{
		shutdown();
	}

	bool GLFWMetalHost::init(const WindowConfig &config)
	{
		if (initialized_)
			return true;

		if (!glfwInit())
		{
			logError("GLFWMetalHost", "", 0, 0, "glfwInit failed");
			return false;
		}
		glfwInitialized_ = true;

		glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
		glfwWindowHint(GLFW_RESIZABLE, config.resizable ? GLFW_TRUE : GLFW_FALSE);
		glfwWindowHint(GLFW_COCOA_RETINA_FRAMEBUFFER, GLFW_TRUE);

		window_ = glfwCreateWindow(config.width, config.height, config.title.c_str(), nullptr, nullptr);
		if (!window_)
		{
			logError("GLFWMetalHost", "", 0, 0, "glfwCreateWindow failed");
			shutdown();
			return false;
		}

		if (config.minWidth > 0 && config.minHeight > 0)
			glfwSetWindowSizeLimits(window_, config.minWidth, config.minHeight, GLFW_DONT_CARE, GLFW_DONT_CARE);

		vsync_ = config.vsync;
		platform_ = std::make_unique<GLFWPlatform>(window_);

		@autoreleasepool
		{
			mtl_ = std::make_unique<MetalState>();
			mtl_->device = MTLCreateSystemDefaultDevice();
			if (!mtl_->device)
			{
				logError("GLFWMetalHost", "", 0, 0, "MTLCreateSystemDefaultDevice returned nil");
				shutdown();
				return false;
			}

			mtl_->commandQueue = [mtl_->device newCommandQueue];
			if (!mtl_->commandQueue)
			{
				logError("GLFWMetalHost", "", 0, 0, "Failed to create MTLCommandQueue");
				shutdown();
				return false;
			}

			mtl_->nsWindow = (__bridge NSWindow *)glfwGetCocoaWindow(window_);
			if (!mtl_->nsWindow || !mtl_->nsWindow.contentView)
			{
				logError("GLFWMetalHost", "", 0, 0, "glfwGetCocoaWindow returned nil");
				shutdown();
				return false;
			}

			mtl_->layer = [CAMetalLayer layer];
			mtl_->layer.device = mtl_->device;
			mtl_->layer.pixelFormat = MTLPixelFormatBGRA8Unorm;
			mtl_->layer.framebufferOnly = YES;
			mtl_->layer.displaySyncEnabled = vsync_ ? YES : NO;
			mtl_->layer.contentsScale = mtl_->nsWindow.backingScaleFactor;

			NSView *contentView = mtl_->nsWindow.contentView;
			contentView.wantsLayer = YES;
			contentView.layer = mtl_->layer;

			int fbW = 1, fbH = 1;
			glfwGetFramebufferSize(window_, &fbW, &fbH);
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
				logError("GLFWMetalHost", "", 0, 0, "MetalBackend initialization failed");
				shutdown();
				return false;
			}

			renderer_ = std::make_unique<Renderer>(*gpu_);
			renderer_->setGeometryMode(config.geometryMode);
			renderer_->setFramebufferSize(fbW, fbH);
			assets_ = std::make_unique<DefaultAssetProvider>(*renderer_);
		}

		lastTimeSec_ = glfwGetTime();
		deltaTime_ = 1.0f / 60.0f;
		frameIndex_ = 0;
		frameStarted_ = false;
		initialized_ = true;
		return true;
	}

	void GLFWMetalHost::shutdown()
	{
		if (!initialized_ && !window_ && !glfwInitialized_ && !mtl_)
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
				if (mtl_->nsWindow && mtl_->nsWindow.contentView &&
					mtl_->nsWindow.contentView.layer == mtl_->layer)
				{
					mtl_->nsWindow.contentView.layer = nil;
				}
				mtl_->layer = nil;
				mtl_->nsWindow = nil;
				mtl_.reset();
			}
		}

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

	bool GLFWMetalHost::pollFrame()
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

	void GLFWMetalHost::beginDraw(Color clearColor)
	{
		frameStarted_ = false;
		if (!initialized_ || !window_ || !mtl_ || !mtl_->layer || !gpu_ || !renderer_)
			return;

		int fbW = 0, fbH = 0;
		glfwGetFramebufferSize(window_, &fbW, &fbH);
		if (fbW <= 0 || fbH <= 0)
			return;

		@autoreleasepool
		{
			if (mtl_->nsWindow)
				mtl_->layer.contentsScale = mtl_->nsWindow.backingScaleFactor;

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

	void GLFWMetalHost::endDraw()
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