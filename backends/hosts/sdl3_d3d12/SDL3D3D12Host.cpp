#include "SDL3D3D12Host.hpp"
#include "Logger.hpp"

#include <SDL3/SDL.h>

#include <algorithm>
#include <string>

namespace ZenitUI
{
	namespace
	{
		using D3D12Detail::ComPtr;

		D3D12_RESOURCE_BARRIER makeTransition(ID3D12Resource *res,
											  D3D12_RESOURCE_STATES before,
											  D3D12_RESOURCE_STATES after) noexcept
		{
			D3D12_RESOURCE_BARRIER b{};
			b.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
			b.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
			b.Transition.pResource = res;
			b.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
			b.Transition.StateBefore = before;
			b.Transition.StateAfter = after;
			return b;
		}
	} // namespace

	void SDL3D3D12Host::waitForFenceValue(uint64_t value)
	{
		if (!fence_ || !fenceEvent_ || value == 0)
			return;
		if (fence_->GetCompletedValue() < value)
		{
			fence_->SetEventOnCompletion(value, fenceEvent_);
			WaitForSingleObject(fenceEvent_, INFINITE);
		}
	}

	void SDL3D3D12Host::waitForGpu()
	{
		if (!commandQueue_ || !fence_ || !fenceEvent_)
			return;
		const uint64_t val = ++nextFenceValue_;
		if (SUCCEEDED(commandQueue_->Signal(fence_.get(), val)))
			waitForFenceValue(val);
	}

	bool SDL3D3D12Host::createBackbufferViews()
	{
		if (!device_ || !swapchain_ || !rtvHeap_)
			return false;

		D3D12_CPU_DESCRIPTOR_HANDLE h = rtvHeap_->GetCPUDescriptorHandleForHeapStart();
		for (uint32_t i = 0; i < kFramesInFlight; ++i)
		{
			if (FAILED(swapchain_->GetBuffer(i, IID_PPV_ARGS(backbuffers_[i].put()))) || !backbuffers_[i])
				return false;
			device_->CreateRenderTargetView(backbuffers_[i].get(), nullptr, h);
			h.ptr += rtvDescSize_;
		}
		swapchainDirty_ = false;
		return true;
	}

	void SDL3D3D12Host::releaseBackbufferViews()
	{
		for (auto &bb : backbuffers_)
			bb.reset();
	}

	bool SDL3D3D12Host::resizeSwapchain(int w, int h)
	{
		if (!swapchain_ || w <= 0 || h <= 0)
			return false;

		if (renderer_)
			renderer_->setNativeFrameContext(nullptr);

		waitForGpu();
		if (gpu_)
			gpu_->flushAllDeferred();

		releaseBackbufferViews();

		if (FAILED(swapchain_->ResizeBuffers(
				kFramesInFlight,
				static_cast<UINT>(w),
				static_cast<UINT>(h),
				DXGI_FORMAT_B8G8R8A8_UNORM,
				0)))
		{
			logError("SDL3D3D12Host", "", 0, 0, "IDXGISwapChain3::ResizeBuffers failed");
			return false;
		}

		swapWidth_ = w;
		swapHeight_ = h;
		return createBackbufferViews();
	}

