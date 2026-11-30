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
    item->drag().onDragStart = [&](DragPayload &) { ++dragStarts; };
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
    item->drag().onDragStart = [&](DragPayload &) { ++dragStarts; };
    item->drag().onDragEnd = [&]() { ++dragEnds; };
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
    item->drag().onDragStart = [&](DragPayload &p)
    {
        ++dragStarts;
        p.typeTag = "card";
        p.data = 42;
    };
    item->drag().onDragEnd = [&]()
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
    item->drag().onDragCancel = [&]()
    {
        ++cancels;
        activeDuringCancel = env.ctx.isDragging();
    };
    item->drag().onDragEnd = [&]() { ++ends; };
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
    item->drag().onDragStart = [&](DragPayload &) { ++dragStarts; };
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
    item->drag().onDragStart = [&](DragPayload &) { ++dragStarts; };
    item->drag().onDragEnd = [&]() { ++dragEnds; };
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

TEST(Drag_drop, drop_fires_on_droppable_under_pointer_with_payload)
{
    Env env;
    int droppedValue = -1;
    std::string droppedTag;
    int endCount = 0;

    auto root = UI::HStack();
    root->size(Percent(100), Percent(100));

    auto src = makeDraggableBox(100, 100);
    src->drag().onDragStart = [](DragPayload &p)
    {
        p.typeTag = "item";
        p.data = 99;
    };
    src->drag().onDragEnd = [&]() { ++endCount; };

    auto dst = std::make_shared<Layout>(LayoutType::Stack);
    dst->size(Px(100), Px(100));
    dst->setDroppable(true);
    dst->drag().onDrop = [&](const DragPayload &p)
    {
        droppedTag = p.typeTag;
        droppedValue = std::any_cast<int>(p.data);
    };

    root->addChild(src);
    root->addChild(dst);
    env.frame(root);

    env.platform.pressLeft({50, 50});
    env.frame(root);
    env.platform.holdLeft({150, 50});
    env.frame(root);
    env.platform.releaseLeft({150, 50});
    env.frame(root);

    CHECK(droppedTag == "item");
    CHECK(droppedValue == 99);
    CHECK(endCount == 1);
    CHECK(!env.ctx.isDragging());
}

TEST(Drag_drop, drop_does_not_fire_on_non_droppable_node)
{
    Env env;
    int dropCalls = 0;

    auto root = UI::HStack();
    root->size(Percent(100), Percent(100));

    auto src = makeDraggableBox(100, 100);
    auto plain = std::make_shared<Layout>(LayoutType::Stack);
    plain->size(Px(100), Px(100));
    plain->drag().onDrop = [&](const DragPayload &) { ++dropCalls; };

    root->addChild(src);
    root->addChild(plain);
    env.frame(root);

    env.platform.pressLeft({50, 50});
    env.frame(root);
    env.platform.holdLeft({150, 50});
    env.frame(root);
    env.platform.releaseLeft({150, 50});
    env.frame(root);

    CHECK(dropCalls == 0);
}

