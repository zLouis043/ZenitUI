#include "TestFramework.hpp"
#include "ZenitUI.hpp"

using namespace ZenitUI;

TEST(Table, columns_sorting_selection_and_inline_rows)
{
    UIContext ctx;
    ctx.viewport = {500.0f, 300.0f};

    auto tbl = UI::Table::create(30.0f, 32.0f);
    tbl->setSize(Px(500.0f), Px(300.0f));
    tbl->addColumn("Name", 200.0f, /*sortable=*/true);
    tbl->addColumn("Size", 100.0f, /*sortable=*/true, /*resizable=*/true, Align::End);
    tbl->addColumn("Notes", 150.0f, /*sortable=*/false);

    tbl->setRows({
        {"Alpha.png", "12 KB", "Texture"},
        {"Beta.ogg", "420 KB", "Audio"},
        {"Gamma.json", "4 KB", "Data"},
    });

    int sortCol = -1;
    UI::SortDirection sortDir = UI::SortDirection::None;
    int selected = -1;
    tbl->onSortChanged = [&](int c, UI::SortDirection d)
    {
        sortCol = c;
        sortDir = d;
    };
    tbl->onSelectionChanged = [&](int r) { selected = r; };

    ctx.mount(tbl);
    ctx.runFrame(0.016f);

    CHECK(tbl->columnCount() == 3);
    CHECK(tbl->getRowCount() == 3);
    CHECK(tbl->headerButton(0)->text() == "Name");

    // Click sortable header -> Ascending -> Descending -> None
    tbl->headerButton(0)->onClick();
    CHECK(sortCol == 0 && sortDir == UI::SortDirection::Ascending);
    CHECK(tbl->headerButton(0)->text() == "Name ^");

    tbl->headerButton(0)->onClick();
    CHECK(sortCol == 0 && sortDir == UI::SortDirection::Descending);
    CHECK(tbl->headerButton(0)->text() == "Name v");

    tbl->headerButton(0)->onClick();
    CHECK(sortCol == -1 && sortDir == UI::SortDirection::None);
    CHECK(tbl->headerButton(0)->text() == "Name");

    // Non-sortable header does not fire onSortChanged
    tbl->headerButton(2)->onClick();
    CHECK(sortCol == -1 && sortDir == UI::SortDirection::None);

    // Selection updates :checked on materialized row
    tbl->selectRow(1, /*notify=*/true);
    CHECK(selected == 1);
    CHECK(tbl->getSelectedRow() == 1);
    CHECK(tbl->body()->children.size() == 3);
    CHECK(tbl->body()->children[1]->getChecked());
}

TEST(Table, column_resize_drag_and_min_width_clamping)
{
    UIContext ctx;
    ctx.viewport = {600.0f, 300.0f};

    auto tbl = UI::Table::create();
    tbl->setSize(Px(600.0f), Px(300.0f));
    tbl->addColumn("Name", 150.0f, false, true, Align::Start, /*minWidth=*/80.0f);
    tbl->addColumn("Type", 120.0f, false, true, Align::Start, /*minWidth=*/60.0f);
    tbl->setRowCount(2);

    int resizedCol = -1;
    float resizedWidth = 0.0f;
    tbl->onColumnResized = [&](int c, float w)
    {
        resizedCol = c;
        resizedWidth = w;
    };

    ctx.mount(tbl);
    ctx.runFrame(0.016f);

    auto handle = tbl->resizeHandle(0);
    CHECK(handle != nullptr);
    const Rect hr = handle->getRect();
    const Vec2 startPos = {hr.x + hr.width * 0.5f, hr.y + hr.height * 0.5f};

    // Press on resize handle
    ctx.pointer.pos = startPos;
    ctx.pointer[MouseButton::Left].pressed = true;
    ctx.pointer[MouseButton::Left].down = true;
    ctx.runFrame(0.016f);

    // Drag +60px to the right
    ctx.pointer[MouseButton::Left].pressed = false;
    ctx.pointer.pos = {startPos.x + 60.0f, startPos.y};
    ctx.runFrame(0.016f);

    CHECK(resizedCol == 0);
    CHECK_NEAR(resizedWidth, 210.0f, 1e-2f);
    CHECK_NEAR(tbl->getColumnWidth(0), 210.0f, 1e-2f);

    // Drag far left -> clamps to minWidth (80px)
    ctx.pointer.pos = {startPos.x - 200.0f, startPos.y};
    ctx.runFrame(0.016f);
    CHECK_NEAR(tbl->getColumnWidth(0), 80.0f, 1e-2f);

    // Release pointer -> ends drag cleanly
    ctx.pointer[MouseButton::Left].down = false;
    ctx.pointer[MouseButton::Left].released = true;
    ctx.runFrame(0.016f);
    ctx.pointer[MouseButton::Left].released = false;

    ctx.pointer.pos = {startPos.x + 120.0f, startPos.y};
    ctx.runFrame(0.016f);
    CHECK_NEAR(tbl->getColumnWidth(0), 80.0f, 1e-2f);
}

