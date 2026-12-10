#pragma once

// @backend_name     Raylib
// @backend_target   ZenitUI::RaylibBackend
// @backend_role     Reference desktop GPU backend (Raylib / rlgl)
// @backend_features Effects, NestedTargets, TargetSubRect
// @backend_classes  ZenitUI::RaylibBackend ZenitUI::RaylibPlatform ZenitUI::RaylibRenderer ZenitUI::RaylibAssetProvider

/**
 * \file RaylibBackend.hpp
 * \brief Aggregation header for the Raylib backend (`RaylibPlatform`,
 *        `RaylibRenderer`, `RaylibAssetProvider`, `RaylibBackend`).
 */

#include "Backend.hpp"
#include "RaylibPlatform.hpp"
#include "RaylibRenderer.hpp"
#include "RaylibAssetProvider.hpp"

#include <memory>

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \class RaylibBackend
	 * \ingroup grp_backends
	 * \brief Unified `IBackend` host wrapping Raylib windowing, rendering, and assets.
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
		IRenderer &renderer() override { return *renderer_; }
		IAssetProvider &assets() override { return *assets_; }

	private:
		std::unique_ptr<RaylibPlatform> platform_;
		std::unique_ptr<RaylibRenderer> renderer_;
		std::unique_ptr<RaylibAssetProvider> assets_;
		bool initialized_{false};
	};

	/** @} */
} // namespace ZenitUI