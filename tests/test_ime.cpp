#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "InputAccumulator.hpp"
#include "ZenitUIComponents.hpp"

#include <algorithm>
#include <string>

using namespace ZenitUI;
using namespace ZenitUI::Test;
using namespace ZenitUI::UI;

TEST(IME_textinput, preedit_renders_inline_with_underline_without_mutating_text)
{
    Env env;
    int changeCalls = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto input = TextInput::create("Hello");
    input->size(Px(240), Px(40));
    input->onTextChanged = [&](const std::string &) { ++changeCalls; };
    root->addChild(input);

    env.frame(root);
    env.ctx.requestFocus(input);
    input->setCursorPos(2); // "He|llo"
    env.frame(root);

    env.renderer.drawnTexts.clear();
    const int rectsBefore = env.renderer.fillRectCount;

    env.platform.setComposition("にほん", 3, 0);
    env.frame(root);

    CHECK(input->isComposing());
    CHECK(input->getCompositionText() == "にほん");
    CHECK(input->getText() == "Hello");
    CHECK(changeCalls == 0);

    const bool drewComposed = std::any_of(
        env.renderer.drawnTexts.begin(), env.renderer.drawnTexts.end(),
        [](const std::string &s) { return s == "Heにほんllo"; });
    CHECK(drewComposed);
    CHECK(env.renderer.fillRectCount > rectsBefore);
}

TEST(IME_textinput, commit_inserts_text_clears_composition_and_suppresses_enter_submit)
{
    Env env;
    int submits = 0;
    int changes = 0;

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto input = TextInput::create("Hi ");
    input->size(Px(240), Px(40));
    input->onSubmit = [&](const std::string &) { ++submits; };
    input->onTextChanged = [&](const std::string &) { ++changes; };
    root->addChild(input);

    env.frame(root);
    env.ctx.requestFocus(input);
    env.frame(root);

    env.platform.setComposition("にほん", 3, 0);
    env.frame(root);
    CHECK(input->isComposing());

    // Commit arrives on the same frame as Enter: must commit text without submitting.
    env.platform.commitComposition("日本");
    env.platform.pressKey(Key::Enter);
    env.frame(root);

    CHECK(!input->isComposing());
    CHECK(input->getText() == "Hi 日本");
    CHECK(changes == 1);
    CHECK(submits == 0);
    CHECK(env.ctx.hasFocus(input.get()));

    // Next Enter (no active composition) submits normally.
    env.platform.pressKey(Key::Enter);
    env.frame(root);
    CHECK(submits == 1);
    CHECK(!env.ctx.hasFocus(input.get()));
}

TEST(IME_textinput, cancel_clears_composition_and_preserves_focus_on_escape)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto input = TextInput::create("Base");
    input->size(Px(240), Px(40));
    root->addChild(input);

    env.frame(root);
    env.ctx.requestFocus(input);
    env.frame(root);

    env.platform.setComposition("かな", 2, 0);
    env.frame(root);
    CHECK(input->isComposing());

    env.platform.cancelComposition();
    env.platform.pressKey(Key::Escape);
    env.frame(root);

    CHECK(!input->isComposing());
    CHECK(input->getText() == "Base");
    CHECK(env.ctx.hasFocus(input.get()));

    // Subsequent Escape blurs normally.
    env.platform.pressKey(Key::Escape);
    env.frame(root);
    CHECK(!env.ctx.hasFocus(input.get()));
}

TEST(IME_textinput, backspace_during_composition_does_not_delete_committed_text)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto input = TextInput::create("ABC");
    input->size(Px(240), Px(40));
    root->addChild(input);

    env.frame(root);
    env.ctx.requestFocus(input);
    env.frame(root);

    env.platform.setComposition("にほ", 2, 0);
    env.frame(root);

    // IME updates pre-edit on Backspace while Key::Backspace also arrives.
    env.platform.setComposition("に", 1, 0);
    env.platform.holdKey(Key::Backspace);
    env.frame(root);

    CHECK(input->getText() == "ABC");
    CHECK(input->getCompositionText() == "に");
}

