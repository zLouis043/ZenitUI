#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "ZMarkup.hpp"
#include "ZenitUIComponents.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace ZenitUI;
using namespace ZenitUI::Test;
using namespace ZenitUI::UI;

namespace
{
    void registerRowPrefab(UIContext &ctx, const std::string &name = "VListRow")
    {
        ZMarkup::registerPrefab(ctx, name, R"(
            HStack.vlist-row {
                Text@lbl ""
            }
        )");
    }
} // namespace

TEST(VirtualList, item_count_and_row_height_accessors)
{
    Env env;
    auto vl = VirtualList::create("VListRow", 100, 24.0f);
    CHECK(vl->getItemCount() == 100);
    CHECK_NEAR(vl->getRowHeight(), 24.0f, 1e-4f);

    vl->setItemCount(50);
    CHECK(vl->getItemCount() == 50);
    vl->setItemCount(-10);
    CHECK(vl->getItemCount() == 0);

    vl->setRowHeight(40.0f);
    CHECK_NEAR(vl->getRowHeight(), 40.0f, 1e-4f);
    vl->setRowHeight(0.0f);
    CHECK_NEAR(vl->getRowHeight(), 1.0f, 1e-4f);
}

TEST(VirtualList, zero_and_one_item_lists)
{
    Env env;
    registerRowPrefab(env.ctx);

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto vl = VirtualList::create("VListRow", 0, 24.0f);
    vl->size(Px(300), Px(240));
    root->addChild(vl);

    env.frame(root);
    CHECK(vl->getFirstVisibleRow() == -1);
    CHECK(vl->getLastVisibleRow() == -1);
    CHECK(vl->children.empty());

    vl->setItemCount(1);
    env.frame(root);
    CHECK(vl->getFirstVisibleRow() == 0);
    CHECK(vl->getLastVisibleRow() == 0);
    CHECK(vl->children.size() == 1);
}

TEST(VirtualList, scroll_content_size_and_visible_range)
{
    Env env;
    registerRowPrefab(env.ctx);

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto vl = VirtualList::create("VListRow", 100, 24.0f);
    vl->size(Px(300), Px(240));
    root->addChild(vl);

    env.frame(root);
    CHECK_NEAR(vl->getMaxScrollY(), 2160.0f, 1.0f);
    CHECK(vl->getFirstVisibleRow() == 0);
    CHECK(vl->getLastVisibleRow() == 9);

    vl->scrollToRow(10);
    env.frame(root);
    env.frame(root);
    CHECK(vl->getFirstVisibleRow() == 10);
    CHECK(vl->getLastVisibleRow() == 19);

    // Scrolling past the end clamps to maxScrollY -> firstVisible = 90.
    vl->scrollToY(999999.0f);
    env.frame(root);
    env.frame(root);
    CHECK(vl->getFirstVisibleRow() == 90);
    CHECK(vl->getLastVisibleRow() == 99);
}

TEST(VirtualList, recycling_bounds_row_creations_across_10k_scroll)
{
    Env env;
    registerRowPrefab(env.ctx);

    int createdCount = 0;
    std::vector<int> boundIndices;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    // Viewport 240 / rowHeight 24 = 10 visible + 2 * 2 buffer = max 14 rows created.
    auto vl = VirtualList::create("VListRow", 10000, 24.0f);
    vl->size(Px(300), Px(240));
    vl->onRowCreated = [&](Layout *) { ++createdCount; };
    vl->onBindRow = [&](int idx, Layout *) { boundIndices.push_back(idx); };
    root->addChild(vl);

    env.frame(root);
    CHECK(createdCount == 12); // [0..11] at top

    // Jump to middle: window [498..511] = 14 rows -> only 2 new rows allocated, 12 recycled.
    vl->scrollToRow(500);
    env.frame(root);
    env.frame(root);
    CHECK(createdCount == 14);
    CHECK(vl->activeRowCount() == 14);

    // Jump repeatedly across the 10,000-row range: ZERO additional row creations!
    for (int target : {1000, 2500, 7500, 9980, 0, 500})
    {
        vl->scrollToRow(target);
        env.frame(root);
        env.frame(root);
    }
    CHECK(createdCount == 14);
    CHECK(vl->activeRowCount() + vl->pooledRowCount() == 14);
}

TEST(VirtualList, scrolled_out_and_back_rebinds_index)
{
    Env env;
    registerRowPrefab(env.ctx);

    int bindRow0Count = 0;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto vl = VirtualList::create("VListRow", 200, 24.0f);
    vl->size(Px(300), Px(240));
    vl->onBindRow = [&](int idx, Layout *)
    {
        if (idx == 0)
            ++bindRow0Count;
    };
    root->addChild(vl);

    env.frame(root);
    CHECK(bindRow0Count == 1);

    vl->scrollToRow(50);
    env.frame(root);
    env.frame(root);

    vl->scrollToRow(0);
    env.frame(root);
    env.frame(root);
    CHECK(bindRow0Count == 2);
}

TEST(VirtualList, hover_during_recycling_fires_exit_on_old_and_enter_on_new)
{
    Env env;
    registerRowPrefab(env.ctx);

    std::vector<int> entered;
    std::vector<int> exited;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto vl = VirtualList::create("VListRow", 100, 24.0f);
    vl->size(Px(300), Px(240));
    vl->onBindRow = [&](int idx, Layout *row)
    {
        row->setInteractive(true);
        row->setBlocksRaycast(true);
        row->onHoverEnter = [&entered, idx]() { entered.push_back(idx); };
        row->onHoverExit = [&exited, idx]() { exited.push_back(idx); };
    };
    root->addChild(vl);

    env.frame(root);

    // Hover row 0 at (50, 12).
    env.platform.moveMouse({50, 12});
    env.frame(root);
    CHECK(entered.size() == 1);
    CHECK(entered[0] == 0);
    CHECK(exited.empty());

    // Scroll so row 0 is recycled out and row 20 lands under (50, 12).
    vl->scrollToRow(20);
    env.frame(root);
    env.frame(root);

    CHECK(std::find(exited.begin(), exited.end(), 0) != exited.end());
    CHECK(std::find(entered.begin(), entered.end(), 20) != entered.end());
}

