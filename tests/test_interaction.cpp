#include "TestFramework.hpp"
#include "Mocks.hpp"

#include "ZenitUIComponents.hpp"

using namespace ZenitUI;
using namespace ZenitUI::Test;

namespace {

struct NotifyingContainer : public TLayout<NotifyingContainer>
{
    NotifyingContainer() : TLayout<NotifyingContainer>(LayoutType::Stack) {}
    int notifyCount = 0;

protected:
    void onDescendantFocused(Layout*) override { notifyCount++; }
};

}


static std::shared_ptr<ZenitUI::Layout> makeClickTarget(int& counter, float w = 100, float h = 50) {
    auto n = std::make_shared<ZenitUI::Layout>(LayoutType::Stack);
    n->size(Px(w), Px(h));
    n->setInteractive(true);
    n->setBlocksRaycast(true);
    n->onClick = [&counter]() { counter++; };
    return n;
}


TEST(Interaction_click, simple_click_increments) {
    Env env;
    int count = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    auto btn = makeClickTarget(count, 100, 50);
    root->addChild(btn);

    env.frame(root);

    env.click(root, { 50, 25 });

    CHECK(count == 1);
}

TEST(Interaction_click, click_outside_does_nothing) {
    Env env;
    int count = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    auto btn = makeClickTarget(count, 100, 50);
    root->addChild(btn);

    env.frame(root);
    env.click(root, { 500, 500 });

    CHECK(count == 0);
}

TEST(Interaction_click, press_only_no_click) {
    Env env;
    int count = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    auto btn = makeClickTarget(count, 100, 50);
    root->addChild(btn);

    env.frame(root);

    env.platform.pressLeft({ 50, 25 });
    env.frame(root);

    CHECK(count == 0);
}


TEST(Interaction_bubbling, child_consumes_parent_does_not_fire) {
    Env env;
    int childCount = 0;
    int parentCount = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->setInteractive(true);
    root->setBlocksRaycast(true);
    root->onClick = [&parentCount]() { parentCount++; };

    auto child = makeClickTarget(childCount, 100, 50);
    root->addChild(child);

    env.frame(root);
    env.click(root, { 50, 25 });

    CHECK(childCount == 1);
    CHECK(parentCount == 0);
}

TEST(Interaction_bubbling, passThrough_lets_parent_fire) {
    Env env;
    int childCount = 0;
    int parentCount = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->setInteractive(true);
    root->setBlocksRaycast(true);
    root->onClick = [&parentCount]() { parentCount++; };

    auto child = makeClickTarget(childCount, 100, 50);
    child->setPassThrough(true);
    root->addChild(child);

    env.frame(root);
    env.click(root, { 50, 25 });

    CHECK(childCount == 1);
    CHECK(parentCount == 1);
}


TEST(Interaction_focus, click_gives_focus) {
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto btn = std::make_shared<Layout>(LayoutType::Stack);
    btn->size(Px(100), Px(50));
    btn->setInteractive(true);
    btn->setBlocksRaycast(true);
    btn->setFocusable(true);
    root->addChild(btn);

    env.frame(root);
    env.click(root, { 50, 25 });

    CHECK(env.ctx.hasFocus(btn.get()));
}

TEST(Interaction_focus, tab_cycles_through_focusables) {
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto a = std::make_shared<Layout>(LayoutType::Stack);
    a->size(Px(100), Px(50));
    a->setInteractive(true);
    a->setBlocksRaycast(true);
    a->setFocusable(true);

    auto b = std::make_shared<Layout>(LayoutType::Stack);
    b->size(Px(100), Px(50));
    b->setInteractive(true);
    b->setBlocksRaycast(true);
    b->setFocusable(true);

    root->addChild(a);
    root->addChild(b);

    env.frame(root);

    env.platform.pressKey(Key::Tab);
    env.frame(root);
    CHECK(env.ctx.hasFocus(a.get()));

    env.platform.pressKey(Key::Tab);
    env.frame(root);
    CHECK(env.ctx.hasFocus(b.get()));

    env.platform.pressKey(Key::Tab);
    env.frame(root);
    CHECK(env.ctx.hasFocus(a.get()));
}

TEST(Interaction_focus, click_outside_releases_focus) {
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto btn = std::make_shared<Layout>(LayoutType::Stack);
    btn->size(Px(100), Px(50));
    btn->setInteractive(true);
    btn->setBlocksRaycast(true);
    btn->setFocusable(true);
    root->addChild(btn);

    env.frame(root);
    env.click(root, { 50, 25 });
    CHECK(env.ctx.hasFocus(btn.get()));

    env.click(root, { 500, 500 });
    CHECK(!env.ctx.hasFocus(btn.get()));
}


