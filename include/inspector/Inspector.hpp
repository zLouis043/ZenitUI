#pragma once

/**
 * \file Inspector.hpp
 * \brief Runtime visual debugger (DevTools) running in an isolated `UIContext`.
 *
 * `ZenitUI::Inspector` is distributed as an optional static target
 * (`ZenitUI::Inspector`) with zero overhead for applications that do not link
 * it. See \ref page_inspector for the integration guide and lifecycle
 * invariants.
 *
 * Typical usage:
 * \code{.cpp}
 * ZenitUI::Inspector inspector;
 * inspector.loadFont(assetPath("assets/fonts/Inter/Inter_18pt-Regular.ttf"),
 *                    assetPath("assets/fonts/Inter/Inter_18pt-SemiBold.ttf"));
 * inspector.attach(ctx);
 *
 * while (backend.pollFrame()) {
 *     const float dt = backend.deltaTime();
 *     inspector.update(dt);     // polls platform once, updates DevTools, filters input to app
 *     ctx.runFrame(dt);
 *     backend.beginDraw(clearColor);
 *     ctx.renderFrame();
 *     inspector.render();       // draws Box-Model overlay + DevTools dock & tooltips
 *     backend.endDraw();
 * }
 *
 * inspector.detach();           // call before ctx.detachBackend() / backend.shutdown()
 * \endcode
 */

