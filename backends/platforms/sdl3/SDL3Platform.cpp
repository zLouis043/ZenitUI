#include "SDL3Platform.hpp"
#include "InputAccumulator.hpp"

#include <SDL3/SDL.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

namespace ZenitUI
{
	namespace
	{
		struct ScancodeBinding
		{
			SDL_Scancode sdl;
			int zenit;
		};

		constexpr ScancodeBinding kScancodeMap[] = {
			{SDL_SCANCODE_BACKSPACE, Key::Backspace},
			{SDL_SCANCODE_DELETE, Key::Delete},
			{SDL_SCANCODE_RETURN, Key::Enter},
			{SDL_SCANCODE_KP_ENTER, Key::Enter},
			{SDL_SCANCODE_ESCAPE, Key::Escape},
			{SDL_SCANCODE_LEFT, Key::Left},
			{SDL_SCANCODE_RIGHT, Key::Right},
			{SDL_SCANCODE_UP, Key::Up},
			{SDL_SCANCODE_DOWN, Key::Down},
			{SDL_SCANCODE_HOME, Key::Home},
			{SDL_SCANCODE_END, Key::End},
			{SDL_SCANCODE_TAB, Key::Tab},
			{SDL_SCANCODE_SPACE, Key::Space},
			{SDL_SCANCODE_A, Key::A},
			{SDL_SCANCODE_C, Key::C},
			{SDL_SCANCODE_V, Key::V},
			{SDL_SCANCODE_X, Key::X},
			{SDL_SCANCODE_Y, Key::Y},
			{SDL_SCANCODE_Z, Key::Z},
		};

		int mapScancode(SDL_Scancode sc)
		{
			for (const auto &entry : kScancodeMap)
			{
				if (entry.sdl == sc)
					return entry.zenit;
			}
			return 0;
		}

		int mapMouseButtonIndex(Uint8 sdlButton)
		{
			switch (sdlButton)
			{
			case SDL_BUTTON_LEFT:
				return static_cast<int>(MouseButton::Left);
			case SDL_BUTTON_RIGHT:
				return static_cast<int>(MouseButton::Right);
			case SDL_BUTTON_MIDDLE:
				return static_cast<int>(MouseButton::Middle);
			default:
				return -1;
			}
		}
	} // namespace

	struct SDL3Platform::Impl
	{
		SDL_Window *window{nullptr};
		InputAccumulator input;
		bool watchInstalled{false};
		std::array<SDL_Cursor *, SDL_SYSTEM_CURSOR_COUNT> cursors{};

		static bool SDLCALL onSdlEvent(void *userdata, SDL_Event *ev)
		{
			auto *self = static_cast<Impl *>(userdata);
			if (!self || !ev)
				return true;

			switch (ev->type)
			{
			case SDL_EVENT_MOUSE_BUTTON_DOWN:
			case SDL_EVENT_MOUSE_BUTTON_UP:
			{
				const int idx = mapMouseButtonIndex(ev->button.button);
				if (idx >= 0)
					self->input.pushMouseButton(static_cast<MouseButton>(idx),
												ev->type == SDL_EVENT_MOUSE_BUTTON_DOWN);
				break;
			}
			case SDL_EVENT_MOUSE_WHEEL:
				self->input.pushMouseWheel(ev->wheel.y);
				break;
			case SDL_EVENT_KEY_DOWN:
				if (!ev->key.repeat)
					self->input.pushKey(mapScancode(ev->key.scancode), true);
#if defined(EMSCRIPTEN)
				// SDL3 Emscripten marks any ctrlKey keydown as a nav key (preventDefault),
				// suppressing keypress -> SDL_EVENT_TEXT_INPUT for Windows AltGr (Ctrl+Alt).
				if ((ev->key.mod & SDL_KMOD_CTRL) && (ev->key.mod & SDL_KMOD_ALT) &&
					(ev->key.key & SDLK_SCANCODE_MASK) == 0)
				{
					const uint32_t cp = static_cast<uint32_t>(ev->key.key);
					if (Utf8::isPrintable(cp))
						self->input.pushTextUtf8(Utf8::encode(cp));
				}
#endif
				break;
			case SDL_EVENT_KEY_UP:
				self->input.pushKey(mapScancode(ev->key.scancode), false);
				break;
			case SDL_EVENT_TEXT_INPUT:
				if (ev->text.text)
					self->input.pushTextUtf8(ev->text.text);
				break;
			case SDL_EVENT_TEXT_EDITING:
				self->input.pushComposition(
					ev->edit.text ? ev->edit.text : "",
					ev->edit.start,
					ev->edit.length);
				break;
			default:
				break;
			}
			return true;
		}
	};

	SDL3Platform::SDL3Platform(SDL_Window *window) : impl_(std::make_unique<Impl>())
	{
		impl_->window = window;
		impl_->watchInstalled = SDL_AddEventWatch(&Impl::onSdlEvent, impl_.get());
		if (window)
			SDL_StartTextInput(window);
	}

	SDL3Platform::~SDL3Platform()
	{
		if (impl_)
		{
			if (SDL_Cursor *def = SDL_GetDefaultCursor())
				SDL_SetCursor(def);
			for (SDL_Cursor *&c : impl_->cursors)
			{
				if (c)
				{
					SDL_DestroyCursor(c);
					c = nullptr;
				}
			}
			if (impl_->window)
				SDL_StopTextInput(impl_->window);
			if (impl_->watchInstalled)
				SDL_RemoveEventWatch(&Impl::onSdlEvent, impl_.get());
		}
	}

