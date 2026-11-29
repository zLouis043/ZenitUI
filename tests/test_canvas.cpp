#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "ZenitUIComponents.hpp"

using namespace ZenitUI;
using namespace ZenitUI::Test;
using namespace ZenitUI::UI;


TEST(Canvas, pushes_offset_transform_inside_target)
{
    Env env;

    auto canvas = CanvasLayout::create();
    canvas->size(Px(200), Px(150));

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->addChild(canvas);

    env.frame(root);

    Rect r = canvas->getRect();

    bool found = false;
    for (const auto& t : env.renderer.transformHistory)
    {
        if (t.pivot.x == 0.0f && t.pivot.y == 0.0f &&
            t.translate.x == -r.x && t.translate.y == -r.y)
        {
            found = true;
            break;
        }
    }
    CHECK(found);
}

TEST(Canvas, offset_transform_matches_canvas_rect)
{
    Env env;

    auto canvas = CanvasLayout::create();
    canvas->size(Px(180), Px(120));

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->getInlineBase().padding = Spacing(Px(30));
    root->addChild(canvas);

    env.frame(root);

    Rect r = canvas->getRect();
    CHECK(r.x > 0.0f);
    CHECK(r.y > 0.0f);

    bool found = false;
    for (const auto& t : env.renderer.transformHistory)
    {
        if (t.pivot.x == 0.0f && t.pivot.y == 0.0f &&
            t.translate.x == -r.x && t.translate.y == -r.y)
        {
            found = true;
            break;
        }
    }
    CHECK(found);
}

TEST(Canvas, effect_property_pushes_shader)
{
    Env env;
    env.renderer.supportsEffects = true;
    env.assets.registerEffect("wave_post");

    auto canvas = CanvasLayout::create();
    canvas->size(Px(200), Px(150));

    canvas->getInlineBase().effect = "wave_post";

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->addChild(canvas);

    env.frame(root);

    CHECK(env.renderer.pushEffectCount >= 1);
    CHECK(env.renderer.lastPushedEffect.valid());
}

TEST(Canvas, no_effect_means_no_push)
{
    Env env;
    env.renderer.supportsEffects = true;

    auto canvas = CanvasLayout::create();
    canvas->size(Px(200), Px(150));

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->addChild(canvas);

    env.frame(root);

    CHECK(env.renderer.pushEffectCount == 0);
}

TEST(Canvas, off_origin_canvas_does_not_cull_children_and_cleans_target_on_detach)
{
    Env env;
    env.renderer.supportsEffects = true;
    env.renderer.supportsNestedTargets = true;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Px(800), Px(600));

    auto canvas = UI::CanvasLayout::create();
    canvas->getInlineBase().position = Position::Absolute;
    canvas->getInlineBase().left = Px(500);
    canvas->getInlineBase().top = Px(300);
    canvas->size(Px(100), Px(100));

    auto child = std::make_shared<Layout>(LayoutType::Stack);
    child->size(Px(40), Px(40));
    child->getInlineBase().background = Colors::Red;
    canvas->addChild(child);
    root->addChild(canvas);

    env.frame(root);
    CHECK(env.renderer.fillRectCount >= 1);
    CHECK(env.renderer.liveTargets == 1);

    root->removeChild(canvas.get());
    CHECK(env.renderer.liveTargets == 0);
}