TEST(Table, virtualization_10k_rows_and_keyboard_navigation)
{
    UIContext ctx;
    ctx.viewport = {480.0f, 240.0f};

    auto tbl = UI::Table::create(24.0f, 30.0f);
    tbl->setSize(Px(480.0f), Px(240.0f));
    tbl->addColumn("ID", 80.0f);
    tbl->addColumn("Label", 200.0f);
    tbl->setRowCount(10000);
    tbl->setCellTextProvider([](int row, int col)
                             { return col == 0 ? std::to_string(row) : ("Row " + std::to_string(row)); });

    int activated = -1;
    tbl->onRowActivated = [&](int r) { activated = r; };

    ctx.mount(tbl);
    ctx.runFrame(0.016f);

    // Only visible rows + overscan are materialized out of 10,000
    CHECK(tbl->body()->children.size() > 0);
    CHECK(tbl->body()->children.size() < 40);

    ctx.requestFocus(tbl);

    ctx.inputEvents.keys.push_back(Key::Down);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    CHECK(tbl->getSelectedRow() == 0);

    ctx.inputEvents.keys.push_back(Key::Down);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    CHECK(tbl->getSelectedRow() == 1);

    ctx.inputEvents.keys.push_back(Key::End);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    CHECK(tbl->getSelectedRow() == 9999);

    ctx.inputEvents.keys.push_back(Key::Enter);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    CHECK(activated == 9999);

    ctx.inputEvents.keys.push_back(Key::Home);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    CHECK(tbl->getSelectedRow() == 0);
}

TEST(Table, zmarkup_columns_custom_cell_factory_and_horizontal_header_sync)
{
    UIContext ctx;
    ctx.viewport = {300.0f, 200.0f};

    CollectingDiagnosticSink sink;
    auto ui = ZMarkup::build(R"zm(
        Table@tbl row-height="28" header-height="30" width="300px" height="200px" {
            TableColumn title="Asset" id="asset" width="220" min-width="90" sortable="true"
            TableColumn title="Kind"  id="kind"  width="180" align="center" resizable="false"
            TableColumn title="Bytes" id="bytes" width="160" align="end" sortable="true"
        }
    )zm",
                             ctx, &sink);
    CHECK(sink.diagnostics().empty());

    auto tbl = ui.ref<UI::Table>("tbl");
    CHECK(tbl != nullptr);
    tbl->setRowCount(5);

    int factoryCalls = 0;
    tbl->setCellFactory([&](int row, int col) -> std::shared_ptr<Layout>
                        {
                            if (col == 1)
                            {
                                ++factoryCalls;
                                return UI::Label("CUSTOM-" + std::to_string(row));
                            }
                            return nullptr;
                        });
    tbl->setCellTextProvider([](int row, int col)
                             { return std::to_string(row) + ":" + std::to_string(col); });

    ctx.mount(ui.root());
    ctx.runFrame(0.016f);

    CHECK(tbl->columnCount() == 3);
    CHECK(tbl->columns()[0].id == "asset");
    CHECK(tbl->columns()[1].align == Align::Center);
    CHECK(tbl->columns()[2].align == Align::End);
    CHECK(tbl->resizeHandle(1) == nullptr);
    CHECK_NEAR(tbl->totalColumnsWidth(), 560.0f, 1e-3f);
    CHECK(factoryCalls > 0);

    // Scrolling body horizontally shifts sticky headerRow_ by the exact same offset
    tbl->body()->scrollToX(80.0f);
    ctx.runFrame(0.016f);
    CHECK_NEAR(tbl->headerRow()->getRect().x, tbl->headerBar()->getRect().x - 80.0f, 1.0f);
}

TEST(Table, horizontal_scroll_past_viewport_width_keeps_rows_visible_and_clickable)
{
    UIContext ctx;
    ctx.viewport = {250.0f, 200.0f};

    auto tbl = UI::Table::create(28.0f, 30.0f);
    tbl->setSize(Px(250.0f), Px(200.0f));
    tbl->addColumn("A", 200.0f);
    tbl->addColumn("B", 200.0f);
    tbl->addColumn("C", 300.0f); // total = 700px (> 2 * viewportWidth)
    tbl->setRowCount(5);
    tbl->setCellTextProvider([](int r, int c) { return std::to_string(r) + "," + std::to_string(c); });

    ctx.mount(tbl);
    ctx.runFrame(0.016f);

    // Scroll right past the entire viewport width (350px > 250px)
    tbl->body()->scrollToX(350.0f);
    ctx.runFrame(0.016f);

    CHECK(!tbl->body()->children.empty());
    const Rect bodyRect = tbl->body()->getRect();
    const Rect row0 = tbl->body()->children[0]->getRect();

    // Row spans full 700px column width and still intersects the visible body viewport
    CHECK_NEAR(row0.width, 700.0f, 1.0f);
    CHECK(row0.x + row0.width > bodyRect.x + bodyRect.width - 1.0f);

    // Clicking on the scrolled-in right column still hits and selects row 0
    ctx.pointer.pos = {bodyRect.x + 120.0f, row0.y + row0.height * 0.5f};
    ctx.pointer[MouseButton::Left].pressed = true;
    ctx.pointer[MouseButton::Left].down = true;
    ctx.runFrame(0.016f);
    ctx.pointer[MouseButton::Left].pressed = false;
    ctx.pointer[MouseButton::Left].down = false;
    ctx.pointer[MouseButton::Left].released = true;
    ctx.runFrame(0.016f);

    CHECK(tbl->getSelectedRow() == 0);
}