	Vec2 SDL3Platform::viewportSize()
	{
		int w = 0, h = 0;
		if (impl_->window)
			SDL_GetWindowSize(impl_->window, &w, &h);
		return {static_cast<float>(w), static_cast<float>(h)};
	}

	double SDL3Platform::time()
	{
		return static_cast<double>(SDL_GetTicksNS()) * 1e-9;
	}

	float SDL3Platform::dpiScale()
	{
		if (!impl_->window)
			return 1.0f;
		const float density = SDL_GetWindowPixelDensity(impl_->window);
		return (density > 0.01f) ? density : 1.0f;
	}

	EdgeInsets SDL3Platform::safeArea()
	{
		return {};
	}

	PointerState SDL3Platform::pointer()
	{
		float mx = 0.0f, my = 0.0f;
		const SDL_MouseButtonFlags mask = SDL_GetMouseState(&mx, &my);

		InputAccumulator::ButtonDownArray liveDown{};
		liveDown[static_cast<size_t>(MouseButton::Left)] = (mask & SDL_BUTTON_LMASK) != 0;
		liveDown[static_cast<size_t>(MouseButton::Right)] = (mask & SDL_BUTTON_RMASK) != 0;
		liveDown[static_cast<size_t>(MouseButton::Middle)] = (mask & SDL_BUTTON_MMASK) != 0;

		return impl_->input.drainPointer({mx, my}, liveDown);
	}

	ModifierState SDL3Platform::modifiers()
	{
		const SDL_Keymod km = SDL_GetModState();
		ModifierState m;
		m.shift = (km & SDL_KMOD_SHIFT) != 0;
		m.ctrl = (km & SDL_KMOD_CTRL) != 0;
		m.alt = (km & SDL_KMOD_ALT) != 0;
		m.super = (km & SDL_KMOD_GUI) != 0;
		return m;
	}

	InputEvents SDL3Platform::pollInputEvents()
	{
		std::vector<int> held;
		int numKeys = 0;
		const bool *kb = SDL_GetKeyboardState(&numKeys);
		if (kb && numKeys > 0)
		{
			for (const auto &entry : kScancodeMap)
			{
				if (entry.sdl < numKeys && kb[entry.sdl])
					held.push_back(entry.zenit);
			}
		}
		return impl_->input.drainEvents(std::move(held));
	}

	void SDL3Platform::setClipboardText(const std::string &text)
	{
		SDL_SetClipboardText(text.c_str());
	}

	std::string SDL3Platform::getClipboardText()
	{
		char *raw = SDL_GetClipboardText();
		if (!raw)
			return {};
		std::string result(raw);
		SDL_free(raw);
		return result;
	}

	void SDL3Platform::setCursor(CursorShape cursor)
	{
		if (!impl_)
			return;

		SDL_SystemCursor sys = SDL_SYSTEM_CURSOR_DEFAULT;
		switch (cursor)
		{
		case CursorShape::Auto:
		case CursorShape::Default:
			sys = SDL_SYSTEM_CURSOR_DEFAULT;
			break;
		case CursorShape::Pointer:
		case CursorShape::Grab:
			sys = SDL_SYSTEM_CURSOR_POINTER;
			break;
		case CursorShape::Text:
			sys = SDL_SYSTEM_CURSOR_TEXT;
			break;
		case CursorShape::Move:
		case CursorShape::Grabbing:
			sys = SDL_SYSTEM_CURSOR_MOVE;
			break;
		case CursorShape::ResizeEW:
			sys = SDL_SYSTEM_CURSOR_EW_RESIZE;
			break;
		case CursorShape::ResizeNS:
			sys = SDL_SYSTEM_CURSOR_NS_RESIZE;
			break;
		case CursorShape::ResizeNESW:
			sys = SDL_SYSTEM_CURSOR_NESW_RESIZE;
			break;
		case CursorShape::ResizeNWSE:
			sys = SDL_SYSTEM_CURSOR_NWSE_RESIZE;
			break;
		case CursorShape::NotAllowed:
			sys = SDL_SYSTEM_CURSOR_NOT_ALLOWED;
			break;
		case CursorShape::Crosshair:
			sys = SDL_SYSTEM_CURSOR_CROSSHAIR;
			break;
		case CursorShape::Wait:
			sys = SDL_SYSTEM_CURSOR_WAIT;
			break;
		}

		const size_t idx = static_cast<size_t>(sys);
		if (idx >= impl_->cursors.size())
			return;
		if (!impl_->cursors[idx])
			impl_->cursors[idx] = SDL_CreateSystemCursor(sys);
		if (impl_->cursors[idx])
			SDL_SetCursor(impl_->cursors[idx]);
	}

	void SDL3Platform::setTextInputRect(Rect inputRect, float cursorXOffset)
	{
		if (!impl_ || !impl_->window)
			return;
		if (inputRect.width <= 0.0f || inputRect.height <= 0.0f)
		{
			SDL_SetTextInputArea(impl_->window, nullptr, 0);
			return;
		}
		SDL_Rect r{};
		r.x = static_cast<int>(std::lround(inputRect.x));
		r.y = static_cast<int>(std::lround(inputRect.y));
		r.w = static_cast<int>(std::lround(inputRect.width));
		r.h = static_cast<int>(std::lround(inputRect.height));
		const int cursor = std::clamp(
			static_cast<int>(std::lround(cursorXOffset)), 0, std::max(0, r.w));
		SDL_SetTextInputArea(impl_->window, &r, cursor);
	}
} // namespace ZenitUI