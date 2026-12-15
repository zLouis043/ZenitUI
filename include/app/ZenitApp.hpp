#pragma once

/**
 * \file ZenitApp.hpp
 * \brief High-level plug-and-play application runner (`ZenitUI::App`).
 *
 * Wraps window/context creation, unified `UIContext` setup, optional embedded
 * default font loading, optional `ZenitUI::Inspector` attachment, and a
 * cross-platform frame loop (desktop + Emscripten WebAssembly) behind a
 * single RAII class.
 *
 * Applications embedding ZenitUI into an existing engine or graphics loop can
 * continue using `UIContext`, `IPlatform`, `IGpuBackend`, and `Renderer`
 * directly without linking `ZenitUI::App`.
 */

#include "ZenitUI.hpp"
#include "Backend.hpp"

#include <functional>
#include <memory>
#include <string>
#include <string_view>

namespace ZenitUI
{
    class Inspector;

    /** \defgroup grp_app Application Runner (ZenitUI::App)
     *  \brief High-level plug-and-play entry point for standalone desktop & WebAssembly apps.
     *  @{
     */

    /** \brief Configuration for `ZenitUI::App`. */
    struct AppConfig
    {
        std::string title{"ZenitUI App"};                ///< Window title.
        int width{1024};                                 ///< Initial logical window width.
        int height{680};                                 ///< Initial logical window height.
        int minWidth{0};                                 ///< Optional minimum window width (0 = unconstrained).
        int minHeight{0};                                ///< Optional minimum window height (0 = unconstrained).
        bool resizable{true};                            ///< Allow user window resizing.
        bool vsync{true};                                ///< Enable vertical sync where supported.
        bool msaa{true};                                 ///< Request 4x MSAA where supported.
        Color clearColor{15, 17, 23, 255};               ///< Framebuffer clear color.
        bool loadDefaultFont{true};                      ///< Register the embedded default font (`"default"`, `"inter"`).
        bool enableInspector{false};                     ///< Attach `ZenitUI::Inspector` (requires `ZENITUI_BUILD_INSPECTOR=ON`).
        bool inspectorOpen{true};                        ///< Start with the Inspector panel open when `enableInspector` is `true`.
        float inspectorSize{380.0f};                     ///< Initial Inspector dock width in logical pixels.
        bool inspectorPushViewport{true};                ///< Shrink app viewport beside the Inspector dock (Push mode).
        GeometryMode geometryMode{GeometryMode::GpuSdf}; ///< Preferred 2D rendering mode.
    };

    /**
     * \class App
     * \brief Self-contained application host for standalone ZenitUI apps.
     *
     * Owns the active `IBackend`, `UIContext`, and optional `Inspector`,
     * guaranteeing safe initialization and teardown order across Windows,
     * Linux, macOS, and Emscripten WebAssembly.
     */
    class App
    {
    public:
        /** \brief Create an application using the CMake-configured host backend (`ZENITUI_APP_BACKEND`). */
        explicit App(AppConfig config = {});

        /** \brief Create an application wrapping a caller-supplied `IBackend` host (e.g. custom or `MockBackend`). */
        App(std::unique_ptr<IBackend> customBackend, AppConfig config = {});

        /** \brief Safely detaches Inspector, unmounts the UI tree, and shuts down the backend. */
        ~App();

        App(const App &) = delete;
        App &operator=(const App &) = delete;
        App(App &&) = delete;
        App &operator=(App &&) = delete;

        /** \brief Return `true` if the window, graphics context, and `UIContext` initialized cleanly. */
        bool isReady() const noexcept;

        /** \brief Human-readable name of the active host backend (e.g. `"GLFW + OpenGL 3.3"`). */
        std::string_view backendName() const noexcept;

        /// \name Styles, Markup & Fonts
        /// @{

        /**
         * \brief Parse a ZStyle stylesheet string into `context().theme`.
         *
         * Diagnostics are routed to the Inspector's Diag tab when enabled, or
         * logged through ZenitUI's logger otherwise.
         * \return `true` if no parse errors occurred.
         */
        bool loadStyle(std::string_view zstyleSource, bool strict = false);

        /** \brief Load and parse a `.zstyle` file into `context().theme`. */
        bool loadStyleFile(std::string_view path, bool strict = false);

        /** \brief Parse and build a ZMarkup tree using `context().markupRegistry()`. */
        ZMarkup::UINode buildMarkup(std::string_view zmarkupSource);

        /** \brief Load, parse, and build a `.zm` markup file using `context().markupRegistry()`. */
        ZMarkup::UINode loadMarkupFile(std::string_view path);

        /**
         * \brief Load a TTF/OTF font under logical \p name, optionally making it the default fallback font.
         */
        FontHandle loadFont(std::string_view name, std::string_view path, bool makeDefault = false);

        /// @}

        /// \name Root Tree & Frame Loop
        /// @{

        /** \brief Set (or replace) the mounted root layout. */
        void setRoot(std::shared_ptr<Layout> root);

        /** \brief Set (or replace) the mounted root layout from a built `ZMarkup::UINode`. */
        void setRoot(const ZMarkup::UINode &ui);

        /** \brief Update the background framebuffer clear color. */
        void setClearColor(Color color) noexcept;

        /** \brief Register a per-frame callback invoked right before `context().runFrame(dt)`. */
        void onUpdate(std::function<void(float dt)> callback);

        /**
         * \brief Enter the frame loop until the window closes or `quit()` is called.
         * \return `0` on clean exit, `1` if the app failed to initialize or has no root mounted.
         */
        int run();

        /** \brief Mount \p root and enter the frame loop. */
        int run(std::shared_ptr<Layout> root);

        /** \brief Mount \p ui.root() and enter the frame loop. */
        int run(const ZMarkup::UINode &ui);

        /** \brief Request the frame loop to stop cleanly at the end of the current frame. */
        void quit() noexcept;

        /// @}

        /// \name Inspector & Low-Level Escape Hatches
        /// @{

        /** \brief Direct access to the application's `UIContext`. */
        UIContext &context() noexcept;
        const UIContext &context() const noexcept;

        /** \brief Direct access to `context().theme`. */
        Theme &theme() noexcept;

        /** \brief Direct access to the underlying `IBackend` host (may be `nullptr` if initialization failed). */
        IBackend *backend() noexcept;

        /** \brief Direct access to the attached `Inspector`, or `nullptr` if disabled or not built. */
        Inspector *inspector() noexcept;

        /** \brief Toggle the Inspector panel when enabled. */
        void toggleInspector();

        /** \brief Open the Inspector panel when enabled. */
        void openInspector();

        /** \brief Close the Inspector panel when enabled. */
        void closeInspector();

        /// @}

    private:
        struct Impl;
        std::unique_ptr<Impl> impl_;
    };

    /** @} */
} // namespace ZenitUI