#ifdef ZENITUI_HAS_INSPECTOR

#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "Inspector.hpp"

using namespace ZenitUI;
using namespace ZenitUI::Test;

namespace
{
    class InspectorTestPlatform final : public IPlatform
    {
    public:
        Vec2 viewport{1000.0f, 600.0f};
        PointerState ptr{};
        ModifierState mods{};
        InputEvents nextEvents{};
        double now{0.0};
        CursorShape lastCursor{CursorShape::Default};
        int pollCount{0};

        void nextFrame(float dt = 1.0f / 60.0f)
        {
            now += dt;
            for (auto &b : ptr.buttons)
            {
                b.pressed = false;
                b.released = false;
            }
            ptr.wheelY = 0.0f;
        }

        void move(Vec2 p) { ptr.pos = p; }

        void pressLeft()
        {
            ptr[MouseButton::Left].down = true;
            ptr[MouseButton::Left].pressed = true;
            ptr[MouseButton::Left].released = false;
        }

        void releaseLeft()
        {
            ptr[MouseButton::Left].down = false;
            ptr[MouseButton::Left].pressed = false;
            ptr[MouseButton::Left].released = true;
        }

        void pressKey(int k) { nextEvents.keys.push_back(k); }

        Vec2 viewportSize() override { return viewport; }
        PointerState pointer() override { return ptr; }
        double time() override { return now; }
        ModifierState modifiers() override { return mods; }
        InputEvents pollInputEvents() override
        {
            ++pollCount;
            InputEvents out = std::move(nextEvents);
            nextEvents = {};
            return out;
        }
        float dpiScale() override { return 1.0f; }
        EdgeInsets safeArea() override { return {}; }
        void setClipboardText(const std::string &s) override { clip = s; }
        std::string getClipboardText() override { return clip; }
        void setCursor(CursorShape c) override { lastCursor = c; }

        std::string clip;
    };

    void stepBoth(InspectorTestPlatform &plat, UIContext &appCtx, Inspector &insp, float dt = 1.0f / 60.0f)
    {
        insp.update(dt);
        appCtx.runFrame(dt);
        appCtx.renderFrame();
        insp.render();
        plat.nextFrame(dt);
    }
} // namespace

TEST(Inspector_T1A, attach_detach_restores_platform_and_isolates_theme)
{
    InspectorTestPlatform plat;
    MockRenderer renderer;
    MockAssetProvider assets;
    UIContext appCtx;
    appCtx.attachBackend(&renderer, &plat, &assets);

    ZMarkup::loadStyleString("Button { background: #FF0000; }", appCtx.theme);
    auto root = UI::VStack();
    root->size(Percent(100), Percent(100));
    appCtx.mount(root);

    Inspector insp;
    insp.attach(appCtx);
    CHECK(insp.isAttached());
    CHECK(appCtx.platform != &plat); // proxy installed

    // Polling runs once per frame even with both contexts active
    insp.open();
    stepBoth(plat, appCtx, insp);
    CHECK(plat.pollCount == 1);

    // App theme rules do not leak into inspector theme
    CHECK(insp.inspectorContext().theme.rules.size() != appCtx.theme.rules.size());

    insp.detach();
    CHECK(!insp.isAttached());
    CHECK(appCtx.platform == &plat);
    appCtx.detachBackend();
}

TEST(Inspector_T1A, docked_panel_captures_pointer_over_underlying_app_button)
{
    InspectorTestPlatform plat;
    MockRenderer renderer;
    MockAssetProvider assets;
    UIContext appCtx;
    appCtx.attachBackend(&renderer, &plat, &assets);

    int leftClicks = 0;
    int rightClicks = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto leftBtn = UI::Btn("Left", [&]() { ++leftClicks; });
    leftBtn->getInlineBase().position = Position::Absolute;
    leftBtn->getInlineBase().left = Px(40);
    leftBtn->getInlineBase().top = Px(40);
    leftBtn->size(Px(120), Px(40));

    // Positioned under the right-docked inspector panel (x = 640..1000)
    auto rightBtn = UI::Btn("UnderDock", [&]() { ++rightClicks; });
    rightBtn->getInlineBase().position = Position::Absolute;
    rightBtn->getInlineBase().left = Px(750);
    rightBtn->getInlineBase().top = Px(200);
    rightBtn->size(Px(120), Px(40));

    root->addChild(leftBtn);
    root->addChild(rightBtn);
    appCtx.mount(root);

    InspectorConfig cfg;
    cfg.initialSize = 360.0f;
    cfg.openOnAttach = true;
    Inspector insp(cfg);
    insp.attach(appCtx);

    // Warm-up layout frame
    stepBoth(plat, appCtx, insp);

    // Click inside dock area over rightBtn -> captured by inspector
    plat.move({800.0f, 220.0f});
    plat.pressLeft();
    stepBoth(plat, appCtx, insp);
    CHECK(insp.wantsCapturePointer());
    plat.releaseLeft();
    stepBoth(plat, appCtx, insp);
    CHECK(rightClicks == 0);

    // Click outside dock area over leftBtn -> delivered to app
    plat.move({80.0f, 60.0f});
    plat.pressLeft();
    stepBoth(plat, appCtx, insp);
    CHECK(!insp.wantsCapturePointer());
    plat.releaseLeft();
    stepBoth(plat, appCtx, insp);
    CHECK(leftClicks == 1);

    insp.detach();
    appCtx.detachBackend();
}

