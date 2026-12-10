#include "GLFWPlatform.hpp"
#include "InputAccumulator.hpp"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <algorithm>
#include <array>
#include <mutex>
#include <unordered_map>
#include <vector>

namespace ZenitUI
{
	namespace
	{
		struct KeyBinding
		{
			int glfw;
			int zenit;
		};

		constexpr KeyBinding kKeyMap[] = {
			{GLFW_KEY_BACKSPACE, Key::Backspace},
			{GLFW_KEY_DELETE, Key::Delete},
			{GLFW_KEY_ENTER, Key::Enter},
			{GLFW_KEY_KP_ENTER, Key::Enter},
			{GLFW_KEY_ESCAPE, Key::Escape},
			{GLFW_KEY_LEFT, Key::Left},
			{GLFW_KEY_RIGHT, Key::Right},
			{GLFW_KEY_UP, Key::Up},
			{GLFW_KEY_DOWN, Key::Down},
			{GLFW_KEY_HOME, Key::Home},
			{GLFW_KEY_END, Key::End},
			{GLFW_KEY_TAB, Key::Tab},
			{GLFW_KEY_SPACE, Key::Space},
			{GLFW_KEY_A, Key::A},
			{GLFW_KEY_C, Key::C},
			{GLFW_KEY_V, Key::V},
			{GLFW_KEY_X, Key::X},
			{GLFW_KEY_Y, Key::Y},
			{GLFW_KEY_Z, Key::Z},
		};

		int mapGlfwKey(int key) noexcept
		{
			for (const auto &entry : kKeyMap)
			{
				if (entry.glfw == key)
					return entry.zenit;
			}
			return 0;
		}

		int mapGlfwMouseButton(int button) noexcept
		{
			switch (button)
			{
			case GLFW_MOUSE_BUTTON_LEFT:
				return static_cast<int>(MouseButton::Left);
			case GLFW_MOUSE_BUTTON_RIGHT:
				return static_cast<int>(MouseButton::Right);
			case GLFW_MOUSE_BUTTON_MIDDLE:
				return static_cast<int>(MouseButton::Middle);
			default:
				return -1;
			}
		}