	bool SDL3D3D12Host::initD3D12(const WindowConfig &config)
	{
		HWND hwnd = static_cast<HWND>(SDL_GetPointerProperty(
			SDL_GetWindowProperties(window_),
			SDL_PROP_WINDOW_WIN32_HWND_POINTER,
			nullptr));
		if (!hwnd)
		{
			logError("SDL3D3D12Host", "", 0, 0, "Failed to retrieve Win32 HWND from SDL3 window");
			return false;
		}

		const bool debugEnabled = D3D12Detail::enableD3D12DebugLayer();

		ComPtr<IDXGIFactory4> factory;
		UINT factoryFlags = debugEnabled ? DXGI_CREATE_FACTORY_DEBUG : 0u;
		if (FAILED(CreateDXGIFactory2(factoryFlags, IID_PPV_ARGS(factory.put()))))
		{
			if (factoryFlags == 0u || FAILED(CreateDXGIFactory2(0, IID_PPV_ARGS(factory.put()))))
			{
				logError("SDL3D3D12Host", "", 0, 0, "CreateDXGIFactory2 failed");
				return false;
			}
		}

		// Pick first hardware adapter supporting D3D12, falling back to WARP
		for (UINT i = 0;; ++i)
		{
			ComPtr<IDXGIAdapter1> adapter;
			if (factory->EnumAdapters1(i, adapter.put()) == DXGI_ERROR_NOT_FOUND)
				break;
			DXGI_ADAPTER_DESC1 desc{};
			adapter->GetDesc1(&desc);
			if (desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE)
				continue;
			if (SUCCEEDED(D3D12CreateDevice(adapter.get(), D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(device_.put()))))
				break;
		}
		if (!device_)
		{
			ComPtr<IDXGIAdapter> warpAdapter;
			if (SUCCEEDED(factory->EnumWarpAdapter(IID_PPV_ARGS(warpAdapter.put()))))
				D3D12CreateDevice(warpAdapter.get(), D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(device_.put()));
		}
		if (!device_)
		{
			logError("SDL3D3D12Host", "", 0, 0, "D3D12CreateDevice failed on all adapters");
			return false;
		}

		D3D12_COMMAND_QUEUE_DESC qdesc{};
		qdesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
		qdesc.Priority = D3D12_COMMAND_QUEUE_PRIORITY_NORMAL;
		qdesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
		if (FAILED(device_->CreateCommandQueue(&qdesc, IID_PPV_ARGS(commandQueue_.put()))))
		{
			logError("SDL3D3D12Host", "", 0, 0, "CreateCommandQueue failed");
			return false;
		}

		int fbW = 1, fbH = 1;
		SDL_GetWindowSizeInPixels(window_, &fbW, &fbH);
		swapWidth_ = std::max(1, fbW);
		swapHeight_ = std::max(1, fbH);

		DXGI_SWAP_CHAIN_DESC1 scd{};
		scd.Width = static_cast<UINT>(swapWidth_);
		scd.Height = static_cast<UINT>(swapHeight_);
		scd.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
		scd.SampleDesc = {1, 0};
		scd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		scd.BufferCount = kFramesInFlight;
		scd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
		scd.Scaling = DXGI_SCALING_STRETCH;
		scd.AlphaMode = DXGI_ALPHA_MODE_IGNORE;

		ComPtr<IDXGISwapChain1> sc1;
		if (FAILED(factory->CreateSwapChainForHwnd(commandQueue_.get(), hwnd, &scd, nullptr, nullptr, sc1.put())) || !sc1)
		{
			logError("SDL3D3D12Host", "", 0, 0, "CreateSwapChainForHwnd failed");
			return false;
		}
		factory->MakeWindowAssociation(hwnd, DXGI_MWA_NO_ALT_ENTER);

		if (FAILED(sc1->QueryInterface(IID_PPV_ARGS(swapchain_.put()))) || !swapchain_)
		{
			logError("SDL3D3D12Host", "", 0, 0, "QueryInterface(IDXGISwapChain3) failed");
			return false;
		}

		D3D12_DESCRIPTOR_HEAP_DESC rtvHd{};
		rtvHd.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
		rtvHd.NumDescriptors = kFramesInFlight;
		rtvHd.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
		if (FAILED(device_->CreateDescriptorHeap(&rtvHd, IID_PPV_ARGS(rtvHeap_.put()))))
			return false;
		rtvDescSize_ = device_->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);

		if (!createBackbufferViews())
			return false;

		for (uint32_t i = 0; i < kFramesInFlight; ++i)
		{
			if (FAILED(device_->CreateCommandAllocator(
					D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(cmdAllocators_[i].put()))))
				return false;
			fenceValues_[i] = 0;
		}

		if (FAILED(device_->CreateCommandList(
				0, D3D12_COMMAND_LIST_TYPE_DIRECT, cmdAllocators_[0].get(), nullptr,
				IID_PPV_ARGS(cmdList_.put()))) ||
			FAILED(cmdList_->Close()))
			return false;

