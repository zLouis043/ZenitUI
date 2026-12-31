#pragma once

/**
 * \file UIContext.hpp
 * \brief Per-application state: renderer, platform, pointer, focus, portals.
 *
 * `UIContext` aggregates every piece
 * of mutable per-frame state the framework needs but does not want to thread
 * through every call. It is the boundary between the platform layer (window,
 * input, clock) and the framework (layout, style, render).
 *
 * Two subsystem layers live here:
 *
 *  - `Renderer` — concrete command-list renderer driving any `IGpuBackend`.
 *    The framework never talks to a specific graphics API directly.
 *
 *  - `IPlatform` / `IAssetProvider` — abstract input and asset backends.
 *
 * `UIContext` itself holds:
 *
 *  - The current frame's pointer / modifier / input snapshot.
 *  - Focus and pointer-capture ownership.
 *  - Hit-test and click-routing state.
 *  - The per-frame portal registry.
 *  - One-shot "was consumed" flags for buttons and the wheel.
 */

#include "Common.hpp"
#include "CoreTypes.hpp"
#include "Geometry2D.hpp"
#include "FilterRegistry.hpp"
#include "Theme.hpp"
#include "text/TextEngine.hpp"
#include "UIEnums.hpp"

#include "platform/IPlatform.hpp"
#include "assets/IAssetProvider.hpp"
#include "render/Renderer.hpp"
#include "render/TargetPool.hpp"
#include "render/SvgCache.hpp"

#include <span>
#include <any>

namespace ZenitUI
{
	/** \addtogroup grp_core
	 *  @{
	 */

	class Layout;

	namespace ZMarkup
	{
		class Registry;
	}

	/**
	 * \struct DragPayload
	 * \brief Opaque user payload carried during an active drag-and-drop operation.
	 */
	struct DragPayload
	{
		std::any data;
		std::string typeTag; ///< User-defined discriminator (e.g. "list-item", "card", "file").
	};

	/**
	 * \struct ActiveDrag
	 * \brief Per-context state tracking a pending or active drag operation.
	 */
	struct ActiveDrag
	{
		std::weak_ptr<Layout> source;
		std::weak_ptr<Layout> ghost;
		DragPayload payload;
		Vec2 startPos{0.0f, 0.0f};
		Vec2 currentPos{0.0f, 0.0f};
		Vec2 grabOffset{0.0f, 0.0f};
		Layout *hoverTarget{nullptr};
		bool pending{false};
		bool active{false};
	};

	/**
	 * \struct UIContext
	 * \brief Per-instance UI context: backends, theme, text engine, frame state, and routing.
	 */
	struct UIContext
	{

		UIContext() = default;
		~UIContext();

		UIContext(const UIContext &) = delete;
		UIContext &operator=(const UIContext &) = delete;
		UIContext(UIContext &&) = delete;
		UIContext &operator=(UIContext &&) = delete;

		// ---- Backends ----
		Renderer *renderer{nullptr};
		IPlatform *platform{nullptr};
		IAssetProvider *assets{nullptr};

		/**
		 * \brief Attach renderer, platform, and asset backends to this context.
		 * \param r         Concrete `Renderer` instance (non-owning).
		 * \param p         Platform backend (non-owning).
		 * \param a         Asset provider backend (non-owning).
		 * \param ownerSlot Optional pointer to an `IBackend::boundCtx_` slot kept in sync on detach.
		 */
		void attachBackend(Renderer *r, IPlatform *p, IAssetProvider *a,
						   UIContext **ownerSlot = nullptr)
		{
			detachBackend();
			renderer = r;
			platform = p;
			assets = a;
			backendOwnerSlot_ = ownerSlot;
			activeCursor = CursorShape::Default;
			cursorInitialized_ = false;
			resetImeRectState();
			if (backendOwnerSlot_)
				*backendOwnerSlot_ = this;
		}

		/**
		 * \brief Flush pooled render targets while the renderer is still valid and clear backend pointers.
		 */
		void detachBackend()
		{
			if (renderer)
			{
				textEngine.clearAtlas(*renderer);
				targetPool.clear(*renderer, &renderStats);
				svgCache.clear(*renderer);
			}
			renderer = nullptr;
			platform = nullptr;
			assets = nullptr;
			activeCursor = CursorShape::Default;
			cursorInitialized_ = false;
			resetImeRectState();
			if (backendOwnerSlot_)
			{
				*backendOwnerSlot_ = nullptr;
				backendOwnerSlot_ = nullptr;
			}
		}

