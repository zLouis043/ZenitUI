#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>

#include "SDL3D3D11Host.hpp"
#include "Logger.hpp"

#include <SDL3/SDL.h>

#include <algorithm>

namespace ZenitUI
{
	bool SDL3D3D11Host::createBackbufferRtv()
	{
		if (backbufferRtv_)
		{
			backbufferRtv_->Release();
			backbufferRtv_ = nullptr;
		}
		if (!swapChain_ || !device_)
			return false;

		ID3D11Texture2D *backbuf = nullptr;
		HRESULT hr = swapChain_->GetBuffer(0, __uuidof(ID3D11Texture2D),
										   reinterpret_cast<void **>(&backbuf));
		if (FAILED(hr) || !backbuf)
			return false;

		hr = device_->CreateRenderTargetView(backbuf, nullptr, &backbufferRtv_);
		backbuf->Release();
		return SUCCEEDED(hr) && backbufferRtv_ != nullptr;
	}

	void SDL3D3D11Host::resizeSwapChainIfNeeded(int fbW, int fbH)
	{
		if (!swapChain_ || !context_ || fbW <= 0 || fbH <= 0)
			return;
		if (fbW == swapW_ && fbH == swapH_)
			return;

		context_->OMSetRenderTargets(0, nullptr, nullptr);
		if (backbufferRtv_)
		{
			if (renderer_)
				renderer_->setNativeFrameContext(nullptr);
			backbufferRtv_->Release();
			backbufferRtv_ = nullptr;
		}

		HRESULT hr = swapChain_->ResizeBuffers(
			0,
			static_cast<UINT>(fbW),
			static_cast<UINT>(fbH),
			DXGI_FORMAT_UNKNOWN,
			0);
		if (SUCCEEDED(hr) && createBackbufferRtv())
		{
			swapW_ = fbW;
			swapH_ = fbH;
		}
	}

	bool SDL3D3D11Host::init(const WindowConfig &config)
	{
		if (initialized_)
			return true;

		if (!SDL_Init(SDL_INIT_VIDEO))
		{
			logError("SDL3D3D11Host", "", 0, 0, std::string("SDL_Init failed: ") + SDL_GetError());
			return false;
		}

		SDL_WindowFlags flags = SDL_WINDOW_HIGH_PIXEL_DENSITY;
		if (config.resizable)
			flags |= SDL_WINDOW_RESIZABLE;

		window_ = SDL_CreateWindow(config.title.c_str(), config.width, config.height, flags);
		if (!window_)
		{
			logError("SDL3D3D11Host", "", 0, 0, std::string("SDL_CreateWindow failed: ") + SDL_GetError());
			SDL_Quit();
			return false;
		}

		if (config.minWidth > 0 && config.minHeight > 0)
			SDL_SetWindowMinimumSize(window_, config.minWidth, config.minHeight);

		HWND hwnd = static_cast<HWND>(
			SDL_GetPointerProperty(SDL_GetWindowProperties(window_),
								   SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr));
		if (!hwnd)
		{
			logError("SDL3D3D11Host", "", 0, 0, "Failed to obtain Win32 HWND from SDL3 window");
			shutdown();
			return false;
		}

		int fbW = 1, fbH = 1;
		SDL_GetWindowSizeInPixels(window_, &fbW, &fbH);
		fbW = std::max(1, fbW);
		fbH = std::max(1, fbH);

		DXGI_SWAP_CHAIN_DESC scd{};
		scd.BufferCount = 2;
		scd.BufferDesc.Width = static_cast<UINT>(fbW);
		scd.BufferDesc.Height = static_cast<UINT>(fbH);
		scd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		scd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		scd.OutputWindow = hwnd;
		scd.SampleDesc.Count = 1;
		scd.SampleDesc.Quality = 0;
		scd.Windowed = TRUE;
		scd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

		const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0};
		D3D_FEATURE_LEVEL chosenLevel = D3D_FEATURE_LEVEL_11_0;

		auto tryCreate = [&](D3D_DRIVER_TYPE drv, DXGI_SWAP_EFFECT swapEffect) -> HRESULT
		{
			scd.SwapEffect = swapEffect;
			return D3D11CreateDeviceAndSwapChain(
				nullptr, drv, nullptr, 0,
				levels, static_cast<UINT>(sizeof(levels) / sizeof(levels[0])),
				D3D11_SDK_VERSION,
				&scd, &swapChain_, &device_, &chosenLevel, &context_);
		};

