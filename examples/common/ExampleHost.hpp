#pragma once

#include "ZenitUI.hpp"
#include "Backend.hpp"

#if defined(__EMSCRIPTEN__)
#include <emscripten.h>
#endif

#define ZENITUI_HEADER_STR_IMPL(x) #x
#define ZENITUI_HEADER_STR(x) ZENITUI_HEADER_STR_IMPL(x)

#ifndef ZENITUI_EXAMPLE_BACKEND_HEADER
#define ZENITUI_EXAMPLE_BACKEND_HEADER RaylibBackend.hpp
#endif
#ifndef ZENITUI_EXAMPLE_BACKEND_CLASS
#define ZENITUI_EXAMPLE_BACKEND_CLASS ZenitUI::RaylibBackend
#endif

#include ZENITUI_HEADER_STR(ZENITUI_EXAMPLE_BACKEND_HEADER)

#include <filesystem>
#include <functional>
#include <memory>
#include <string>
#include <string_view>

namespace ZenitExample
{
	inline std::unique_ptr<ZenitUI::IBackend> createBackend()
	{
		return std::make_unique<ZENITUI_EXAMPLE_BACKEND_CLASS>();
	}

	/**
	 * Resolve a path relative to the repository root (e.g. "assets/fonts/Inter/Inter_18pt-Regular.ttf")
	 * whether the executable is launched from the repo root or from build/examples/bin/<name>/.
	 */
	inline std::string assetPath(std::string_view rel)
	{
		namespace fs = std::filesystem;
		const fs::path relPath(rel);
		if (fs::exists(relPath))
			return relPath.string();

		fs::path probe = fs::current_path();
		for (int depth = 0; depth < 6; ++depth)
		{
			fs::path candidate = probe / relPath;
			if (fs::exists(candidate))
				return candidate.string();
			if (!probe.has_parent_path() || probe.parent_path() == probe)
				break;
			probe = probe.parent_path();
		}
		return std::string(rel);
	}

	/** Load Inter (Regular, SemiBold, Bold) via the unified UIContext asset API. */
	inline void loadDefaultFonts(ZenitUI::UIContext &ctx)
	{
		auto regular = ctx.loadFont("inter", assetPath("assets/fonts/Inter/Inter_18pt-Regular.ttf"));
		ctx.loadFont("inter-semibold", assetPath("assets/fonts/Inter/Inter_18pt-SemiBold.ttf"));
		ctx.loadFont("inter-bold", assetPath("assets/fonts/Inter/Inter_18pt-Bold.ttf"));
		if (regular.valid())
			ctx.setDefaultFont(regular);
	}

