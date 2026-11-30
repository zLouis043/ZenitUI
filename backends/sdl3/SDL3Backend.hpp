#pragma once

// @backend_name     SDL3 + OpenGL 3.3
// @backend_target   ZenitUI::SDL3Backend
// @backend_role     Desktop GPU backend with HiDPI (SDL3 + batched GL 3.3 Core)
// @backend_features Effects, NestedTargets, TargetSubRect
// @backend_classes  ZenitUI::SDL3Backend ZenitUI::SDL3Platform ZenitUI::SDL3Renderer ZenitUI::SDL3AssetProvider

/**
 * \file SDL3Backend.hpp
 * \brief Aggregation header for the SDL3 + OpenGL 3.3 backend (`SDL3Platform`,
 *        `SDL3Renderer`, `SDL3AssetProvider`, `SDL3Backend`).
 */

#include "Backend.hpp"
#include "SDL3Platform.hpp"
#include "SDL3Renderer.hpp"
#include "SDL3AssetProvider.hpp"

#include <cstdint>
#include <memory>

struct SDL_Window;
struct SDL_GLContextState;
using SDL_GLContext = SDL_GLContextState *;

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \class SDL3Backend
	 * \ingroup grp_backends
	 * \brief Unified `IBackend` host managing an SDL3 window, OpenGL 3.3 Core
	 *        context, and `SDL3Platform` / `SDL3Renderer` / `SDL3AssetProvider`.
	 */
	class SDL3Backend final : public IBackend
	{
	public:
		SDL3Backend() = default;
		~SDL3Backend() override { shutdown(); }

		SDL3Backend(const SDL3Backend &) = delete;
		SDL3Backend &operator=(const SDL3Backend &) = delete;

		bool init(const WindowConfig &config) override;
		void shutdown() override;
		bool pollFrame() override;
		float deltaTime() const override { return deltaTime_; }
		void beginDraw(Color clearColor) override;
		void endDraw() override;
		std::string_view name() const override { return "SDL3 + OpenGL 3.3"; }

		IPlatform &platform() override { return *platform_; }
		IRenderer &renderer() override { return *renderer_; }
		IAssetProvider &assets() override { return *assets_; }

	private:
		SDL_Window *window_{nullptr};
		SDL_GLContext glContext_{nullptr};
		std::unique_ptr<SDL3Platform> platform_;
		std::unique_ptr<SDL3Renderer> renderer_;
		std::unique_ptr<SDL3AssetProvider> assets_;
		uint64_t lastTicksNs_{0};
		float deltaTime_{1.0f / 60.0f};
		bool running_{false};
		bool initialized_{false};
	};

	/** @} */
} // namespace ZenitUI