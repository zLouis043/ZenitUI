#pragma once

/**
 * \file Inspector.hpp
 * \brief Runtime visual debugger (DevTools) running in an isolated `UIContext`.
 *
 * Usage:
 * \code{.cpp}
 * ZenitUI::Inspector inspector;
 * inspector.attach(ctx);
 * inspector.loadFont(assetPath("assets/fonts/Inter/Inter_18pt-Regular.ttf"));
 *
 * while (backend.pollFrame()) {
 *     const float dt = backend.deltaTime();
 *     inspector.update(dt);     // polls platform once, updates DevTools, filters input to app
 *     ctx.runFrame(dt);
 *     backend.beginDraw(clearColor);
 *     ctx.renderFrame();
 *     inspector.render();       // draws box-model overlay + DevTools panel
 *     backend.endDraw();
 * }
 *
 * inspector.detach();           // call before ctx.detachBackend() / backend.shutdown()
 * \endcode
 */

#include "ZenitUI.hpp"

#include <cstdint>
#include <memory>
#include <string_view>

namespace ZenitUI
{
    /** \brief Dock placement of the runtime Inspector panel. */
    enum class InspectorDock : uint8_t
    {
        Right,
        Bottom
    };

    /** \brief Configuration for `ZenitUI::Inspector`. */
    struct InspectorConfig
    {
        InspectorDock dock{InspectorDock::Right};
        float initialSize{360.0f};        ///< Initial width (Right) or height (Bottom) in logical px.
        float minSize{220.0f};            ///< Minimum dock dimension when resizing.
        float maxFraction{0.75f};         ///< Maximum fraction of viewport occupied by the dock.
        bool openOnAttach{false};         ///< Start with the DevTools panel open.
        bool showBoxModel{true};          ///< Draw margin/border/padding/content overlay on selection.
        bool showGridOverlay{true};       ///< Draw cell outlines when inspecting a `LayoutType::Grid`.
        bool showDimensionsBadge{true};   ///< Draw floating tag + size label near highlighted node.
        bool showHiddenNodes{true};       ///< Show `setVisible(false)` nodes dimmed in the Elements tree.
        bool showDefaultStyleProps{false}; ///< Show default-valued properties in the Computed Style list.
    };

    /** \brief One entry in the Inspector's Computed Style list (or custom property in scope). */
    struct InspectedStyleProp
    {
        std::string name;         ///< Kebab-case CSS name (or `--custom-prop`).
        std::string camelName;    ///< Original camelCase C++ name (empty for custom properties).
        std::string value;        ///< Human-readable formatted value.
        bool isCustomProp{false};
        bool isDefault{false};
        bool hasColor{false};
        Color color{};
    };

    /** \brief One matched stylesheet rule ordered by descending cascade priority. */
    struct InspectedMatchedRule
    {
        std::string selector;
        std::string specificity;  ///< Formatted `ids.classes.tags`.
        std::string declarations;
    };

    /**
     * \class Inspector
     * \brief Self-contained runtime DevTools overlay for inspecting any `UIContext`.
     *
     * Runs in its own isolated `UIContext` (dedicated theme, markup registry,
     * `TextEngine`, and `TargetPool`), sharing only `IRenderer` and `IPlatform`
     * with the inspected application.
     */
    class Inspector
    {
    public:
        explicit Inspector(InspectorConfig config = {});
        ~Inspector();

        Inspector(const Inspector &) = delete;
        Inspector &operator=(const Inspector &) = delete;
        Inspector(Inspector &&) = delete;
        Inspector &operator=(Inspector &&) = delete;

        // ---- Lifecycle ----

        /**
         * \brief Attach to \p appCtx and inspect its mounted root (`appCtx.mountedRoot()`).
         * \note Call `detach()` (or destroy `Inspector`) before `appCtx.detachBackend()` / `backend.shutdown()`.
         */
        void attach(UIContext &appCtx);

        /** \brief Attach to \p appCtx and explicitly inspect \p explicitRoot. */
        void attach(UIContext &appCtx, std::shared_ptr<Layout> explicitRoot);

        /** \brief Restore `appCtx.platform`, release inspector GPU resources, and detach. */
        void detach();

        bool isAttached() const noexcept;