	/**
	 * Load Arabic, Hebrew, and (when present on the host OS) CJK fallback fonts.
	 * Returns true if a system CJK font was found and loaded under the logical name "cjk".
	 */
	inline bool loadI18nFonts(ZenitUI::UIContext &ctx)
	{
		loadDefaultFonts(ctx);
		ctx.loadFont("arabic", assetPath("assets/fonts/NotoSansArabic/NotoSansArabic-Regular.ttf"));
		ctx.loadFont("arabic-bold", assetPath("assets/fonts/NotoSansArabic/NotoSansArabic-Bold.ttf"));
		ctx.loadFont("hebrew", assetPath("assets/fonts/NotoSansHebrew/NotoSansHebrew-Regular.ttf"));
		ctx.loadFont("hebrew-bold", assetPath("assets/fonts/NotoSansHebrew/NotoSansHebrew-Bold.ttf"));

		namespace fs = std::filesystem;
		auto tryLoadFirst = [&](std::string_view logicalName,
								std::initializer_list<const char *> candidates) -> bool
		{
			for (const char *path : candidates)
			{
				if (fs::exists(path) && ctx.loadFont(logicalName, path).id != 0)
					return true;
			}
			return false;
		};

		bool anyCjk = false;
#if defined(_WIN32)
		anyCjk |= tryLoadFirst("cjk-jp", {"C:/Windows/Fonts/YuGothM.ttc", "C:/Windows/Fonts/meiryo.ttc"});
		anyCjk |= tryLoadFirst("cjk-sc", {"C:/Windows/Fonts/msyh.ttc", "C:/Windows/Fonts/simhei.ttf"});
		anyCjk |= tryLoadFirst("cjk-kr", {"C:/Windows/Fonts/malgun.ttf"});
#elif defined(__APPLE__)
		anyCjk |= tryLoadFirst("cjk-jp", {"/System/Library/Fonts/ヒラギノ角ゴシック W3.ttc", "/System/Library/Fonts/Hiragino Sans GB.ttc"});
		anyCjk |= tryLoadFirst("cjk-sc", {"/System/Library/Fonts/PingFang.ttc", "/System/Library/Fonts/STHeiti Light.ttc"});
		anyCjk |= tryLoadFirst("cjk-kr", {"/System/Library/Fonts/AppleSDGothicNeo.ttc"});
#else
		anyCjk |= tryLoadFirst("cjk-jp", {"/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc",
										  "/usr/share/fonts/noto-cjk/NotoSansCJK-Regular.ttc",
										  "/usr/share/fonts/truetype/noto/NotoSansCJK-Regular.ttc",
										  "/usr/share/fonts/truetype/droid/DroidSansFallbackFull.ttf"});
		anyCjk |= tryLoadFirst("cjk-sc", {"/usr/share/fonts/truetype/wqy/wqy-zenhei.ttc",
										  "/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc"});
		anyCjk |= tryLoadFirst("cjk-kr", {"/usr/share/fonts/truetype/nanum/NanumGothic.ttf",
										  "/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc"});
#endif
		return anyCjk;
	}

	/**
	 * Run a frame loop across both desktop (blocking while-loop) and WebAssembly
	 * (Emscripten requestAnimationFrame via emscripten_set_main_loop_arg).
	 * `step()` returns false when the application should exit.
	 */
	inline void runLoop(std::function<bool()> step, std::function<void()> onExit = nullptr)
	{
#if defined(__EMSCRIPTEN__)
		struct LoopState
		{
			std::function<bool()> step;
			std::function<void()> onExit;
		};
		auto *state = new LoopState{std::move(step), std::move(onExit)};
		emscripten_set_main_loop_arg(
			[](void *arg)
			{
				auto *st = static_cast<LoopState *>(arg);
				if (!st->step())
				{
					emscripten_cancel_main_loop();
					if (st->onExit)
						st->onExit();
					delete st;
				}
			},
			state, 0, true);
#else
		while (step())
		{
		}
		if (onExit)
			onExit();
#endif
	}

	/**
	 * Standard host runner used by all ZenitUI 1.0 examples.
	 * `setup(ctx, backend)` loads styles/assets and returns the root Layout to mount.
	 * Optional `onTick(ctx, dt)` runs once per frame right before `ctx.runFrame(dt)`.
	 */
	inline int runApp(const ZenitUI::WindowConfig &config,
					  std::function<std::shared_ptr<ZenitUI::Layout>(ZenitUI::UIContext &, ZenitUI::IBackend &)> setup,
					  std::function<void(ZenitUI::UIContext &, float)> onTick = nullptr,
					  ZenitUI::Color clearColor = ZenitUI::Color{14, 15, 20, 255})
	{
		auto backend = createBackend();
		ZenitUI::UIContext ctx;
		if (!backend->initAndBind(config, ctx))
			return 1;

		auto root = setup(ctx, *backend);
		if (!root)
		{
			backend->shutdown();
			return 1;
		}
		ctx.mount(root);

		runLoop(
			[&]() -> bool
			{
				if (!backend->pollFrame())
					return false;
				const float dt = backend->deltaTime();
				if (onTick)
					onTick(ctx, dt);
				ctx.runFrame(dt);

				backend->beginDraw(clearColor);
				ctx.renderFrame();
				backend->endDraw();
				return true;
			},
			[&]()
			{
				ctx.unmount();
				backend->shutdown();
			});
		return 0;
	}
} // namespace ZenitExample