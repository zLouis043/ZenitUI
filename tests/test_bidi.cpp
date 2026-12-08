#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "text/TextEngine.hpp"

#include <cmath>
#include <string>

using namespace ZenitUI;
using namespace ZenitUI::Test;

#ifndef ZENITUI_TEXT_BACKEND_LITE
TEST(Bidi_text, detect_direction_ltr_rtl_and_neutral)
{
    CHECK(TextEngine::detectDirection("Hello world") == TextDirection::LTR);
    CHECK(TextEngine::detectDirection("12345 !") == TextDirection::LTR);
    CHECK(TextEngine::detectDirection("שלום עולם") == TextDirection::RTL);
    CHECK(TextEngine::detectDirection("مرحبا بالعالم") == TextDirection::RTL);
    // Neutral prefix before first strong RTL character -> RTL
    CHECK(TextEngine::detectDirection("123 שלום") == TextDirection::RTL);
    // Strong LTR first -> LTR
    CHECK(TextEngine::detectDirection("Hello שלום") == TextDirection::LTR);
}

TEST(Bidi_text, pure_rtl_visual_order_caret_and_hittest)
{
    TextEngine engine;
    engine.setFallbackCharWidth(10.0f);

    // Three 2-byte Hebrew letters: א [0..2), ב [2..4), ג [4..6)
    const std::string text = "אבג";
    TextMeasureSpec spec;
    spec.fontSize = 16.0f;
    spec.direction = TextDirection::Auto;

    TextLayout lo = engine.layout(text, spec);
    CHECK(lo.resolvedDirection == TextDirection::RTL);
    CHECK(lo.lines.size() == 1);
    const auto &ln = lo.lines[0];
    CHECK(ln.isRtl);
    CHECK(ln.glyphs.size() == 3);

    // Visual left-to-right order must be: ג (4), ב (2), א (0)
    CHECK(ln.glyphs[0].cluster == 4);
    CHECK(ln.glyphs[1].cluster == 2);
    CHECK(ln.glyphs[2].cluster == 0);
    CHECK(ln.glyphs[0].rtl && ln.glyphs[1].rtl && ln.glyphs[2].rtl);

    // Caret positions: byte 0 at right edge (30), byte 2 at 20, byte 4 at 10, byte 6 at 0
    CHECK_NEAR(TextEngine::caretXOnLine(ln, 0), 30.0f, 0.5f);
    CHECK_NEAR(TextEngine::caretXOnLine(ln, 2), 20.0f, 0.5f);
    CHECK_NEAR(TextEngine::caretXOnLine(ln, 4), 10.0f, 0.5f);
    CHECK_NEAR(TextEngine::caretXOnLine(ln, 6), 0.0f, 0.5f);

    // Hit-testing from left edge to right edge
    CHECK(TextEngine::hitTestLine(text, ln, 2.0f) == 6);  // left half of ג -> after ג
    CHECK(TextEngine::hitTestLine(text, ln, 8.0f) == 4);  // right half of ג -> before ג
    CHECK(TextEngine::hitTestLine(text, ln, 12.0f) == 4); // left half of ב -> after ב
    CHECK(TextEngine::hitTestLine(text, ln, 18.0f) == 2); // right half of ב -> before ב
    CHECK(TextEngine::hitTestLine(text, ln, 28.0f) == 0); // right half of א -> before א
}

TEST(Bidi_text, mixed_ltr_and_rtl_visual_runs_and_split_selection)
{
    TextEngine engine;
    engine.setFallbackCharWidth(10.0f);

    // "Hi אב!" -> bytes: H[0,1), i[1,2), ' '[2,3), א[3,5), ב[5,7), ![7,8)
    const std::string text = "Hi אב!";
    TextMeasureSpec spec;
    spec.fontSize = 16.0f;
    spec.direction = TextDirection::LTR;

    TextLayout lo = engine.layout(text, spec);
    CHECK(lo.resolvedDirection == TextDirection::LTR);
    CHECK(lo.lines.size() == 1);
    const auto &ln = lo.lines[0];
    CHECK(!ln.isRtl);
    CHECK(ln.glyphs.size() == 6);

    // Visual order: H(0), i(1), ' '(2), ב(5), א(3), !(7)
    CHECK(ln.glyphs[0].cluster == 0 && !ln.glyphs[0].rtl);
    CHECK(ln.glyphs[1].cluster == 1 && !ln.glyphs[1].rtl);
    CHECK(ln.glyphs[2].cluster == 2 && !ln.glyphs[2].rtl);
    CHECK(ln.glyphs[3].cluster == 5 && ln.glyphs[3].rtl);
    CHECK(ln.glyphs[4].cluster == 3 && ln.glyphs[4].rtl);
    CHECK(ln.glyphs[5].cluster == 7 && !ln.glyphs[5].rtl);

    // Logical selection [2, 5) = ' ' (x=20..30) + א (x=40..50) -> 2 disjoint visual rects!
    auto rects = TextEngine::selectionRects(lo, 2, 5);
    CHECK(rects.size() == 2);
    CHECK_NEAR(rects[0].x, 20.0f, 0.5f);
    CHECK_NEAR(rects[0].width, 10.0f, 0.5f);
    CHECK_NEAR(rects[1].x, 40.0f, 0.5f);
    CHECK_NEAR(rects[1].width, 10.0f, 0.5f);
}