TEST(Interaction_capture, captured_node_receives_events_outside) {
    Env env;
    int pressCount = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto btn = std::make_shared<Layout>(LayoutType::Stack);
    btn->size(Px(100), Px(50));
    btn->setInteractive(true);
    btn->setBlocksRaycast(true);
    btn->onPress = [&pressCount, b = btn.get()]() {
        pressCount++;
        b->capturePointer();
    };
    root->addChild(btn);

    env.frame(root);

    env.platform.pressLeft({ 50, 25 });
    env.frame(root);
    CHECK(pressCount == 1);

    auto captured = env.ctx.pointerCapture.lock();
    CHECK(captured.get() == btn.get());

    env.platform.releaseLeft({ 500, 500 });
    env.frame(root);

    auto after = env.ctx.pointerCapture.lock();
    CHECK(!after);
}


TEST(Interaction_portal, portal_wins_over_overlap) {
    Env env;
    int normalCount  = 0;
    int portalCount  = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto normal = makeClickTarget(normalCount, 200, 200);
    root->addChild(normal);

    auto portal = std::make_shared<Layout>(LayoutType::Stack);
    portal->size(Px(100), Px(100));
    portal->setInteractive(true);
    portal->setBlocksRaycast(true);
    portal->setPortal(true);
    portal->onClick = [&portalCount]() { portalCount++; };
    portal->arrange({ 50, 50, 100, 100 });
    root->addChild(portal);

    env.frame(root);

    env.click(root, { 100, 100 });

    CHECK(portalCount == 1);
    CHECK(normalCount == 0);
}


TEST(Interaction_zindex, higher_z_wins) {
    Env env;
    int lowCount  = 0;
    int highCount = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto low = makeClickTarget(lowCount, 200, 200);
    low->getInlineBase().position = Position::Relative;
    low->getInlineBase().zIndex   = ZIndex(1);
    root->addChild(low);

    auto high = makeClickTarget(highCount, 200, 200);
    high->getInlineBase().position = Position::Relative;
    high->getInlineBase().zIndex   = ZIndex(10);
    root->addChild(high);

    env.frame(root);

    env.click(root, { 100, 100 });

    CHECK(highCount == 1);
    CHECK(lowCount == 0);
}

TEST(Interaction_subtree, checked_propagates_to_children) {
    Env env;
    env.ctx.theme.clear();

    ZMarkup::loadStyleString(R"(
        Toggle { width: 100px; height: 50px; }
        .toggle-knob {
            position: absolute;
            width: 30px; height: 30px;
            top: 10px; left: 10px;
        }
        Toggle:checked .toggle-knob { left: 60px; }
    )", env.ctx.theme);

    auto ui = ZMarkup::build(R"(Toggle#t)");
    auto toggle = ui.find("t");
    auto knob   = toggle->children[0];

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->addChild(toggle);

    env.frame(root);
    CHECK_NEAR(knob->getRect().x, 10.0f, 1.0f);

    toggle->setChecked(true);
    env.frame(root);
    CHECK_NEAR(knob->getRect().x, 60.0f, 1.0f);
}

TEST(Interaction_hover, exit_does_not_fire_on_press) {
    Env env;
    int enters = 0, exits = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto btn = std::make_shared<Layout>(LayoutType::Stack);
    btn->size(Px(100), Px(50));
    btn->setInteractive(true);
    btn->setBlocksRaycast(true);
    btn->onHoverEnter = [&enters]() { enters++; };
    btn->onHoverExit  = [&exits]()  { exits++; };
    root->addChild(btn);

    env.frame(root);

    env.platform.moveMouse({50, 25});
    env.frame(root);
    CHECK(enters == 1);
    CHECK(exits  == 0);

    env.platform.pressLeft({50, 25});
    env.frame(root);
    CHECK(enters == 1);
    CHECK(exits  == 0);

    env.platform.releaseLeft({50, 25});
    env.frame(root);
    CHECK(exits == 0);

    env.platform.moveMouse({500, 500});
    env.frame(root);
    CHECK(exits == 1);
}

TEST(Interaction_scroll, reset_on_overflow_change_only) {
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        .scroller { overflow: scroll; }
    )", env.ctx.theme);

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto sv = std::make_shared<Layout>(LayoutType::Vertical);
    sv->size(Px(200), Px(100));
    sv->cls("scroller");
    sv->addChild(std::make_shared<Layout>(LayoutType::Stack)->size(Px(100), Px(500)));
    root->addChild(sv);

    env.frame(root);

    sv->scrollToY(100.0f);
    env.frame(root);
    CHECK(sv->getScrollY() > 0.0f);

    sv->setEnabled(true);
    env.frame(root);
    CHECK(sv->getScrollY() > 0.0f);

    sv->getInlineBase().overflowY = Overflow::Hidden;
    env.frame(root);
    env.frame(root);
    CHECK_NEAR(sv->getScrollY(), 0.0f, 1e-4);
}

