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

TEST(Inspector_T1B, live_tree_syncs_expand_collapse_mutations_and_hidden_toggle)
{
    InspectorTestPlatform plat;
    MockRenderer renderer;
    MockAssetProvider assets;
    UIContext appCtx;
    appCtx.attachBackend(&renderer, &plat, &assets);

    auto root = UI::VStack();
    root->setId("app-root");
    root->size(Percent(100), Percent(100));

    auto branch = UI::VStack();
    branch->cls("sidebar");
    auto leaf = UI::Text::create("Item A");
    leaf->setRef("item-a");
    branch->addChild(leaf);

    auto hiddenNode = UI::Box();
    hiddenNode->setId("secret");
    hiddenNode->setVisible(false);

    root->addChild(branch);
    root->addChild(hiddenNode);
    appCtx.mount(root);

    InspectorConfig cfg;
    cfg.openOnAttach = true;
    Inspector insp(cfg);
    insp.attach(appCtx);
    stepBoth(plat, appCtx, insp);

    // Root auto-expanded: root, branch, hiddenNode (leaf collapsed under branch)
    CHECK(insp.isTreeNodeExpanded(root.get()));
    CHECK(!insp.isTreeNodeExpanded(branch.get()));
    CHECK(insp.visibleTreeRowCount() == 3);
    CHECK(insp.visibleTreeRowNode(0).get() == root.get());
    CHECK(insp.visibleTreeRowNode(1).get() == branch.get());
    CHECK(insp.visibleTreeRowNode(2).get() == hiddenNode.get());

    // Hide hidden nodes from the explorer
    insp.setShowHiddenNodes(false);
    CHECK(insp.visibleTreeRowCount() == 2);

    // Expand all -> reveals leaf
    insp.expandAllTreeNodes();
    CHECK(insp.visibleTreeRowCount() == 3);
    CHECK(insp.visibleTreeRowNode(2).get() == leaf.get());

    // Dynamic add + remove detected automatically on next frame
    auto extra = UI::Text::create("Dynamic");
    branch->addChild(extra);
    stepBoth(plat, appCtx, insp);
    CHECK(insp.visibleTreeRowCount() == 4);
    CHECK(insp.visibleTreeRowNode(3).get() == extra.get());

    branch->removeChild(extra.get());
    stepBoth(plat, appCtx, insp);
    CHECK(insp.visibleTreeRowCount() == 3);

    // Collapse all keeps only root row visible
    insp.collapseAllTreeNodes();
    stepBoth(plat, appCtx, insp);
    CHECK(insp.visibleTreeRowCount() == 1);
    CHECK(!insp.isTreeNodeExpanded(root.get()));

    insp.detach();
    appCtx.detachBackend();
}

TEST(Inspector_T1B, search_filters_by_tag_id_class_ref_and_preserves_expansion)
{
    InspectorTestPlatform plat;
    MockRenderer renderer;
    MockAssetProvider assets;
    UIContext appCtx;
    appCtx.attachBackend(&renderer, &plat, &assets);

    auto root = UI::VStack();
    root->size(Percent(100), Percent(100));

    auto panelA = UI::VStack();
    panelA->cls("panel-a");
    auto deepTarget = UI::Btn("Save", nullptr);
    deepTarget->setId("save-btn");
    deepTarget->setRef("primary-save");
    panelA->addChild(deepTarget);

    auto panelB = UI::VStack();
    panelB->cls("panel-b");
    auto other = UI::Text::create("Unrelated");
    panelB->addChild(other);

    root->addChild(panelA);
    root->addChild(panelB);
    appCtx.mount(root);

    InspectorConfig cfg;
    cfg.openOnAttach = true;
    Inspector insp(cfg);
    insp.attach(appCtx);
    stepBoth(plat, appCtx, insp);

    // Initially panelA is collapsed -> 3 rows (root, panelA, panelB)
    CHECK(insp.visibleTreeRowCount() == 3);
    CHECK(!insp.isTreeNodeExpanded(panelA.get()));

    // Case-insensitive search by @ref auto-shows ancestor chain (root -> panelA -> deepTarget)
    insp.setTreeSearchFilter("PRIMARY-SAVE");
    CHECK(insp.visibleTreeRowCount() == 3);
    CHECK(insp.visibleTreeRowNode(0).get() == root.get());
    CHECK(insp.visibleTreeRowNode(1).get() == panelA.get());
    CHECK(insp.visibleTreeRowNode(2).get() == deepTarget.get());

    // Search by #id
    insp.setTreeSearchFilter("#save-btn");
    CHECK(insp.visibleTreeRowCount() == 3);
    CHECK(insp.visibleTreeRowNode(2).get() == deepTarget.get());

    // Search by .class
    insp.setTreeSearchFilter(".panel-b");
    CHECK(insp.visibleTreeRowCount() == 2);
    CHECK(insp.visibleTreeRowNode(1).get() == panelB.get());

    // Clearing search restores original collapsed state of panelA
    insp.setTreeSearchFilter("");
    CHECK(!insp.isTreeNodeExpanded(panelA.get()));
    CHECK(insp.visibleTreeRowCount() == 3);

    insp.detach();
    appCtx.detachBackend();
}