        /** \brief Load a TTF/OTF font for the Inspector UI (optional; falls back to synthetic text in headless tests). */
        void loadFont(std::string_view regularPath, std::string_view boldPath = {});

        /** \brief Load a TTF/OTF font from memory for the Inspector UI. */
        void loadFontFromMemory(const void *data, size_t size);

        // ---- Frame loop ----

        /**
         * \brief Advance the Inspector by \p dt seconds.
         *
         * Must be called once per frame **before** `appCtx.runFrame(dt)`.
         * Polls the real `IPlatform` once, updates the DevTools UI and Element Picker,
         * and masks pointer/keyboard input forwarded to `appCtx` when captured.
         */
        void update(float dt);

        /**
         * \brief Draw the Box-Model overlay and the docked DevTools UI.
         *
         * Must be called once per frame **after** `appCtx.renderFrame()` and
         * before `backend.endDraw()`. No-op when closed and not picking.
         */
        void render();

        // ---- Visibility, Dock & Element Picker ----

        void open();
        void close();
        void toggle();
        bool isOpen() const noexcept;

        void setDock(InspectorDock dock);
        InspectorDock dock() const noexcept;

        void setPanelSize(float px);
        float panelSize() const noexcept;

        void startPicking();
        void stopPicking();
        bool isPicking() const noexcept;

        void selectNode(const std::shared_ptr<Layout> &node);
        void clearSelection();
        std::shared_ptr<Layout> selectedNode() const;
        std::shared_ptr<Layout> hoveredNode() const;

        void setShowBoxModel(bool show);
        bool showBoxModel() const noexcept;

        void setShowGridOverlay(bool show);
        bool showGridOverlay() const noexcept;

        // ---- Live Tree Explorer ----

        void setTreeSearchFilter(std::string_view query);
        std::string_view treeSearchFilter() const noexcept;

        void setShowHiddenNodes(bool show);
        bool showHiddenNodes() const noexcept;

        void expandAllTreeNodes();
        void collapseAllTreeNodes();
        void setTreeNodeExpanded(const Layout *node, bool expanded);
        bool isTreeNodeExpanded(const Layout *node) const;

        /** \brief Expand ancestors of \p node in the Elements tree and scroll its row into view. */
        void revealNodeInTree(const std::shared_ptr<Layout> &node);

        size_t visibleTreeRowCount() const noexcept;
        std::shared_ptr<Layout> visibleTreeRowNode(size_t index) const;

        // ---- Style Inspector & Live Editing ----

        void setStyleSearchFilter(std::string_view query);
        std::string_view styleSearchFilter() const noexcept;

        void setShowDefaultStyleProps(bool show);
        bool showDefaultStyleProps() const noexcept;

        const std::vector<InspectedStyleProp> &inspectedStyleProps() const noexcept;
        const std::vector<InspectedMatchedRule> &inspectedMatchedRules() const noexcept;

        /**
         * \brief Parse ZStyle declarations (e.g. `"background: #2563EB; padding: 12px"`)
         *        and overlay them onto the selected node's `inlineBase`.
         * \return `true` on success; on failure populates \p errorOut with the parser diagnostic.
         */
        bool applyInlineStyle(std::string_view zstyleDecls, std::string *errorOut = nullptr);

        /** \brief Clear a single property (camelCase, kebab-case, or `--custom`) from the selected node's `inlineBase`. */
        bool clearInlineStyleProp(std::string_view propName);

        bool toggleSelectedVisible();
        bool toggleSelectedEnabled();
        bool setSelectedOpacity(float opacity);
        bool addClassToSelected(std::string_view className);
        bool removeClassFromSelected(std::string_view className);

        /** \brief `true` if the Inspector panel, resize handle, or Element Picker consumed pointer input this frame. */
        bool wantsCapturePointer() const noexcept;

        /** \brief `true` if the Inspector panel or Element Picker consumed keyboard input this frame. */
        bool wantsCaptureKeyboard() const noexcept;

        /** \brief Direct access to the Inspector's isolated `UIContext` (for tests or custom styling). */
        UIContext &inspectorContext() noexcept;

        const InspectorConfig &config() const noexcept;

    private:
        struct Impl;
        std::unique_ptr<Impl> impl_;
    };

} // namespace ZenitUI