TEST(Bidi_text, text_align_start_and_end_respect_line_direction)
{
    TextEngine engine;
    engine.setFallbackCharWidth(10.0f);

    TextMeasureSpec spec;
    spec.fontSize = 16.0f;
    spec.direction = TextDirection::RTL;

    const std::string text = "אבג"; // width = 30px
    TextLayout lo = engine.layout(text, spec);

    // In a 200px box, RTL Align::Start aligns to right edge (x = 170..200),
    // so byte 0 (leading edge of RTL) sits at x = 200.
    Rect cStart = TextEngine::caretRect(lo, 0, 2.0f, Align::Start, 200.0f);
    CHECK_NEAR(cStart.x, 200.0f, 0.5f);

    // RTL Align::End aligns to left edge (x = 0..30), so byte 0 sits at x = 30.
    Rect cEnd = TextEngine::caretRect(lo, 0, 2.0f, Align::End, 200.0f);
    CHECK_NEAR(cEnd.x, 30.0f, 0.5f);

    // Cache must distinguish LTR vs RTL for identical text.
    TextMeasureSpec ltrSpec = spec;
    ltrSpec.direction = TextDirection::LTR;
    auto cLtr = engine.layoutCached("123", ltrSpec);
    auto cRtl = engine.layoutCached("123", spec);
    CHECK(cLtr->resolvedDirection == TextDirection::LTR);
    CHECK(cRtl->resolvedDirection == TextDirection::RTL);
}
#endif

TEST(Bidi_layout, dir_property_inherits_via_zstyle_and_zmarkup)
{
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        .rtl-root { dir: rtl; }
        .ltr-override { dir: ltr; }
    )", env.ctx.theme);

    auto ui = ZMarkup::build(R"(
        VStack.rtl-root width="300px" height="200px" {
            HStack@child {
                Text@leaf "שלום"
            }
            HStack.ltr-override@sub {
                Text@subleaf "Hello"
            }
        }
    )", env.ctx);

    env.frame(ui.root());

    CHECK(ui.root()->getStyle().dir == TextDirection::RTL);
    CHECK(ui.ref("child")->getStyle().dir == TextDirection::RTL);
    CHECK(ui.ref("leaf")->getStyle().dir == TextDirection::RTL);
    CHECK(ui.ref("sub")->getStyle().dir == TextDirection::LTR);
    CHECK(ui.ref("subleaf")->getStyle().dir == TextDirection::LTR);
}

TEST(Bidi_layout, hstack_rtl_mirrors_children_and_justify)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto row = UI::HStack();
    row->size(Px(300), Px(60));
    row->getInlineBase().dir = TextDirection::RTL;
    row->getInlineBase().gap = Px(10);
    row->getInlineBase().justify = Justify::Start;

    auto a = std::make_shared<Layout>(LayoutType::Stack)->size(Px(100), Px(40));
    auto b = std::make_shared<Layout>(LayoutType::Stack)->size(Px(50), Px(40));
    row->addChild(a);
    row->addChild(b);
    root->addChild(row);

    env.frame(root);

    // Justify::Start in RTL packs against the right edge: A=[200..300], B=[140..190]
    CHECK_NEAR(a->getRect().x, 200.0f, 0.5f);
    CHECK_NEAR(b->getRect().x, 140.0f, 0.5f);

    // Justify::End in RTL packs against the left edge: A=[60..160], B=[0..50]
    row->getInlineBase().justify = Justify::End;
    env.frame(root);
    CHECK_NEAR(a->getRect().x, 60.0f, 0.5f);
    CHECK_NEAR(b->getRect().x, 0.0f, 0.5f);

    // Justify::SpaceBetween in RTL: A on far right [200..300], B on far left [0..50]
    row->getInlineBase().justify = Justify::SpaceBetween;
    env.frame(root);
    CHECK_NEAR(a->getRect().x, 200.0f, 0.5f);
    CHECK_NEAR(b->getRect().x, 0.0f, 0.5f);
}