TEST(Drag_drop, drag_enter_and_leave_fire_on_hover_transitions)
{
    Env env;
    int enterA = 0, leaveA = 0;
    int enterB = 0, leaveB = 0;

    auto root = UI::HStack();
    root->size(Percent(100), Percent(100));

    auto src = makeDraggableBox(100, 100);
    auto zoneA = std::make_shared<Layout>(LayoutType::Stack);
    zoneA->size(Px(100), Px(100));
    zoneA->setDroppable(true);
    zoneA->drag().onDragEnter = [&]() { ++enterA; };
    zoneA->drag().onDragLeave = [&]() { ++leaveA; };

    auto zoneB = std::make_shared<Layout>(LayoutType::Stack);
    zoneB->size(Px(100), Px(100));
    zoneB->setDroppable(true);
    zoneB->drag().onDragEnter = [&]() { ++enterB; };
    zoneB->drag().onDragLeave = [&]() { ++leaveB; };

    root->addChild(src);
    root->addChild(zoneA);
    root->addChild(zoneB);
    env.frame(root);

    env.platform.pressLeft({50, 50});
    env.frame(root);

    // Move over zoneA (x: 100..200)
    env.platform.holdLeft({150, 50});
    env.frame(root);
    CHECK(enterA == 1 && leaveA == 0);
    CHECK(enterB == 0 && leaveB == 0);

    // Stay on zoneA: no duplicate enter
    env.platform.holdLeft({160, 50});
    env.frame(root);
    CHECK(enterA == 1 && leaveA == 0);

    // Move to zoneB (x: 200..300)
    env.platform.holdLeft({250, 50});
    env.frame(root);
    CHECK(enterA == 1 && leaveA == 1);
    CHECK(enterB == 1 && leaveB == 0);

    // Move outside both zones
    env.platform.holdLeft({500, 500});
    env.frame(root);
    CHECK(enterB == 1 && leaveB == 1);

    env.platform.releaseLeft({500, 500});
    env.frame(root);
}

TEST(Drag_drop, canAcceptDrop_false_excludes_node_and_falls_through_to_parent)
{
    Env env;
    int outerDrops = 0;
    int innerDrops = 0;
    int innerEnters = 0;

    auto root = UI::HStack();
    root->size(Percent(100), Percent(100));

    auto src = makeDraggableBox(100, 100);
    src->drag().onDragStart = [](DragPayload &p) { p.typeTag = "card"; };

    auto outer = std::make_shared<Layout>(LayoutType::Stack);
    outer->size(Px(200), Px(200));
    outer->setDroppable(true);
    outer->drag().onDrop = [&](const DragPayload &) { ++outerDrops; };

    auto inner = std::make_shared<Layout>(LayoutType::Stack);
    inner->size(Px(100), Px(100));
    inner->setDroppable(true);
    inner->drag().canAcceptDrop = [](const DragPayload &p) { return p.typeTag == "file"; };
    inner->drag().onDragEnter = [&]() { ++innerEnters; };
    inner->drag().onDrop = [&](const DragPayload &) { ++innerDrops; };

    outer->addChild(inner);
    root->addChild(src);
    root->addChild(outer);
    env.frame(root);

    env.platform.pressLeft({50, 50});
    env.frame(root);
    env.platform.holdLeft({150, 50});
    env.frame(root);
    env.platform.releaseLeft({150, 50});
    env.frame(root);

    CHECK(innerEnters == 0);
    CHECK(innerDrops == 0);
    CHECK(outerDrops == 1);
}

TEST(Drag_drop, nested_droppables_innermost_wins)
{
    Env env;
    int outerDrops = 0;
    int innerDrops = 0;

    auto root = UI::HStack();
    root->size(Percent(100), Percent(100));

    auto src = makeDraggableBox(100, 100);

    auto outer = std::make_shared<Layout>(LayoutType::Stack);
    outer->size(Px(200), Px(200));
    outer->setDroppable(true);
    outer->drag().onDrop = [&](const DragPayload &) { ++outerDrops; };

    auto inner = std::make_shared<Layout>(LayoutType::Stack);
    inner->size(Px(100), Px(100));
    inner->setDroppable(true);
    inner->drag().onDrop = [&](const DragPayload &) { ++innerDrops; };

    outer->addChild(inner);
    root->addChild(src);
    root->addChild(outer);
    env.frame(root);

    env.platform.pressLeft({50, 50});
    env.frame(root);
    env.platform.holdLeft({150, 50});
    env.frame(root);
    env.platform.releaseLeft({150, 50});
    env.frame(root);

    CHECK(innerDrops == 1);
    CHECK(outerDrops == 0);
}

