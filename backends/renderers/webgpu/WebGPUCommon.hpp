#pragma once

#include "CoreTypes.hpp"
#include "Logger.hpp"

#include <webgpu/webgpu.h>

#include <cstdint>
#include <string>
#include <string_view>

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

		struct Result
		{
			WGPUAdapter adapter{nullptr};
			bool done{false};
		} res{};

		WGPURequestAdapterOptions opts{};
		opts.compatibleSurface = surface;
		opts.powerPreference = WGPUPowerPreference_HighPerformance;

		WGPURequestAdapterCallbackInfo cb{};
		cb.mode = WGPUCallbackMode_AllowSpontaneous;
		cb.userdata1 = &res;
		cb.callback = [](WGPURequestAdapterStatus status, WGPUAdapter adapter,
						 WGPUStringView message, void *userdata1, void *)
		{
			auto *r = static_cast<Result *>(userdata1);
			if (status == WGPURequestAdapterStatus_Success && adapter)
			{
				r->adapter = adapter;
			}
			else
			{
				logError("WebGPU", "", 0, 0,
						 "wgpuInstanceRequestAdapter failed: " + toStdString(message));
			}
			r->done = true;
		};

		wgpuInstanceRequestAdapter(instance, &opts, cb);
		return res.adapter;
	}

	inline WGPUDevice requestDeviceSync(WGPUAdapter adapter)
	{
		if (!adapter)
			return nullptr;

		struct Result
		{
			WGPUDevice device{nullptr};
			bool done{false};
		} res{};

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
		cb.mode = WGPUCallbackMode_AllowSpontaneous;
		cb.userdata1 = &res;
		cb.callback = [](WGPURequestDeviceStatus status, WGPUDevice device,
						 WGPUStringView message, void *userdata1, void *)
		{
			auto *r = static_cast<Result *>(userdata1);
			if (status == WGPURequestDeviceStatus_Success && device)
			{
				r->device = device;
			}
			else
			{
				logError("WebGPU", "", 0, 0,
						 "wgpuAdapterRequestDevice failed: " + toStdString(message));
			}
			r->done = true;
		};

		wgpuAdapterRequestDevice(adapter, &desc, cb);
		return res.device;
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