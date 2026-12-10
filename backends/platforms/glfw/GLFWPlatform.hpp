#pragma once

// @backend_name     GLFW Platform
// @backend_target   ZenitUI::PlatformGLFW
// @backend_role     Windowing, input, HiDPI, clipboard, and native cursors via GLFW
// @backend_features HiDPI, OS Cursors, Clipboard
// @backend_classes  ZenitUI::GLFWPlatform

#include "platform/IPlatform.hpp"

#include <memory>
#include <string>

struct GLFWwindow;

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \class GLFWPlatform
	 * \ingroup grp_backends
	 * \brief Reference `IPlatform` backed by GLFW window, input, cursor, and clipboard APIs.
	 *
	 * Chains existing GLFW input callbacks without overwriting `glfwSetWindowUserPointer`,
	 * allowing safe embedding inside host applications and game engines.
	 */
	class GLFWPlatform final : public IPlatform
	{
	public:
		explicit GLFWPlatform(GLFWwindow *window);
		~GLFWPlatform() override;

		GLFWPlatform(const GLFWPlatform &) = delete;
		GLFWPlatform &operator=(const GLFWPlatform &) = delete;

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

	private:
		struct Impl;
		std::unique_ptr<Impl> impl_;
	};

	/** @} */
} // namespace ZenitUI