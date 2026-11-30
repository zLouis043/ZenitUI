#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOGDI
#define NOGDI
#endif
#ifndef NOUSER
#define NOUSER
#endif
#endif

#include "RaylibPlatform.hpp"

#include <raylib.h>

namespace ZenitUI
{
	namespace
	{
		ButtonState sampleMouseButton(int rlButton)
		{
			return {
				IsMouseButtonDown(rlButton),
				IsMouseButtonPressed(rlButton),
				IsMouseButtonReleased(rlButton)};
		}
	} // namespace

	Vec2 RaylibPlatform::viewportSize()
	{
		const float s = dpiScale();
		return {static_cast<float>(GetScreenWidth()) / s,
				static_cast<float>(GetScreenHeight()) / s};
	}

	double RaylibPlatform::time()
	{
		return GetTime();
	}

	float RaylibPlatform::dpiScale()
	{
		return 1.0f;
	}

	EdgeInsets RaylibPlatform::safeArea()
	{
		return {};
	}

	PointerState RaylibPlatform::pointer()
	{
		const auto mp = GetMousePosition();
		const float s = dpiScale();

		PointerState state;
		state.pos = {mp.x / s, mp.y / s};
		state.wheelY = GetMouseWheelMove();
		state[MouseButton::Left] = sampleMouseButton(MOUSE_BUTTON_LEFT);
		state[MouseButton::Right] = sampleMouseButton(MOUSE_BUTTON_RIGHT);
		state[MouseButton::Middle] = sampleMouseButton(MOUSE_BUTTON_MIDDLE);
		return state;
	}

	ModifierState RaylibPlatform::modifiers()
	{
		ModifierState m;
		m.shift = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);
		m.ctrl = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
		m.alt = IsKeyDown(KEY_LEFT_ALT) || IsKeyDown(KEY_RIGHT_ALT);
		m.super = IsKeyDown(KEY_LEFT_SUPER) || IsKeyDown(KEY_RIGHT_SUPER);
		return m;
	}

	InputEvents RaylibPlatform::pollInputEvents()
	{
		struct KeyBinding
		{
			int rlKey;
			int zenitKey;
		};
		static constexpr KeyBinding kKeyMap[] = {
			{KEY_BACKSPACE, Key::Backspace},
			{KEY_DELETE, Key::Delete},
			{KEY_ENTER, Key::Enter},
			{KEY_ESCAPE, Key::Escape},
			{KEY_LEFT, Key::Left},
			{KEY_RIGHT, Key::Right},
			{KEY_UP, Key::Up},
			{KEY_DOWN, Key::Down},
			{KEY_HOME, Key::Home},
			{KEY_END, Key::End},
			{KEY_TAB, Key::Tab},
			{KEY_SPACE, Key::Space},
			{KEY_A, Key::A},
			{KEY_C, Key::C},
			{KEY_V, Key::V},
			{KEY_X, Key::X},
			{KEY_Y, Key::Y},
			{KEY_Z, Key::Z},
		};

		InputEvents ev;

		for (int ch = GetCharPressed(); ch > 0; ch = GetCharPressed())
			ev.chars.push_back(ch);

		for (int key = GetKeyPressed(); key > 0; key = GetKeyPressed())
		{
			for (const auto &entry : kKeyMap)
			{
				if (entry.rlKey == key)
				{
					ev.keys.push_back(entry.zenitKey);
					break;
				}
			}
		}

		for (const auto &entry : kKeyMap)
		{
			if (IsKeyDown(entry.rlKey))
				ev.held.push_back(entry.zenitKey);
		}

		return ev;
	}

	void RaylibPlatform::setClipboardText(const std::string &text)
	{
		SetClipboardText(text.c_str());
	}

	std::string RaylibPlatform::getClipboardText()
	{
		const char *text = GetClipboardText();
		return text ? std::string(text) : std::string{};
	}

	void RaylibPlatform::setCursor(CursorShape cursor)
	{
		if (!IsWindowReady())
			return;

		int rlCursor = MOUSE_CURSOR_DEFAULT;
		switch (cursor)
		{
		case CursorShape::Auto:
		case CursorShape::Default:
			rlCursor = MOUSE_CURSOR_DEFAULT;
			break;
		case CursorShape::Pointer:
		case CursorShape::Grab:
			rlCursor = MOUSE_CURSOR_POINTING_HAND;
			break;
		case CursorShape::Text:
			rlCursor = MOUSE_CURSOR_IBEAM;
			break;
		case CursorShape::Move:
		case CursorShape::Grabbing:
			rlCursor = MOUSE_CURSOR_RESIZE_ALL;
			break;
		case CursorShape::ResizeEW:
			rlCursor = MOUSE_CURSOR_RESIZE_EW;
			break;
		case CursorShape::ResizeNS:
			rlCursor = MOUSE_CURSOR_RESIZE_NS;
			break;
		case CursorShape::ResizeNESW:
			rlCursor = MOUSE_CURSOR_RESIZE_NESW;
			break;
		case CursorShape::ResizeNWSE:
			rlCursor = MOUSE_CURSOR_RESIZE_NWSE;
			break;
		case CursorShape::NotAllowed:
			rlCursor = MOUSE_CURSOR_NOT_ALLOWED;
			break;
		case CursorShape::Crosshair:
			rlCursor = MOUSE_CURSOR_CROSSHAIR;
			break;
		case CursorShape::Wait:
			rlCursor = MOUSE_CURSOR_DEFAULT;
			break;
		}
		SetMouseCursor(rlCursor);
	}
} // namespace ZenitUI