#include "ZenitApp.hpp"

#include "Diagnostics.hpp"
#include "Logger.hpp"

#if defined(ZENITUI_APP_HAS_INSPECTOR)
#include "Inspector.hpp"
#endif

#if defined(__EMSCRIPTEN__)
#include <emscripten.h>
#endif

#define ZENITUI_APP_STR_IMPL(x) #x
#define ZENITUI_APP_STR(x) ZENITUI_APP_STR_IMPL(x)

#if defined(ZENITUI_APP_BACKEND_HEADER) && defined(ZENITUI_APP_BACKEND_CLASS)
#include ZENITUI_APP_STR(ZENITUI_APP_BACKEND_HEADER)
#endif

#include <filesystem>
#include <utility>

#if defined(ZENITUI_APP_HAS_DEFAULT_FONT)
namespace ZenitUI::Detail
{
    extern const unsigned char kDefaultFontData[];
    extern const std::size_t kDefaultFontSize;
}
#endif

namespace ZenitUI
{
    namespace
    {
        void logDiagnostics(const char *category, const CollectingDiagnosticSink &sink)
        {
            for (const auto &d : sink.diagnostics())
            {
                LogLevel level = LogLevel::Info;
                if (d.severity == DiagnosticSeverity::Error)
                    level = LogLevel::Error;
                else if (d.severity == DiagnosticSeverity::Warning)
                    level = LogLevel::Warning;

                std::string text = d.message;
                if (!d.hint.empty())
                {
                    text += " (hint: ";
                    text += d.hint;
                    text += ")";
                }

                logImpl(level, category,
                        std::string(d.span.file),
                        static_cast<int>(d.span.line),
                        static_cast<int>(d.span.column),
                        text);
            }
        }

        std::unique_ptr<IBackend> createDefaultBackend()
        {
#if defined(ZENITUI_APP_BACKEND_CLASS)
            return std::make_unique<ZENITUI_APP_BACKEND_CLASS>();
#else
            return nullptr;
#endif
        }
    } // namespace

    struct App::Impl
    {
        AppConfig config;
        std::unique_ptr<IBackend> backend;
        UIContext ctx;
        std::shared_ptr<Layout> root;
        std::function<void(float)> onUpdateCb;
#if defined(ZENITUI_APP_HAS_INSPECTOR)
        std::unique_ptr<Inspector> inspector;
#endif
        bool ready{false};
        bool quitRequested{false};

        void init(std::unique_ptr<IBackend> host, AppConfig cfg)
        {
            config = std::move(cfg);
            backend = std::move(host);

            if (!backend)
            {
                logError("ZenitApp", "", 0, 0,
                         "No host backend configured. Set ZENITUI_APP_BACKEND (default: 'auto') or pass a custom IBackend.");
                return;
            }

            WindowConfig winCfg;
            winCfg.title = config.title;
            winCfg.width = config.width;
            winCfg.height = config.height;
            winCfg.minWidth = config.minWidth;
            winCfg.minHeight = config.minHeight;
            winCfg.resizable = config.resizable;
            winCfg.vsync = config.vsync;
            winCfg.msaa = config.msaa;
            winCfg.geometryMode = config.geometryMode;

            if (!backend->initAndBind(winCfg, ctx))
            {
                logError("ZenitApp", "", 0, 0,
                         "Failed to initialize backend '" + std::string(backend->name()) + "'.");
                backend.reset();
                return;
            }

#if defined(ZENITUI_APP_HAS_DEFAULT_FONT)
            if (config.loadDefaultFont)
            {
                FontHandle f = ctx.loadFontFromMemory(
                    "default", Detail::kDefaultFontData, Detail::kDefaultFontSize);
                if (f.valid())
                    ctx.setDefaultFont(f);
            }
#endif

            if (config.enableInspector)
            {
#if defined(ZENITUI_APP_HAS_INSPECTOR)
                InspectorConfig icfg;
                icfg.dock = InspectorDock::Right;
                icfg.initialSize = config.inspectorSize;
                icfg.openOnAttach = config.inspectorOpen;
                icfg.shrinkAppViewport = config.inspectorPushViewport;

                inspector = std::make_unique<Inspector>(icfg);
#if defined(ZENITUI_APP_HAS_DEFAULT_FONT)
                if (config.loadDefaultFont)
                    inspector->loadFontFromMemory(Detail::kDefaultFontData, Detail::kDefaultFontSize);
#endif
#else
                logWarn("ZenitApp", "", 0, 0,
                        "AppConfig::enableInspector is true, but ZenitUI was built with ZENITUI_BUILD_INSPECTOR=OFF.");
#endif
            }

            ready = true;
        }