		// ---- Unified Asset Management (Fonts, Textures, Shaders) ----

		/** \brief Load a TTF/OTF font from disk under logical \p name. */
		FontHandle loadFont(std::string_view name, std::string_view path)
		{
			return textEngine.loadFont(name, path);
		}

		/** \brief Load a TTF/OTF font from memory under logical \p name (copies bytes). */
		FontHandle loadFontFromMemory(std::string_view name, const void *data, size_t size)
		{
			return textEngine.loadFontFromMemory(name, data, size);
		}

		/** \brief Unload a font by logical \p name. */
		void unloadFont(std::string_view name)
		{
			textEngine.unloadFont(name);
		}

		/** \brief Look up a loaded font by logical \p name (`{0}` if not found). */
		FontHandle getFont(std::string_view name) const
		{
			return textEngine.getFont(name);
		}

		/** \brief Set the fallback font used when a node specifies no font or an unknown font name. */
		void setDefaultFont(FontHandle h)
		{
			textEngine.setDefaultFont(h);
		}

		/** \brief Return the current default font handle (`{0}` if none). */
		FontHandle defaultFont() const
		{
			return textEngine.defaultFont();
		}

		/** \brief Load a 2D texture from disk under logical \p name. */
		TextureHandle loadTexture(std::string_view name, std::string_view path)
		{
			return assets ? assets->loadTexture(name, path) : TextureHandle{};
		}

		/** \brief Load a 2D texture from encoded image bytes (PNG/JPG/BMP/...) under logical \p name. */
		TextureHandle loadTextureFromMemory(std::string_view name, const void *data, size_t size)
		{
			return assets ? assets->loadTextureFromMemory(name, data, size) : TextureHandle{};
		}

		/** \brief Unload a 2D texture by logical \p name. */
		void unloadTexture(std::string_view name)
		{
			if (assets)
				assets->unloadTexture(name);
		}

		/** \brief Look up a loaded 2D texture by logical \p name (`{0}` if not found). */
		TextureHandle getTexture(std::string_view name) const
		{
			return assets ? assets->getTexture(name) : TextureHandle{};
		}

		/** \brief Load an SVG document from disk under logical \p name. */
		SvgHandle loadSvg(std::string_view name, std::string_view path)
		{
			return assets ? assets->loadSvg(name, path) : SvgHandle{};
		}

		/** \brief Load an SVG document from UTF-8 XML bytes in memory under logical \p name. */
		SvgHandle loadSvgFromMemory(std::string_view name, const void *data, size_t size)
		{
			return assets ? assets->loadSvgFromMemory(name, data, size) : SvgHandle{};
		}

		/** \brief Unload a loaded SVG document by logical \p name and evict its cached rasterizations. */
		void unloadSvg(std::string_view name)
		{
			if (!assets)
				return;
			const SvgHandle h = assets->getSvg(name);
			assets->unloadSvg(name);
			if (h.valid() && renderer)
				svgCache.invalidate(h.id, *renderer);
		}

		/** \brief Look up a loaded SVG document by logical \p name (`{0}` if not found). */
		SvgHandle getSvg(std::string_view name) const
		{
			return assets ? assets->getSvg(name) : SvgHandle{};
		}

		/** \brief Load a custom fragment/vertex shader effect from disk under logical \p name. */
		EffectHandle loadEffect(std::string_view name,
								std::string_view fsPath,
								std::string_view vsPath = {})
		{
			return assets ? assets->loadEffect(name, fsPath, vsPath) : EffectHandle{};
		}

		/** \brief Load a shader effect from in-memory source strings under logical \p name. */
		EffectHandle loadEffectFromMemory(std::string_view name,
										  std::string_view fsSource,
										  std::string_view vsSource = {})
		{
			return assets ? assets->loadEffectFromMemory(name, fsSource, vsSource) : EffectHandle{};
		}