TEST(Interaction_scroll, portal_does_not_move_with_scroll) {
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        .scroller { overflow: scroll; }
    )", env.ctx.theme);

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto sv = std::make_shared<Layout>(LayoutType::Vertical);
    sv->size(Px(200), Px(100));
    sv->cls("scroller");
    sv->addChild(std::make_shared<Layout>(LayoutType::Stack)->size(Px(100), Px(500)));

    auto portal = std::make_shared<Layout>(LayoutType::Stack);
    portal->size(Px(50), Px(50));
    portal->setPortal(true);
    portal->arrange({0, 0, 50, 50});
    sv->addChild(portal);

    root->addChild(sv);
    env.frame(root);

    float py0 = portal->getRect().y;

    sv->scrollToY(200.0f);
    env.frame(root);

    CHECK_NEAR(portal->getRect().y, py0, 0.5f);
}

TEST(Interaction_scroll, dropdown_list_follows_trigger) {
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        .scroller { overflow: scroll; }
        Dropdown { width: 150px; height: 40px; }
    )", env.ctx.theme);

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto sv = std::make_shared<Layout>(LayoutType::Vertical);
    sv->size(Px(300), Px(200));
    sv->cls("scroller");

    auto spacer = std::make_shared<Layout>(LayoutType::Stack);
    spacer->size(Px(10), Px(80));
    sv->addChild(spacer);

    auto dd = UI::Dropdown::create(std::vector<std::string>{"A", "B", "C"}, 0);
    sv->addChild(dd);

    auto filler = std::make_shared<Layout>(LayoutType::Stack);
    filler->size(Px(10), Px(500));
    sv->addChild(filler);

    root->addChild(sv);
    env.frame(root);

    dd->setOpen(true);
    env.frame(root);
    env.frame(root);

    auto list = dd->children[1];

    sv->scrollToY(60.0f);
    env.frame(root);
    env.frame(root);

    Rect btnRect  = dd->children[0]->getRect();
    Rect listRect = list->getRect();

    float gapBelow = listRect.y - (btnRect.y + btnRect.height);
    float gapAbove = btnRect.y - (listRect.y + listRect.height);

    bool okBelow = std::abs(gapBelow - 4.0f) < 2.0f;
    bool okAbove = std::abs(gapAbove - 4.0f) < 2.0f;
    CHECK(okBelow || okAbove);
}

TEST(Interaction_focus, click_fires_on_descendant_focused)
{
    Env env;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto container = NotifyingContainer::create();
    container->size(Px(200), Px(200));

    auto btn = std::make_shared<Layout>(LayoutType::Stack);
    btn->size(Px(100), Px(50));
    btn->setInteractive(true);
    btn->setBlocksRaycast(true);
    btn->setFocusable(true);
    container->addChild(btn);
    root->addChild(container);

    env.frame(root);

    CHECK(container->notifyCount == 0);

    env.click(root, { 50, 25 });

    CHECK(env.ctx.hasFocus(btn.get()));
    CHECK(container->notifyCount == 1);
}

TEST(Interaction_modal, hidden_modal_does_not_block_click)
{
    Env env;
    env.ctx.theme.clear();

    int clicks = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto btn = std::make_shared<Layout>(LayoutType::Stack);
    btn->size(Px(200), Px(60));
    btn->setInteractive(true);
    btn->setBlocksRaycast(true);
    btn->onClick = [&clicks]{ clicks++; };
    root->addChild(btn);

    auto modal = UI::Modal::create();
    modal->size(Percent(100), Percent(100));
    root->addChild(modal);

    env.frame(root);

    env.click(root, { 100, 30 });
    CHECK(clicks == 1);

    modal->show();
    env.frame(root);
    env.frame(root);

    env.click(root, { 100, 30 });
    CHECK(clicks == 1);

    modal->hide();
    env.frame(root);
    env.frame(root);

    env.click(root, { 100, 30 });
    CHECK(clicks == 2);
}

TEST(Interaction_modal, show_and_hide_callbacks)
{
    Env env;
    env.ctx.theme.clear();

    auto modal = UI::Modal::create();
    int showCount = 0;
    int hideCount = 0;
    modal->onShow = [&] { showCount++; };
    modal->onHide = [&] { hideCount++; };

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->addChild(modal);

    env.frame(root);

    modal->show();
    CHECK(showCount == 1);
    CHECK(hideCount == 0);

    modal->hide();
    CHECK(showCount == 1);
    CHECK(hideCount == 1);

    modal->show();
    modal->hide();
    CHECK(showCount == 2);
    CHECK(hideCount == 2);
}


