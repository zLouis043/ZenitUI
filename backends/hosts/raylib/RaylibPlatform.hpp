#pragma once

#include "UIContext.hpp"

#include <string>

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \class RaylibPlatform
	 * \ingroup grp_backends
	 * \brief Reference `IPlatform` backed by Raylib window, input, and clipboard APIs.
	 */
	class RaylibPlatform final : public IPlatform
	{
	public:
		RaylibPlatform() = default;
		~RaylibPlatform() override = default;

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
	};

	/** @} */
} // namespace ZenitUI