        DiagnosticSink *activeSink(CollectingDiagnosticSink &fallback) noexcept
        {
#if defined(ZENITUI_APP_HAS_INSPECTOR)
            if (inspector)
                return &inspector->diagnosticSink();
#endif
            return &fallback;
        }

        void flushFallbackSink(const char *category, const CollectingDiagnosticSink &fallback) const
        {
#if defined(ZENITUI_APP_HAS_INSPECTOR)
            if (inspector)
                return;
#endif
            logDiagnostics(category, fallback);
        }

        bool stepFrame()
        {
            if (quitRequested || !ready || !backend)
                return false;

            if (!backend->pollFrame())
                return false;

            const float dt = backend->deltaTime();

#if defined(ZENITUI_APP_HAS_INSPECTOR)
            if (inspector && inspector->isAttached())
                inspector->update(dt);
#endif

            if (onUpdateCb)
                onUpdateCb(dt);

            ctx.runFrame(dt);

            backend->beginDraw(config.clearColor);
            ctx.renderFrame();
#if defined(ZENITUI_APP_HAS_INSPECTOR)
            if (inspector && inspector->isAttached())
                inspector->render();
#endif
            backend->endDraw();
            return !quitRequested;
        }

        void teardown()
        {
#if defined(ZENITUI_APP_HAS_INSPECTOR)
            if (inspector)
            {
                if (inspector->isAttached())
                    inspector->detach();
                inspector.reset();
            }
#endif
            ctx.unmount();
            root.reset();
            if (backend)
            {
                backend->shutdown();
                backend.reset();
            }
            ready = false;
        }
    };

    App::App(AppConfig config) : impl_(std::make_unique<Impl>())
    {
        impl_->init(createDefaultBackend(), std::move(config));
    }

    App::App(std::unique_ptr<IBackend> customBackend, AppConfig config)
        : impl_(std::make_unique<Impl>())
    {
        impl_->init(std::move(customBackend), std::move(config));
    }

    App::~App()
    {
        if (impl_)
            impl_->teardown();
    }

    bool App::isReady() const noexcept
    {
        return impl_ && impl_->ready;
    }

    std::string_view App::backendName() const noexcept
    {
        return (impl_ && impl_->backend) ? impl_->backend->name() : std::string_view{};
    }

    bool App::loadStyle(std::string_view zstyleSource, bool strict)
    {
        if (!impl_)
            return false;
        CollectingDiagnosticSink local;
        const bool ok = ZMarkup::loadStyleString(
            zstyleSource, impl_->ctx.theme, "<string>", impl_->activeSink(local), strict, &impl_->ctx.markupRegistry());
        impl_->flushFallbackSink("ZStyle", local);
        return ok;
    }

    bool App::loadStyleFile(std::string_view path, bool strict)
    {
        if (!impl_)
            return false;
        CollectingDiagnosticSink local;
        const bool ok = ZMarkup::loadStyleFile(
            std::string(path), impl_->ctx.theme, impl_->activeSink(local), strict, &impl_->ctx.markupRegistry());
        impl_->flushFallbackSink("ZStyle", local);
        return ok;
    }