TEST(Interaction_buttonCallbacks, middle_press_fires_onButtonPress)
{
    Env env;
    int calls = 0;
    MouseButton lastBtn = MouseButton::Left;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto btn = std::make_shared<Layout>(LayoutType::Stack);
    btn->size(Px(100), Px(50));
    btn->setInteractive(true);
    btn->setBlocksRaycast(true);
    btn->onButtonPress = [&](MouseButton b) { calls++; lastBtn = b; };
    root->addChild(btn);

    env.frame(root);

    env.platform.pressMiddle({50, 25});
    env.frame(root);

    CHECK(calls == 1);
    CHECK(lastBtn == MouseButton::Middle);
}

TEST(Interaction_buttonCallbacks, middle_click_fires_onButtonClick)
{
    Env env;
    int calls = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto btn = std::make_shared<Layout>(LayoutType::Stack);
    btn->size(Px(100), Px(50));
    btn->setInteractive(true);
    btn->setBlocksRaycast(true);
    btn->onButtonClick = [&](MouseButton) { calls++; };
    root->addChild(btn);

    env.frame(root);

    env.platform.pressMiddle({50, 25});
    env.frame(root);
    env.platform.releaseMiddle({50, 25});
    env.frame(root);

    CHECK(calls == 1);
}

TEST(Interaction_buttonCallbacks, left_click_fires_both_legacy_and_unified)
{
    Env env;
    int legacyCalls = 0;
    int unifiedCalls = 0;
    MouseButton lastBtn = MouseButton::Right;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto btn = std::make_shared<Layout>(LayoutType::Stack);
    btn->size(Px(100), Px(50));
    btn->setInteractive(true);
    btn->setBlocksRaycast(true);
    btn->onClick = [&]() { legacyCalls++; };
    btn->onButtonClick = [&](MouseButton b) { unifiedCalls++; lastBtn = b; };
    root->addChild(btn);

    env.frame(root);

    env.click(root, {50, 25});

    CHECK(legacyCalls == 1);
    CHECK(unifiedCalls == 1);
    CHECK(lastBtn == MouseButton::Left);
}

TEST(Interaction_buttonCallbacks, right_click_does_not_fire_onButtonClick)
{
    Env env;
    int legacyRightCalls = 0;
    int unifiedCalls = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto btn = std::make_shared<Layout>(LayoutType::Stack);
    btn->size(Px(100), Px(50));
    btn->setInteractive(true);
    btn->setBlocksRaycast(true);
    btn->onRightClick = [&]() { legacyRightCalls++; };
    btn->onButtonClick = [&](MouseButton) { unifiedCalls++; };
    root->addChild(btn);

    env.frame(root);

    env.platform.pressRight({50, 25});
    env.frame(root);
    env.platform.releaseRight({50, 25});
    env.frame(root);

    CHECK(legacyRightCalls == 1);
    CHECK(unifiedCalls == 0);
}

TEST(Interaction_buttonCallbacks, middle_click_on_empty_area_does_not_fire)
{
    Env env;
    int calls = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto btn = std::make_shared<Layout>(LayoutType::Stack);
    btn->size(Px(100), Px(50));
    btn->setInteractive(true);
    btn->setBlocksRaycast(true);
    btn->onButtonClick = [&](MouseButton) { calls++; };
    root->addChild(btn);

    env.frame(root);

    env.platform.pressMiddle({500, 500});
    env.frame(root);
    env.platform.releaseMiddle({500, 500});
    env.frame(root);

    CHECK(calls == 0);
}

TEST(Interaction_lifetime, removeFromParent_during_onClick_does_not_dangle)
{
    Env env;

    auto root = std::make_shared<Layout>(LayoutType::Vertical);
    root->size(Percent(100), Percent(100));

    auto row = std::make_shared<Layout>(LayoutType::Horizontal);
    row->size(Px(200), Px(40));
    root->addChild(row);

    std::weak_ptr<Layout> weakRow = row;

    {
        auto btn = std::make_shared<Layout>(LayoutType::Stack);
        btn->size(Px(40), Px(40));
        btn->setInteractive(true);
        btn->setBlocksRaycast(true);
        btn->onClick = [weakRow]{
            if (auto r = weakRow.lock()) r->removeFromParent();
        };
        row->addChild(btn);
    }

    auto sibling = std::make_shared<Layout>(LayoutType::Stack);
    sibling->size(Px(200), Px(40));
    root->addChild(sibling);

    env.frame(root);

    row.reset();

    env.click(root, {20, 20});
    env.frame(root);

    CHECK(root->children.size() == 1);
    CHECK(root->children[0] == sibling);
    CHECK(weakRow.expired());
}

