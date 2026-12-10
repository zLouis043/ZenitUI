#pragma once

// @backend_name     SDL3 + OpenGL 3.3
// @backend_target   ZenitUI::HostSDL3OpenGL
// @backend_role     Standalone host composing SDL3Platform, OpenGLBackend, CommandListRenderer, and DefaultAssetProvider
// @backend_features GPU SDF, Effects, NestedTargets, TargetSubRect, HiDPI
// @backend_classes  ZenitUI::SDL3OpenGLHost

#include "Backend.hpp"
#include "SDL3Platform.hpp"
#include "OpenGLBackend.hpp"
#include "render/CommandListRenderer.hpp"
#include "assets/DefaultAssetProvider.hpp"

#include <cstdint>
#include <memory>

struct SDL_Window;
struct SDL_GLContextState;
using SDL_GLContext = SDL_GLContextState *;

namespace ZenitUI
{
	class SDL3OpenGLHost final : public IBackend
	{
	public:
		SDL3OpenGLHost() = default;
		~SDL3OpenGLHost() override { shutdown(); }

		SDL3OpenGLHost(const SDL3OpenGLHost &) = delete;
		SDL3OpenGLHost &operator=(const SDL3OpenGLHost &) = delete;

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

		CommandListRenderer &commandRenderer() { return *renderer_; }
		OpenGLBackend &gpuBackend() { return *gpu_; }
		DefaultAssetProvider &defaultAssets() { return *assets_; }
		SDL_Window *window() const noexcept { return window_; }

	private:
		SDL_Window *window_{nullptr};
		SDL_GLContext glContext_{nullptr};
		std::unique_ptr<SDL3Platform> platform_;
		std::unique_ptr<OpenGLBackend> gpu_;
		std::unique_ptr<CommandListRenderer> renderer_;
		std::unique_ptr<DefaultAssetProvider> assets_;

		uint64_t lastTicksNs_{0};
		float deltaTime_{1.0f / 60.0f};
		bool running_{false};
		bool initialized_{false};
	};
} // namespace ZenitUI