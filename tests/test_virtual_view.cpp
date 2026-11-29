#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "ZenitUIComponents.hpp"

using namespace ZenitUI;
using namespace ZenitUI::Test;
using namespace ZenitUI::UI;

namespace {
    std::shared_ptr<ZenitUI::Layout> makeUniformRow()
    {
        return std::make_shared<ZenitUI::Layout>(LayoutType::Stack);
    }

    std::shared_ptr<ZenitUI::Layout> makeVariableRow(int i)
    {
        auto row = std::make_shared<ZenitUI::Layout>(LayoutType::Stack);
        row->size(Px(100), Px(i % 2 == 0 ? 24.0f : 48.0f));
        return row;
    }
}

TEST(VirtualView, item_count_get_set)
{
    Env env;
    auto v = VirtualView::create(makeUniformRow, 100);
    CHECK(v->getItemCount() == 100);
    v->setItemCount(50);
    CHECK(v->getItemCount() == 50);
    v->setItemCount(-5);
    CHECK(v->getItemCount() == 0);
}

TEST(VirtualView, uniform_height_get_set)
{
    Env env;
    auto v = VirtualView::create(makeUniformRow, 100);
    CHECK(v->getUniformHeight() == 0.0f);
    v->setUniformHeight(32.0f);
    CHECK(v->getUniformHeight() == 32.0f);
}

TEST(VirtualView, first_visible_uniform_at_top)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto v = VirtualView::create(makeUniformRow, 100);
    v->size(Percent(100), Px(240));
    v->setUniformHeight(24.0f);
    root->addChild(v);
    env.frame(root);

    CHECK(v->getFirstVisibleItem() == 0);
    CHECK(v->getLastVisibleItem() == 9);
}

TEST(VirtualView, first_visible_uniform_after_scroll)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto v = VirtualView::create(makeUniformRow, 100);
    v->size(Percent(100), Px(240));
    v->setUniformHeight(24.0f);
    root->addChild(v);
    env.frame(root);

    v->scrollToY(240.0f);
    env.frame(root);
    env.frame(root);

    CHECK(v->getFirstVisibleItem() == 10);
    CHECK(v->getLastVisibleItem() == 19);
}

TEST(VirtualView, zero_items)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto v = VirtualView::create(makeUniformRow, 0);
    v->size(Percent(100), Px(240));
    v->setUniformHeight(24.0f);
    root->addChild(v);
    env.frame(root);

    CHECK(v->getFirstVisibleItem() == -1);
    CHECK(v->getLastVisibleItem()  == -1);
}

TEST(VirtualView, content_size_uniform)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto v = VirtualView::create(makeUniformRow, 100);
    v->size(Percent(100), Px(240));
    v->setUniformHeight(24.0f);
    root->addChild(v);
    env.frame(root);

    CHECK_NEAR(v->getMaxScrollY(), 2160.0f, 1.0f);
}

TEST(VirtualView, scroll_to_item_uniform)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto v = VirtualView::create(makeUniformRow, 1000);
    v->size(Percent(100), Px(240));
    v->setUniformHeight(24.0f);
    root->addChild(v);
    env.frame(root);

    v->scrollToItem(500);
    env.frame(root);

    CHECK(v->getFirstVisibleItem() <= 500);
    CHECK(v->getLastVisibleItem()  >= 500);
}

TEST(VirtualView, auto_height_measure_variable)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto v = VirtualView::create(makeVariableRow, 100);
    v->size(Percent(100), Px(240));
    root->addChild(v);
    env.frame(root);

    CHECK_NEAR(v->getMaxScrollY(), 3600.0f - 240.0f, 1.0f);
}

TEST(VirtualView, auto_first_visible_at_top)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto v = VirtualView::create(makeVariableRow, 100);
    v->size(Percent(100), Px(240));
    root->addChild(v);
    env.frame(root);

    CHECK(v->getFirstVisibleItem() == 0);
    CHECK(v->getLastVisibleItem() == 6);
}

TEST(VirtualView, materialized_count_bounded)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto v = VirtualView::create(makeUniformRow, 10000);
    v->size(Percent(100), Px(240));
    v->setUniformHeight(24.0f);
    root->addChild(v);
    env.frame(root);

    CHECK(v->children.size() == 12);
}