TEST(Interaction_scroll, container_shrinks_after_child_removal)
{
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        .scroller {
            overflow-y: auto;
            max-height: 100px;
            width: 200px;
        }
    )", env.ctx.theme);

    auto root = std::make_shared<Layout>(LayoutType::Vertical);
    root->size(Percent(100), Percent(100));

    auto scroller = std::make_shared<Layout>(LayoutType::Vertical);
    scroller->cls("scroller");
    root->addChild(scroller);

    std::vector<std::shared_ptr<Layout>> rows;
    for (int i = 0; i < 10; ++i)
    {
        auto r = std::make_shared<Layout>(LayoutType::Stack);
        r->size(Px(200), Px(20));
        scroller->addChild(r);
        rows.push_back(r);
    }

    env.frame(root);
    env.frame(root);

    CHECK(scroller->getMaxScrollY() > 0.0f);
    CHECK_NEAR(scroller->getRect().height, 100.0f, 1.0f);

    for (int i = 0; i < 9; ++i)
        rows[i]->removeFromParent();

    env.frame(root);
    env.frame(root);

    CHECK_NEAR(scroller->getMaxScrollY(), 0.0f, 0.5f);
    CHECK_NEAR(scroller->getRect().height, 20.0f, 2.0f);

    rows[9]->removeFromParent();
    env.frame(root);
    env.frame(root);

    CHECK_NEAR(scroller->getRect().height, 0.0f, 1.0f);
}

TEST(Interaction_tooltip, clamps_to_viewport_and_flips_below) {
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    
    auto anchor = std::make_shared<Layout>(LayoutType::Stack);
    anchor->size(Px(100), Px(50));
    anchor->getInlineBase().position = Position::Absolute;
    anchor->getInlineBase().top = Px(0);
    anchor->getInlineBase().left = Px(0);
    anchor->setInteractive(true);
    root->addChild(anchor);
    
    auto tip = UI::Tooltip::attach(anchor, "Test tip", 0.0f);
    
    env.frame(root);
    env.platform.moveMouse({50, 25});
    env.frame(root);
    env.frame(root);
    
    CHECK(tip->getRect().y >= 56.0f);
}

TEST(Interaction_subtree, class_change_propagates_to_children)
{
    Env env;
    env.ctx.theme.clear();

    ZMarkup::loadStyleString(R"(
        Toggle { width: 100px; height: 50px; }
        .toggle-knob {
            position: absolute;
            width: 30px; height: 30px;
            top: 10px; left: 10px;
        }
        Toggle.active .toggle-knob { left: 60px; }
    )", env.ctx.theme);

    auto ui = ZMarkup::build(R"(Toggle#t)");
    auto toggle = ui.find("t");
    auto knob   = toggle->children[0];

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->addChild(toggle);

    env.frame(root);
    CHECK_NEAR(knob->getRect().x, 10.0f, 1.0f);

    toggle->addClass("active");
    env.frame(root);
    CHECK_NEAR(knob->getRect().x, 60.0f, 1.0f);
}

TEST(Style_reverseDep, unrelated_class_does_not_trigger_reresolve)
{
    Env env;
    env.ctx.theme.clear();

    ZMarkup::loadStyleString(R"(
        .knob { position: absolute; }
        .active .knob { left: 60px; }
    )", env.ctx.theme);

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto a = std::make_shared<Layout>(LayoutType::Stack);
    a->size(Px(100), Px(50));
    auto knobA = std::make_shared<Layout>(LayoutType::Stack);
    knobA->cls("knob");
    knobA->size(Px(30), Px(30));
    a->addChild(knobA);

    auto b = std::make_shared<Layout>(LayoutType::Stack);
    b->size(Px(100), Px(50));
    auto plainB = std::make_shared<Layout>(LayoutType::Stack);
    plainB->size(Px(30), Px(30));
    b->addChild(plainB);

    root->addChild(a);
    root->addChild(b);
    env.frame(root);

    CHECK_NEAR(knobA->getRect().x, 0.0f, 1.0f);

    a->addClass("active");
    b->addClass("active");
    for (int i = 0; i < 30; ++i)
        env.frame(root);

    CHECK_NEAR(knobA->getRect().x, 60.0f, 1.0f);
    CHECK_NEAR(plainB->getRect().x, 0.0f, 1.0f);
}

