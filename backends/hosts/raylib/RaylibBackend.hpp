#pragma once

// @backend_name     Raylib
// @backend_target   ZenitUI::RaylibBackend
// @backend_role     Reference desktop GPU host composing RaylibPlatform, RaylibGpuBackend, Renderer, and DefaultAssetProvider
// @backend_features Effects, NestedTargets, TargetSubRect
// @backend_classes  ZenitUI::RaylibBackend ZenitUI::RaylibPlatform ZenitUI::RaylibGpuBackend

/**
 * \file RaylibBackend.hpp
 * \brief Aggregation header for the Raylib host (`RaylibPlatform`,
 *        `RaylibGpuBackend`, `RaylibBackend`).
 */

#include "Backend.hpp"
#include "RaylibPlatform.hpp"
#include "RaylibGpuBackend.hpp"
#include "render/Renderer.hpp"
#include "assets/DefaultAssetProvider.hpp"

#include <memory>

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \class RaylibBackend
	 * \ingroup grp_backends
	 * \brief Unified `IBackend` host wrapping Raylib windowing, `RaylibGpuBackend`,
	 *        concrete `Renderer`, and `DefaultAssetProvider`.
	 */
	class RaylibBackend final : public IBackend
	{
	public:
		RaylibBackend() = default;
		~RaylibBackend() override { shutdown(); }

		RaylibBackend(const RaylibBackend &) = delete;
		RaylibBackend &operator=(const RaylibBackend &) = delete;

		bool init(const WindowConfig &config) override;
		void shutdown() override;
		bool pollFrame() override;
		float deltaTime() const override;
		void beginDraw(Color clearColor) override;
		void endDraw() override;
		std::string_view name() const override { return "Raylib"; }

		IPlatform &platform() override { return *platform_; }
		IGpuBackend &gpuBackend() override { return *gpu_; }
		Renderer &renderer() override { return *renderer_; }
		IAssetProvider &assets() override { return *assets_; }

	private:
		std::unique_ptr<RaylibPlatform> platform_;
		std::unique_ptr<RaylibGpuBackend> gpu_;
		std::unique_ptr<Renderer> renderer_;
		std::unique_ptr<DefaultAssetProvider> assets_;
		bool initialized_{false};
	};

	/** @} */
} // namespace ZenitUI