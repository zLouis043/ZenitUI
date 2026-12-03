#include "TestFramework.hpp"
#include "ZenitUI.hpp"

using namespace ZenitUI;

TEST(TabView, imperative_add_switch_rename_and_remove)
{
    auto tv = UI::TabView::create();
    CHECK(tv->tabCount() == 0);
    CHECK(tv->getActiveTab() == -1);

    int lastEvent = -1;
    int eventCount = 0;
    tv->onTabChanged = [&](int idx)
    {
        lastEvent = idx;
        ++eventCount;
    };

    auto p0 = tv->addTab("General", UI::Label("Gen"));
    auto p1 = tv->addTab("Audio", UI::Label("Aud"));
    auto p2 = tv->addTab("Video", UI::Label("Vid"));

    CHECK(tv->tabCount() == 3);
    CHECK(tv->getActiveTab() == 0);
    CHECK(p0->isVisible());
    CHECK(!p1->isVisible());
    CHECK(!p2->isVisible());
    CHECK(tv->tabButton(0)->getChecked());
    CHECK(!tv->tabButton(1)->getChecked());

    tv->setActiveTab(2, /*notify=*/true);
    CHECK(tv->getActiveTab() == 2);
    CHECK(lastEvent == 2);
    CHECK(eventCount == 1);
    CHECK(!p0->isVisible());
    CHECK(p2->isVisible());
    CHECK(tv->tabButton(2)->getChecked());

    tv->setTabTitle(1, "Sound");
    CHECK(tv->getTabTitle(1) == "Sound");
    CHECK(tv->tabButton(1)->text() == "Sound");

    // Removing a tab before active shifts activeIndex_ down cleanly
    CHECK(tv->removeTab(0));
    CHECK(tv->tabCount() == 2);
    CHECK(tv->getActiveTab() == 1);
    CHECK(tv->getTabTitle(1) == "Video");
    CHECK(p2->isVisible());

    // Removing the active last tab clamps to the new last tab
    CHECK(tv->removeTab(1));
    CHECK(tv->tabCount() == 1);
    CHECK(tv->getActiveTab() == 0);
    CHECK(p1->isVisible());
}

TEST(TabView, tab_bar_position_top_and_bottom)
{
    UIContext ctx;
    ctx.viewport = {400.0f, 300.0f};

    auto tv = UI::TabView::create(0, UI::TabBarPosition::Top);
    tv->setSize(Px(400.0f), Px(300.0f));
    tv->addTab("One", UI::Box());
    tv->addTab("Two", UI::Box());

    ctx.mount(tv);
    ctx.runFrame(0.016f);

    CHECK(tv->tabBar()->getRect().y < tv->contentHost()->getRect().y);

    tv->setTabBarPosition(UI::TabBarPosition::Bottom);
    ctx.runFrame(0.016f);

    CHECK(tv->tabBar()->getRect().y > tv->contentHost()->getRect().y);
}

TEST(TabView, keyboard_navigation_skips_disabled_tabs)
{
    UIContext ctx;
    ctx.viewport = {400.0f, 300.0f};

    auto tv = UI::TabView::create();
    tv->setSize(Px(400.0f), Px(300.0f));
    tv->addTab("First", UI::Box());
    tv->addTab("Disabled", UI::Box());
    tv->addTab("Last", UI::Box());
    tv->setTabEnabled(1, false);

    ctx.mount(tv);
    ctx.runFrame(0.016f);

    CHECK(!tv->tabButton(1)->getEnabled());

    // Focus first tab button and press Right -> skips disabled tab 1 to tab 2
    ctx.requestFocus(tv->tabButton(0));
    ctx.inputEvents.keys.push_back(Key::Right);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();

    CHECK(tv->getActiveTab() == 2);
    CHECK(ctx.hasFocus(tv->tabButton(2).get()));

    // Press Left -> skips disabled tab 1 back to tab 0
    ctx.inputEvents.keys.push_back(Key::Left);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();

    CHECK(tv->getActiveTab() == 0);
    CHECK(ctx.hasFocus(tv->tabButton(0).get()));
    
    // End / Home jump to outer enabled tabs
    ctx.inputEvents.keys.push_back(Key::End);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    CHECK(tv->getActiveTab() == 2);

    ctx.inputEvents.keys.push_back(Key::Home);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    CHECK(tv->getActiveTab() == 0);
}

TEST(TabView, zmarkup_declarative_tabs_and_initial_selection)
{
    UIContext ctx;
    ctx.viewport = {400.0f, 300.0f};

    CollectingDiagnosticSink sink;
    auto ui = ZMarkup::build(
        "TabView@tv selected=\"1\" position=\"bottom\" {\n"
        "  Tab@t0 title=\"General\" {\n"
        "    Text \"Page 0\"\n"
        "  }\n"
        "  Tab@t1 title=\"Audio\" {\n"
        "    Text \"Page 1\"\n"
        "  }\n"
        "}",
        &sink);
    CHECK(sink.diagnostics().empty());

    auto tv = ui.ref<UI::TabView>("tv");
    auto t0 = ui.ref<UI::Tab>("t0");
    auto t1 = ui.ref<UI::Tab>("t1");
    CHECK(tv != nullptr && t0 != nullptr && t1 != nullptr);
    CHECK(tv->tabCount() == 2);
    CHECK(tv->getActiveTab() == 1);
    CHECK(tv->getTabBarPosition() == UI::TabBarPosition::Bottom);

    ctx.mount(ui.root());
    ctx.runFrame(0.016f);

    CHECK(!t0->isVisible());
    CHECK(t1->isVisible());
    CHECK(tv->tabButton(1)->getChecked());

    // Trigger click on tab 0 button
    int selectedFromCb = -1;
    tv->onTabChanged = [&](int idx) { selectedFromCb = idx; };
    tv->tabButton(0)->onClick();

    CHECK(tv->getActiveTab() == 0);
    CHECK(selectedFromCb == 0);
    CHECK(t0->isVisible());
    CHECK(!t1->isVisible());
}