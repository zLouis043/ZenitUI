#pragma once

// @backend_name     SDL3 Platform
// @backend_target   ZenitUI::PlatformSDL3
// @backend_role     Windowing, input, HiDPI, clipboard, native cursors, and IME via SDL3
// @backend_features HiDPI, OS Cursors, Clipboard, IME
// @backend_classes  ZenitUI::SDL3Platform

#include "platform/IPlatform.hpp"

#include <memory>
#include <string>

struct SDL_Window;

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \class SDL3Platform
	 * \ingroup grp_backends
	 * \brief Reference `IPlatform` backed by SDL3 window, input, IME, and clipboard APIs.
	 */
	class SDL3Platform final : public IPlatform
	{
	public:
		explicit SDL3Platform(SDL_Window *window);
		~SDL3Platform() override;

		SDL3Platform(const SDL3Platform &) = delete;
		SDL3Platform &operator=(const SDL3Platform &) = delete;

		Vec2 viewportSize() override;
		PointerState pointer() override;
		double time() override;
		ModifierState modifiers() override;
		InputEvents pollInputEvents() override;
		float dpiScale() override;
		EdgeInsets safeArea() override;
		void setClipboardText(const std::string &text) override;
		std::string getClipboardText() override;
		void setCursor(CursorShape cursor) override;
		void setTextInputRect(Rect inputRect, float cursorXOffset = 0.0f) override;

	private:
		struct Impl;
		std::unique_ptr<Impl> impl_;
	};

	/** @} */
} // namespace ZenitUI