		/**
		 * \brief Load a shader effect by stem \p fileStem under \p baseDir, automatically
		 *        resolving the file extension for the active renderer's `ShaderLanguage`.
		 */
		EffectHandle loadEffectAsset(std::string_view name,
									 std::string_view baseDir,
									 std::string_view fileStem)
		{
			if (!assets || !renderer)
				return {};
			return assets->loadEffectAsset(name, baseDir, fileStem, renderer->shaderLanguage());
		}

		/** \brief Unload a shader effect by logical \p name. */
		void unloadEffect(std::string_view name)
		{
			if (assets)
				assets->unloadEffect(name);
		}

		/** \brief Look up a loaded shader effect by logical \p name (`{0}` if not found). */
		EffectHandle getEffect(std::string_view name) const
		{
			return assets ? assets->getEffect(name) : EffectHandle{};
		}

		// ---- Per-frame state ----
		PointerState pointer;
		float dt{0.0f};
		double time{0.0};
		float dpiScale{1.0f};
		EdgeInsets safeArea;
		ModifierState modifiers;
		bool wheelConsumedThisFrame{false};
		std::array<bool, (size_t)MouseButton::Count> buttonConsumed{};
		Vec2 viewport{1280.0f, 720.0f}; ///< Current logical viewport dimensions.

		/** \brief Mark \p b as consumed; subsequent handlers in the same frame will skip it. */
		void consumeClick(MouseButton b) { buttonConsumed[(size_t)b] = true; }
		/** \brief `true` if \p b was already consumed this frame. */
		bool wasConsumed(MouseButton b) const { return buttonConsumed[(size_t)b]; }

		InputEvents inputEvents;
		std::weak_ptr<Layout> focusedNode;
		std::weak_ptr<Layout> pointerCapture;

		FilterRegistry filters; ///< Per-context post-processing filter definitions (preloaded with builtins).
		Theme theme;			///< Per-context stylesheet (rules, keyframes, and `:root` style).
		TextEngine textEngine;	///< Per-context FreeType/HarfBuzz shaper, glyph atlas, and layout cache.

		/**
		 * \brief Return this context's isolated `ZMarkup::Registry`, lazily initialized with built-in widgets.
		 *
		 * Prefabs and custom tags registered here are scoped strictly to this `UIContext`
		 * and never leak to other contexts or the global registry.
		 */
		ZMarkup::Registry &markupRegistry();

		/** \brief Return this context's `ZMarkup::Registry` if initialized, or `nullptr` without allocating. */
		const ZMarkup::Registry *markupRegistryPtr() const noexcept { return markupRegistry_.get(); }

		uint32_t viewportGeneration{0};

		/** \brief Force style-cache invalidation across the tree. */
		void invalidateStyles() { viewportGeneration++; }

		// ---- Hit-test and click routing ----
		Layout *topmostConsumer{nullptr};
		Layout *hoverTarget{nullptr};
		Layout *pressTarget{nullptr};
		Layout *releaseTarget{nullptr};

		CursorShape activeCursor{CursorShape::Default};

		/** \brief `true` if \p n is the current press target. */
		bool isPressTarget(const Layout *n) const { return pressTarget == n; }
		/** \brief `true` if press and release targets agree (a valid click). */
		bool isValidClick() const
		{
			return pressTarget && releaseTarget && pressTarget == releaseTarget;
		}

		// ---- Drag & Drop ----
		ActiveDrag activeDrag;
		float dragThreshold{5.0f};
		std::function<std::shared_ptr<Layout>(const DragPayload &)> dragGhostFactory;

		/** \brief `true` while a drag gesture has crossed `dragThreshold` and is active. */
		bool isDragging() const noexcept { return activeDrag.active; }
		/** \brief `true` while a press on a draggable node is waiting to cross `dragThreshold`. */
		bool hasPendingDrag() const noexcept { return activeDrag.pending; }
		/** \brief Reset all pending/active drag state and destroy any active drag ghost without invoking callbacks. */
		void clearDragState();

		/** \brief Return the currently active drag ghost node, or `nullptr` if none. */
		std::shared_ptr<Layout> dragGhost() const { return dragGhost_; }

		/** \brief Apply \p shape to the active platform backend, deduplicating unchanged requests. */
		void applyCursor(CursorShape shape)
		{
			const CursorShape resolved = (shape == CursorShape::Auto) ? CursorShape::Default : shape;
			if (cursorInitialized_ && activeCursor == resolved)
				return;
			activeCursor = resolved;
			cursorInitialized_ = true;
			if (platform)
				platform->setCursor(resolved);
		}

