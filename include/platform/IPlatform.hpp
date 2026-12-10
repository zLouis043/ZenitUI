#pragma once

#include "../CoreTypes.hpp"
#include "../UIEnums.hpp"

#include <string>

namespace ZenitUI
{
	/** \addtogroup grp_core
	 *  @{
	 */

	class IPlatform
	{
	public:
		virtual ~IPlatform() = default;

		virtual Vec2 viewportSize() = 0;
		virtual PointerState pointer() = 0;
		virtual double time() = 0;
		virtual ModifierState modifiers() = 0;
		virtual InputEvents pollInputEvents() = 0;
		virtual float dpiScale() = 0;
		virtual EdgeInsets safeArea() = 0;
		virtual void setClipboardText(const std::string &text) = 0;
		virtual std::string getClipboardText() = 0;
		virtual void setCursor(CursorShape /*cursor*/) {}
		virtual void setTextInputRect(Rect /*inputRect*/, float /*cursorXOffset*/ = 0.0f) {}
	};

	/** @} */
} // namespace ZenitUI