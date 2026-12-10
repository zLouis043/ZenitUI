#pragma once

#include "UIContext.hpp"

#include <string>
#include <string_view>

namespace ZenitUI::Test
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \class MockPlatform
	 * \ingroup grp_backends
	 * \brief Programmable `IPlatform` for injecting deterministic pointer,
	 *        keyboard, IME, viewport, and clipboard state in tests.
	 */
	class MockPlatform final : public IPlatform
	{
	public:
		Vec2 viewport{800.0f, 600.0f};
		double currentTime{0.0};
		ModifierState mods{};
		PointerState nextPointer{};
		InputEvents nextEvents{};
		EdgeInsets safe{};
		std::string clipboardData;
		CursorShape currentCursor{CursorShape::Default};
		int setCursorCount{0};
		Rect textInputRect{0.0f, 0.0f, 0.0f, 0.0f};
		float textInputCursorOffset{0.0f};
		int setTextInputRectCount{0};

		void reset();

		/// \name IPlatform Overrides
		/// @{
		Vec2 viewportSize() override;
		double time() override;
		float dpiScale() override;
		EdgeInsets safeArea() override;
		ModifierState modifiers() override;
		void setCursor(CursorShape cursor) override;
		PointerState pointer() override;
		InputEvents pollInputEvents() override;
		void setClipboardText(const std::string &text) override;
		std::string getClipboardText() override;
		void setTextInputRect(Rect r, float cursorXOffset = 0.0f) override;
		/// @}

		/// \name Test Input Injection Helpers
		/// @{
		void setComposition(std::string text, int cursor = -1, int selectionLen = 0);
		void commitComposition(std::string_view utf8);
		void cancelComposition();

		void moveMouse(Vec2 pos);
		void pressLeft(Vec2 pos);
		void holdLeft(Vec2 pos);
		void releaseLeft(Vec2 pos);
		void pressRight(Vec2 pos);
		void releaseRight(Vec2 pos);
		void pressMiddle(Vec2 pos);
		void holdMiddle(Vec2 pos);
		void releaseMiddle(Vec2 pos);
		void scrollWheel(float delta);
		void pressKey(int key);
		void holdKey(int key);
		void typeChar(int codepoint);
		/// @}

	private:
		void setButton(MouseButton btn, Vec2 pos, bool down, bool pressed, bool released);
	};

	/** @} */
} // namespace ZenitUI::Test