TEST(Inspector_T1A, element_picker_selects_non_interactive_node_and_escape_cancels)
{
    InspectorTestPlatform plat;
    MockRenderer renderer;
    MockAssetProvider assets;
    UIContext appCtx;
    appCtx.attachBackend(&renderer, &plat, &assets);

    int cardClicks = 0;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto card = UI::VStack();
    card->setInteractive(true);
    card->setBlocksRaycast(true);
    card->onClick = [&]() { ++cardClicks; };
    card->getInlineBase().position = Position::Absolute;
    card->getInlineBase().left = Px(50);
    card->getInlineBase().top = Px(50);
    card->getInlineBase().padding = Spacing(Px(12));
    card->size(Px(200), Px(100));

    auto label = UI::Text::create("Inspect me");
    label->setInteractive(false);
    label->setBlocksRaycast(false);
    label->size(Px(140), Px(30));
    card->addChild(label);
    root->addChild(card);
    appCtx.mount(root);

    Inspector insp;
    insp.attach(appCtx);
    stepBoth(plat, appCtx, insp);

    // Start picking, hover over the non-interactive label
    insp.startPicking();
    CHECK(insp.isPicking());
    plat.move({90.0f, 75.0f});
    stepBoth(plat, appCtx, insp);
    CHECK(insp.hoveredNode().get() == label.get());
    CHECK(plat.lastCursor == CursorShape::Crosshair);

    // Left-click selects label, stops picking, opens panel, does NOT click card
    plat.pressLeft();
    stepBoth(plat, appCtx, insp);
    plat.releaseLeft();
    stepBoth(plat, appCtx, insp);
    CHECK(!insp.isPicking());
    CHECK(insp.isOpen());
    CHECK(insp.selectedNode().get() == label.get());
    CHECK(cardClicks == 0);

    // Escape cancels picking without changing selection
    insp.startPicking();
    plat.pressKey(Key::Escape);
    stepBoth(plat, appCtx, insp);
    CHECK(!insp.isPicking());
    CHECK(insp.selectedNode().get() == label.get());

    insp.detach();
    appCtx.detachBackend();
}

TEST(Inspector_T1A, dock_resize_drag_clamps_panel_size_and_overlay_keeps_app_stats_clean)
{
    InspectorTestPlatform plat;
    MockRenderer renderer;
    MockAssetProvider assets;
    UIContext appCtx;
    appCtx.attachBackend(&renderer, &plat, &assets);

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    auto box = UI::Box();
    box->getInlineBase().position = Position::Absolute;
    box->getInlineBase().left = Px(40);
    box->getInlineBase().top = Px(40);
    box->getInlineBase().margin = Spacing(Px(8));
    box->getInlineBase().borderWidth = Spacing(Px(2));
    box->getInlineBase().padding = Spacing(Px(10));
    box->size(Px(120), Px(80));
    root->addChild(box);
    appCtx.mount(root);

    InspectorConfig cfg;
    cfg.initialSize = 360.0f;
    cfg.minSize = 220.0f;
    cfg.maxFraction = 0.6f;
    cfg.openOnAttach = true;
    Inspector insp(cfg);
    insp.attach(appCtx);
    insp.selectNode(box);

    stepBoth(plat, appCtx, insp);
    CHECK_NEAR(insp.panelSize(), 360.0f, 1.0f);

    // Drag the left resize handle of the Right dock (x = 1000 - 360 = 640..646)
    plat.move({642.0f, 300.0f});
    plat.pressLeft();
    stepBoth(plat, appCtx, insp);

    plat.move({500.0f, 300.0f});
    stepBoth(plat, appCtx, insp);
    CHECK_NEAR(insp.panelSize(), 500.0f, 1.0f);

    // Clamp at maxFraction (0.6 * 1000 = 600)
    plat.move({100.0f, 300.0f});
    stepBoth(plat, appCtx, insp);
    CHECK_NEAR(insp.panelSize(), 600.0f, 1.0f);

    plat.releaseLeft();
    stepBoth(plat, appCtx, insp);

    // App renderStats must remain unaffected by Inspector rendering
    CHECK(appCtx.renderStats.liveTargets == 0);
    CHECK(appCtx.renderStats.pushTargetCalls == 0);

    insp.detach();
    appCtx.detachBackend();
}

#endif // ZENITUI_HAS_INSPECTOR