TEST(Drag_drop, non_droppable_overlay_does_not_block_droppable_behind)
{
    Env env;
    int drops = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto src = makeDraggableBox(80, 80);

    auto zone = std::make_shared<Layout>(LayoutType::Stack);
    zone->size(Px(200), Px(200));
    zone->getInlineBase().position = Position::Absolute;
    zone->getInlineBase().left = Px(120);
    zone->getInlineBase().top = Px(0);
    zone->setDroppable(true);
    zone->drag().onDrop = [&](const DragPayload &) { ++drops; };

    auto blocker = std::make_shared<Layout>(LayoutType::Stack);
    blocker->size(Px(200), Px(200));
    blocker->getInlineBase().position = Position::Absolute;
    blocker->getInlineBase().left = Px(120);
    blocker->getInlineBase().top = Px(0);
    blocker->setBlocksRaycast(true); // blocks regular clicks, but is NOT droppable

    root->addChild(src);
    root->addChild(zone);
    root->addChild(blocker);
    env.frame(root);

    env.platform.pressLeft({40, 40});
    env.frame(root);
    env.platform.holdLeft({180, 50});
    env.frame(root);
    env.platform.releaseLeft({180, 50});
    env.frame(root);

    CHECK(drops == 1);
}

TEST(Drag_drop, source_excluded_so_droppable_parent_accepts_drop)
{
    Env env;
    int parentDrops = 0;
    int selfDrops = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto list = std::make_shared<Layout>(LayoutType::Stack);
    list->size(Px(200), Px(200));
    list->setDroppable(true);
    list->drag().onDrop = [&](const DragPayload &) { ++parentDrops; };

    // Draggable AND droppable source must still be excluded from its own drag.
    auto item = makeDraggableBox(100, 100);
    item->setDroppable(true);
    item->drag().onDrop = [&](const DragPayload &) { ++selfDrops; };

    list->addChild(item);
    root->addChild(list);
    env.frame(root);

    env.platform.pressLeft({20, 20});
    env.frame(root);
    env.platform.holdLeft({60, 60});
    env.frame(root);
    env.platform.releaseLeft({60, 60});
    env.frame(root);

    CHECK(selfDrops == 0);
    CHECK(parentDrops == 1);
}

TEST(Drag_drop, escape_cancels_without_drop_and_fires_drag_leave)
{
    Env env;
    int enters = 0, leaves = 0, drops = 0, cancels = 0;

    auto root = UI::HStack();
    root->size(Percent(100), Percent(100));

    auto src = makeDraggableBox(100, 100);
    src->drag().onDragCancel = [&]() { ++cancels; };

    auto dst = std::make_shared<Layout>(LayoutType::Stack);
    dst->size(Px(100), Px(100));
    dst->setDroppable(true);
    dst->drag().onDragEnter = [&]() { ++enters; };
    dst->drag().onDragLeave = [&]() { ++leaves; };
    dst->drag().onDrop = [&](const DragPayload &) { ++drops; };

    root->addChild(src);
    root->addChild(dst);
    env.frame(root);

    env.platform.pressLeft({50, 50});
    env.frame(root);
    env.platform.holdLeft({150, 50});
    env.frame(root);
    CHECK(enters == 1 && leaves == 0);

    env.platform.pressKey(Key::Escape);
    env.platform.holdLeft({150, 50});
    env.frame(root);

    CHECK(leaves == 1);
    CHECK(cancels == 1);
    CHECK(drops == 0);
}