TEST(Style_reverseDep, class_change_reresolves_knob_with_relevant_ancestor_class)
{
    Env env;
    env.ctx.theme.clear();

    ZMarkup::loadStyleString(R"(
        .knob { position: absolute; }
        .active .knob { left: 60px; }
    )", env.ctx.theme);

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto a = std::make_shared<Layout>(LayoutType::Stack);
    a->size(Px(100), Px(50));

    auto knobA = std::make_shared<Layout>(LayoutType::Stack);
    knobA->cls("knob");
    knobA->size(Px(30), Px(30));
    a->addChild(knobA);

    root->addChild(a);
    env.frame(root);

    CHECK_NEAR(knobA->getRect().x, 0.0f, 1.0f);

    a->addClass("active");
    for (int i = 0; i < 30; ++i)
        env.frame(root);
    CHECK_NEAR(knobA->getRect().x, 60.0f, 1.0f);

    a->removeClass("active");
    for (int i = 0; i < 30; ++i)
        env.frame(root);
    CHECK_NEAR(knobA->getRect().x, 0.0f, 1.0f);
}

TEST(Style_reverseDep, class_mentioned_only_in_unmatched_rules_still_invalidates)
{
    Env env;
    env.ctx.theme.clear();

    ZMarkup::loadStyleString(R"(
        .bar { position: absolute; }
        .foo .bar { left: 50px; }
    )", env.ctx.theme);

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto child = std::make_shared<Layout>(LayoutType::Stack);
    child->cls("bar");
    child->size(Px(30), Px(30));
    root->addChild(child);

    env.frame(root);
    CHECK_NEAR(child->getRect().x, 0.0f, 1.0f);

    root->addClass("foo");
    for (int i = 0; i < 30; ++i)
        env.frame(root);
    CHECK_NEAR(child->getRect().x, 50.0f, 1.0f);
}

