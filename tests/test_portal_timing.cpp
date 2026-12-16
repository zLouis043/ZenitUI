#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "ZenitUIComponents.hpp"
#include "ZMarkup.hpp"

using namespace ZenitUI;
using namespace ZenitUI::Test;


static std::shared_ptr<ZenitUI::Layout> makeClickTargetAt(float x, float y,
                                                  float w, float h,
                                                  int& counter)
{
    auto n = std::make_shared<ZenitUI::Layout>(LayoutType::Stack);
    n->size(Px(w), Px(h));
    n->setInteractive(true);
    n->setBlocksRaycast(true);
    n->onClick = [&counter] { counter++; };
    n->getInlineBase().position = Position::Absolute;
    n->getInlineBase().left = Px(x);
    n->getInlineBase().top  = Px(y);
    return n;
}

static std::shared_ptr<ZenitUI::Layout> makePortalAt(float x, float y,
                                              float w, float h,
                                              int& counter)
{
    auto n = std::make_shared<Layout>(LayoutType::Stack);
    n->size(Px(w), Px(h));
    n->setInteractive(true);
    n->setBlocksRaycast(true);
    n->setPortal(true);
    n->onClick = [&counter] { counter++; };
    n->arrange({ x, y, w, h });
    return n;
}


TEST(Portal_timing, click_spanning_registration_frame_is_invalid)
{
    Env env;

    int normalClicks = 0;
    int portalClicks = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto normal = makeClickTargetAt(50, 50, 100, 100, normalClicks);
    root->addChild(normal);

    env.frame(root);
    env.frame(root);

    auto portal = makePortalAt(50, 50, 100, 100, portalClicks);
    root->addChild(portal);

    env.platform.pressLeft({100.0f, 100.0f});
    env.frame(root);

    env.platform.releaseLeft({100.0f, 100.0f});
    env.frame(root);

    CHECK(normalClicks == 0);
    CHECK(portalClicks == 0);
}

TEST(Portal_timing, click_after_promotion_reaches_portal)
{
    Env env;

    int normalClicks = 0;
    int portalClicks = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto normal = makeClickTargetAt(50, 50, 100, 100, normalClicks);
    root->addChild(normal);

    env.frame(root);
    env.frame(root);

    auto portal = makePortalAt(50, 50, 100, 100, portalClicks);
    root->addChild(portal);

    env.frame(root);

    env.platform.pressLeft({100.0f, 100.0f});
    env.frame(root);
    env.platform.releaseLeft({100.0f, 100.0f});
    env.frame(root);

    CHECK(portalClicks == 1);
    CHECK(normalClicks == 0);
}


TEST(Portal_timing, destroyed_portal_is_skipped)
{
    Env env;

    int portalClicks = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto portal = makePortalAt(50, 50, 100, 100, portalClicks);
    root->addChild(portal);

    env.frame(root);
    env.frame(root);

    portal->removeFromParent();
    env.frame(root);
    env.frame(root);

    env.platform.pressLeft({100.0f, 100.0f});
    env.frame(root);
    env.platform.releaseLeft({100.0f, 100.0f});
    env.frame(root);

    CHECK(portalClicks == 0);
}

TEST(Portal_timing, destroyed_portal_does_not_block_underlying)
{
    Env env;

    int normalClicks = 0;
    int portalClicks = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto normal = makeClickTargetAt(50, 50, 100, 100, normalClicks);
    root->addChild(normal);

    auto portal = makePortalAt(50, 50, 100, 100, portalClicks);
    root->addChild(portal);

    env.frame(root);
    env.frame(root);

    portal->removeFromParent();
    env.frame(root);
    env.frame(root);

    env.platform.pressLeft({100.0f, 100.0f});
    env.frame(root);
    env.platform.releaseLeft({100.0f, 100.0f});
    env.frame(root);

    CHECK(normalClicks == 1);
    CHECK(portalClicks == 0);
}


TEST(Portal_timing, last_registered_portal_wins_overlap)
{
    Env env;

    int firstClicks  = 0;
    int secondClicks = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto first  = makePortalAt(50, 50, 100, 100, firstClicks);
    auto second = makePortalAt(50, 50, 100, 100, secondClicks);

    root->addChild(first);
    root->addChild(second);

    env.frame(root);
    env.frame(root);

    env.platform.pressLeft({100.0f, 100.0f});
    env.frame(root);
    env.platform.releaseLeft({100.0f, 100.0f});
    env.frame(root);

    CHECK(secondClicks == 1);
    CHECK(firstClicks == 0);
}