TEST(Drag_ghost, ghost_created_follows_pointer_and_destroyed_on_drop)
{
    Env env;
    int factoryCalls = 0;

    auto root = UI::HStack();
    root->size(Percent(100), Percent(100));

    auto src = makeDraggableBox(80, 40);
    src->drag().onDragStart = [](DragPayload &p) { p.typeTag = "badge"; };
    src->drag().onGhostFactory = [&](const DragPayload &p) -> std::shared_ptr<Layout>
    {
        ++factoryCalls;
        CHECK(p.typeTag == "badge");
        auto g = std::make_shared<Layout>(LayoutType::Stack);
        g->size(Px(80), Px(40));
        g->getInlineBase().background = Colors::Blue;
        return g;
    };

    auto dst = std::make_shared<Layout>(LayoutType::Stack);
    dst->size(Px(120), Px(120));
    dst->setDroppable(true);

    root->addChild(src);
    root->addChild(dst);
    env.frame(root);

    // Press at (20, 10) inside src (rect: 0,0,80,40 -> grabOffset = 20,10).
    env.platform.pressLeft({20, 10});
    env.frame(root);
    CHECK(factoryCalls == 0);
    CHECK(env.ctx.dragGhost() == nullptr);

    // Move to (140, 60) -> ghost positioned at (120, 50).
    env.platform.holdLeft({140, 60});
    env.frame(root);
    CHECK(factoryCalls == 1);
    std::weak_ptr<Layout> weakGhost = env.ctx.activeDrag.ghost;
    auto ghost = weakGhost.lock();
    CHECK(ghost != nullptr);
    CHECK_NEAR(ghost->getRect().x, 120.0f, 0.5f);
    CHECK_NEAR(ghost->getRect().y, 50.0f, 0.5f);
    CHECK_NEAR(ghost->getRect().width, 80.0f, 0.5f);
    CHECK_NEAR(ghost->getRect().height, 40.0f, 0.5f);

    // Move further to (200, 110) -> ghost tracks to (180, 100).
    env.platform.holdLeft({200, 110});
    env.frame(root);
    CHECK_NEAR(ghost->getRect().x, 180.0f, 0.5f);
    CHECK_NEAR(ghost->getRect().y, 100.0f, 0.5f);
    ghost.reset();

    // Release -> ghost destroyed.
    env.platform.releaseLeft({200, 110});
    env.frame(root);
    CHECK(env.ctx.dragGhost() == nullptr);
    CHECK(weakGhost.expired());
}

TEST(Drag_ghost, context_factory_fallback_and_source_override)
{
    Env env;
    int globalCalls = 0;
    int localCalls = 0;

    env.ctx.dragGhostFactory = [&](const DragPayload &) -> std::shared_ptr<Layout>
    {
        ++globalCalls;
        return std::make_shared<Layout>(LayoutType::Stack)->size(Px(40), Px(40));
    };

    auto root = UI::HStack();
    root->size(Percent(100), Percent(100));

    auto srcGlobal = makeDraggableBox(80, 40);
    auto srcLocal = makeDraggableBox(80, 40);
    srcLocal->drag().onGhostFactory = [&](const DragPayload &) -> std::shared_ptr<Layout>
    {
        ++localCalls;
        return std::make_shared<Layout>(LayoutType::Stack)->size(Px(60), Px(30));
    };

    root->addChild(srcGlobal);
    root->addChild(srcLocal);
    env.frame(root);

    // Drag srcGlobal -> uses UIContext::dragGhostFactory.
    env.platform.pressLeft({20, 20});
    env.frame(root);
    env.platform.holdLeft({50, 20});
    env.frame(root);
    CHECK(globalCalls == 1);
    CHECK(localCalls == 0);
    CHECK(env.ctx.dragGhost() != nullptr);
    env.platform.releaseLeft({50, 20});
    env.frame(root);

    // Drag srcLocal (x: 80..160) -> per-source factory takes precedence.
    env.platform.pressLeft({100, 20});
    env.frame(root);
    env.platform.holdLeft({130, 20});
    env.frame(root);
    CHECK(globalCalls == 1);
    CHECK(localCalls == 1);
    CHECK(env.ctx.dragGhost() != nullptr);
    CHECK_NEAR(env.ctx.dragGhost()->getRect().width, 60.0f, 0.5f);
    env.platform.releaseLeft({130, 20});
    env.frame(root);
}