		HRESULT hr = tryCreate(D3D_DRIVER_TYPE_HARDWARE, DXGI_SWAP_EFFECT_FLIP_DISCARD);
		if (FAILED(hr))
			hr = tryCreate(D3D_DRIVER_TYPE_HARDWARE, DXGI_SWAP_EFFECT_DISCARD);
		if (FAILED(hr))
			hr = tryCreate(D3D_DRIVER_TYPE_WARP, DXGI_SWAP_EFFECT_FLIP_DISCARD);
		if (FAILED(hr))
			hr = tryCreate(D3D_DRIVER_TYPE_WARP, DXGI_SWAP_EFFECT_DISCARD);

		if (FAILED(hr) || !device_ || !context_ || !swapChain_)
		{
			logError("SDL3D3D11Host", "", 0, 0, "D3D11CreateDeviceAndSwapChain failed");
			shutdown();
			return false;
		}

		if (!createBackbufferRtv())
		{
			logError("SDL3D3D11Host", "", 0, 0, "Failed to create D3D11 backbuffer RTV");
			shutdown();
			return false;
		}

		swapW_ = fbW;
		swapH_ = fbH;
		vsync_ = config.vsync;

		platform_ = std::make_unique<SDL3Platform>(window_);
		gpu_ = std::make_unique<D3D11Backend>(device_, context_, config.msaa ? 4 : 1);
		if (!gpu_->isReady())
		{
			shutdown();
			return false;
		}

		renderer_ = std::make_unique<CommandListRenderer>(*gpu_);
		renderer_->setGeometryMode(config.geometryMode);
		renderer_->setFramebufferSize(swapW_, swapH_);
		assets_ = std::make_unique<DefaultAssetProvider>(*renderer_);

		lastTicksNs_ = SDL_GetTicksNS();
		deltaTime_ = 1.0f / 60.0f;
		running_ = true;
		initialized_ = true;
		return true;
	}

	void SDL3D3D11Host::shutdown()
	{
		if (!initialized_ && !window_ && !device_ && !swapChain_)
			return;

		unbind();
		assets_.reset();
		renderer_.reset();
		gpu_.reset();
		platform_.reset();

		if (context_)
			context_->ClearState();

		if (backbufferRtv_)
		{
			backbufferRtv_->Release();
			backbufferRtv_ = nullptr;
		}
		if (swapChain_)
		{
			swapChain_->Release();
			swapChain_ = nullptr;
		}
		if (context_)
		{
			context_->Release();
			context_ = nullptr;
		}
		if (device_)
		{
			device_->Release();
			device_ = nullptr;
		}
		if (window_)
		{
			SDL_DestroyWindow(window_);
			window_ = nullptr;
		}
		SDL_Quit();
		swapW_ = 0;
		swapH_ = 0;
		running_ = false;
		initialized_ = false;
	}

	bool SDL3D3D11Host::pollFrame()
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
			{
				resizeSwapChainIfNeeded(fbW, fbH);
				renderer_->setFramebufferSize(swapW_, swapH_);
			}
		}

		return running_;
	}

	void SDL3D3D11Host::beginDraw(Color clearColor)
	{
		if (!initialized_ || !context_)
			return;

		if (window_)
		{
			int fbW = 0, fbH = 0;
			SDL_GetWindowSizeInPixels(window_, &fbW, &fbH);
			if (fbW > 0 && fbH > 0)
				resizeSwapChainIfNeeded(fbW, fbH);
		}

		if (renderer_)
		{
			renderer_->setFramebufferSize(std::max(1, swapW_), std::max(1, swapH_));
			if (platform_)
				renderer_->setFrameTime(platform_->time());
			renderer_->setNativeFrameContext(backbufferRtv_);
		}

		if (backbufferRtv_)
		{
			const float cc[4] = {
				clearColor.r / 255.0f,
				clearColor.g / 255.0f,
				clearColor.b / 255.0f,
				clearColor.a / 255.0f};
			context_->OMSetRenderTargets(1, &backbufferRtv_, nullptr);
			context_->ClearRenderTargetView(backbufferRtv_, cc);
		}
	}

	void SDL3D3D11Host::endDraw()
	{
		if (renderer_)
			renderer_->setNativeFrameContext(nullptr);
		if (swapChain_ && backbufferRtv_)
			swapChain_->Present(vsync_ ? 1u : 0u, 0u);
	}
} // namespace ZenitUI