		/** \brief Forward the active text-input IME rect to the platform, deduplicating unchanged rects. */
		void setTextInputRect(Rect inputRect, float cursorXOffset = 0.0f)
		{
			const bool valid = (inputRect.width > 0.0f && inputRect.height > 0.0f);
			if (!valid && !imeRectInitialized_)
			{
				imeRectInitialized_ = true;
				return;
			}
			if (valid)
				imeRectUpdatedThisFrame_ = true;

			const Rect norm = valid ? inputRect : Rect{0.0f, 0.0f, 0.0f, 0.0f};
			const float normCursor = valid ? cursorXOffset : 0.0f;
			if (imeRectInitialized_ &&
				std::abs(activeImeRect_.x - norm.x) < 0.5f &&
				std::abs(activeImeRect_.y - norm.y) < 0.5f &&
				std::abs(activeImeRect_.width - norm.width) < 0.5f &&
				std::abs(activeImeRect_.height - norm.height) < 0.5f &&
				std::abs(activeImeCursorOffset_ - normCursor) < 0.5f)
			{
				return;
			}
			activeImeRect_ = norm;
			activeImeCursorOffset_ = normCursor;
			imeRectInitialized_ = true;
			if (platform)
				platform->setTextInputRect(norm, normCursor);
		}

		/** \brief Clear cached IME rect state (e.g. on backend switch or test reset). */
		void resetImeRectState()
		{
			activeImeRect_ = {0.0f, 0.0f, 0.0f, 0.0f};
			activeImeCursorOffset_ = 0.0f;
			imeRectInitialized_ = false;
			imeRectUpdatedThisFrame_ = false;
		}

		// ---- Portals ----
		std::vector<std::weak_ptr<Layout>> activePortals;
		std::vector<std::weak_ptr<Layout>> framePortals;

		std::mt19937 rng;

		// ---- Render instrumentation & target pool ----
		RenderStats renderStats;
		TargetPool targetPool;
		SvgCache svgCache;

		// ---- Screen-space culling clip stack across off-screen targets ----
		std::vector<Rect> cullingClipStack;
		std::vector<float> targetScaleStack_;

		/** \brief Active screen-space clip rect used by `Layout::drawLayer()` for off-screen layer sizing. */
		Rect getCullingClip() const
		{
			if (!cullingClipStack.empty())
				return cullingClipStack.front();
			return renderer ? renderer->getClipRect()
							: Rect{0.0f, 0.0f, viewport.x, viewport.y};
		}

		/** \brief Push an off-screen target while preserving the root screen-space culling clip. */
		void pushLayerTarget(TargetHandle t, float targetScale = 1.0f)
		{
			if (!renderer)
				return;
			cullingClipStack.push_back(getCullingClip());
			targetScaleStack_.push_back(targetScale);
			textEngine.setTargetDpiScale(targetScale);
			renderer->pushTarget(t);
			renderStats.pushTargetCalls++;
		}

		/** \brief Pop an off-screen target pushed via `pushLayerTarget`. */
		void popLayerTarget()
		{
			if (!renderer)
				return;
			renderer->popTarget();
			if (!cullingClipStack.empty())
				cullingClipStack.pop_back();
			if (!targetScaleStack_.empty())
				targetScaleStack_.pop_back();
			textEngine.setTargetDpiScale(targetScaleStack_.empty() ? 1.0f : targetScaleStack_.back());
		}

		/** \brief Effective physical-pixel scale for the current draw target (layer scale inside targets, dpiScale on main framebuffer). */
		float effectivePixelScale() const noexcept
		{
			if (renderer && renderer->inTarget())
			{
				const float s = targetScaleStack_.empty() ? 1.0f : targetScaleStack_.back();
				return (s > 0.01f) ? s : 1.0f;
			}
			return (dpiScale > 0.01f) ? dpiScale : 1.0f;
		}