TEST(IME_textinput, setTextInputRect_updates_on_focus_deduplicates_and_clears_on_blur)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto input = TextInput::create("abc");
    input->size(Px(200), Px(40));
    root->addChild(input);

    // Unfocused: no IME rect calls.
    env.frame(root);
    CHECK(env.platform.setTextInputRectCount == 0);

    // Focus -> sets non-empty rect once.
    env.ctx.requestFocus(input);
    env.frame(root);
    CHECK(env.platform.setTextInputRectCount == 1);
    CHECK(env.platform.textInputRect.width > 0.0f);
    CHECK(env.platform.textInputRect.height > 0.0f);
    const float cursorX0 = env.platform.textInputCursorOffset;

    // Idle focused frame -> deduplicated (no extra call).
    env.frame(root);
    CHECK(env.platform.setTextInputRectCount == 1);

    // Typing shifts caret offset -> updates rect.
    env.platform.typeChar('d');
    env.frame(root);
    CHECK(env.platform.setTextInputRectCount == 2);
    CHECK(env.platform.textInputCursorOffset > cursorX0);

    // Blur -> clears IME rect to empty once.
    env.ctx.releaseFocus();
    env.frame(root);
    CHECK(env.platform.setTextInputRectCount == 3);
    CHECK_NEAR(env.platform.textInputRect.width, 0.0f, 1e-4f);
    CHECK_NEAR(env.platform.textInputRect.height, 0.0f, 1e-4f);

    // Staying unfocused -> deduplicated.
    env.frame(root);
    CHECK(env.platform.setTextInputRectCount == 3);
}

TEST(IME_textarea, preedit_commit_and_cancel_work_multiline)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto area = TextArea::create("Line 1\nLine 2", 4);
    area->size(Px(240), Px(140));
    root->addChild(area);

    env.frame(root);
    env.ctx.requestFocus(area);
    env.frame(root);
    CHECK(env.platform.textInputRect.width > 0.0f);

    env.renderer.drawnTexts.clear();
    env.platform.setComposition("テスト", 0, 3);
    env.frame(root);

    CHECK(area->isComposing());
    CHECK(area->getText() == "Line 1\nLine 2");
    const bool drewPreedit = std::any_of(
        env.renderer.drawnTexts.begin(), env.renderer.drawnTexts.end(),
        [](const std::string &s) { return s.find("テスト") != std::string::npos; });
    CHECK(drewPreedit);

    env.platform.commitComposition("試験");
    env.frame(root);

    CHECK(!area->isComposing());
    CHECK(area->getText() == "Line 1\nLine 2試験");
}

TEST(IME_textarea, focus_loss_clears_active_composition)
{
    Env env;
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));

    auto area = TextArea::create("Hello", 3);
    area->size(Px(240), Px(120));
    root->addChild(area);

    env.frame(root);
    env.ctx.requestFocus(area);
    env.frame(root);

    env.platform.setComposition("かな", 2, 0);
    env.frame(root);
    CHECK(area->isComposing());

    env.ctx.releaseFocus();
    env.frame(root);

    CHECK(!area->isComposing());
    CHECK(area->getText() == "Hello");
    CHECK_NEAR(env.platform.textInputRect.width, 0.0f, 1e-4f);
}

TEST(IME_accumulator, composition_and_commit_ordering)
{
    InputAccumulator acc;

    acc.pushComposition("にほん", 3, 0);
    InputEvents ev1 = acc.drainEvents();
    CHECK(ev1.hasCompositionUpdate);
    CHECK(ev1.compositionText == "にほん");
    CHECK(ev1.compositionCursor == 3);
    CHECK(!ev1.compositionCommitted);

    // No new IME event -> hasCompositionUpdate is false on next drain.
    InputEvents ev2 = acc.drainEvents();
    CHECK(!ev2.hasCompositionUpdate);

    // Text commit clears active composition and delivers codepoints.
    acc.pushTextUtf8("日本");
    InputEvents ev3 = acc.drainEvents();
    CHECK(ev3.hasCompositionUpdate);
    CHECK(ev3.compositionCommitted);
    CHECK(ev3.compositionText.empty());
    CHECK(ev3.chars.size() == 2);
}