		if (FAILED(device_->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(fence_.put()))))
			return false;
		fenceEvent_ = CreateEventW(nullptr, FALSE, FALSE, nullptr);
		if (!fenceEvent_)
			return false;
		nextFenceValue_ = 0;

		D3D12BackendInitInfo d12Info{};
		d12Info.device = device_.get();
		d12Info.commandQueue = commandQueue_.get();
		d12Info.swapchainFormat = DXGI_FORMAT_B8G8R8A8_UNORM;
		d12Info.framesInFlight = kFramesInFlight;
		d12Info.msaaSamples = config.msaa ? 4 : 1;

		gpu_ = std::make_unique<D3D12Backend>(d12Info);
		if (!gpu_->isReady())
		{
			logError("SDL3D3D12Host", "", 0, 0, "D3D12Backend initialization failed");
			return false;
		}
		return true;
	}

	void SDL3D3D12Host::destroyD3D12()
	{
		if (renderer_)
			renderer_->setNativeFrameContext(nullptr);

		waitForGpu();
		if (gpu_)
			gpu_->flushAllDeferred();

		assets_.reset();
		renderer_.reset();
		gpu_.reset();

		releaseBackbufferViews();

		cmdList_.reset();
		for (auto &a : cmdAllocators_)
			a.reset();

		if (fenceEvent_)
		{
			CloseHandle(fenceEvent_);
			fenceEvent_ = nullptr;
		}
		fence_.reset();
		rtvHeap_.reset();
		swapchain_.reset();
		commandQueue_.reset();
		device_.reset();
	}

	bool SDL3D3D12Host::init(const WindowConfig &config)
	{
		if (initialized_)
			return true;

		if (!SDL_Init(SDL_INIT_VIDEO))
		{
			logError("SDL3D3D12Host", "", 0, 0, std::string("SDL_Init failed: ") + SDL_GetError());
			return false;
		}

		SDL_WindowFlags flags = SDL_WINDOW_HIGH_PIXEL_DENSITY;
		if (config.resizable)
			flags |= SDL_WINDOW_RESIZABLE;

		window_ = SDL_CreateWindow(config.title.c_str(), config.width, config.height, flags);
		if (!window_)
		{
			logError("SDL3D3D12Host", "", 0, 0, std::string("SDL_CreateWindow failed: ") + SDL_GetError());
			SDL_Quit();
			return false;
		}

		if (config.minWidth > 0 && config.minHeight > 0)
			SDL_SetWindowMinimumSize(window_, config.minWidth, config.minHeight);

		vsync_ = config.vsync;
		platform_ = std::make_unique<SDL3Platform>(window_);

		if (!initD3D12(config))
		{
			shutdown();
			return false;
		}

		renderer_ = std::make_unique<Renderer>(*gpu_);
		renderer_->setGeometryMode(config.geometryMode);
		renderer_->setFramebufferSize(swapWidth_, swapHeight_);
		assets_ = std::make_unique<DefaultAssetProvider>(*renderer_);

		lastTicksNs_ = SDL_GetTicksNS();
		deltaTime_ = 1.0f / 60.0f;
		frameIndex_ = 0;
		frameStarted_ = false;
		running_ = true;
		initialized_ = true;
		return true;
	}

	void SDL3D3D12Host::shutdown()
	{
		if (!initialized_ && !window_ && !device_)
			return;

		unbind();
		destroyD3D12();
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

	bool SDL3D3D12Host::pollFrame()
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
				swapchainDirty_ = true;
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

	void SDL3D3D12Host::beginDraw(Color clearColor)
	{
		frameStarted_ = false;
		if (!initialized_ || !window_ || !swapchain_ || !gpu_ || !renderer_)
			return;

		int fbW = 0, fbH = 0;
		SDL_GetWindowSizeInPixels(window_, &fbW, &fbH);
		if (fbW <= 0 || fbH <= 0)
			return;

		if (swapchainDirty_ || fbW != swapWidth_ || fbH != swapHeight_)
		{
			if (!resizeSwapchain(fbW, fbH))
				return;
		}

		const uint32_t slot = frameIndex_ % kFramesInFlight;
		waitForFenceValue(fenceValues_[slot]);

		if (FAILED(cmdAllocators_[slot]->Reset()) ||
			FAILED(cmdList_->Reset(cmdAllocators_[slot].get(), nullptr)))
			return;

		gpu_->beginHostFrame(frameIndex_);

		backbufferIndex_ = swapchain_->GetCurrentBackBufferIndex();
		ID3D12Resource *bb = backbuffers_[backbufferIndex_].get();

		D3D12_RESOURCE_BARRIER toRt = makeTransition(
			bb, D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);
		cmdList_->ResourceBarrier(1, &toRt);

		D3D12_CPU_DESCRIPTOR_HANDLE rtv = rtvHeap_->GetCPUDescriptorHandleForHeapStart();
		rtv.ptr += static_cast<SIZE_T>(backbufferIndex_) * rtvDescSize_;

		const float cc[4] = {
			clearColor.r / 255.0f,
			clearColor.g / 255.0f,
			clearColor.b / 255.0f,
			clearColor.a / 255.0f};
		cmdList_->ClearRenderTargetView(rtv, cc, 0, nullptr);

		activeFrameCtx_.commandList = cmdList_.get();
		activeFrameCtx_.backbufferRtv = rtv;
		activeFrameCtx_.frameIndex = frameIndex_;

		renderer_->setFramebufferSize(swapWidth_, swapHeight_);
		if (platform_)
			renderer_->setFrameTime(platform_->time());
		renderer_->setNativeFrameContext(&activeFrameCtx_);
		frameStarted_ = true;
	}

	void SDL3D3D12Host::endDraw()
	{
		if (!frameStarted_)
			return;
		frameStarted_ = false;

		if (renderer_)
			renderer_->setNativeFrameContext(nullptr);

		ID3D12Resource *bb = backbuffers_[backbufferIndex_].get();
		D3D12_RESOURCE_BARRIER toPresent = makeTransition(
			bb, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
		cmdList_->ResourceBarrier(1, &toPresent);

		if (FAILED(cmdList_->Close()))
			return;

		ID3D12CommandList *lists[] = {cmdList_.get()};
		commandQueue_->ExecuteCommandLists(1, lists);

		swapchain_->Present(vsync_ ? 1u : 0u, 0u);

		const uint32_t slot = frameIndex_ % kFramesInFlight;
		const uint64_t sig = ++nextFenceValue_;
		if (SUCCEEDED(commandQueue_->Signal(fence_.get(), sig)))
			fenceValues_[slot] = sig;

		++frameIndex_;
	}
} // namespace ZenitUI