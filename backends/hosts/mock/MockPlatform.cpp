#include "MockPlatform.hpp"
#include "Utf8.hpp"

#include <algorithm>
#include <utility>

namespace ZenitUI::Test
{
	void MockPlatform::reset()
	{
		viewport = {800.0f, 600.0f};
		currentTime = 0.0;
		mods = {};
		nextPointer = {};
		nextEvents = {};
		safe = {};
		currentCursor = CursorShape::Default;
		setCursorCount = 0;
		textInputRect = {0.0f, 0.0f, 0.0f, 0.0f};
		textInputCursorOffset = 0.0f;
		setTextInputRectCount = 0;
	}

	Vec2 MockPlatform::viewportSize() { return viewport; }
	double MockPlatform::time() { return currentTime; }
	float MockPlatform::dpiScale() { return 1.0f; }
	EdgeInsets MockPlatform::safeArea() { return safe; }
	ModifierState MockPlatform::modifiers() { return mods; }

	void MockPlatform::setCursor(CursorShape cursor)
	{
		currentCursor = cursor;
		++setCursorCount;
	}

	PointerState MockPlatform::pointer()
	{
		PointerState polled = nextPointer;
		nextPointer.wheelY = 0.0f;
		for (auto &b : nextPointer.buttons)
		{
			b.pressed = false;
			b.released = false;
		}
		return polled;
	}

	InputEvents MockPlatform::pollInputEvents()
	{
		InputEvents polled = std::move(nextEvents);
		nextEvents = {};
		return polled;
	}

	void MockPlatform::setClipboardText(const std::string &text)
	{
		clipboardData = text;
	}

	std::string MockPlatform::getClipboardText()
	{
		return clipboardData;
	}

	void MockPlatform::setTextInputRect(Rect r, float cursorXOffset)
	{
		textInputRect = r;
		textInputCursorOffset = cursorXOffset;
		++setTextInputRectCount;
	}

	void MockPlatform::setComposition(std::string text, int cursor, int selectionLen)
	{
		nextEvents.hasCompositionUpdate = true;
		nextEvents.compositionText = std::move(text);
		nextEvents.compositionCursor = cursor;
		nextEvents.compositionSelectionLen = std::max(0, selectionLen);
	}

	void MockPlatform::commitComposition(std::string_view utf8)
	{
		nextEvents.hasCompositionUpdate = true;
		nextEvents.compositionText.clear();
		nextEvents.compositionCursor = 0;
		nextEvents.compositionSelectionLen = 0;
		nextEvents.compositionCommitted = true;
		size_t pos = 0;
		while (pos < utf8.size())
		{
			const uint32_t cp = Utf8::next(utf8, pos);
			if (cp > 0)
				nextEvents.chars.push_back(static_cast<int>(cp));
		}
	}

	void MockPlatform::cancelComposition()
	{
		nextEvents.hasCompositionUpdate = true;
		nextEvents.compositionText.clear();
		nextEvents.compositionCursor = 0;
		nextEvents.compositionSelectionLen = 0;
	}

	void MockPlatform::moveMouse(Vec2 pos)
	{
		nextPointer.pos = pos;
		for (auto &b : nextPointer.buttons)
			b = {};
	}

	void MockPlatform::pressLeft(Vec2 pos) { setButton(MouseButton::Left, pos, true, true, false); }
	void MockPlatform::holdLeft(Vec2 pos) { setButton(MouseButton::Left, pos, true, false, false); }
	void MockPlatform::releaseLeft(Vec2 pos) { setButton(MouseButton::Left, pos, false, false, true); }

	void MockPlatform::pressRight(Vec2 pos) { setButton(MouseButton::Right, pos, true, true, false); }
	void MockPlatform::releaseRight(Vec2 pos) { setButton(MouseButton::Right, pos, false, false, true); }

	void MockPlatform::pressMiddle(Vec2 pos) { setButton(MouseButton::Middle, pos, true, true, false); }
	void MockPlatform::holdMiddle(Vec2 pos) { setButton(MouseButton::Middle, pos, true, false, false); }
	void MockPlatform::releaseMiddle(Vec2 pos) { setButton(MouseButton::Middle, pos, false, false, true); }

	void MockPlatform::scrollWheel(float delta) { nextPointer.wheelY = delta; }
	void MockPlatform::pressKey(int key) { nextEvents.keys.push_back(key); }
	void MockPlatform::holdKey(int key) { nextEvents.held.push_back(key); }
	void MockPlatform::typeChar(int codepoint) { nextEvents.chars.push_back(codepoint); }

	void MockPlatform::setButton(MouseButton btn, Vec2 pos, bool down, bool pressed, bool released)
	{
		nextPointer.pos = pos;
		nextPointer[btn] = {down, pressed, released};
	}
} // namespace ZenitUI::Test