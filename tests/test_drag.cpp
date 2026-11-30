#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "ZMarkup.hpp"
#include "ZenitUIComponents.hpp"

#include <string>

using namespace ZenitUI;
using namespace ZenitUI::Test;

namespace
{
    std::shared_ptr<Layout> makeDraggableBox(float w = 100.0f, float h = 50.0f)
    {
        auto n = std::make_shared<Layout>(LayoutType::Stack);
        n->size(Px(w), Px(h));
        n->setDraggable(true);
        return n;
    }
} // namespace

TEST(Drag_state, simple_click_does_not_start_drag)
{
    Env env;
    int clicks = 0;
    int dragStarts = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto item = makeDraggableBox();
    item->onClick = [&]() { ++clicks; };
    item->onDragStart = [&](DragPayload &) { ++dragStarts; };
    root->addChild(item);

    env.frame(root);
    env.click(root, {50, 25});

    CHECK(clicks == 1);
    CHECK(dragStarts == 0);
    CHECK(!env.ctx.isDragging());
    CHECK(!env.ctx.hasPendingDrag());
}

TEST(Drag_state, release_without_crossing_threshold_does_not_start_drag)
{
    Env env;
    env.ctx.dragThreshold = 10.0f;
    int dragStarts = 0;
    int dragEnds = 0;
    int clicks = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto item = makeDraggableBox();
    item->onClick = [&]() { ++clicks; };
    item->onDragStart = [&](DragPayload &) { ++dragStarts; };
    item->onDragEnd = [&]() { ++dragEnds; };
    root->addChild(item);

    env.frame(root);

    env.platform.pressLeft({50, 25});
    env.frame(root);
    CHECK(env.ctx.hasPendingDrag());
    CHECK(!env.ctx.isDragging());

    // Move by 5px (< 10px threshold)
    env.platform.holdLeft({55, 25});
    env.frame(root);
    CHECK(!env.ctx.isDragging());

    env.platform.releaseLeft({55, 25});
    env.frame(root);

    CHECK(dragStarts == 0);
    CHECK(dragEnds == 0);
    CHECK(clicks == 1);
    CHECK(!env.ctx.hasPendingDrag());
}

TEST(Drag_state, move_beyond_threshold_starts_drag_and_sets_payload_and_cursor)
{
    Env env;
    env.ctx.dragThreshold = 5.0f;
    int dragStarts = 0;
    int dragEnds = 0;
    bool activeDuringEnd = false;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto item = makeDraggableBox();
    item->onDragStart = [&](DragPayload &p)
    {
        ++dragStarts;
        p.typeTag = "card";
        p.data = 42;
    };
    item->onDragEnd = [&]()
    {
        ++dragEnds;
        activeDuringEnd = env.ctx.isDragging();
    };
    root->addChild(item);

    env.frame(root);

    env.platform.pressLeft({20, 15});
    env.frame(root);
    CHECK(!env.ctx.isDragging());

    env.platform.holdLeft({40, 15});
    env.frame(root);

    CHECK(dragStarts == 1);
    CHECK(env.ctx.isDragging());
    CHECK(env.ctx.activeDrag.payload.typeTag == "card");
    CHECK(std::any_cast<int>(env.ctx.activeDrag.payload.data) == 42);
    CHECK_NEAR(env.ctx.activeDrag.grabOffset.x, 20.0f, 0.5f);
    CHECK_NEAR(env.ctx.activeDrag.grabOffset.y, 15.0f, 0.5f);
    CHECK(env.platform.currentCursor == CursorShape::Grabbing);

    env.platform.releaseLeft({40, 15});
    env.frame(root);

    CHECK(dragEnds == 1);
    CHECK(activeDuringEnd);
    CHECK(!env.ctx.isDragging());
}

TEST(Drag_state, escape_cancels_drag_and_fires_onDragCancel_before_clear)
{
    Env env;
    int cancels = 0;
    int ends = 0;
    bool activeDuringCancel = false;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto item = makeDraggableBox();
    item->onDragCancel = [&]()
    {
        ++cancels;
        activeDuringCancel = env.ctx.isDragging();
    };
    item->onDragEnd = [&]() { ++ends; };
    root->addChild(item);

    env.frame(root);

    env.platform.pressLeft({50, 25});
    env.frame(root);
    env.platform.holdLeft({80, 25});
    env.frame(root);
    CHECK(env.ctx.isDragging());

    env.platform.pressKey(Key::Escape);
    env.platform.holdLeft({80, 25});
    env.frame(root);

    CHECK(cancels == 1);
    CHECK(activeDuringCancel);
    CHECK(ends == 0);
    CHECK(!env.ctx.isDragging());

    // Subsequent release must not trigger onDragEnd.
    env.platform.releaseLeft({80, 25});
    env.frame(root);
    CHECK(ends == 0);
}

TEST(Drag_state, source_destruction_mid_drag_cancels_cleanly)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto item = makeDraggableBox();
    root->addChild(item);

    env.frame(root);

    env.platform.pressLeft({50, 25});
    env.frame(root);
    env.platform.holdLeft({90, 25});
    env.frame(root);
    CHECK(env.ctx.isDragging());

    root->removeChild(item.get());
    item.reset();

    env.platform.holdLeft({100, 25});
    env.frame(root);
    CHECK(!env.ctx.isDragging());
}

TEST(Drag_state, disabling_source_mid_press_prevents_drag_start)
{
    Env env;
    int dragStarts = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto item = makeDraggableBox();
    item->onDragStart = [&](DragPayload &) { ++dragStarts; };
    root->addChild(item);

    env.frame(root);

    env.platform.pressLeft({50, 25});
    env.frame(root);
    CHECK(env.ctx.hasPendingDrag());

    item->setEnabled(false);

    env.platform.holdLeft({90, 25});
    env.frame(root);

    CHECK(dragStarts == 0);
    CHECK(!env.ctx.isDragging());
    CHECK(!env.ctx.hasPendingDrag());
}

TEST(Drag_state, move_back_to_origin_and_release_ends_drag_without_click)
{
    Env env;
    int clicks = 0;
    int dragStarts = 0;
    int dragEnds = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto item = makeDraggableBox();
    item->onClick = [&]() { ++clicks; };
    item->onDragStart = [&](DragPayload &) { ++dragStarts; };
    item->onDragEnd = [&]() { ++dragEnds; };
    root->addChild(item);

    env.frame(root);

    env.platform.pressLeft({50, 25});
    env.frame(root);
    env.platform.holdLeft({90, 25});
    env.frame(root);
    CHECK(dragStarts == 1);

    // Return over origin and release.
    env.platform.holdLeft({50, 25});
    env.frame(root);
    env.platform.releaseLeft({50, 25});
    env.frame(root);

    CHECK(dragEnds == 1);
    CHECK(clicks == 0);
    CHECK(!env.ctx.isDragging());
}

TEST(Drag_state, zmarkup_draggable_and_droppable_attributes)
{
    Env env;
    auto ui = ZMarkup::build(R"(
        VStack {
            Box@src draggable="true" width="100px" height="40px"
            Box@dst droppable="true" width="100px" height="40px"
        }
    )", env.ctx);

    auto src = ui.ref("src");
    auto dst = ui.ref("dst");
    CHECK(src != nullptr && dst != nullptr);
    CHECK(src->isDraggable());
    CHECK(!src->isDroppable());
    CHECK(!dst->isDraggable());
    CHECK(dst->isDroppable());
}