TEST(Inspector_T1B, picker_auto_expands_ancestors_and_reveals_deep_node)
{
    InspectorTestPlatform plat;
    MockRenderer renderer;
    MockAssetProvider assets;
    UIContext appCtx;
    appCtx.attachBackend(&renderer, &plat, &assets);

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto outer = UI::VStack();
    outer->getInlineBase().position = Position::Absolute;
    outer->getInlineBase().left = Px(40);
    outer->getInlineBase().top = Px(40);
    outer->size(Px(220), Px(140));

    auto inner = UI::VStack();
    inner->size(Px(200), Px(100));

    auto deepLabel = UI::Text::create("Deep Node");
    deepLabel->size(Px(160), Px(40));

    inner->addChild(deepLabel);
    outer->addChild(inner);
    root->addChild(outer);
    appCtx.mount(root);

    Inspector insp;
    insp.attach(appCtx);
    stepBoth(plat, appCtx, insp);

    // Outer & inner start collapsed
    CHECK(!insp.isTreeNodeExpanded(outer.get()));
    CHECK(!insp.isTreeNodeExpanded(inner.get()));

    // Pick deepLabel in the scene
    insp.startPicking();
    plat.move({80.0f, 60.0f});
    stepBoth(plat, appCtx, insp);
    plat.pressLeft();
    stepBoth(plat, appCtx, insp);
    plat.releaseLeft();
    stepBoth(plat, appCtx, insp);

    CHECK(insp.selectedNode().get() == deepLabel.get());
    CHECK(insp.isTreeNodeExpanded(root.get()));
    CHECK(insp.isTreeNodeExpanded(outer.get()));
    CHECK(insp.isTreeNodeExpanded(inner.get()));
    CHECK(insp.visibleTreeRowCount() == 4);
    CHECK(insp.visibleTreeRowNode(3).get() == deepLabel.get());

    insp.detach();
    appCtx.detachBackend();
}

TEST(Inspector_T1B, clicking_and_hovering_tree_rows_updates_selection_and_hover_preview)
{
    InspectorTestPlatform plat;
    MockRenderer renderer;
    MockAssetProvider assets;
    UIContext appCtx;
    appCtx.attachBackend(&renderer, &plat, &assets);

    auto root = UI::VStack();
    root->size(Percent(100), Percent(100));
    auto childA = UI::Box();
    childA->setId("child-a");
    childA->size(Px(100), Px(40));
    auto childB = UI::Box();
    childB->setId("child-b");
    childB->size(Px(100), Px(40));
    root->addChild(childA);
    root->addChild(childB);
    appCtx.mount(root);

    InspectorConfig cfg;
    cfg.initialSize = 360.0f;
    cfg.openOnAttach = true;
    Inspector insp(cfg);
    insp.attach(appCtx);

    // Warm up 3 frames:
    // 1) app lays out root/children, 2) VirtualView materializes rows, 3) rows arrange their rects
    stepBoth(plat, appCtx, insp);
    stepBoth(plat, appCtx, insp);
    stepBoth(plat, appCtx, insp);

    // Locate the materialized row for childB inside the inspector's VirtualView
    auto inspRoot = insp.inspectorContext().mountedRoot();
    CHECK(inspRoot != nullptr);

    Layout *rowForB = nullptr;
    auto findVirtualView = [](auto &self, Layout *n) -> UI::VirtualView *
    {
        if (!n)
            return nullptr;
        if (auto *vv = dynamic_cast<UI::VirtualView *>(n))
            return vv;
        for (const auto &c : n->children)
            if (auto *found = self(self, c.get()))
                return found;
        return nullptr;
    };
    UI::VirtualView *vv = findVirtualView(findVirtualView, inspRoot);
    CHECK(vv != nullptr);
    CHECK(vv->children.size() >= 3);
    rowForB = vv->children[2].get(); // 0: root, 1: childA, 2: childB
    CHECK(rowForB->getRect().width > 0.0f);
    CHECK(rowForB->getRect().height > 0.0f);
    const Vec2 centerB = rowForB->getRect().center();

    // Hovering row B previews childB via hoveredNode()
    plat.move(centerB);
    stepBoth(plat, appCtx, insp);
    CHECK(insp.hoveredNode().get() == childB.get());

    // Clicking row B selects childB
    plat.pressLeft();
    stepBoth(plat, appCtx, insp);
    plat.releaseLeft();
    stepBoth(plat, appCtx, insp);
    CHECK(insp.selectedNode().get() == childB.get());

    // Moving pointer outside dock clears tree hover preview
    plat.move({100.0f, 100.0f});
    stepBoth(plat, appCtx, insp);
    CHECK(insp.hoveredNode() == nullptr);
    CHECK(insp.selectedNode().get() == childB.get());

    insp.detach();
    appCtx.detachBackend();
}