TEST(VirtualList, click_fires_rebound_closure_for_current_index)
{
    Env env;
    registerRowPrefab(env.ctx);

    int lastClicked = -1;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto vl = VirtualList::create("VListRow", 100, 24.0f);
    vl->size(Px(300), Px(240));
    vl->onBindRow = [&](int idx, Layout *row)
    {
        row->setInteractive(true);
        row->setBlocksRaycast(true);
        row->onClick = [&lastClicked, idx]() { lastClicked = idx; };
    };
    root->addChild(vl);

    env.frame(root);

    // Click row 1 (y = 24..48).
    env.click(root, {50, 36});
    CHECK(lastClicked == 1);

    // Scroll to row 30; clicking y = 36 now hits row 31.
    vl->scrollToRow(30);
    env.frame(root);
    env.frame(root);

    env.click(root, {50, 36});
    CHECK(lastClicked == 31);
}

TEST(VirtualList, onBindRowNode_updates_refs_and_refresh_rebinds)
{
    Env env;
    registerRowPrefab(env.ctx);

    std::string prefix = "Item ";
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto vl = VirtualList::create("VListRow", 20, 24.0f);
    vl->size(Px(300), Px(120));
    vl->onBindRowNode = [&](int idx, ZMarkup::UINode &row)
    {
        row.setTextRef("lbl", prefix + std::to_string(idx));
    };
    root->addChild(vl);

    env.frame(root);
    CHECK(!vl->children.empty());
    auto firstLbl = std::dynamic_pointer_cast<Text>(vl->children[0]->children[0]);
    CHECK(firstLbl != nullptr);
    CHECK(firstLbl->getText() == "Item 0");

    prefix = "Updated ";
    vl->refresh();
    env.frame(root);
    CHECK(firstLbl->getText() == "Updated 0");
}

TEST(VirtualList, zmarkup_tag_parses_prefab_items_and_row_height)
{
    Env env;
    registerRowPrefab(env.ctx, "MarkupRow");

    auto ui = ZMarkup::build(R"(
        VStack width="300px" height="240px" {
            VirtualList#logs prefab="MarkupRow" items="50" row-height="30" width="100%" height="100%"
        }
    )", env.ctx);

    auto vl = ui.find<VirtualList>("logs");
    CHECK(vl != nullptr);
    CHECK(vl->getPrefab() == "MarkupRow");
    CHECK(vl->getItemCount() == 50);
    CHECK_NEAR(vl->getRowHeight(), 30.0f, 1e-4f);

    env.frame(ui.root());
    CHECK(vl->getFirstVisibleRow() == 0);
    CHECK(vl->getLastVisibleRow() == 7);
}

TEST(VirtualList, shrink_item_count_parks_excess_and_reuses_fifo)
{
    Env env;
    registerRowPrefab(env.ctx);

    int created = 0;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto vl = VirtualList::create("VListRow", 100, 24.0f);
    vl->size(Px(300), Px(240));
    vl->onRowCreated = [&](Layout *) { ++created; };
    root->addChild(vl);

    env.frame(root);
    CHECK(created == 12);
    CHECK(vl->activeRowCount() == 12);
    CHECK(vl->pooledRowCount() == 0);

    // Shrink to 3 items: 9 rows move to freePool_.
    vl->setItemCount(3);
    env.frame(root);
    CHECK(vl->activeRowCount() == 3);
    CHECK(vl->pooledRowCount() == 9);
    CHECK(vl->children.size() == 3);

    // Grow back to 100: reuses all 9 pooled rows with ZERO new creations.
    vl->setItemCount(100);
    env.frame(root);
    CHECK(vl->activeRowCount() == 12);
    CHECK(vl->pooledRowCount() == 0);
    CHECK(created == 12);
}

TEST(VirtualList, nested_inside_scrollview_scrolls_independently)
{
    Env env;
    registerRowPrefab(env.ctx);

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto outer = ScrollView::create();
    outer->size(Px(320), Px(300));

    auto vl = VirtualList::create("VListRow", 100, 24.0f);
    vl->size(Px(300), Px(200));
    outer->addChild(vl);
    root->addChild(outer);

    env.frame(root);
    vl->scrollToRow(20);
    env.frame(root);
    env.frame(root);

    CHECK(vl->getFirstVisibleRow() == 20);
    CHECK_NEAR(outer->getScrollY(), 0.0f, 0.5f);
}

TEST(VirtualList, idle_arrange_does_not_force_subtree_dirty)
{
    struct InspectableVirtualList : public VirtualList
    {
        using VirtualList::VirtualList;
        void initBuild() { onBuild(); }
        bool isSubtreeDirty() const { return internal_.subtreeDirty != 0; }
    };

    Env env;
    registerRowPrefab(env.ctx);

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto vl = std::make_shared<InspectableVirtualList>("VListRow", 100, 24.0f);
    vl->initBuild();
    vl->size(Px(300), Px(240));
    root->addChild(vl);

    env.frame(root);
    env.frame(root);
    env.frame(root);

    CHECK(!vl->isSubtreeDirty());
}