		void encodeUtf8(unsigned int cp, char out[5]) noexcept
		{
			if (cp < 0x80u)
			{
				out[0] = static_cast<char>(cp);
				out[1] = '\0';
			}
			else if (cp < 0x800u)
			{
				out[0] = static_cast<char>(0xC0u | (cp >> 6));
				out[1] = static_cast<char>(0x80u | (cp & 0x3Fu));
				out[2] = '\0';
			}
			else if (cp < 0x10000u)
			{
				out[0] = static_cast<char>(0xE0u | (cp >> 12));
				out[1] = static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu));
				out[2] = static_cast<char>(0x80u | (cp & 0x3Fu));
				out[3] = '\0';
			}
			else if (cp <= 0x10FFFFu)
			{
				out[0] = static_cast<char>(0xF0u | (cp >> 18));
				out[1] = static_cast<char>(0x80u | ((cp >> 12) & 0x3Fu));
				out[2] = static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu));
				out[3] = static_cast<char>(0x80u | (cp & 0x3Fu));
				out[4] = '\0';
			}
			else
			{
				out[0] = '\0';
			}
		}

		int mapCursorShape(CursorShape cursor) noexcept
		{
			switch (cursor)
			{
			case CursorShape::Auto:
			case CursorShape::Default:
				return 0;
			case CursorShape::Pointer:
			case CursorShape::Grab:
#ifdef GLFW_POINTING_HAND_CURSOR
				return GLFW_POINTING_HAND_CURSOR;
#else
				return GLFW_HAND_CURSOR;
#endif
			case CursorShape::Text:
				return GLFW_IBEAM_CURSOR;
			case CursorShape::Move:
			case CursorShape::Grabbing:
#ifdef GLFW_RESIZE_ALL_CURSOR
				return GLFW_RESIZE_ALL_CURSOR;
#else
				return GLFW_HAND_CURSOR;
#endif
			case CursorShape::ResizeEW:
#ifdef GLFW_RESIZE_EW_CURSOR
				return GLFW_RESIZE_EW_CURSOR;
#else
				return GLFW_HRESIZE_CURSOR;
#endif
			case CursorShape::ResizeNS:
#ifdef GLFW_RESIZE_NS_CURSOR
				return GLFW_RESIZE_NS_CURSOR;
#else
				return GLFW_VRESIZE_CURSOR;
#endif
			case CursorShape::ResizeNESW:
#ifdef GLFW_RESIZE_NESW_CURSOR
				return GLFW_RESIZE_NESW_CURSOR;
#else
				return GLFW_HRESIZE_CURSOR;
#endif
			case CursorShape::ResizeNWSE:
#ifdef GLFW_RESIZE_NWSE_CURSOR
				return GLFW_RESIZE_NWSE_CURSOR;
#else
				return GLFW_HRESIZE_CURSOR;
#endif
			case CursorShape::NotAllowed:
#ifdef GLFW_NOT_ALLOWED_CURSOR
				return GLFW_NOT_ALLOWED_CURSOR;
#else
				return 0;
#endif
			case CursorShape::Crosshair:
				return GLFW_CROSSHAIR_CURSOR;
			case CursorShape::Wait:
				return 0;
			}
			return 0;
		}
	} // namespace

	struct GLFWPlatform::Impl
	{
		static constexpr size_t kCursorCount = static_cast<size_t>(CursorShape::Wait) + 1u;

		GLFWwindow *window{nullptr};
		InputAccumulator input;
		std::array<GLFWcursor *, kCursorCount> cursors{};
		CursorShape activeCursor{CursorShape::Default};

		GLFWkeyfun prevKeyCb{nullptr};
		GLFWcharfun prevCharCb{nullptr};
		GLFWmousebuttonfun prevMouseBtnCb{nullptr};
		GLFWscrollfun prevScrollCb{nullptr};

		static std::mutex &registryMutex()
		{
			static std::mutex mtx;
			return mtx;
		}

		static std::unordered_map<GLFWwindow *, Impl *> &registry()
		{
			static std::unordered_map<GLFWwindow *, Impl *> map;
			return map;
		}

		static Impl *find(GLFWwindow *win)
		{
			std::lock_guard<std::mutex> lock(registryMutex());
			auto it = registry().find(win);
			return (it != registry().end()) ? it->second : nullptr;
		}

		static void onKey(GLFWwindow *win, int key, int scancode, int action, int mods)
		{
			Impl *self = find(win);
			if (self)
			{
				if (action == GLFW_PRESS)
					self->input.pushKey(mapGlfwKey(key), true);
				else if (action == GLFW_RELEASE)
					self->input.pushKey(mapGlfwKey(key), false);

				if (self->prevKeyCb)
					self->prevKeyCb(win, key, scancode, action, mods);
			}
		}

		static void onChar(GLFWwindow *win, unsigned int codepoint)
		{
			Impl *self = find(win);
			if (self)
			{
				char utf8[5]{};
				encodeUtf8(codepoint, utf8);
				if (utf8[0] != '\0')
					self->input.pushTextUtf8(utf8);

				if (self->prevCharCb)
					self->prevCharCb(win, codepoint);
			}
		}

		static void onMouseButton(GLFWwindow *win, int button, int action, int mods)
		{
			Impl *self = find(win);
			if (self)
			{
				const int idx = mapGlfwMouseButton(button);
				if (idx >= 0)
					self->input.pushMouseButton(static_cast<MouseButton>(idx), action == GLFW_PRESS);

				if (self->prevMouseBtnCb)
					self->prevMouseBtnCb(win, button, action, mods);
			}
		}

		static void onScroll(GLFWwindow *win, double xoffset, double yoffset)
		{
			Impl *self = find(win);
			if (self)
			{
				self->input.pushMouseWheel(static_cast<float>(yoffset));
				if (self->prevScrollCb)
					self->prevScrollCb(win, xoffset, yoffset);
			}
		}

		float computeDpiScale() const
		{
			if (!window)
				return 1.0f;

			int winW = 0, winH = 0;
			int fbW = 0, fbH = 0;
			glfwGetWindowSize(window, &winW, &winH);
			glfwGetFramebufferSize(window, &fbW, &fbH);

			float scale = 1.0f;
			if (winW > 0 && fbW > 0)
				scale = static_cast<float>(fbW) / static_cast<float>(winW);

			float xscale = 1.0f, yscale = 1.0f;
			glfwGetWindowContentScale(window, &xscale, &yscale);
			if (xscale > scale)
				scale = xscale;

			return (scale > 0.01f) ? scale : 1.0f;
		}
	};

	GLFWPlatform::GLFWPlatform(GLFWwindow *window) : impl_(std::make_unique<Impl>())
	{
		impl_->window = window;
		if (window)
		{
			{
				std::lock_guard<std::mutex> lock(Impl::registryMutex());
				Impl::registry()[window] = impl_.get();
			}
			impl_->prevKeyCb = glfwSetKeyCallback(window, &Impl::onKey);
			impl_->prevCharCb = glfwSetCharCallback(window, &Impl::onChar);
			impl_->prevMouseBtnCb = glfwSetMouseButtonCallback(window, &Impl::onMouseButton);
			impl_->prevScrollCb = glfwSetScrollCallback(window, &Impl::onScroll);
		}
	}

	GLFWPlatform::~GLFWPlatform()
	{
		if (!impl_)
			return;

		if (impl_->window)
		{
			glfwSetCursor(impl_->window, nullptr);
			glfwSetKeyCallback(impl_->window, impl_->prevKeyCb);
			glfwSetCharCallback(impl_->window, impl_->prevCharCb);
			glfwSetMouseButtonCallback(impl_->window, impl_->prevMouseBtnCb);
			glfwSetScrollCallback(impl_->window, impl_->prevScrollCb);

			std::lock_guard<std::mutex> lock(Impl::registryMutex());
			auto it = Impl::registry().find(impl_->window);
			if (it != Impl::registry().end() && it->second == impl_.get())
				Impl::registry().erase(it);
		}

		for (GLFWcursor *&c : impl_->cursors)
		{
			if (c)
			{
				glfwDestroyCursor(c);
				c = nullptr;
			}
		}
	}

	Vec2 GLFWPlatform::viewportSize()
	{
		if (!impl_ || !impl_->window)
			return {0.0f, 0.0f};

		int fbW = 0, fbH = 0;
		glfwGetFramebufferSize(impl_->window, &fbW, &fbH);
		const float dpi = impl_->computeDpiScale();
		return {
			static_cast<float>(fbW) / dpi,
			static_cast<float>(fbH) / dpi};
	}

	double GLFWPlatform::time()
	{
		return glfwGetTime();
	}

	float GLFWPlatform::dpiScale()
	{
		return impl_ ? impl_->computeDpiScale() : 1.0f;
	}

	EdgeInsets GLFWPlatform::safeArea()
	{
		return {};
	}

	PointerState GLFWPlatform::pointer()
	{
		if (!impl_ || !impl_->window)
			return {};

		double cx = 0.0, cy = 0.0;
		glfwGetCursorPos(impl_->window, &cx, &cy);

		int winW = 0, winH = 0;
		int fbW = 0, fbH = 0;
		glfwGetWindowSize(impl_->window, &winW, &winH);
		glfwGetFramebufferSize(impl_->window, &fbW, &fbH);

		const float dpi = impl_->computeDpiScale();
		const float sx = (winW > 0 && fbW > 0) ? (static_cast<float>(fbW) / static_cast<float>(winW)) / dpi : 1.0f;
		const float sy = (winH > 0 && fbH > 0) ? (static_cast<float>(fbH) / static_cast<float>(winH)) / dpi : 1.0f;

		InputAccumulator::ButtonDownArray liveDown{};
		liveDown[static_cast<size_t>(MouseButton::Left)] =
			glfwGetMouseButton(impl_->window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
		liveDown[static_cast<size_t>(MouseButton::Right)] =
			glfwGetMouseButton(impl_->window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS;
		liveDown[static_cast<size_t>(MouseButton::Middle)] =
			glfwGetMouseButton(impl_->window, GLFW_MOUSE_BUTTON_MIDDLE) == GLFW_PRESS;

		return impl_->input.drainPointer(
			{static_cast<float>(cx) * sx, static_cast<float>(cy) * sy},
			liveDown);
	}

	ModifierState GLFWPlatform::modifiers()
	{
		ModifierState m{};
		if (!impl_ || !impl_->window)
			return m;

		GLFWwindow *w = impl_->window;
		m.shift = glfwGetKey(w, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS ||
				  glfwGetKey(w, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS;
		m.ctrl = glfwGetKey(w, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS ||
				 glfwGetKey(w, GLFW_KEY_RIGHT_CONTROL) == GLFW_PRESS;
		m.alt = glfwGetKey(w, GLFW_KEY_LEFT_ALT) == GLFW_PRESS ||
				glfwGetKey(w, GLFW_KEY_RIGHT_ALT) == GLFW_PRESS;
		m.super = glfwGetKey(w, GLFW_KEY_LEFT_SUPER) == GLFW_PRESS ||
				  glfwGetKey(w, GLFW_KEY_RIGHT_SUPER) == GLFW_PRESS;
		return m;
	}

	InputEvents GLFWPlatform::pollInputEvents()
	{
		std::vector<int> held;
		if (impl_ && impl_->window)
		{
			for (const auto &entry : kKeyMap)
			{
				if (glfwGetKey(impl_->window, entry.glfw) == GLFW_PRESS)
				{
					if (std::find(held.begin(), held.end(), entry.zenit) == held.end())
						held.push_back(entry.zenit);
				}
			}
		}
		return impl_->input.drainEvents(std::move(held));
	}

	void GLFWPlatform::setClipboardText(const std::string &text)
	{
		if (impl_ && impl_->window)
			glfwSetClipboardString(impl_->window, text.c_str());
	}

	std::string GLFWPlatform::getClipboardText()
	{
		if (!impl_ || !impl_->window)
			return {};
		const char *raw = glfwGetClipboardString(impl_->window);
		return raw ? std::string(raw) : std::string{};
	}

	void GLFWPlatform::setCursor(CursorShape cursor)
	{
		if (!impl_ || !impl_->window || impl_->activeCursor == cursor)
			return;
		impl_->activeCursor = cursor;

		const int shape = mapCursorShape(cursor);
		if (shape == 0)
		{
			glfwSetCursor(impl_->window, nullptr);
			return;
		}

		const size_t idx = static_cast<size_t>(cursor);
		if (idx >= impl_->cursors.size())
		{
			glfwSetCursor(impl_->window, nullptr);
			return;
		}

		if (!impl_->cursors[idx])
			impl_->cursors[idx] = glfwCreateStandardCursor(shape);
		glfwSetCursor(impl_->window, impl_->cursors[idx]);
	}
} // namespace ZenitUI