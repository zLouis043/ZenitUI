#pragma once

#include "CoreTypes.hpp"
#include "Logger.hpp"

#include <webgpu/webgpu.h>

#include <chrono>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>

namespace ZenitUI::WebGPUDetail
{
	inline WGPUStringView makeStr(std::string_view sv) noexcept
	{
		WGPUStringView out{};
		out.data = sv.data();
		out.length = sv.size();
		return out;
	}

	inline std::string toStdString(WGPUStringView sv)
	{
		if (!sv.data || sv.length == 0)
			return {};
		return std::string(sv.data, sv.length);
	}

	inline WGPUAdapter requestAdapterSync(WGPUInstance instance, WGPUSurface surface)
	{
		if (!instance)
			return nullptr;

		struct State
		{
			std::mutex mtx;
			WGPUAdapter adapter{nullptr};
			bool done{false};
			bool abandoned{false};
		};

		auto state = std::make_shared<State>();
		auto *cbState = new std::shared_ptr<State>(state);

		WGPURequestAdapterOptions opts{};
		opts.compatibleSurface = surface;
		opts.powerPreference = WGPUPowerPreference_HighPerformance;

		WGPURequestAdapterCallbackInfo cb{};
		cb.mode = WGPUCallbackMode_AllowProcessEvents;
		cb.userdata1 = cbState;
		cb.callback = [](WGPURequestAdapterStatus status, WGPUAdapter adapter,
						 WGPUStringView message, void *userdata1, void *)
		{
			std::unique_ptr<std::shared_ptr<State>> holder(
				static_cast<std::shared_ptr<State> *>(userdata1));
			auto &st = **holder;
			std::lock_guard<std::mutex> lock(st.mtx);
			if (st.abandoned)
			{
				if (adapter)
					wgpuAdapterRelease(adapter);
				return;
			}
			if (status == WGPURequestAdapterStatus_Success && adapter)
			{
				st.adapter = adapter;
			}
			else
			{
				logError("WebGPU", "", 0, 0,
						 "wgpuInstanceRequestAdapter failed: " + toStdString(message));
			}
			st.done = true;
		};

		wgpuInstanceRequestAdapter(instance, &opts, cb);

		const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
		for (;;)
		{
			{
				std::lock_guard<std::mutex> lock(state->mtx);
				if (state->done)
					return state->adapter;
			}
			wgpuInstanceProcessEvents(instance);
			{
				std::lock_guard<std::mutex> lock(state->mtx);
				if (state->done)
					return state->adapter;
			}
			if (std::chrono::steady_clock::now() >= deadline)
			{
				std::lock_guard<std::mutex> lock(state->mtx);
				if (state->done)
					return state->adapter;
				state->abandoned = true;
				logError("WebGPU", "", 0, 0, "wgpuInstanceRequestAdapter timed out");
				return nullptr;
			}
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
		}
	}

	inline WGPUDevice requestDeviceSync(WGPUInstance instance, WGPUAdapter adapter)
	{
		if (!instance || !adapter)
			return nullptr;

		struct State
		{
			std::mutex mtx;
			WGPUDevice device{nullptr};
			bool done{false};
			bool abandoned{false};
		};

		auto state = std::make_shared<State>();
		auto *cbState = new std::shared_ptr<State>(state);

		WGPUDeviceDescriptor desc{};
		desc.label = makeStr("ZenitUI::Device");

		desc.uncapturedErrorCallbackInfo.callback =
			[](WGPUDevice const *, WGPUErrorType type, WGPUStringView message, void *, void *)
		{
			logError("WebGPU", "", 0, 0,
					 "Uncaptured WebGPU error (" + std::to_string(static_cast<int>(type)) +
						 "): " + toStdString(message));
		};

		desc.deviceLostCallbackInfo.mode = WGPUCallbackMode_AllowSpontaneous;
		desc.deviceLostCallbackInfo.callback =
			[](WGPUDevice const *, WGPUDeviceLostReason reason, WGPUStringView message, void *, void *)
		{
			if (reason != WGPUDeviceLostReason_Destroyed)
			{
				logWarn("WebGPU", "", 0, 0,
						"WebGPU device lost (" + std::to_string(static_cast<int>(reason)) +
							"): " + toStdString(message));
			}
		};

		WGPURequestDeviceCallbackInfo cb{};
		cb.mode = WGPUCallbackMode_AllowProcessEvents;
		cb.userdata1 = cbState;
		cb.callback = [](WGPURequestDeviceStatus status, WGPUDevice device,
						 WGPUStringView message, void *userdata1, void *)
		{
			std::unique_ptr<std::shared_ptr<State>> holder(
				static_cast<std::shared_ptr<State> *>(userdata1));
			auto &st = **holder;
			std::lock_guard<std::mutex> lock(st.mtx);
			if (st.abandoned)
			{
				if (device)
					wgpuDeviceRelease(device);
				return;
			}
			if (status == WGPURequestDeviceStatus_Success && device)
			{
				st.device = device;
			}
			else
			{
				logError("WebGPU", "", 0, 0,
						 "wgpuAdapterRequestDevice failed: " + toStdString(message));
			}
			st.done = true;
		};

		wgpuAdapterRequestDevice(adapter, &desc, cb);

		const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
		for (;;)
		{
			{
				std::lock_guard<std::mutex> lock(state->mtx);
				if (state->done)
					return state->device;
			}
			wgpuInstanceProcessEvents(instance);
			{
				std::lock_guard<std::mutex> lock(state->mtx);
				if (state->done)
					return state->device;
			}
			if (std::chrono::steady_clock::now() >= deadline)
			{
				std::lock_guard<std::mutex> lock(state->mtx);
				if (state->done)
					return state->device;
				state->abandoned = true;
				logError("WebGPU", "", 0, 0, "wgpuAdapterRequestDevice timed out");
				return nullptr;
			}
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
		}
	}
	