TEST(VirtualView, materialized_dropped_when_out_of_range)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    std::vector<int> createdBefore;
    std::vector<int> createdAfter;
    bool phase2 = false;

    auto v = VirtualView::create(makeUniformRow, 10000);
    v->size(Percent(100), Px(240));
    v->setUniformHeight(24.0f);
    v->onItemCreated = [&](Layout*, int idx) {
        if (phase2) createdAfter.push_back(idx);
        else        createdBefore.push_back(idx);
    };
    root->addChild(v);
    env.frame(root);

    CHECK(createdBefore.size() == 12);
    CHECK(std::find(createdBefore.begin(), createdBefore.end(), 0) != createdBefore.end());
    CHECK(std::find(createdBefore.begin(), createdBefore.end(), 9) != createdBefore.end());

    phase2 = true;
    v->scrollToY(1000.0f * 24.0f);
    env.frame(root);
    env.frame(root);

    for (int idx : createdAfter)
    {
        CHECK(idx >= 998);
        CHECK(idx <= 1011);
    }
    CHECK(!createdAfter.empty());
    CHECK(v->getFirstVisibleItem() >= 998);
    CHECK(v->getFirstVisibleItem() <= 1000);
}

TEST(VirtualView, on_item_created_fires_for_materialized)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    std::vector<int> created;
    auto v = VirtualView::create(makeUniformRow, 1000);
    v->size(Percent(100), Px(240));
    v->setUniformHeight(24.0f);
    v->onItemCreated = [&](Layout*, int idx) { created.push_back(idx); };
    root->addChild(v);
    env.frame(root);

    CHECK(created.size() == 12);
    CHECK(std::find(created.begin(), created.end(), 0) != created.end());
    CHECK(std::find(created.begin(), created.end(), 9) != created.end());
}

TEST(VirtualView, removeAllChildren_clears_materialized)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto v = VirtualView::create(makeUniformRow, 1000);
    v->size(Percent(100), Px(240));
    v->setUniformHeight(24.0f);
    root->addChild(v);
    env.frame(root);

    CHECK(v->children.size() == 12);

    v->removeAllChildren();
    CHECK(v->children.empty());

    env.frame(root);
    CHECK(v->children.size() == 12);
}

TEST(VirtualView, first_visible_before_measure_is_minus_one)
{
    Env env;
    auto v = VirtualView::create(makeUniformRow, 1000);

    CHECK(v->getFirstVisibleItem() == -1);
    CHECK(v->getLastVisibleItem()  == -1);
}

TEST(VirtualView_dirty, idle_arrange_does_not_force_subtree_dirty)
{
    struct InspectableVirtualView : public UI::VirtualView
    {
        using UI::VirtualView::VirtualView;
        void initBuild() { onBuild(); }
        bool isSubtreeDirty() const { return internal_.subtreeDirty != 0; }
    };

    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto vv = std::make_shared<InspectableVirtualView>(
        [](int) { return UI::Label("row"); }, 100);
    vv->initBuild();
    vv->setUniformHeight(24.0f);
    vv->size(Px(300.0f), Px(240.0f));
    root->addChild(vv);

    // Warm up initial materialization and settle dirty flags.
    env.frame(root);
    env.frame(root);
    env.frame(root);

    CHECK(!vv->isSubtreeDirty());
}

TEST(VirtualView, clipped_overscan_rows_do_not_receive_hover_or_right_click)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Vertical);
    root->size(Percent(100), Percent(100));

    auto topSpacer = std::make_shared<Layout>(LayoutType::Stack);
    topSpacer->size(Px(300), Px(100));
    root->addChild(topSpacer);

    int rightClicks = 0;
    auto v = VirtualView::create(
        [&](int)
        {
            auto row = std::make_shared<Layout>(LayoutType::Stack);
            row->setInteractive(true);
            row->setBlocksRaycast(true);
            row->onRightClick = [&]() { ++rightClicks; };
            return row;
        },
        100);
    v->size(Px(300), Px(120)); // y = 100..220 (5 visible rows of 24px)
    v->setUniformHeight(24.0f);
    root->addChild(v);

    auto bottomSpacer = std::make_shared<Layout>(LayoutType::Stack);
    bottomSpacer->size(Px(300), Px(100));
    root->addChild(bottomSpacer);

    env.frame(root);

    // Scroll down so overscan rows exist both above (y < 100) and below (y > 220).
    v->scrollToY(240.0f);
    env.frame(root);
    env.frame(root);

    // Right-click in the overscan zone above VirtualView (y = 85 < 100).
    env.platform.pressRight({50, 85});
    env.frame(root);
    env.platform.releaseRight({50, 85});
    env.frame(root);
    CHECK(rightClicks == 0);

    // Right-click in the overscan zone below VirtualView (y = 235 > 220).
    env.platform.pressRight({50, 235});
    env.frame(root);
    env.platform.releaseRight({50, 235});
    env.frame(root);
    CHECK(rightClicks == 0);

    // Right-click inside the visible VirtualView viewport (y = 130).
    env.platform.pressRight({50, 130});
    env.frame(root);
    env.platform.releaseRight({50, 130});
    env.frame(root);
    CHECK(rightClicks == 1);
}