#include "TestFramework.hpp"
#include "ZenitUI.hpp"

using namespace ZenitUI;

TEST(MenuBar, open_toggle_switch_and_trigger_closes_hierarchy)
{
    UIContext ctx;
    ctx.viewport = {640.0f, 480.0f};

    auto bar = UI::MenuBar::create();
    int saveCount = 0;
    bool gridVisible = true;
    int lastOpened = -1;
    int lastClosed = -1;

    bar->onMenuOpened = [&](int idx) { lastOpened = idx; };
    bar->onMenuClosed = [&](int idx) { lastClosed = idx; };

    bar->addMenu("File", {
        UI::MenuEntry::action("New", nullptr, "Ctrl+N"),
        UI::MenuEntry::action("Save", [&]() { ++saveCount; }, "Ctrl+S"),
        UI::MenuEntry::separator(),
        UI::MenuEntry::action("Disabled", nullptr, "", /*enabled=*/false)
    });
    bar->addMenu("View", {
        UI::MenuEntry::checkbox("Show Grid", true, [&](bool v) { gridVisible = v; }, "G")
    });

    ctx.mount(bar);
    ctx.runFrame(0.016f);

    CHECK(bar->menuCount() == 2);
    CHECK(!bar->isMenuOpen());
    CHECK(bar->menuButton(0)->text() == "File");
    CHECK(bar->menuButton(1)->text() == "View");

    // Click File button opens menu 0
    bar->menuButton(0)->onClick();
    ctx.runFrame(0.016f);
    CHECK(bar->getOpenMenuIndex() == 0);
    CHECK(lastOpened == 0);
    CHECK(bar->menuAt(0)->isOpen());
    CHECK(bar->menuButton(0)->getChecked());

    // Trigger Save -> callback fires and closes menu bar
    bar->menuAt(0)->items()[1]->trigger();
    CHECK(saveCount == 1);
    CHECK(!bar->isMenuOpen());
    CHECK(lastClosed == 0);

    // Open View and toggle checkbox item
    bar->openMenu(1);
    ctx.runFrame(0.016f);
    auto gridItem = bar->menuAt(1)->items()[0];
    CHECK(gridItem->isCheckable());
    CHECK(gridItem->isItemChecked());
    gridItem->trigger();
    CHECK(!gridVisible);
    CHECK(!gridItem->isItemChecked());
    CHECK(!bar->isMenuOpen());
}

TEST(MenuBar, keyboard_navigation_submenus_and_menubar_switching)
{
    UIContext ctx;
    ctx.viewport = {640.0f, 480.0f};

    auto bar = UI::MenuBar::create();
    int exportPngCount = 0;

    bar->addMenu("File", {
        UI::MenuEntry::action("Open", nullptr, "Ctrl+O"),
        UI::MenuEntry::submenu("Export", {
            UI::MenuEntry::action("PNG", [&]() { ++exportPngCount; }),
            UI::MenuEntry::action("SVG", nullptr)
        })
    });
    bar->addMenu("Edit", {
        UI::MenuEntry::action("Undo", nullptr, "Ctrl+Z")
    });

    ctx.mount(bar);
    ctx.runFrame(0.016f);

    // Open File menu and navigate with keyboard
    bar->openMenu(0);
    ctx.runFrame(0.016f);

    // Down -> Open (idx 0), Down -> Export (idx 1)
    ctx.inputEvents.keys.push_back(Key::Down);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    CHECK(bar->menuAt(0)->getHighlightedIndex() == 0);

    ctx.inputEvents.keys.push_back(Key::Down);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    CHECK(bar->menuAt(0)->getHighlightedIndex() == 1);

    // Right -> opens Export submenu and highlights PNG (idx 0)
    ctx.inputEvents.keys.push_back(Key::Right);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    auto sub = bar->menuAt(0)->activeSubmenu();
    CHECK(sub != nullptr && sub->isOpen());
    CHECK(sub->getHighlightedIndex() == 0);

    // Left -> closes Export submenu, keeps File menu open
    ctx.inputEvents.keys.push_back(Key::Left);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    CHECK(!sub->isOpen());
    CHECK(bar->menuAt(0)->isOpen());

    // Re-open submenu and press Enter -> triggers PNG and closes everything
    ctx.inputEvents.keys.push_back(Key::Right);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    ctx.inputEvents.keys.push_back(Key::Enter);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    CHECK(exportPngCount == 1);
    CHECK(!bar->isMenuOpen());

    // Open File at idx 0 (non-submenu) and press Right -> switches to Edit menu
    bar->openMenu(0, /*highlightFirst=*/true);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.push_back(Key::Right);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    CHECK(bar->getOpenMenuIndex() == 1);
    CHECK(bar->menuAt(1)->isOpen());
}

TEST(MenuBar, structured_context_menu_and_zmarkup_declaration)
{
    UIContext ctx;
    ctx.viewport = {640.0f, 480.0f};

    // 1. Standalone structured ContextMenu(std::vector<MenuEntry>)
    int copyHits = 0;
    auto root = UI::VStack();
    auto ctxMenu = UI::ContextMenu({
        UI::MenuEntry::action("Copy", [&]() { ++copyHits; }, "Ctrl+C"),
        UI::MenuEntry::separator(),
        UI::MenuEntry::submenu("More", {
            UI::MenuEntry::action("Inspect", nullptr)
        })
    });
    root->addChild(ctxMenu);

    ctx.mount(root);
    ctxMenu->openAt({100.0f, 120.0f});
    ctx.runFrame(0.016f);
    CHECK(ctxMenu->isOpen());
    ctxMenu->items()[0]->trigger();
    CHECK(copyHits == 1);
    CHECK(!ctxMenu->isOpen());

    // 2. ZMarkup declarative MenuBar + nested submenu + onClickRef compatibility
    CollectingDiagnosticSink sink;
    auto ui = ZMarkup::build(
        "MenuBar@bar {\n"
        "  Menu title=\"File\" {\n"
        "    MenuItem@save label=\"Save\" shortcut=\"Ctrl+S\" value=\"save\"\n"
        "    MenuSeparator\n"
        "    MenuItem@recent label=\"Recent\" {\n"
        "      MenuItem@r1 \"Campaign.json\"\n"
        "    }\n"
        "  }\n"
        "  Menu title=\"View\" {\n"
        "    MenuItem@snap label=\"Snap\" checkable=\"true\" checked=\"true\"\n"
        "  }\n"
        "}",
        &sink);
    CHECK(sink.diagnostics().empty());

    int refClicks = 0;
    ui.onClickRef("save", [&]() { ++refClicks; });

    auto bar = ui.ref<UI::MenuBar>("bar");
    auto save = ui.ref<UI::MenuItem>("save");
    auto recent = ui.ref<UI::MenuItem>("recent");
    auto snap = ui.ref<UI::MenuItem>("snap");
    CHECK(bar != nullptr && save != nullptr && recent != nullptr && snap != nullptr);
    CHECK(bar->menuCount() == 2);
    CHECK(save->getShortcut() == "Ctrl+S");
    CHECK(snap->isCheckable() && snap->isItemChecked());

    UIContext ctx2;
    ctx2.viewport = {640.0f, 480.0f};
    ctx2.mount(ui.root());
    ctx2.runFrame(0.016f);

    CHECK(recent->hasSubmenu());
    bar->openMenu(0);
    ctx2.runFrame(0.016f);
    save->trigger();
    CHECK(refClicks == 1);
    CHECK(!bar->isMenuOpen());
}