	inline WGPUTextureFormat pickSurfaceFormat(WGPUSurface surface, WGPUAdapter adapter)
	{
		WGPUTextureFormat chosen = WGPUTextureFormat_BGRA8Unorm;
		WGPUSurfaceCapabilities caps{};
		if (wgpuSurfaceGetCapabilities(surface, adapter, &caps) != WGPUStatus_Success)
			return chosen;

		if (caps.formatCount > 0 && caps.formats)
		{
			// Prefer non-sRGB BGRA8 / RGBA8 so UI colors match OpenGL/D3D/Vulkan/Metal without double gamma
			chosen = caps.formats[0];
			for (size_t i = 0; i < caps.formatCount; ++i)
			{
				if (caps.formats[i] == WGPUTextureFormat_BGRA8Unorm)
				{
					chosen = WGPUTextureFormat_BGRA8Unorm;
					break;
				}
				if (caps.formats[i] == WGPUTextureFormat_RGBA8Unorm)
					chosen = WGPUTextureFormat_RGBA8Unorm;
			}
		}
		wgpuSurfaceCapabilitiesFreeMembers(caps);
		return chosen;
	}

	inline bool configureSurface(WGPUSurface surface,
								 WGPUAdapter adapter,
								 WGPUDevice device,
								 WGPUTextureFormat format,
								 uint32_t width,
								 uint32_t height,
								 bool vsync)
	{
		if (!surface || !adapter || !device || width == 0 || height == 0)
			return false;

		WGPUPresentMode presentMode = WGPUPresentMode_Fifo;
		WGPUCompositeAlphaMode alphaMode = WGPUCompositeAlphaMode_Opaque;

		WGPUSurfaceCapabilities caps{};
		if (wgpuSurfaceGetCapabilities(surface, adapter, &caps) == WGPUStatus_Success)
		{
			if (!vsync && caps.presentModeCount > 0 && caps.presentModes)
			{
				for (size_t i = 0; i < caps.presentModeCount; ++i)
				{
					if (caps.presentModes[i] == WGPUPresentMode_Mailbox)
					{
						presentMode = WGPUPresentMode_Mailbox;
						break;
					}
					if (caps.presentModes[i] == WGPUPresentMode_Immediate)
						presentMode = WGPUPresentMode_Immediate;
				}
			}

			if (caps.alphaModeCount > 0 && caps.alphaModes)
			{
				alphaMode = caps.alphaModes[0];
				for (size_t i = 0; i < caps.alphaModeCount; ++i)
				{
					if (caps.alphaModes[i] == WGPUCompositeAlphaMode_Opaque)
					{
						alphaMode = WGPUCompositeAlphaMode_Opaque;
						break;
					}
				}
			}
			wgpuSurfaceCapabilitiesFreeMembers(caps);
		}

		WGPUSurfaceConfiguration cfg{};
		cfg.device = device;
		cfg.format = format;
		cfg.usage = WGPUTextureUsage_RenderAttachment;
		cfg.width = width;
		cfg.height = height;
		cfg.presentMode = presentMode;
		cfg.alphaMode = alphaMode;
		wgpuSurfaceConfigure(surface, &cfg);
		return true;
	}

	inline void encodeClearPass(WGPUCommandEncoder encoder,
								WGPUTextureView view,
								Color clearColor)
	{
		if (!encoder || !view)
			return;

		WGPURenderPassColorAttachment att{};
		att.view = view;
		att.depthSlice = WGPU_DEPTH_SLICE_UNDEFINED;
		att.loadOp = WGPULoadOp_Clear;
		att.storeOp = WGPUStoreOp_Store;
		att.clearValue = {
			clearColor.r / 255.0,
			clearColor.g / 255.0,
			clearColor.b / 255.0,
			clearColor.a / 255.0};

		WGPURenderPassDescriptor rpd{};
		rpd.label = makeStr("ZenitUI::ClearPass");
		rpd.colorAttachmentCount = 1;
		rpd.colorAttachments = &att;

		WGPURenderPassEncoder rp = wgpuCommandEncoderBeginRenderPass(encoder, &rpd);
		if (rp)
		{
			wgpuRenderPassEncoderEnd(rp);
			wgpuRenderPassEncoderRelease(rp);
		}
	}
} // namespace ZenitUI::WebGPUDetail