#include "ZenitUI.hpp"
#include "Diagnostics.hpp"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace ZenitUI
{
    /** \addtogroup grp_inspector
     *  @{
     */

    /** \brief Dock placement of the runtime Inspector panel. */
    enum class InspectorDock : uint8_t
    {
        Right,  ///< Dock along the right edge of the window.
        Bottom  ///< Dock along the bottom edge of the window.
    };

    /** \brief Initial configuration for `ZenitUI::Inspector`. */
    struct InspectorConfig
    {
        InspectorDock dock{InspectorDock::Right}; ///< Initial dock edge (`Right` or `Bottom`).
        float initialSize{360.0f};                ///< Initial width (`Right`) or height (`Bottom`) in logical px.
        float minSize{260.0f};                    ///< Minimum dock dimension when resizing via drag handle.
        float maxFraction{0.75f};                 ///< Maximum fraction of viewport occupied by the dock.
        bool openOnAttach{false};                 ///< Start with the DevTools panel open upon `attach()`.
        bool shrinkAppViewport{true};             ///< Push mode: resize inspected app viewport beside the dock.
        bool showBoxModel{true};                  ///< Draw margin/border/padding/content overlay on selection.
        bool showGridOverlay{true};               ///< Draw cell outlines when inspecting a `LayoutType::Grid`.
        bool showDimensionsBadge{true};           ///< Draw floating tag + size badge near highlighted node.
        bool showHiddenNodes{true};               ///< Show `setVisible(false)` nodes dimmed in the Elements tree.
        bool showDefaultStyleProps{false};        ///< Show default-valued properties in the Computed Style list.
    };

    /**
     * \struct InspectedStyleProp
     * \brief Single entry in the Inspector's Computed Style list, scoped CSS
     *        custom properties (`--*`), or active `element.style` inline overrides.
     */
    struct InspectedStyleProp
    {
        std::string name;         ///< Kebab-case CSS property name (or `--custom-prop`).
        std::string camelName;    ///< Original camelCase C++ field name (empty for custom properties).
        std::string value;        ///< Human-readable formatted value.
        bool isCustomProp{false}; ///< `true` if this entry is a `--*` CSS custom property.
        bool isDefault{false};    ///< `true` if the resolved value equals `ComputedStyle{}` default.
        bool hasColor{false};     ///< `true` if `color` holds a valid swatch color for UI display.
        Color color{};            ///< Resolved RGBA color when `hasColor` is `true`.
    };

    /**
     * \struct InspectedMatchedRule
     * \brief One stylesheet rule matching the selected node, ordered by
     *        descending CSS cascade priority (specificity, then source order).
     */
    struct InspectedMatchedRule
    {
        std::string selector;     ///< Formatted selector chain (combinators, pseudo-classes, `:not()`, `::part`).
        std::string specificity;  ///< Specificity formatted as `ids.classes.tags`.
        std::string declarations; ///< Formatted sparse declarations applied by this rule.
    };

    /**
     * \struct InspectorPerfStats
     * \brief Rolling frame-time statistics (from a 120-sample ring buffer) and
     *        live tree-health counters exposed by the Perf tab.
     */
    struct InspectorPerfStats
    {
        float lastFrameMs{0.0f}; ///< Duration of the most recent frame in milliseconds.
        float avgFrameMs{0.0f};  ///< Arithmetic mean frame duration across buffered samples (ms).
        float minFrameMs{0.0f};  ///< Minimum frame duration in the current buffer (ms).
        float maxFrameMs{0.0f};  ///< Maximum frame duration in the current buffer (ms).
        float p95FrameMs{0.0f};  ///< 95th-percentile frame duration across buffered samples (ms).
        float fps{0.0f};         ///< Derived FPS (`1000.0f / avgFrameMs`, or `0` if empty).
        size_t sampleCount{0};   ///< Number of frame samples currently stored (up to 120).
        size_t totalNodes{0};    ///< Total nodes in the inspected tree.
        size_t visibleNodes{0};  ///< Nodes with `isVisible() == true`.
        size_t animatedNodes{0}; ///< Visible nodes with active transitions or keyframe animations.
        size_t portalNodes{0};   ///< Visible nodes mounted as portals.
    };

    /**
     * \class Inspector
     * \brief Self-contained runtime DevTools overlay for inspecting any `UIContext`.
     *
     * Runs in its own isolated `UIContext` (dedicated theme, markup registry,
     * `TextEngine`, and `TargetPool`), sharing only `IRenderer` and `IPlatform`
     * with the inspected application through a single-poll snapshot proxy.
     */
    class Inspector
    {
    public:
        /** \brief Construct an Inspector with the given initial configuration. */
        explicit Inspector(InspectorConfig config = {});

        /** \brief Automatically calls `detach()` if still attached. */
        ~Inspector();

        Inspector(const Inspector &) = delete;
        Inspector &operator=(const Inspector &) = delete;
        Inspector(Inspector &&) = delete;
        Inspector &operator=(Inspector &&) = delete;

        /// \name Lifecycle & Fonts
        /// @{

        /**
         * \brief Attach to \p appCtx and inspect its mounted primary root (`appCtx.mountedRoot()`).
         * \note Call `detach()` (or destroy `Inspector`) before `appCtx.detachBackend()` / `backend.shutdown()`.
         */
        void attach(UIContext &appCtx);

        /** \brief Attach to \p appCtx and explicitly inspect \p explicitRoot instead of `mountedRoot()`. */
        void attach(UIContext &appCtx, std::shared_ptr<Layout> explicitRoot);

        /** \brief Restore `appCtx.platform`, release Inspector GPU resources, and detach. */
        void detach();

        /** \brief Return `true` while attached to an application `UIContext`. */
        bool isAttached() const noexcept;

        /**
         * \brief Load a TTF/OTF font for the Inspector's isolated `TextEngine`.
         * \param regularPath Path to the regular font face (registered as `"inspector"` and default font).
         * \param boldPath    Optional path to a SemiBold/Bold face (registered as `"inspector-bold"`).
         */
        void loadFont(std::string_view regularPath, std::string_view boldPath = {});

        /** \brief Load the Inspector's primary font from an in-memory TTF/OTF buffer (copies bytes). */
        void loadFontFromMemory(const void *data, size_t size);

        /// @}

        /// \name Frame Loop
        /// @{

        /**
         * \brief Advance the Inspector by \p dt seconds and record a frame-time sample.
         *
         * Must be called once per frame **before** `appCtx.runFrame(dt)`.
         * Polls the real `IPlatform` once, updates the DevTools UI and Element Picker,
         * applies the Push-mode viewport override when enabled, and masks
         * pointer/keyboard input forwarded to `appCtx` whenever captured.
         */
        void update(float dt);

        /**
         * \brief Draw the Box-Model overlay and the docked DevTools UI (including Tooltip portals).
         *
         * Must be called once per frame **after** `appCtx.renderFrame()` and
         * before `backend.endDraw()`. No-op when closed and not picking.
         */
        void render();

        /// @}

        /// \name Visibility, Dock & Element Picker
        /// @{

        /** \brief Open the DevTools panel and schedule a tree/style refresh. */
        void open();

        /** \brief Close the DevTools panel, cancel active picking/resizing, and restore full app viewport. */
        void close();

        /** \brief Toggle the DevTools panel open or closed. */
        void toggle();

        /** \brief Return `true` when the DevTools panel is open. */
        bool isOpen() const noexcept;

        /** \brief Move the dock between `InspectorDock::Right` and `InspectorDock::Bottom`. */
        void setDock(InspectorDock dock);

        /** \brief Return the active dock edge. */
        InspectorDock dock() const noexcept;

        /** \brief Set the dock width (`Right`) or height (`Bottom`) in logical pixels (clamped to `[minSize, viewport * maxFraction]`). */
        void setPanelSize(float px);

        /** \brief Return the current clamped dock size in logical pixels. */
        float panelSize() const noexcept;

        /**
         * \brief Enable or disable Push mode (shrinking the inspected app viewport beside the dock).
         *
         * When `true`, `appCtx` receives a reduced logical viewport so the app
         * reflows live alongside DevTools (triggering `@media` queries as you
         * resize). When `false`, DevTools floats as an overlay over the full viewport.
         */
        void setShrinkAppViewport(bool shrink);

        /** \brief Return `true` if Push mode (app viewport shrinking) is enabled. */
        bool shrinkAppViewport() const noexcept;

        /** \brief Activate Element Picker mode (hover highlights deepest node; left-click selects; `Esc` / right-click cancels). */
        void startPicking();

        /** \brief Exit Element Picker mode without changing the current selection. */
        void stopPicking();

        /** \brief Return `true` while Element Picker mode is active. */
        bool isPicking() const noexcept;

        /** \brief Select \p node, reveal it in the Elements tree, and refresh the Styles panel. */
        void selectNode(const std::shared_ptr<Layout> &node);

        /** \brief Clear the current node selection. */
        void clearSelection();

        /** \brief Return the currently selected node, or `nullptr` if none or expired. */
        std::shared_ptr<Layout> selectedNode() const;

        /** \brief Return the node currently highlighted by the Element Picker or hovered in the Elements tree. */
        std::shared_ptr<Layout> hoveredNode() const;

        /** \brief Show or hide the Box-Model overlay (margin, border, padding, content) on the highlighted node. */
        void setShowBoxModel(bool show);

        /** \brief Return `true` if the Box-Model overlay is enabled. */
        bool showBoxModel() const noexcept;

        /** \brief Show or hide `LayoutType::Grid` cell outlines in the Box-Model overlay. */
        void setShowGridOverlay(bool show);

        /** \brief Return `true` if `Grid` cell outlines are enabled in the overlay. */
        bool showGridOverlay() const noexcept;

        /// @}

        /// \name Live Tree Explorer (Elements Tab)
        /// @{

        /**
         * \brief Set a case-insensitive search query to filter the live Elements tree.
         *
         * Matches against each node's formatted identity (`Tag`, `#id`, `.class`, `@ref`).
         * Matching nodes and their ancestor chain are projected automatically without
         * overwriting the user's manual expand/collapse state. Passing an empty string
         * clears the filter and restores the previous expansion state.
         */
        void setTreeSearchFilter(std::string_view query);

        /** \brief Return the active search query applied to the Elements tree. */
        std::string_view treeSearchFilter() const noexcept;

        /** \brief Control whether `setVisible(false)` nodes are projected (dimmed) in the live Elements tree. */
        void setShowHiddenNodes(bool show);

        /** \brief Return `true` if `setVisible(false)` nodes are included in the Elements tree projection. */
        bool showHiddenNodes() const noexcept;

        /** \brief Expand every branch in the inspected tree projection of the Elements tab. */
        void expandAllTreeNodes();

        /** \brief Collapse every branch in the Elements tab so only the root row remains projected. */
        void collapseAllTreeNodes();

        /** \brief Expand or collapse a specific \p node in the live Elements tree projection. */
        void setTreeNodeExpanded(const Layout *node, bool expanded);

        /** \brief Return `true` if \p node is currently expanded in the Elements tree. */
        bool isTreeNodeExpanded(const Layout *node) const;

        /** \brief Expand all ancestors of \p node in the Elements tree and scroll its projected row into view. */
        void revealNodeInTree(const std::shared_ptr<Layout> &node);

        /** \brief Return the number of rows currently projected into the virtualized Elements tree. */
        size_t visibleTreeRowCount() const noexcept;

        /** \brief Return the `Layout` node backing projected row \p index in the Elements tree (`nullptr` if out of range or expired). */
        std::shared_ptr<Layout> visibleTreeRowNode(size_t index) const;

        /// @}

        /// \name Style Inspector & Live Editing (Styles Tab)
        /// @{

        /**
         * \brief Filter the Computed Style list in the Styles tab by property name (kebab-case or camelCase),
         *        custom property name (`--*`), or formatted value (case-insensitive).
         */
        void setStyleSearchFilter(std::string_view query);

        /** \brief Return the active search query applied to the Computed Style list. */
        std::string_view styleSearchFilter() const noexcept;

        /** \brief Toggle whether default-valued properties are shown (`All`) or omitted (`Changed`) in the Computed Style list. */
        void setShowDefaultStyleProps(bool show);

        /** \brief Return `true` if default-valued properties are included in `inspectedStyleProps()`. */
        bool showDefaultStyleProps() const noexcept;

        /**
         * \brief Return the filtered computed style properties and scoped `--*` custom
         *        properties for the currently selected node (sourced from `propTable()`).
         */
        const std::vector<InspectedStyleProp> &inspectedStyleProps() const noexcept;

        /**
         * \brief Return the active inline style overrides currently set on the selected
         *        node's `inlineBase` (shown in the `element.style` section with per-property undo).
         */
        const std::vector<InspectedStyleProp> &inspectedInlineOverrides() const noexcept;

        /**
         * \brief Return the stylesheet rules matching the selected node, ordered by
         *        descending CSS specificity (`ids`, `classes`, `tags`) and cascade source order.
         */
        const std::vector<InspectedMatchedRule> &inspectedMatchedRules() const noexcept;

        /**
         * \brief Parse ZStyle declarations in strict mode (e.g. `"background: #2563EB; padding: 12px"`)
         *        and overlay them onto the selected node's `inlineBase`.
         * \param zstyleDecls One or more semicolon-separated ZStyle declarations (trailing `;` optional).
         * \param errorOut    Optional output receiving the parser diagnostic message on failure.
         * \return `true` if parsed and applied cleanly; `false` if no node is selected or parsing failed.
         */
        bool applyInlineStyle(std::string_view zstyleDecls, std::string *errorOut = nullptr);

        /** \brief Clear a single property (camelCase, kebab-case, or `--custom`) from the selected node's `inlineBase`. */
        bool clearInlineStyleProp(std::string_view propName);

        /**
         * \brief Reset the selected node's entire `inlineBase` (`Style{}`), clearing all
         *        inline overrides and invalidating styles so stylesheet rules take over again.
         * \return `true` if a node was selected and reset; `false` otherwise.
         */
        bool resetInlineStyle();

        /** \brief Toggle `setVisible()` on the selected node. */
        bool toggleSelectedVisible();

        /** \brief Toggle `setEnabled()` on the selected node. */
        bool toggleSelectedEnabled();

        /** \brief Set `inlineBase.opacity` on the selected node (clamped to `[0, 1]`). */
        bool setSelectedOpacity(float opacity);

        /** \brief Add \p className to the selected node and refresh matched rules and computed styles. */
        bool addClassToSelected(std::string_view className);

        /** \brief Remove \p className from the selected node and refresh matched rules and computed styles. */
        bool removeClassFromSelected(std::string_view className);

        /// @}

        /// \name Performance Telemetry & Diagnostics (Perf & Diag Tabs)
        /// @{

        /**
         * \brief Return rolling frame-time metrics computed from the internal 120-sample
         *        ring buffer (recorded on every `update()`, even while closed) together with
         *        live node counts from the inspected tree.
         */
        const InspectorPerfStats &perfStats() const noexcept;

        /** \brief Clear all samples in the 120-sample frame-time ring buffer and reset rolling Perf metrics. */
        void resetPerfHistory();

        /**
         * \brief Return the Inspector's live `DiagnosticSink` backing the Diag tab.
         *
         * Pass `&inspector.diagnosticSink()` to `ZMarkup::loadStyleString`,
         * `ZMarkup::loadStyleFile`, or `ZMarkup::build` to stream parse and lint
         * diagnostics directly into the DevTools UI.
         */
        DiagnosticSink &diagnosticSink();

        /** \brief Append a single diagnostic record to the Diag tab log. */
        void addDiagnostic(ZStyleDiagnostic diag);

        /** \brief Copy all diagnostics from an existing `CollectingDiagnosticSink` into the Diag tab log. */
        void recordDiagnostics(const CollectingDiagnosticSink &sink);

        /** \brief Remove all recorded diagnostics from the Diag tab log. */
        void clearDiagnostics();

        /** \brief Set a case-insensitive text query filtering diagnostics by message, hint, file, or code. */
        void setDiagSearchFilter(std::string_view query);

        /** \brief Return the active search query applied to the Diag tab. */
        std::string_view diagSearchFilter() const noexcept;

        /**
         * \brief Control which severity levels (`Error`, `Warning`, `Info`) are included
         *        in `filteredDiagnostics()` and displayed in the Diag tab.
         */
        void setDiagSeverityFilter(bool showErrors, bool showWarnings, bool showInfo);

        /** \brief Return the total number of diagnostics recorded (before filtering). */
        size_t diagnosticCount() const noexcept;

        /** \brief Return the number of diagnostics matching the active severity and text filters. */
        size_t filteredDiagnosticCount() const noexcept;

        /** \brief Return the diagnostics currently visible in the Diag tab after severity and text filtering. */
        const std::vector<ZStyleDiagnostic> &filteredDiagnostics() const noexcept;

        /// @}

        /// \name Input Capture & Context Access
        /// @{

        /** \brief Return `true` if the Inspector panel, resize handle, or Element Picker consumed pointer input this frame. */
        bool wantsCapturePointer() const noexcept;

        /** \brief Return `true` if the Inspector panel or Element Picker consumed keyboard input this frame. */
        bool wantsCaptureKeyboard() const noexcept;

        /** \brief Direct access to the Inspector's isolated `UIContext` (for tests or custom styling). */
        UIContext &inspectorContext() noexcept;

        /** \brief Return the active `InspectorConfig`. */
        const InspectorConfig &config() const noexcept;

        /// @}

    private:
        struct Impl;
        std::unique_ptr<Impl> impl_;
    };

    /** @} */
} // namespace ZenitUI