TEST(Drag_ghost, ghost_destroyed_on_escape_cancel)
{
    Env env;
    env.ctx.dragGhostFactory = [](const DragPayload &)
    {
        return std::make_shared<Layout>(LayoutType::Stack)->size(Px(50), Px(50));
    };

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    auto src = makeDraggableBox(80, 40);
    root->addChild(src);
    env.frame(root);

    env.platform.pressLeft({20, 20});
    env.frame(root);
    env.platform.holdLeft({60, 20});
    env.frame(root);

    std::weak_ptr<Layout> weakGhost = env.ctx.activeDrag.ghost;
    CHECK(!weakGhost.expired());

    env.platform.pressKey(Key::Escape);
    env.platform.holdLeft({60, 20});
    env.frame(root);

    CHECK(env.ctx.dragGhost() == nullptr);
    CHECK(weakGhost.expired());
}

TEST(Drag_ghost, ghost_not_clipped_by_source_overflow_hidden_ancestor)
{
    struct ClipProbeGhost : public TLayout<ClipProbeGhost>
    {
        ClipProbeGhost() : TLayout<ClipProbeGhost>(LayoutType::Stack) {}
        int drawCalls{0};
        Rect seenClip{0, 0, 0, 0};

    protected:
        void renderContent(float, const ComputedStyle &) override
        {
            ++drawCalls;
            if (auto *ctx = context(); ctx && ctx->renderer)
                seenClip = ctx->renderer->getClipRect();
        }
    };

    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto clipBox = std::make_shared<Layout>(LayoutType::Stack);
    clipBox->size(Px(100), Px(60));
    clipBox->getInlineBase().overflowX = Overflow::Hidden;
    clipBox->getInlineBase().overflowY = Overflow::Hidden;

    auto src = makeDraggableBox(80, 40);
    std::shared_ptr<ClipProbeGhost> probe;
    src->drag().onGhostFactory = [&](const DragPayload &) -> std::shared_ptr<Layout>
    {
        probe = ClipProbeGhost::create();
        probe->size(Px(80), Px(40));
        return probe;
    };

    clipBox->addChild(src);
    root->addChild(clipBox);
    env.frame(root);

    // Drag well outside clipBox (100x60) to (350, 250).
    env.platform.pressLeft({20, 20});
    env.frame(root);
    env.platform.holdLeft({350, 250});
    env.frame(root);

    CHECK(probe != nullptr);
    CHECK(probe->drawCalls >= 1);
    CHECK_NEAR(probe->getRect().x, 330.0f, 0.5f);
    CHECK_NEAR(probe->getRect().y, 230.0f, 0.5f);
    // Clip rect during ghost draw must NOT be clamped to clipBox (100x60).
    CHECK(probe->seenClip.width > 100.0f);
    CHECK(probe->seenClip.height > 60.0f);

    env.platform.releaseLeft({350, 250});
    env.frame(root);
}

TEST(Drag_ghost, ghost_does_not_block_drop_target_under_pointer)
{
    Env env;
    int drops = 0;

    auto root = UI::HStack();
    root->size(Percent(100), Percent(100));

    auto src = makeDraggableBox(80, 40);
    src->drag().onGhostFactory = [](const DragPayload &)
    {
        auto g = std::make_shared<Layout>(LayoutType::Stack);
        g->size(Px(100), Px(100));
        g->setDroppable(true); // Even if marked droppable, ghost is excluded by hitTestDroppable.
        return g;
    };

    auto dst = std::make_shared<Layout>(LayoutType::Stack);
    dst->size(Px(120), Px(120));
    dst->setDroppable(true);
    dst->drag().onDrop = [&](const DragPayload &) { ++drops; };

    root->addChild(src);
    root->addChild(dst);
    env.frame(root);

    env.platform.pressLeft({20, 20});
    env.frame(root);
    env.platform.holdLeft({140, 40});
    env.frame(root);
    env.platform.releaseLeft({140, 40});
    env.frame(root);

    CHECK(drops == 1);
}