TEST(Widget_checkbox, click_sets_checked_pseudo_and_css_overrides_defaults)
{
    Env env;
    ZMarkup::loadStyleString(R"(
        Checkbox { background: #112233; }
        Checkbox:checked { background: #445566; }
    )", env.ctx.theme);

    auto cb = UI::Checkbox::create(false);
    cb->size(Px(24), Px(24));
    env.frame(cb);

    CHECK((cb->getStyle().background == Color{0x11, 0x22, 0x33, 0xFF}));

    env.click(cb, {12, 12});
    env.frame(cb);
    CHECK(cb->isChecked);
    CHECK(cb->getChecked());
    CHECK((cb->getStyle().background == Color{0x44, 0x55, 0x66, 0xFF}));

    cb->setChecked(false);
    CHECK(!cb->isChecked);
}

TEST(Widget_consistency, button_setText_works_with_leading_icon)
{
    auto btn = UI::Button::create(nullptr);
    auto icon = std::make_shared<Layout>();
    btn->addChild(icon);
    btn->addChild(UI::Label("Save"));

    CHECK(btn->text() == "Save");
    btn->setText("Saved!");
    CHECK(btn->text() == "Saved!");
    CHECK(btn->children.size() == 2);
}

TEST(Widget_consistency, checkbox_and_toggle_sync_getChecked_and_toggle)
{
    auto cb = UI::Checkbox::create(false);
    int cbCalls = 0;
    cb->onToggle = [&](bool) { cbCalls++; };

    cb->setChecked(true);
    CHECK(cb->getChecked());
    CHECK(cb->isChecked);
    CHECK(cbCalls == 0);

    cb->toggle(true);
    CHECK(!cb->getChecked());
    CHECK(!cb->isChecked);
    CHECK(cbCalls == 1);

    auto tg = UI::Toggle::create(false);
    int tgCalls = 0;
    tg->onToggle = [&](bool) { tgCalls++; };

    tg->setChecked(true);
    CHECK(tg->getChecked());
    CHECK(tg->isChecked);
    CHECK(tgCalls == 0);

    tg->toggle(true);
    CHECK(!tg->getChecked());
    CHECK(!tg->isChecked);
    CHECK(tgCalls == 1);
}

TEST(Widget_consistency, popup_escape_from_child_restores_previous_focus)
{
    Env env;
    auto root = UI::VStack();
    root->size(Percent(100), Percent(100));
    auto trigger = UI::Btn("Open");
    auto popup = UI::Popup::create();
    auto innerBtn = UI::Btn("Inner");
    popup->setContent(innerBtn);

    root->addChild(trigger);
    root->addChild(popup);
    env.frame(root);

    env.ctx.requestFocus(trigger);
    CHECK(env.ctx.hasFocus(trigger.get()));

    popup->openBelow(trigger);
    env.frame(root);
    CHECK(popup->isOpen());

    env.ctx.requestFocus(innerBtn);
    CHECK(env.ctx.hasFocus(innerBtn.get()));

    env.platform.pressKey(Key::Escape);
    env.frame(root);

    CHECK(!popup->isOpen());
    CHECK(env.ctx.hasFocus(trigger.get()));
}

TEST(Widget_consistency, nested_popup_inside_modal_consumes_escape_first)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    auto trigger = UI::Btn("Launch");
    auto modal = UI::Modal::create();
    auto popup = UI::Popup::create();
    popup->setContent(UI::Btn("Action"));

    modal->contentTarget()->addChild(popup);
    root->addChild(trigger);
    root->addChild(modal);
    env.frame(root);

    env.ctx.requestFocus(trigger);
    modal->show();
    env.frame(root);
    CHECK(modal->isOpen());

    popup->openAt({40.0f, 40.0f});
    env.frame(root);
    CHECK(popup->isOpen());

    // First Escape closes only the inner Popup.
    env.platform.pressKey(Key::Escape);
    env.frame(root);
    CHECK(!popup->isOpen());
    CHECK(modal->isOpen());

    // Second Escape closes the Modal and restores focus to trigger.
    env.platform.pressKey(Key::Escape);
    env.frame(root);
    CHECK(!modal->isOpen());
    CHECK(env.ctx.hasFocus(trigger.get()));
}

TEST(Cursor, default_widget_cursors_and_deduplication)
{
    Env env;
    auto root = UI::VStack();
    root->size(Percent(100), Percent(100));

    auto btn = UI::Btn("Click");
    btn->size(Px(100), Px(40));
    auto input = UI::TextInput::create();
    input->size(Px(100), Px(40));
    root->addChild(btn);
    root->addChild(input);

    // Empty area -> Default
    env.platform.moveMouse({500, 500});
    env.frame(root);
    CHECK(env.platform.currentCursor == CursorShape::Default);
    int calls0 = env.platform.setCursorCount;

    // Staying on empty area must not spam setCursor
    env.frame(root);
    CHECK(env.platform.setCursorCount == calls0);

    // Hover Button -> Pointer
    env.platform.moveMouse({50, 20});
    env.frame(root);
    CHECK(env.platform.currentCursor == CursorShape::Pointer);

    // Hover TextInput -> Text
    env.platform.moveMouse({50, 60});
    env.frame(root);
    CHECK(env.platform.currentCursor == CursorShape::Text);
}

TEST(Cursor, zstyle_cursor_overrides_default_and_inherits)
{
    Env env;
    ZMarkup::loadStyleString(R"(
        .zone { cursor: grab; }
        .drag { cursor: grab; }
        .drag:pressed { cursor: grabbing; }
        .explicit-default { cursor: default; }
        .forbidden { cursor: not-allowed; }
    )", env.ctx.theme);

    auto root = UI::VStack();
    root->size(Percent(100), Percent(100));

    auto zone = std::make_shared<Layout>(LayoutType::Vertical);
    zone->cls("zone")->size(Px(200), Px(100));

    auto childInherit = std::make_shared<Layout>(LayoutType::Stack);
    childInherit->size(Px(200), Px(50));
    childInherit->setInteractive(true);
    zone->addChild(childInherit);

    auto childDefault = std::make_shared<Layout>(LayoutType::Stack);
    childDefault->cls("explicit-default")->size(Px(200), Px(50));
    childDefault->setInteractive(true);
    zone->addChild(childDefault);

    auto forbidden = std::make_shared<Layout>(LayoutType::Stack);
    forbidden->cls("forbidden")->size(Px(100), Px(40));
    forbidden->setInteractive(true);

    auto drag = std::make_shared<Layout>(LayoutType::Stack);
    drag->cls("drag")->size(Px(100), Px(40));
    drag->setInteractive(true);
    drag->onPress = [d = drag.get()]() { d->capturePointer(); };

    root->addChild(zone);
    root->addChild(forbidden);
    root->addChild(drag);

    // Warm up layout rects before hit-testing.
    env.frame(root);

    // Inherited grab on childInherit (y: 0..50)
    env.platform.moveMouse({50, 25});
    env.frame(root);
    CHECK(env.platform.currentCursor == CursorShape::Grab);

    // Explicit cursor: default overrides inherited grab (y: 50..100)
    env.platform.moveMouse({50, 75});
    env.frame(root);
    CHECK(env.platform.currentCursor == CursorShape::Default);

    // Explicit not-allowed (y: 100..140)
    env.platform.moveMouse({50, 120});
    env.frame(root);
    CHECK(env.platform.currentCursor == CursorShape::NotAllowed);

    // Press & drag outside keeps captured node's :pressed cursor (y: 140..180)
    env.platform.pressLeft({50, 160});
    env.frame(root);
    CHECK(env.platform.currentCursor == CursorShape::Grabbing);

    env.platform.holdLeft({500, 500});
    env.frame(root);
    CHECK(env.platform.currentCursor == CursorShape::Grabbing);

    env.platform.releaseLeft({500, 500});
    env.frame(root);
    CHECK(env.platform.currentCursor == CursorShape::Default);
}

TEST(Modal_backdrop, click_outside_closes_when_enabled)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Px(600), Px(400));

    auto modal = UI::Modal::create();
    modal->size(Percent(100), Percent(100));
    auto card = UI::VStack();
    card->size(Px(200), Px(150));
    modal->contentTarget()->addChild(card);
    modal->contentTarget()->getInlineBase().width = Percent(100);
    modal->contentTarget()->getInlineBase().height = Percent(100);
    modal->contentTarget()->getInlineBase().alignItems = Align::Center;
    modal->contentTarget()->getInlineBase().justify = Justify::Center;
    root->addChild(modal);

    modal->show();
    for (int i = 0; i < 30; ++i)
        env.frame(root);
    CHECK(modal->isOpen());

    // 1. Click inside card -> stays open
    const Rect cr = card->getRect();
    env.click(root, {cr.x + cr.width * 0.5f, cr.y + cr.height * 0.5f});
    CHECK(modal->isOpen());

    // 2. Press inside card, release outside -> stays open
    env.platform.pressLeft({cr.x + 10.0f, cr.y + 10.0f});
    env.frame(root);
    env.platform.releaseLeft({10.0f, 10.0f});
    env.frame(root);
    CHECK(modal->isOpen());

    // 3. Disabled flag -> click outside stays open
    modal->closeOnBackdropClick = false;
    env.click(root, {10.0f, 10.0f});
    CHECK(modal->isOpen());

    // 4. Enabled flag -> click outside closes
    modal->closeOnBackdropClick = true;
    env.click(root, {10.0f, 10.0f});
    CHECK(!modal->isOpen());
}

