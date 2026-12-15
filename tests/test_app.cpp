#include "TestFramework.hpp"
#include "MockBackend.hpp"
#include "ZenitApp.hpp"

#ifdef ZENITUI_HAS_INSPECTOR
#include "Inspector.hpp"
#endif

#include <memory>

using namespace ZenitUI;
using namespace ZenitUI::Test;

TEST(ZenitApp, custom_mock_backend_runs_frames_and_quits_cleanly)
{
    auto mock = std::make_unique<MockBackend>();
    mock->maxFrames = 10;
    mock->fixedDt = 0.016f;

    AppConfig cfg;
    cfg.title = "Unit Test App";
    cfg.width = 640;
    cfg.height = 480;
    cfg.loadDefaultFont = false;

    App app(std::move(mock), cfg);
    CHECK(app.isReady());
    CHECK(!app.backendName().empty());

    CHECK(app.loadStyle("VStack { padding: 12px; gap: 8px; }"));
    auto ui = app.buildMarkup(R"zm(
        VStack {
            Text@lbl "Hello"
            Button@btn "Click"
        }
    )zm");
    CHECK(ui.root() != nullptr);

    int frames = 0;
    app.onUpdate([&](float dt)
    {
        CHECK(dt > 0.0f);
        ++frames;
        if (frames == 3)
            app.quit();
    });

    CHECK(app.run(ui) == 0);
    CHECK(frames == 3);
}

TEST(ZenitApp, run_without_root_returns_error)
{
    auto mock = std::make_unique<MockBackend>();
    mock->maxFrames = 2;

    AppConfig cfg;
    cfg.loadDefaultFont = false;

    App app(std::move(mock), cfg);
    CHECK(app.isReady());
    CHECK(app.run() == 1);
}

TEST(ZenitApp, strict_style_error_returns_false)
{
    auto mock = std::make_unique<MockBackend>();

    AppConfig cfg;
    cfg.loadDefaultFont = false;

    App app(std::move(mock), cfg);
    CHECK(!app.loadStyle("Button { totally-unknown-prop: 123px; }", /*strict=*/true));
}

#ifdef ZENITUI_HAS_INSPECTOR
TEST(ZenitApp, inspector_attaches_and_receives_style_diagnostics)
{
    auto mock = std::make_unique<MockBackend>();
    mock->maxFrames = 2;

    AppConfig cfg;
    cfg.loadDefaultFont = false;
    cfg.enableInspector = true;
    cfg.inspectorOpen = false;

    App app(std::move(mock), cfg);
    CHECK(app.isReady());
    CHECK(app.inspector() != nullptr);

    app.loadStyle("Button { unknown-prop-xyz: 42px; }");
    CHECK(app.inspector()->diagnosticCount() > 0);

    app.openInspector();
    CHECK(app.inspector()->isOpen());
    app.closeInspector();
    CHECK(!app.inspector()->isOpen());

    auto ui = app.buildMarkup("VStack { Text \"Inspected\" }");
    CHECK(app.run(ui) == 0);
}
#endif