		/**
		 * \brief Advance the frame: pull platform state and reset one-shot flags.
		 *
		 * Called once at the top of `Layout::runFrame`. On viewport or
		 * safe-area change, `viewportGeneration` is bumped so every cached
		 * style key changes and everything re-resolves.
		 *
		 * \param delta_time Seconds since the previous frame.
		 */
		void beginFrame(float delta_time)
		{
			dt = delta_time;
			time += delta_time;
			wheelConsumedThisFrame = false;
			buttonConsumed.fill(false);
			topmostConsumer = nullptr;
			hoverTarget = nullptr;
			releaseTarget = nullptr;
			cullingClipStack.clear();
			targetScaleStack_.clear();
			textEngine.setTargetDpiScale(1.0f);
			renderStats.beginFrame();
			activePortals = std::move(framePortals);
			framePortals.clear();
			if (platform)
			{
				Vec2 newVp = platform->viewportSize();
				EdgeInsets newSafe = platform->safeArea();
				if (newVp.x != viewport.x || newVp.y != viewport.y ||
					newSafe != safeArea)
				{
					viewportGeneration++;
				}
				viewport = newVp;
				safeArea = newSafe;
				pointer = platform->pointer();
				modifiers = platform->modifiers();
				inputEvents = platform->pollInputEvents();
				dpiScale = platform->dpiScale();
				textEngine.setDpiScale(dpiScale);
				if (renderer)
				{
					renderer->setDpiScale(dpiScale);
				}
			}
		}

		/** \brief End-of-frame housekeeping (trims idle pooled render targets). */
		void endFrame()
		{
			if (renderer)
			{
				targetPool.trim(*renderer, &renderStats);
				svgCache.trim(*renderer);
			}
		}

		/** \brief Set \p n as the focused node; null clears focus. */
		void requestFocus(std::shared_ptr<Layout> n);

		/** \brief Attach a root `Layout` subtree to this context and set it as the primary root. */
		void mount(Layout &root);
		void mount(const std::shared_ptr<Layout> &root)
		{
			if (root)
				mount(*root);
		}

		/** \brief Detach a previously mounted root `Layout` subtree from this context. */
		void unmount(Layout &root);
		void unmount(const std::shared_ptr<Layout> &root)
		{
			if (root)
				unmount(*root);
		}

		/** \brief Detach the currently mounted primary root, if any. */
		void unmount();

		/** \brief Return the primary root set by `mount()`, or `nullptr` if none. */
		Layout *mountedRoot() const { return primaryRoot_; }

		/** \brief Detach every root currently attached to this context. */
		void detachAllRoots();

		/** \brief Run one full update/measure/arrange frame on the mounted primary root. */
		void runFrame(float dt);

		/** \brief Render the mounted primary root (`beginFrame`, `draw`, `endFrame`). */
		void renderFrame();

		/** \brief Run one full update/measure/arrange frame on \p root using this context. */
		void runFrame(Layout &root, float dt);

		/** \brief Render \p root (`beginFrame`, `draw`, `endFrame`) using this context. */
		void renderFrame(Layout &root);

		/** \brief Clear focus. */
		void releaseFocus() { focusedNode.reset(); }
		/** \brief `true` if \p n is the current focused node. */
		bool hasFocus(const Layout *n) const
		{
			auto sp = focusedNode.lock();
			return sp && sp.get() == n;
		}

	private:
		friend class Layout;

		void registerRoot(Layout *root)
		{
			if (!root)
				return;
			if (std::find(attachedRoots_.begin(), attachedRoots_.end(), root) == attachedRoots_.end())
				attachedRoots_.push_back(root);
		}

		void unregisterRoot(Layout *root)
		{
			if (primaryRoot_ == root)
				primaryRoot_ = nullptr;
			auto it = std::find(attachedRoots_.begin(), attachedRoots_.end(), root);
			if (it != attachedRoots_.end())
				attachedRoots_.erase(it);
		}

		std::vector<Layout *> attachedRoots_;
		Layout *primaryRoot_{nullptr};
		UIContext **backendOwnerSlot_{nullptr};
		std::shared_ptr<ZMarkup::Registry> markupRegistry_;
		bool cursorInitialized_{false};
		Rect activeImeRect_{0.0f, 0.0f, 0.0f, 0.0f};
		float activeImeCursorOffset_{0.0f};
		bool imeRectInitialized_{false};
		bool imeRectUpdatedThisFrame_{false};
		std::shared_ptr<Layout> dragGhost_;
	};

	/** @} */
}