TEST(Interaction_scroll, dynamic_gutter_reserves_space_only_when_scrollbar_visible)
{
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        .scroller {
            overflow-x: hidden;
            overflow-y: auto;
            width: 200px;
            height: 100px;
        }
        .item {
            width: 100%;
            height: 40px;
        }
    )", env.ctx.theme);

    auto root = std::make_shared<Layout>(LayoutType::Vertical);
    root->size(Percent(100), Percent(100));

    auto scroller = std::make_shared<Layout>(LayoutType::Vertical);
    scroller->cls("scroller");
    root->addChild(scroller);

    auto first = std::make_shared<Layout>(LayoutType::Stack);
    first->cls("item");
    scroller->addChild(first);

    env.frame(root);
    env.frame(root);

    // No overflow -> no scrollbar gutter reserved.
    CHECK_NEAR(scroller->getMaxScrollY(), 0.0f, 0.5f);
    CHECK_NEAR(first->getRect().width, 200.0f, 0.5f);

    // Add items to trigger vertical scrollbar -> reserves BAR_GUTTER on the right.
    std::vector<std::shared_ptr<Layout>> extra;
    for (int i = 0; i < 4; ++i)
    {
        auto item = std::make_shared<Layout>(LayoutType::Stack);
        item->cls("item");
        scroller->addChild(item);
        extra.push_back(item);
    }

    env.frame(root);
    env.frame(root);

    CHECK(scroller->getMaxScrollY() > 0.0f);
    CHECK_NEAR(first->getRect().width, 200.0f - ScrollController::BAR_GUTTER, 0.5f);

    // Remove extra items -> scrollbar disappears and full width is restored.
    for (auto &item : extra)
        item->removeFromParent();

    env.frame(root);
    env.frame(root);

    CHECK_NEAR(scroller->getMaxScrollY(), 0.0f, 0.5f);
    CHECK_NEAR(first->getRect().width, 200.0f, 0.5f);
}

TEST(Interaction_style, snapStyleTransitions_skips_animation_for_theme_switch)
{
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        .root { --bg: #000000; }
        .root.theme-light { --bg: #ffffff; }
        .btn {
            background: var(--bg);
            transition: background 1.0s linear;
        }
        .btn:hover { background: #888888; }
    )", env.ctx.theme);

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->cls("root")->size(Px(200), Px(100));

    auto btn = std::make_shared<Layout>(LayoutType::Stack);
    btn->cls("btn")->size(Px(100), Px(40));
    btn->setInteractive(true);
    root->addChild(btn);

    env.platform.moveMouse({500, 500});
    env.frame(root);
    CHECK((btn->getStyle().background == Color{0x00, 0x00, 0x00, 0xFF}));

    // Theme switch with snapStyleTransitions() -> snaps in a single frame.
    root->addClass("theme-light");
    root->snapStyleTransitions();
    env.frame(root);
    CHECK((btn->getStyle().background == Color{0xFF, 0xFF, 0xFF, 0xFF}));

    // Subsequent normal hover interaction still transitions smoothly.
    env.platform.moveMouse({50, 20});
    env.frame(root);
    CHECK(btn->getStyle().background.r < 0xFF);
    CHECK(btn->getStyle().background.r > 0x90);
}