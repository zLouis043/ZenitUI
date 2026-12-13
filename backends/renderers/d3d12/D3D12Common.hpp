#pragma once

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#endif

#include <d3d12.h>
#include <dxgi1_4.h>

#include "Logger.hpp"

#include <cstdlib>
#include <string>
#include <utility>

namespace ZenitUI::D3D12Detail
{
	template <typename T>
	class ComPtr
	{
	public:
		ComPtr() noexcept = default;
		ComPtr(std::nullptr_t) noexcept {}
		explicit ComPtr(T *p) noexcept : ptr_(p) {}

		ComPtr(const ComPtr &other) noexcept : ptr_(other.ptr_)
		{
			if (ptr_)
				ptr_->AddRef();
		}

		ComPtr(ComPtr &&other) noexcept : ptr_(other.ptr_)
		{
			other.ptr_ = nullptr;
		}

		~ComPtr()
		{
			reset();
		}

		ComPtr &operator=(std::nullptr_t) noexcept
		{
			reset();
			return *this;
		}

		ComPtr &operator=(const ComPtr &other) noexcept
		{
			if (this != &other)
			{
				if (other.ptr_)
					other.ptr_->AddRef();
				reset();
				ptr_ = other.ptr_;
			}
			return *this;
		}

		ComPtr &operator=(ComPtr &&other) noexcept
		{
			if (this != &other)
			{
				reset();
				ptr_ = other.ptr_;
				other.ptr_ = nullptr;
			}
			return *this;
		}

		void reset() noexcept
		{
			if (ptr_)
			{
				ptr_->Release();
				ptr_ = nullptr;
			}
		}

		T *get() const noexcept { return ptr_; }
		T *operator->() const noexcept { return ptr_; }
		explicit operator bool() const noexcept { return ptr_ != nullptr; }

		T **put() noexcept
		{
			reset();
			return &ptr_;
		}

		void **putVoid() noexcept
		{
			reset();
			return reinterpret_cast<void **>(&ptr_);
		}

	private:
		T *ptr_{nullptr};
	};

	inline bool isDebugLayerRequested()
	{
		std::string val;
#if defined(_MSC_VER)
		char *buf = nullptr;
		size_t len = 0;
		if (_dupenv_s(&buf, &len, "ZENITUI_D3D12_DEBUG") == 0 && buf != nullptr)
		{
			val.assign(buf);
			std::free(buf);
		}
#else
		if (const char *env = std::getenv("ZENITUI_D3D12_DEBUG"))
			val.assign(env);
#endif
		if (!val.empty())
			return val != "0" && val != "false" && val != "FALSE" && val != "off" && val != "OFF";

#if !defined(NDEBUG)
		return true;
#else
		return false;
#endif
	}

	inline bool enableD3D12DebugLayer()
	{
		if (!isDebugLayerRequested())
			return false;

		ComPtr<ID3D12Debug> dbg;
		if (SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(dbg.put()))) && dbg)
		{
			dbg->EnableDebugLayer();
			return true;
		}
		logWarn("D3D12Debug", "", 0, 0,
				"ZENITUI_D3D12_DEBUG enabled, but D3D12 Debug Layer (Graphics Tools) is not installed");
		return false;
	}
} // namespace ZenitUI::D3D12Detail