#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "TextEngine.hpp"

#include <cmath>
#include <string>

using namespace ZenitUI;
using namespace ZenitUI::Test;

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