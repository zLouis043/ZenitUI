#import <Cocoa/Cocoa.h>
#import <QuartzCore/CAMetalLayer.h>

#define GLFW_EXPOSE_NATIVE_COCOA
#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>

namespace ZenitUI::WebGPUDetail
{
	void *glfwCreateMetalLayer(GLFWwindow *window)
	{
		if (!window)
			return nullptr;
		@autoreleasepool
		{
			NSWindow *nsWin = (NSWindow *)glfwGetCocoaWindow(window);
			if (!nsWin || !nsWin.contentView)
				return nullptr;
			CAMetalLayer *layer = [CAMetalLayer layer];
			layer.contentsScale = nsWin.backingScaleFactor;
			NSView *contentView = nsWin.contentView;
			contentView.wantsLayer = YES;
			contentView.layer = layer;
			return (__bridge_retained void *)layer;
		}
	}

	void glfwDestroyMetalLayer(GLFWwindow *window, void *layerPtr)
	{
		if (!layerPtr)
			return;
		@autoreleasepool
		{
			CAMetalLayer *layer = (__bridge_transfer CAMetalLayer *)layerPtr;
			if (window)
			{
				NSWindow *nsWin = (NSWindow *)glfwGetCocoaWindow(window);
				if (nsWin && nsWin.contentView && nsWin.contentView.layer == layer)
					nsWin.contentView.layer = nil;
			}
			layer = nil;
		}
	}
} // namespace ZenitUI::WebGPUDetail