    ZMarkup::UINode App::buildMarkup(std::string_view zmarkupSource)
    {
        if (!impl_)
            return ZMarkup::UINode{nullptr, nullptr};
        CollectingDiagnosticSink local;
        ZMarkup::UINode node = ZMarkup::build(zmarkupSource, impl_->ctx, impl_->activeSink(local));
        impl_->flushFallbackSink("ZMarkup", local);
        return node;
    }

    ZMarkup::UINode App::loadMarkupFile(std::string_view path)
    {
        if (!impl_)
            return ZMarkup::UINode{nullptr, nullptr};
        CollectingDiagnosticSink local;
        ZMarkup::UINode node = ZMarkup::loadMarkupFile(
            std::filesystem::path(path), impl_->ctx, impl_->activeSink(local));
        impl_->flushFallbackSink("ZMarkup", local);
        return node;
    }

    FontHandle App::loadFont(std::string_view name, std::string_view path, bool makeDefault)
    {
        if (!impl_)
            return {};
        FontHandle h = impl_->ctx.loadFont(name, path);
        if (makeDefault && h.valid())
            impl_->ctx.setDefaultFont(h);
        return h;
    }

    void App::setRoot(std::shared_ptr<Layout> root)
    {
        if (!impl_)
            return;
        impl_->root = std::move(root);
        if (impl_->root)
            impl_->ctx.mount(impl_->root);
        else
            impl_->ctx.unmount();
    }

    void App::setRoot(const ZMarkup::UINode &ui)
    {
        setRoot(ui.root());
    }

    void App::setClearColor(Color color) noexcept
    {
        if (impl_)
            impl_->config.clearColor = color;
    }

    void App::onUpdate(std::function<void(float dt)> callback)
    {
        if (impl_)
            impl_->onUpdateCb = std::move(callback);
    }

    int App::run()
    {
        if (!isReady())
            return 1;
        if (!impl_->root)
        {
            logError("ZenitApp", "", 0, 0, "App::run() called with no root layout mounted.");
            return 1;
        }

        impl_->quitRequested = false;

#if defined(ZENITUI_APP_HAS_INSPECTOR)
        if (impl_->inspector && !impl_->inspector->isAttached())
            impl_->inspector->attach(impl_->ctx);
#endif

#if defined(__EMSCRIPTEN__)
        emscripten_set_main_loop_arg(
            [](void *arg)
            {
                auto *self = static_cast<Impl *>(arg);
                if (!self->stepFrame())
                {
                    emscripten_cancel_main_loop();
                    self->teardown();
                }
            },
            impl_.get(), 0, true);
#else
        while (impl_->stepFrame())
        {
        }
        impl_->teardown();
#endif
        return 0;
    }

    int App::run(std::shared_ptr<Layout> root)
    {
        setRoot(std::move(root));
        return run();
    }

    int App::run(const ZMarkup::UINode &ui)
    {
        return run(ui.root());
    }

    void App::quit() noexcept
    {
        if (impl_)
            impl_->quitRequested = true;
    }

    UIContext &App::context() noexcept { return impl_->ctx; }
    const UIContext &App::context() const noexcept { return impl_->ctx; }
    Theme &App::theme() noexcept { return impl_->ctx.theme; }
    IBackend *App::backend() noexcept { return impl_ ? impl_->backend.get() : nullptr; }

    Inspector *App::inspector() noexcept
    {
#if defined(ZENITUI_APP_HAS_INSPECTOR)
        return impl_ ? impl_->inspector.get() : nullptr;
#else
        return nullptr;
#endif
    }

    void App::toggleInspector()
    {
#if defined(ZENITUI_APP_HAS_INSPECTOR)
        if (impl_ && impl_->inspector)
            impl_->inspector->toggle();
#endif
    }

    void App::openInspector()
    {
#if defined(ZENITUI_APP_HAS_INSPECTOR)
        if (impl_ && impl_->inspector)
            impl_->inspector->open();
#endif
    }

    void App::closeInspector()
    {
#if defined(ZENITUI_APP_HAS_INSPECTOR)
        if (impl_ && impl_->inspector)
            impl_->inspector->close();
#endif
    }
} // namespace ZenitUI