TEST(Popup_callbacks, onOpen_fires)
{
    Env env;
    env.ctx.theme.clear();

    auto popup = UI::Popup::create();
    auto content = std::make_shared<Layout>(LayoutType::Stack);
    content->addChild(UI::Label("test"));
    popup->setContent(content);

    int openCount = 0;
    popup->onOpen = [&] { openCount++; };

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->addChild(popup);

    env.frame(root);

    popup->openAt({100, 100});
    CHECK(openCount == 1);

    popup->close();
    popup->openAt({200, 200});
    CHECK(openCount == 2);
}

TEST(Popup_callbacks, right_click_open_does_not_dismiss_same_frame)
{
    Env env;
    env.ctx.theme.clear();

    auto popup = UI::Popup::create();
    auto content = std::make_shared<Layout>(LayoutType::Stack);
    content->size(Px(140.0f), Px(60.0f));
    popup->setContent(content);

    auto target = std::make_shared<Layout>(LayoutType::Stack);
    target->size(Px(120.0f), Px(40.0f));
    target->setInteractive(true);
    target->onRightClick = [&]()
    {
        popup->openAt({300.0f, 300.0f});
    };

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->addChild(target);
    root->addChild(popup);

    env.frame(root);

    env.platform.pressRight({20.0f, 20.0f});
    env.frame(root);
    CHECK(popup->isOpen());

    env.platform.releaseRight({20.0f, 20.0f});
    env.frame(root);
    CHECK(popup->isOpen());

    env.platform.pressLeft({20.0f, 20.0f});
    env.frame(root);
    CHECK(!popup->isOpen());
}

TEST(Popup_callbacks, context_menu_shrinks_to_content_and_respects_explicit_width)
{
    Env env;
    env.ctx.theme.clear();

    std::vector<std::pair<std::string, std::function<void()>>> items = {
        {"Action", {}},
        {"Other voice", {}},
    };
    auto menu = UI::ContextMenu(std::move(items));

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->addChild(menu);

    env.frame(root);
    menu->openAt({20.0f, 20.0f});
    env.frame(root);

    const Rect autoRect = menu->getRect();
    CHECK(autoRect.width > 0.0f);
    CHECK(autoRect.width < root->getRect().width * 0.5f);

    menu->getInlineBase().width = Px(220.0f);
    env.frame(root);
    CHECK(menu->getRect().width >= 219.0f && menu->getRect().width <= 221.0f);
}

TEST(Popup_callbacks, context_menu_closes_before_item_callback)
{
    Env env;
    env.ctx.theme.clear();

    std::shared_ptr<UI::Popup> menu;
    bool callbackFired = false;
    bool wasOpenInCallback = true;

    std::vector<std::pair<std::string, std::function<void()>>> items = {
        {"Confirm", [&]()
         {
             callbackFired = true;
             wasOpenInCallback = menu && menu->isOpen();
         }},
    };
    menu = UI::ContextMenu(std::move(items));

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->addChild(menu);

    env.frame(root);
    menu->openAt({20.0f, 20.0f});
    env.frame(root);

    const Rect r = menu->getRect();
    const Vec2 center{r.x + r.width * 0.5f, r.y + r.height * 0.5f};

    env.platform.pressLeft(center);
    env.frame(root);
    env.platform.releaseLeft(center);
    env.frame(root);

    CHECK(callbackFired);
    CHECK(!wasOpenInCallback);
    CHECK(!menu->isOpen());
}

TEST(Popup_callbacks, wheel_outside_closes_popup_while_wheel_inside_keeps_it_open)
{
    Env env;
    env.ctx.theme.clear();

    auto popup = UI::Popup::create();
    auto content = std::make_shared<Layout>(LayoutType::Stack);
    content->size(Px(140.0f), Px(60.0f));
    popup->setContent(content);

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->addChild(popup);

    env.frame(root);
    popup->openAt({200.0f, 200.0f});
    env.frame(root);
    CHECK(popup->isOpen());

    env.platform.moveMouse({240.0f, 220.0f});
    env.platform.scrollWheel(-1.0f);
    env.frame(root);
    CHECK(popup->isOpen());

    env.platform.moveMouse({20.0f, 20.0f});
    env.platform.scrollWheel(-1.0f);
    env.frame(root);
    CHECK(!popup->isOpen());

    popup->closeOnScrollOutside = false;
    popup->openAt({200.0f, 200.0f});
    env.frame(root);
    env.platform.moveMouse({20.0f, 20.0f});
    env.platform.scrollWheel(-1.0f);
    env.frame(root);
    CHECK(popup->isOpen());
}