TEST(Inspector_T1C, matched_rules_sorted_by_specificity_and_computed_props_searchable)
{
    InspectorTestPlatform plat;
    MockRenderer renderer;
    MockAssetProvider assets;
    UIContext appCtx;
    appCtx.attachBackend(&renderer, &plat, &assets);

    ZMarkup::loadStyleString(R"zs(
        :root { --accent: #3B82F6; }
        Button { padding: 8px; background: #111111; }
        .primary { background: var(--accent); radius: 6px; }
        #hero-btn { opacity: 0.85; }
    )zs", appCtx.theme);

    auto root = UI::VStack();
    root->size(Percent(100), Percent(100));
    auto btn = UI::Btn("Go", nullptr);
    btn->cls("primary");
    btn->setId("hero-btn");
    root->addChild(btn);
    appCtx.mount(root);

    InspectorConfig cfg;
    cfg.openOnAttach = true;
    Inspector insp(cfg);
    insp.attach(appCtx);

    stepBoth(plat, appCtx, insp);
    insp.selectNode(btn);
    stepBoth(plat, appCtx, insp);

    // Matched rules ordered highest specificity first: #hero-btn (1.0.0) > .primary (0.1.0) > Button (0.0.1)
    const auto &rules = insp.inspectedMatchedRules();
    CHECK(rules.size() == 3);
    CHECK(rules[0].selector == "#hero-btn");
    CHECK(rules[0].specificity == "1.0.0");
    CHECK(rules[1].selector == ".primary");
    CHECK(rules[1].specificity == "0.1.0");
    CHECK(rules[2].selector == "Button");
    CHECK(rules[2].specificity == "0.0.1");

    // Default mode (showDefaultStyleProps == false) includes custom vars + non-default props only
    const size_t nonDefaultCount = insp.inspectedStyleProps().size();
    CHECK(nonDefaultCount > 0);
    CHECK(nonDefaultCount < propTable().size());
    CHECK(insp.inspectedStyleProps().front().isCustomProp);
    CHECK(insp.inspectedStyleProps().front().name == "--accent");

    // Showing all props includes every entry in propTable() + custom vars
    insp.setShowDefaultStyleProps(true);
    CHECK(insp.inspectedStyleProps().size() == propTable().size() + 1);

    // Search matches kebab-case, camelCase, custom vars, and values
    insp.setStyleSearchFilter("font-size");
    CHECK(insp.inspectedStyleProps().size() == 1);
    CHECK(insp.inspectedStyleProps()[0].name == "font-size");

    insp.setStyleSearchFilter("#3B82F6");
    CHECK(insp.inspectedStyleProps().size() >= 2); // --accent and background

    insp.setStyleSearchFilter("");
    insp.detach();
    appCtx.detachBackend();
}

TEST(Inspector_T1C, live_inline_style_edit_clear_and_error_reporting)
{
    InspectorTestPlatform plat;
    MockRenderer renderer;
    MockAssetProvider assets;
    UIContext appCtx;
    appCtx.attachBackend(&renderer, &plat, &assets);

    auto root = UI::VStack();
    root->size(Percent(100), Percent(100));
    auto box = UI::Box();
    box->size(Px(100), Px(60));
    root->addChild(box);
    appCtx.mount(root);

    InspectorConfig cfg;
    cfg.openOnAttach = true;
    Inspector insp(cfg);
    insp.attach(appCtx);
    insp.selectNode(box);
    stepBoth(plat, appCtx, insp);

    // Apply valid inline declarations (without trailing semicolon)
    std::string err;
    CHECK(insp.applyInlineStyle("background: #2563EB; padding: 14px; --custom-gap: 9px", &err));
    CHECK(err.empty());
    stepBoth(plat, appCtx, insp);

    CHECK((box->getStyle().background == Color{0x25, 0x63, 0xEB, 0xFF}));
    CHECK(box->getStyle().padding.top == Px(14.0f));
    CHECK(box->getStyle().customProps.contains("--custom-gap"));

    // Invalid property rejected cleanly in strict mode with diagnostic message
    CHECK(!insp.applyInlineStyle("backgrnd: #FF0000", &err));
    CHECK(!err.empty());

    // Clearing inline property restores default
    CHECK(insp.clearInlineStyleProp("background"));
    CHECK(insp.clearInlineStyleProp("--custom-gap"));
    stepBoth(plat, appCtx, insp);
    CHECK(box->getStyle().background == Colors::Blank);
    CHECK(!box->getStyle().customProps.contains("--custom-gap"));

    insp.detach();
    appCtx.detachBackend();
}

TEST(Inspector_T1C, live_quick_toggles_opacity_and_class_editing)
{
    InspectorTestPlatform plat;
    MockRenderer renderer;
    MockAssetProvider assets;
    UIContext appCtx;
    appCtx.attachBackend(&renderer, &plat, &assets);

    ZMarkup::loadStyleString(".highlight { background: #10B981; }", appCtx.theme);

    auto root = UI::VStack();
    root->size(Percent(100), Percent(100));
    auto box = UI::Box();
    box->size(Px(100), Px(60));
    root->addChild(box);
    appCtx.mount(root);

    InspectorConfig cfg;
    cfg.openOnAttach = true;
    Inspector insp(cfg);
    insp.attach(appCtx);
    insp.selectNode(box);
    stepBoth(plat, appCtx, insp);

    // Toggle visible & enabled
    CHECK(insp.toggleSelectedVisible());
    CHECK(!box->isVisible());
    CHECK(insp.toggleSelectedVisible());
    CHECK(box->isVisible());

    CHECK(insp.toggleSelectedEnabled());
    CHECK(!box->getEnabled());
    CHECK(insp.toggleSelectedEnabled());
    CHECK(box->getEnabled());

    // Live opacity edit
    CHECK(insp.setSelectedOpacity(0.4f));
    stepBoth(plat, appCtx, insp);
    CHECK_NEAR(box->getStyle().opacity, 0.4f, 0.01f);

    // Add & remove CSS class -> updates matched rules and computed background
    CHECK(insp.addClassToSelected("highlight"));
    stepBoth(plat, appCtx, insp);
    CHECK(box->hasClass("highlight"));
    CHECK((box->getStyle().background == Color{0x10, 0xB9, 0x81, 0xFF}));
    CHECK(insp.inspectedMatchedRules().size() == 1);

    CHECK(insp.removeClassFromSelected("highlight"));
    stepBoth(plat, appCtx, insp);
    CHECK(!box->hasClass("highlight"));
    CHECK(box->getStyle().background == Colors::Blank);
    CHECK(insp.inspectedMatchedRules().empty());

    insp.detach();
    appCtx.detachBackend();
}

TEST(Inspector_T1D, perf_stats_tracks_frame_times_p95_node_counts_and_resets)
{
    InspectorTestPlatform plat;
    MockRenderer renderer;
    MockAssetProvider assets;
    UIContext appCtx;
    appCtx.attachBackend(&renderer, &plat, &assets);

    auto root = UI::VStack();
    root->size(Percent(100), Percent(100));
    auto visibleChild = UI::Box();
    visibleChild->size(Px(80), Px(40));
    auto hiddenChild = UI::Box();
    hiddenChild->setVisible(false);
    root->addChild(visibleChild);
    root->addChild(hiddenChild);
    appCtx.mount(root);

    InspectorConfig cfg;
    cfg.openOnAttach = false; // starts closed, still collects frame samples
    Inspector insp(cfg);
    insp.attach(appCtx);

    stepBoth(plat, appCtx, insp, 0.010f); // 10 ms
    stepBoth(plat, appCtx, insp, 0.020f); // 20 ms
    stepBoth(plat, appCtx, insp, 0.030f); // 30 ms

    const auto &st = insp.perfStats();
    CHECK(st.sampleCount == 3);
    CHECK_NEAR(st.minFrameMs, 10.0f, 0.1f);
    CHECK_NEAR(st.avgFrameMs, 20.0f, 0.1f);
    CHECK_NEAR(st.maxFrameMs, 30.0f, 0.1f);
    CHECK_NEAR(st.lastFrameMs, 30.0f, 0.1f);
    CHECK_NEAR(st.fps, 50.0f, 0.5f);

    // Opening inspector updates tree node counts & renders the graph
    insp.open();
    stepBoth(plat, appCtx, insp, 0.016f);
    CHECK(insp.perfStats().totalNodes == 3);
    CHECK(insp.perfStats().visibleNodes == 2);

    insp.resetPerfHistory();
    CHECK(insp.perfStats().sampleCount == 0);
    CHECK_NEAR(insp.perfStats().avgFrameMs, 0.0f, 0.01f);

    insp.detach();
    appCtx.detachBackend();
}

TEST(Inspector_T1D, diagnostic_sink_captures_and_filters_by_severity_and_query)
{
    InspectorTestPlatform plat;
    MockRenderer renderer;
    MockAssetProvider assets;
    UIContext appCtx;
    appCtx.attachBackend(&renderer, &plat, &assets);

    auto root = UI::VStack();
    root->size(Percent(100), Percent(100));
    appCtx.mount(root);

    InspectorConfig cfg;
    cfg.openOnAttach = true;
    Inspector insp(cfg);
    insp.attach(appCtx);

    // Feed real ZStyle parser warning + error directly into inspector.diagnosticSink()
    ZMarkup::loadStyleString("Button { colr: #FF0000; }", appCtx.theme, "app.zstyle", &insp.diagnosticSink());
    ZMarkup::loadStyleString("Button { background: #123456;", appCtx.theme, "broken.zstyle", &insp.diagnosticSink());
    insp.addDiagnostic(makeDiagnostic(
        DiagnosticCode::UnusedVariable,
        DiagnosticSeverity::Info,
        {"tokens.zstyle", 2, 1, 8},
        "Custom property '--unused' is never referenced"));

    CHECK(insp.diagnosticCount() >= 3);
    CHECK(insp.diagnosticSink().hasErrors());

    // Filter to errors only
    insp.setDiagSeverityFilter(/*err=*/true, /*warn=*/false, /*info=*/false);
    CHECK(insp.filteredDiagnosticCount() >= 1);
    for (const auto &d : insp.filteredDiagnostics())
        CHECK(d.severity == DiagnosticSeverity::Error);

    // Filter to warnings + query "colr"
    insp.setDiagSeverityFilter(/*err=*/false, /*warn=*/true, /*info=*/false);
    insp.setDiagSearchFilter("colr");
    CHECK(insp.filteredDiagnosticCount() == 1);
    CHECK(insp.filteredDiagnostics()[0].code == DiagnosticCode::UnknownProperty);

    // Filter to info + query "tokens.zstyle"
    insp.setDiagSeverityFilter(/*err=*/false, /*warn=*/false, /*info=*/true);
    insp.setDiagSearchFilter("tokens.zstyle");
    CHECK(insp.filteredDiagnosticCount() == 1);
    CHECK(insp.filteredDiagnostics()[0].severity == DiagnosticSeverity::Info);

    // Render one frame with Diag tab active/populated and verify clearDiagnostics()
    stepBoth(plat, appCtx, insp);
    insp.clearDiagnostics();
    CHECK(insp.diagnosticCount() == 0);
    CHECK(insp.filteredDiagnosticCount() == 0);

    insp.detach();
    appCtx.detachBackend();
}

#endif // ZENITUI_HAS_INSPECTOR