TEST(Bidi_layout, hstack_wrap_rtl_mirrors_each_line)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto row = UI::HStack();
    row->size(Px(220), Px(150));
    row->getInlineBase().dir = TextDirection::RTL;
    row->getInlineBase().wrap = true;
    row->getInlineBase().gap = Px(10);

    auto a = std::make_shared<Layout>(LayoutType::Stack)->size(Px(100), Px(30));
    auto b = std::make_shared<Layout>(LayoutType::Stack)->size(Px(100), Px(30));
    auto c = std::make_shared<Layout>(LayoutType::Stack)->size(Px(80), Px(30));
    row->addChild(a);
    row->addChild(b);
    row->addChild(c);
    root->addChild(row);

    env.frame(root);

    // Line 1: A=[120..220], B=[10..110]; Line 2: C=[140..220]
    CHECK_NEAR(a->getRect().x, 120.0f, 0.5f);
    CHECK_NEAR(b->getRect().x, 10.0f, 0.5f);
    CHECK_NEAR(c->getRect().x, 140.0f, 0.5f);
    CHECK(c->getRect().y > a->getRect().y);
}

TEST(Bidi_layout, vstack_and_stack_rtl_align_start_and_end)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto col = UI::VStack();
    col->size(Px(200), Px(120));
    col->getInlineBase().dir = TextDirection::RTL;
    col->getInlineBase().alignItems = Align::Start;

    auto itemStart = std::make_shared<Layout>(LayoutType::Stack)->size(Px(60), Px(30));
    auto itemEnd = std::make_shared<Layout>(LayoutType::Stack)->size(Px(60), Px(30));
    itemEnd->getInlineBase().alignH = Align::End;

    col->addChild(itemStart);
    col->addChild(itemEnd);
    root->addChild(col);

    env.frame(root);

    // Start in RTL -> right edge (x = 140); End in RTL -> left edge (x = 0)
    CHECK_NEAR(itemStart->getRect().x, 140.0f, 0.5f);
    CHECK_NEAR(itemEnd->getRect().x, 0.0f, 0.5f);
}

#ifndef ZENITUI_TEXT_BACKEND_LITE
TEST(Bidi_widgets, textinput_rtl_click_and_ime_rect_use_right_aligned_origin)
{
    Env env;
    env.ctx.textEngine.setFallbackCharWidth(10.0f);

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto input = UI::TextInput::create("אבג"); // 3 clusters * 10px = 30px
    input->size(Px(200), Px(40));
    input->getInlineBase().padding = Spacing(Px(0));
    input->getInlineBase().borderWidth = Spacing(Px(0));
    input->getInlineBase().letterSpacing = Px(0);
    input->getInlineBase().dir = TextDirection::RTL;
    root->addChild(input);

    env.frame(root);
    env.ctx.requestFocus(input);
    input->setCursorPos(0);
    env.frame(root);

    // Byte 0 of RTL text inside a 200px box sits at the right edge (~200px).
    CHECK_NEAR(env.platform.textInputCursorOffset, 200.0f, 1.0f);

    // Clicking near the left side of the 30px RTL string (x=172 -> inside left half of ג)
    // maps to byte 6 (end of string).
    env.click(root, {172, 20});
    CHECK(input->getCursorPos() == 6);
}

TEST(Bidi_widgets, textarea_rtl_hittest_and_caret_respect_inner_width)
{
    Env env;
    env.ctx.textEngine.setFallbackCharWidth(10.0f);

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto area = UI::TextArea::create("אבג", 3);
    area->size(Px(208), Px(100)); // innerW = 200 (after 8px scrollbar reserve)
    area->getInlineBase().padding = Spacing(Px(0));
    area->getInlineBase().borderWidth = Spacing(Px(0));
    area->getInlineBase().dir = TextDirection::RTL;
    root->addChild(area);

    env.frame(root);
    env.ctx.requestFocus(area);
    area->setCursorPos(0);
    env.frame(root);

    CHECK_NEAR(env.platform.textInputCursorOffset, 200.0f, 1.0f);
}

#endif