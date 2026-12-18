#include "components/TextArea.hpp"
#include "Utf8.hpp"

#include <algorithm>
#include <cmath>

namespace ZenitUI::UI
{
    namespace
    {
        size_t utf8ByteOffsetForCodepoints(std::string_view s, int cpOffset)
        {
            if (cpOffset <= 0)
                return 0;
            size_t pos = 0;
            int count = 0;
            while (pos < s.size() && count < cpOffset)
            {
                (void)Utf8::next(s, pos);
                ++count;
            }
            return pos;
        }
    } // namespace

    TextArea::TextArea(std::string initial, int rows)
        : TLayout<TextArea>(LayoutType::Stack),
          text(std::move(initial)),
          rows_(std::max(1, rows))
    {
        setInteractive(true);
        setFocusable(true);
        setStyleTag("TextArea");
        cursorPos = (int)text.size();
        saveHistory();

        auto &defs = style_.ensureInlineDefaults();
        defs.background = Color{18, 18, 20, 255};
        defs.color = Colors::White;
        defs.radius = Px(6.0f);
        defs.padding = Spacing(Px(8.0f), Px(12.0f));
        defs.borderColor = Color{51, 51, 56, 255};
        defs.borderWidth = Px(1.0f);
        defs.cursor = CursorShape::Text;
        internal_.pendingTransition = 1;
    }

    void TextArea::setText(std::string t)
    {
        text = std::move(t);
        cursorPos = static_cast<int>(
            Utf8::snapFloor(text, std::min<size_t>(static_cast<size_t>(std::max(0, cursorPos)), text.size())));
        selectionStart = -1;
        scrollY = 0.0f;
        text_dirty = true;
        internal_.pendingTransition = 1;
        compositionText_.clear();
        displayText_.clear();
        compositionCursor_ = 0;
        compositionSelLen_ = 0;
        text_dirty = true;
        invalidateLayerCache();
        saveHistory();
    }

    void TextArea::setCursorPos(int pos)
    {
        size_t clamped = static_cast<size_t>(std::clamp(pos, 0, static_cast<int>(text.size())));
        cursorPos = static_cast<int>(Utf8::snapFloor(text, clamped));
        selectionStart = -1;
        internal_.pendingTransition = 1;
        invalidateLayerCache();
    }

    void TextArea::setPlaceholder(std::string p)
    {
        placeholder = std::move(p);
        placeholder_dirty = true;
        internal_.pendingTransition = 1;
        invalidateLayerCache();
    }

    void TextArea::setPlaceholderWrap(bool w)
    {
        placeholderWrap_ = w;
        placeholder_dirty = true;
        internal_.pendingTransition = 1;
        invalidateLayerCache();
    }

    void TextArea::setRows(int r)
    {
        rows_ = std::max(1, r);
        internal_.pendingTransition = 1;
        invalidateLayerCache();
    }

    void TextArea::setFont(FontHandle f)
    {
        defaultFont = f;
        text_dirty = true;
        placeholder_dirty = true;
        internal_.pendingTransition = 1;
        invalidateLayerCache();
    }

    Vec2 TextArea::computeIntrinsicSize(float /*availW*/, float /*availH*/)
    {
        auto *ctx = context();
        if (!ctx)
            return {0.0f, 0.0f};

        TextMeasureSpec mSpec = makeSpec(style_.currentStyle);
        mSpec.letterSpacing = 0.0f;
        float charW = ctx->textEngine.measureText("M", mSpec).x;
        if (charW <= 0.0f)
            charW = mSpec.fontSize * 0.6f;

        const float lineH = mSpec.lineHeight;
        return {std::max(180.0f, charW * 16.0f), std::max(40.0f, lineH * (float)rows_)};
    }

    void TextArea::onEnabledChanged(bool nowEnabled)
    {
        if (!nowEnabled)
        {
            hasFocusCache = false;
            repeatStates.clear();
            cursorBlink = 0.0f;
            selectionStart = -1;
            compositionText_.clear();
            displayText_.clear();
            compositionCursor_ = 0;
            compositionSelLen_ = 0;
            text_dirty = true;
            invalidateLayerCache();
        }
    }

    void TextArea::onUpdate(float dt)
    {
        auto *ctx = context();
        if (!ctx)
            return;

        const int cursor0 = cursorPos;
        const int sel0 = selectionStart;
        const float scroll0 = scrollY;
        const bool focus0 = hasFocusCache;
        const bool blink0 = (cursorBlink < 0.5f);
        const std::string comp0 = compositionText_;
        const int compCur0 = compositionCursor_;
        const int compSel0 = compositionSelLen_;
        bool changed = false;

        struct CacheGuard
        {
            TextArea &self;
            int cursor0;
            int sel0;
            float scroll0;
            bool focus0;
            bool blink0;
            const std::string &comp0;
            int compCur0;
            int compSel0;
            bool &textChanged;

            ~CacheGuard()
            {
                const bool blinkNow = (self.cursorBlink < 0.5f);
                if (textChanged ||
                    self.cursorPos != cursor0 ||
                    self.selectionStart != sel0 ||
                    std::abs(self.scrollY - scroll0) > 0.01f ||
                    self.hasFocusCache != focus0 ||
                    self.compositionText_ != comp0 ||
                    self.compositionCursor_ != compCur0 ||
                    self.compositionSelLen_ != compSel0 ||
                    (self.hasFocusCache && self.config.enabled && blinkNow != blink0))
                {
                    self.invalidateLayerCache();
                }
            }
        } cacheGuard{*this, cursor0, sel0, scroll0, focus0, blink0, comp0, compCur0, compSel0, changed};

        hasFocusCache = ctx->hasFocus(this);
        cursorBlink += dt;
        if (cursorBlink > 1.0f)
            cursorBlink -= 1.0f;

        auto &ev = ctx->inputEvents;
        const Vec2 vp = viewportSize();

        const float bwl = style_.currentStyle.borderWidth.left.resolveH(rect.width, rect.height, vp);
        const float bwr = style_.currentStyle.borderWidth.right.resolveH(rect.width, rect.height, vp);
        const float bwt = style_.currentStyle.borderWidth.top.resolveV(rect.width, rect.height, vp);
        const float bwb = style_.currentStyle.borderWidth.bottom.resolveV(rect.width, rect.height, vp);

        const float pl = style_.currentStyle.padding.left.resolveH(rect.width, rect.height, vp) + bwl;
        const float pr = style_.currentStyle.padding.right.resolveH(rect.width, rect.height, vp) + bwr;
        const float pt = style_.currentStyle.padding.top.resolveV(rect.width, rect.height, vp) + bwt;
        const float pb = style_.currentStyle.padding.bottom.resolveV(rect.width, rect.height, vp) + bwb;

        const float innerW = std::max(0.0f, rect.width - pl - pr - 8.0f);
        const float innerH = std::max(0.0f, rect.height - pt - pb);

        const float fs = style_.currentStyle.fontSize.resolveV(vp.x, vp.y, vp);
        const float lineH = fs * 1.4f;

        auto clearComposition = [&]()
        {
            if (!compositionText_.empty() || !displayText_.empty())
                text_dirty = true;
            compositionText_.clear();
            displayText_.clear();
            compositionCursor_ = 0;
            compositionSelLen_ = 0;
        };

        ensureLines(innerW, style_.currentStyle);

        const float totalH = textLayout_ ? textLayout_->size.y : lineH;
        const float maxScroll = std::max(0.0f, totalH - innerH);
        scrollY = std::clamp(scrollY, 0.0f, maxScroll);

        // Vertical mouse-wheel scrolling (yields to parent scroll containers at bounds).
        if (!ctx->wheelConsumedThisFrame && ctx->topmostConsumer == this &&
            rect.contains(ctx->pointer.pos) && ctx->pointer.wheelY != 0.0f && maxScroll > 0.0f)
        {
            float nextScroll = std::clamp(scrollY - ctx->pointer.wheelY * lineH * 2.0f, 0.0f, maxScroll);
            if (std::abs(nextScroll - scrollY) > 0.01f)
            {
                scrollY = nextScroll;
                ctx->wheelConsumedThisFrame = true;
            }
        }

        if (state.pressed && !hasPointerCapture())
        {
            if (!compositionText_.empty())
            {
                clearComposition();
                ensureLines(innerW, style_.currentStyle);
            }
            capturePointer();
            ctx->requestFocus(shared_from_this());

            double now = ctx->platform ? ctx->platform->time() : ctx->time;
            clickCount = (now - lastClickTime < 0.4) ? (clickCount + 1) : 1;
            lastClickTime = now;

            cursorPos = cursorIndexFromPos(ctx->pointer.pos.x - rect.x, ctx->pointer.pos.y - rect.y, pl, pt);
            selectionStart = cursorPos;

            if (clickCount == 2)
            {
                selectWordAtCursor();
            }
            else if (clickCount >= 3)
            {
                selectionStart = 0;
                cursorPos = (int)text.size();
            }

            cursorBlink = 0.0f;
            internal_.pendingTransition = 1;
        }

        if (hasPointerCapture() && clickCount == 1)
        {
            int newPos = cursorIndexFromPos(ctx->pointer.pos.x - rect.x, ctx->pointer.pos.y - rect.y, pl, pt);
            if (newPos != cursorPos)
            {
                cursorPos = newPos;
                cursorBlink = 0.0f;
                internal_.pendingTransition = 1;
            }
        }

        if (!hasFocusCache)
        {
            repeatStates.clear();
            selectionStart = -1;
            clearComposition();
            return;
        }

        auto deleteSelection = [&]()
        {
            if (selectionStart != -1 && selectionStart != cursorPos)
            {
                int s1 = std::min(selectionStart, cursorPos);
                int s2 = std::max(selectionStart, cursorPos);
                text.erase(text.begin() + s1, text.begin() + s2);
                cursorPos = s1;
                selectionStart = -1;
                text_dirty = true;
                changed = true;
                return true;
            }
            selectionStart = -1;
            return false;
        };

        bool keepCursorInView = false;
        const bool wasComposing = !compositionText_.empty();

        // 1. Apply IME pre-edit update (if any arrived this frame).
        if (ev.hasCompositionUpdate)
        {
            if (!ev.compositionText.empty())
            {
                deleteSelection();
                compositionText_ = ev.compositionText;
                compositionCursor_ = ev.compositionCursor;
                compositionSelLen_ = std::max(0, ev.compositionSelectionLen);
                text_dirty = true;
                cursorBlink = 0.0f;
                internal_.pendingTransition = 1;
                keepCursorInView = true;
            }
            else
            {
                clearComposition();
                internal_.pendingTransition = 1;
            }
        }

        // 2. Insert committed chars (typing or IME commit).
        const bool shortcutMod = (ctx->modifiers.ctrl && !ctx->modifiers.alt) || ctx->modifiers.super;
        if (!shortcutMod)
        {
            bool inserted = false;
            for (int c : ev.chars)
            {
                uint32_t cp = static_cast<uint32_t>(c);
                if (!Utf8::isPrintable(cp))
                    continue;
                if (!compositionText_.empty())
                    clearComposition();
                deleteSelection();
                std::string encoded = Utf8::encode(cp);
                text.insert(static_cast<size_t>(cursorPos), encoded);
                cursorPos += static_cast<int>(encoded.size());
                text_dirty = true;
                changed = true;
                inserted = true;
                keepCursorInView = true;
            }
            if (inserted)
                saveHistory();
        }

        const bool composingNow = !compositionText_.empty();
        const bool suppressNavKeys = composingNow || (wasComposing && (ev.hasCompositionUpdate || ev.compositionCommitted || !ev.chars.empty()));

        auto syncViewAndImeRect = [&](bool scrollToCaret)
        {
            ensureLines(innerW, style_.currentStyle);
            if (!textLayout_ || textLayout_->lines.empty())
                return;

            const size_t activeCaretByte = !compositionText_.empty()
                                               ? (static_cast<size_t>(cursorPos) +
                                                  (compositionCursor_ >= 0
                                                       ? utf8ByteOffsetForCodepoints(compositionText_, compositionCursor_)
                                                       : compositionText_.size()))
                                               : static_cast<size_t>(cursorPos);

            if (scrollToCaret)
            {
                const size_t curLine = TextEngine::lineIndexForByte(*textLayout_, activeCaretByte);
                const float curTop = textLayout_->lines[curLine].yOffset;
                const float curBot = curTop + textLayout_->lines[curLine].height;
                if (curTop < scrollY)
                    scrollY = curTop;
                if (curBot > scrollY + innerH)
                    scrollY = curBot - innerH;
                const float newMax = std::max(0.0f, textLayout_->size.y - innerH);
                scrollY = std::clamp(scrollY, 0.0f, newMax);
            }

            if (hasFocusCache && config.enabled)
            {
                const Rect cr = TextEngine::caretRect(*textLayout_, activeCaretByte, 2.0f, Align::Start, innerW);
                const float caretScreenY = rect.y + pt + cr.y - scrollY;
                const float clampedY = std::clamp(
                    caretScreenY, rect.y + pt, rect.y + pt + std::max(0.0f, innerH - lineH));
                ctx->setTextInputRect(
                    {rect.x + pl, clampedY, innerW, lineH},
                    std::clamp(cr.x, 0.0f, innerW));
            }
        };

        if (suppressNavKeys)
        {
            repeatStates.clear();
            if (changed)
            {
                internal_.pendingTransition = 1;
                if (onTextChanged)
                    onTextChanged(text);
            }
            syncViewAndImeRect(keepCursorInView);
            return;
        }

        if (shortcutMod)
        {
            for (int k : ev.keys)
            {
                if (k == Key::A)
                {
                    selectionStart = 0;
                    cursorPos = (int)text.size();
                    internal_.pendingTransition = 1;
                }
                else if (k == Key::C || k == Key::X)
                {
                    if (selectionStart != -1 && selectionStart != cursorPos)
                    {
                        int s1 = std::min(selectionStart, cursorPos);
                        int s2 = std::max(selectionStart, cursorPos);
                        if (ctx->platform)
                            ctx->platform->setClipboardText(text.substr(s1, s2 - s1));
                        if (k == Key::X)
                        {
                            deleteSelection();
                            saveHistory();
                            keepCursorInView = true;
                        }
                    }
                }
                else if (k == Key::V)
                {
                    deleteSelection();
                    std::string clean = ctx->platform
                                            ? Utf8::sanitizeMultiLine(ctx->platform->getClipboardText())
                                            : std::string{};
                    if (!clean.empty())
                    {
                        text.insert(static_cast<size_t>(cursorPos), clean);
                        cursorPos += static_cast<int>(clean.size());
                        changed = true;
                    }
                    if (changed)
                    {
                        text_dirty = true;
                        saveHistory();
                        keepCursorInView = true;
                    }
                }
                else if (k == Key::Z)
                {
                    if (ctx->modifiers.shift)
                        redo();
                    else
                        undo();
                    keepCursorInView = true;
                }
                else if (k == Key::Y)
                {
                    redo();
                    keepCursorInView = true;
                }
            }
        }

        auto moveVertical = [&](int dir)
        {
            ensureLines(innerW, style_.currentStyle);
            if (!textLayout_ || textLayout_->lines.empty())
                return;

            const size_t curLine = TextEngine::lineIndexForByte(*textLayout_, static_cast<size_t>(cursorPos));
            const int targetLine = std::clamp(
                static_cast<int>(curLine) + dir, 0, static_cast<int>(textLayout_->lines.size()) - 1);
            if (targetLine == static_cast<int>(curLine))
                return;

            const float curX = TextEngine::caretRect(
                                   *textLayout_, static_cast<size_t>(cursorPos), 2.0f, Align::Start, innerW)
                                   .x;
            const auto &tLine = textLayout_->lines[static_cast<size_t>(targetLine)];
            const float tOff = tLine.isRtl ? (innerW - tLine.width) : 0.0f;
            cursorPos = static_cast<int>(
                TextEngine::hitTestLine(text, tLine, curX - tOff, true));
            internal_.pendingTransition = 1;
            keepCursorInView = true;
        };

        auto doAction = [&](int key)
        {
            bool actionChanged = false;
            const bool wordJump = shortcutMod;
            switch (key)
            {
            case Key::Backspace:
                if (deleteSelection())
                    actionChanged = true;
                else if (cursorPos > 0)
                {
                    size_t prev = wordJump
                                      ? Utf8::prevWordBoundary(text, static_cast<size_t>(cursorPos))
                                      : Utf8::prevCluster(text, static_cast<size_t>(cursorPos));
                    text.erase(prev, static_cast<size_t>(cursorPos) - prev);
                    cursorPos = static_cast<int>(prev);
                    actionChanged = true;
                }
                break;
            case Key::Delete:
                if (deleteSelection())
                    actionChanged = true;
                else if (cursorPos < static_cast<int>(text.size()))
                {
                    size_t next = wordJump
                                      ? Utf8::nextWordBoundary(text, static_cast<size_t>(cursorPos))
                                      : Utf8::nextCluster(text, static_cast<size_t>(cursorPos));
                    text.erase(static_cast<size_t>(cursorPos), next - static_cast<size_t>(cursorPos));
                    actionChanged = true;
                }
                break;
            case Key::Left:
                if (ctx->modifiers.shift)
                {
                    if (selectionStart == -1)
                        selectionStart = cursorPos;
                }
                else
                    selectionStart = -1;
                if (cursorPos > 0)
                {
                    size_t prev = wordJump
                                      ? Utf8::prevWordBoundary(text, static_cast<size_t>(cursorPos))
                                      : Utf8::prevCluster(text, static_cast<size_t>(cursorPos));
                    cursorPos = static_cast<int>(prev);
                    internal_.pendingTransition = 1;
                }
                break;
            case Key::Right:
                if (ctx->modifiers.shift)
                {
                    if (selectionStart == -1)
                        selectionStart = cursorPos;
                }
                else
                    selectionStart = -1;
                if (cursorPos < static_cast<int>(text.size()))
                {
                    size_t next = wordJump
                                      ? Utf8::nextWordBoundary(text, static_cast<size_t>(cursorPos))
                                      : Utf8::nextCluster(text, static_cast<size_t>(cursorPos));
                    cursorPos = static_cast<int>(next);
                    internal_.pendingTransition = 1;
                }
                break;
            case Key::Up:
                if (ctx->modifiers.shift)
                {
                    if (selectionStart == -1)
                        selectionStart = cursorPos;
                }
                else
                    selectionStart = -1;
                moveVertical(-1);
                break;
            case Key::Down:
                if (ctx->modifiers.shift)
                {
                    if (selectionStart == -1)
                        selectionStart = cursorPos;
                }
                else
                    selectionStart = -1;
                moveVertical(1);
                break;
            default:
                break;
            }
            if (actionChanged)
            {
                text_dirty = true;
                changed = true;
                if (key == Key::Backspace || key == Key::Delete)
                    saveHistory();
            }
            cursorBlink = 0.0f;
            keepCursorInView = true;
        };

        constexpr float REPEAT_DELAY = 0.40f;
        constexpr float REPEAT_INTERVAL = 0.04f;
        auto handleRepeat = [&](int key)
        {
            bool isHeld = std::find(ev.held.begin(), ev.held.end(), key) != ev.held.end();
            auto it = repeatStates.find(key);
            if (!isHeld)
            {
                if (it != repeatStates.end())
                    repeatStates.erase(it);
                return;
            }
            if (it == repeatStates.end())
            {
                doAction(key);
                repeatStates[key] = {0.0f, REPEAT_DELAY};
            }
            else
            {
                it->second.holdTime += dt;
                while (it->second.holdTime >= it->second.nextFireTime)
                {
                    doAction(key);
                    it->second.nextFireTime += REPEAT_INTERVAL;
                }
            }
        };

        handleRepeat(Key::Backspace);
        handleRepeat(Key::Delete);
        handleRepeat(Key::Left);
        handleRepeat(Key::Right);
        handleRepeat(Key::Up);
        handleRepeat(Key::Down);

        for (int k : ev.keys)
        {
            switch (k)
            {
            case Key::Enter:
                deleteSelection();
                text.insert(text.begin() + cursorPos, '\n');
                cursorPos++;
                text_dirty = true;
                changed = true;
                cursorBlink = 0.0f;
                saveHistory();
                keepCursorInView = true;
                break;
            case Key::Escape:
                ctx->releaseFocus();
                hasFocusCache = false;
                repeatStates.clear();
                return;
            case Key::Home:
            {
                ensureLines(innerW, style_.currentStyle);
                if (ctx->modifiers.shift)
                {
                    if (selectionStart == -1)
                        selectionStart = cursorPos;
                }
                else
                    selectionStart = -1;
                if (textLayout_ && !textLayout_->lines.empty())
                {
                    size_t ln = TextEngine::lineIndexForByte(*textLayout_, static_cast<size_t>(cursorPos));
                    cursorPos = static_cast<int>(textLayout_->lines[ln].byteStart);
                }
                internal_.pendingTransition = 1;
                keepCursorInView = true;
                break;
            }
            case Key::End:
            {
                ensureLines(innerW, style_.currentStyle);
                if (ctx->modifiers.shift)
                {
                    if (selectionStart == -1)
                        selectionStart = cursorPos;
                }
                else
                    selectionStart = -1;
                if (textLayout_ && !textLayout_->lines.empty())
                {
                    size_t ln = TextEngine::lineIndexForByte(*textLayout_, static_cast<size_t>(cursorPos));
                    const auto &line = textLayout_->lines[ln];
                    if (line.hardBreak)
                    {
                        cursorPos = static_cast<int>(line.byteEnd);
                    }
                    else
                    {
                        size_t prev = Utf8::prevCluster(text, line.byteEnd);
                        cursorPos = static_cast<int>(std::max(line.byteStart, prev));
                    }
                }
                internal_.pendingTransition = 1;
                keepCursorInView = true;
                break;
            }
            default:
                break;
            }
        }

        if (changed)
        {
            internal_.pendingTransition = 1;
            if (onTextChanged)
                onTextChanged(text);
        }

        syncViewAndImeRect(keepCursorInView);
    }

    void TextArea::renderContent(float op, const ComputedStyle &style)
    {
        auto *ctx = context();
        auto *r = ctx ? ctx->renderer : nullptr;
        if (!r)
            return;

        const Vec2 vp = viewportSize();
        const TextMeasureSpec spec = makeSpec(style);
        const float fs = spec.fontSize;

        const float bwl = style.borderWidth.left.resolveH(rect.width, rect.height, vp);
        const float bwr = style.borderWidth.right.resolveH(rect.width, rect.height, vp);
        const float bwt = style.borderWidth.top.resolveV(rect.width, rect.height, vp);
        const float bwb = style.borderWidth.bottom.resolveV(rect.width, rect.height, vp);

        const float pl = style.padding.left.resolveH(rect.width, rect.height, vp) + bwl;
        const float pr = style.padding.right.resolveH(rect.width, rect.height, vp) + bwr;
        const float pt = style.padding.top.resolveV(rect.width, rect.height, vp) + bwt;
        const float pb = style.padding.bottom.resolveV(rect.width, rect.height, vp) + bwb;

        const float innerW = std::max(0.0f, rect.width - pl - pr - 8.0f);
        const float innerH = std::max(0.0f, rect.height - pt - pb);

        ensureLines(innerW, style);

        const Rect clipRect = {rect.x + pl, rect.y + pt, std::max(0.0f, rect.width - pl - pr), innerH};
        r->pushClip(clipRect);

        const bool composing = hasFocusCache && !compositionText_.empty();
        const std::string &renderStr = composing ? displayText_ : text;
        const Color textColor = config.enabled ? style.color : Color{120, 120, 125, 255};

        if (renderStr.empty() && !placeholder.empty())
        {
            Style phStyle = partStyle(PART_PLACEHOLDER);
            const Color phColor = phStyle.color.is_set ? phStyle.color.value : Color{115, 115, 125, 255};
            ensurePlaceholderLines(innerW, style);
            if (placeholderLayout_)
            {
                ctx->textEngine.draw(*r, *placeholderLayout_,
                                     {rect.x + pl, rect.y + pt, innerW, innerH},
                                     phColor.withAlpha(op),
                                     spec, Align::Start, placeholder, &clipRect);
            }
        }
        else if (textLayout_)
        {
            const bool hasSel = hasFocusCache && !composing && selectionStart != -1 && selectionStart != cursorPos;
            if (hasSel)
            {
                Style selStyle = partStyle(PART_SELECTION);
                const Color selColor = selStyle.background.is_set ? selStyle.background.value : Color{50, 130, 220, 128};
                auto selRects = TextEngine::selectionRects(
                    *textLayout_,
                    static_cast<size_t>(std::min(selectionStart, cursorPos)),
                    static_cast<size_t>(std::max(selectionStart, cursorPos)),
                    Align::Start, innerW);
                for (const auto &sr : selRects)
                {
                    const float ly = rect.y + pt + sr.y - scrollY;
                    if (ly + sr.height < rect.y + pt || ly > rect.y + pt + innerH)
                        continue;
                    r->fillRect({rect.x + pl + sr.x, ly, sr.width, sr.height}, selColor.withAlpha(op));
                }
            }

            if (!renderStr.empty())
            {
                ctx->textEngine.draw(*r, *textLayout_,
                                     {rect.x + pl, rect.y + pt - scrollY, innerW, textLayout_->size.y},
                                     textColor.withAlpha(op),
                                     spec, Align::Start, renderStr, &clipRect);

                if (composing)
                {
                    const size_t compStart = static_cast<size_t>(cursorPos);
                    const size_t compEnd = compStart + compositionText_.size();
                    auto compRects = TextEngine::selectionRects(*textLayout_, compStart, compEnd,
                                                                Align::Start, innerW);
                    for (const auto &sr : compRects)
                    {
                        const float ulY = rect.y + pt + sr.y + fs - scrollY;
                        if (ulY + 2.0f < rect.y + pt || ulY > rect.y + pt + innerH)
                            continue;
                        r->fillRect({rect.x + pl + sr.x, ulY, sr.width, 1.5f},
                                    textColor.withAlpha(op * 0.85f));
                    }

                    if (compositionSelLen_ > 0)
                    {
                        const int startCp = std::max(0, compositionCursor_);
                        const size_t clStart = compStart + utf8ByteOffsetForCodepoints(compositionText_, startCp);
                        const size_t clEnd = compStart + utf8ByteOffsetForCodepoints(compositionText_, startCp + compositionSelLen_);
                        if (clEnd > clStart)
                        {
                            auto clRects = TextEngine::selectionRects(*textLayout_, clStart, clEnd,
                                                                      Align::Start, innerW);
                            for (const auto &sr : clRects)
                            {
                                const float ulY = rect.y + pt + sr.y + fs - 0.5f - scrollY;
                                if (ulY + 3.0f < rect.y + pt || ulY > rect.y + pt + innerH)
                                    continue;
                                r->fillRect({rect.x + pl + sr.x, ulY, sr.width, 2.5f},
                                            textColor.withAlpha(op));
                            }
                        }
                    }
                }
            }
        }

        if (hasFocusCache && config.enabled && cursorBlink < 0.5f &&
            (composing || selectionStart == -1 || selectionStart == cursorPos) && textLayout_)
        {
            Style cursorStyle = partStyle(PART_CURSOR);
            const Color cursorColor = cursorStyle.color.is_set
                                          ? cursorStyle.color.value
                                          : (cursorStyle.background.is_set ? cursorStyle.background.value : textColor);
            const float cursorW = cursorStyle.borderWidth.is_set
                                      ? cursorStyle.borderWidth.value.left.resolveH(fs, fs, vp)
                                      : 2.0f;
            const size_t caretByte = composing
                                         ? (static_cast<size_t>(cursorPos) +
                                            (compositionCursor_ >= 0
                                                 ? utf8ByteOffsetForCodepoints(compositionText_, compositionCursor_)
                                                 : compositionText_.size()))
                                         : static_cast<size_t>(cursorPos);
            const Rect cr = TextEngine::caretRect(*textLayout_, caretByte, cursorW, Align::Start, innerW);
            const float mAsc = (textLayout_->metrics.ascent > 0.0f) ? textLayout_->metrics.ascent : fs * 0.80f;
            const float mDesc = (textLayout_->metrics.descent > 0.0f) ? textLayout_->metrics.descent : fs * 0.20f;
            const float lineH = (textLayout_->metrics.lineHeight > 0.0f) ? textLayout_->metrics.lineHeight : fs * 1.4f;
            float baseOff = (lineH - (mAsc + mDesc)) * 0.5f + mAsc;
            if (!textLayout_->lines.empty())
            {
                const size_t lnIdx = TextEngine::lineIndexForByte(*textLayout_, caretByte);
                baseOff = textLayout_->lines[lnIdx].baselineOffset;
            }
            const float caretAsc = std::min(mAsc, fs * 0.80f);
            const float caretDesc = std::min(mDesc, fs * 0.22f);
            const float caretY = rect.y + pt + cr.y + baseOff - caretAsc - scrollY;
            const float caretH = std::max(1.0f, caretAsc + caretDesc);
            r->fillRect({rect.x + pl + cr.x, caretY, cr.width, caretH},
                        cursorColor.withAlpha(op));
        }

        // Internal scrollbar when content exceeds visible height.
        const float totalH = textLayout_ ? textLayout_->size.y : 0.0f;
        if (totalH > innerH + 1.0f && innerH > 10.0f)
        {
            const float sbW = 4.0f;
            const float sbX = rect.x + rect.width - bwr - sbW - 3.0f;
            const float ratio = innerH / totalH;
            const float thumbH = std::max(20.0f, innerH * ratio);
            const float maxScroll = totalH - innerH;
            const float scrollFrac = (maxScroll > 0.0f) ? (scrollY / maxScroll) : 0.0f;
            const float thumbY = rect.y + pt + scrollFrac * (innerH - thumbH);
            r->fillRoundedRect({sbX, thumbY, sbW, thumbH}, 2.0f, Color{130, 130, 140, 180}.withAlpha(op));
        }

        r->popClip();
    }

    TextMeasureSpec TextArea::makeSpec(const ComputedStyle &style) const
    {
        const Vec2 vp = viewportSize();
        TextMeasureSpec spec;
        spec.fontStack = style.font;
        spec.font = resolveFont(style, defaultFont);
        spec.fontSize = style.fontSize.resolveV(vp.x, vp.y, vp);
        spec.letterSpacing = style.letterSpacing.resolveH(vp.x, vp.y, vp);
        spec.lineHeight = spec.fontSize * 1.4f;
        spec.direction = style.dir;
        return spec;
    }

    void TextArea::ensureLines(float availW, const ComputedStyle &style)
    {
        auto *ctx = context();
        if (!ctx)
            return;

        const TextMeasureSpec spec = makeSpec(style);
        if (textLayout_ && !text_dirty &&
            std::abs(availW - lastWrapW) <= 0.5f &&
            std::abs(spec.fontSize - lastFontSize) <= 0.1f &&
            std::abs(spec.letterSpacing - lastLetterSpacing) <= 0.01f &&
            spec.font.id == lastFontId &&
            spec.fontStack == lastFontStack &&
            spec.direction == lastDir)
            return;

        text_dirty = false;
        lastWrapW = availW;
        lastFontSize = spec.fontSize;
        lastLetterSpacing = spec.letterSpacing;
        lastFontId = spec.font.id;
        lastFontStack = spec.fontStack;
        lastDir = spec.direction;

        if (!compositionText_.empty())
        {
            const size_t pos = std::min<size_t>(static_cast<size_t>(std::max(0, cursorPos)), text.size());
            displayText_.clear();
            displayText_.reserve(text.size() + compositionText_.size());
            displayText_.append(text, 0, pos);
            displayText_.append(compositionText_);
            displayText_.append(text, pos, text.size() - pos);
        }
        else
        {
            displayText_.clear();
        }

        const std::string &src = compositionText_.empty() ? text : displayText_;
        TextLayoutOptions opts;
        opts.maxWidth = availW;
        opts.wrap = (availW > 1.0f);
        opts.preserveSpaces = true;
        textLayout_ = ctx->textEngine.layoutCached(src, spec, opts);
    }

    void TextArea::ensurePlaceholderLines(float availW, const ComputedStyle &style)
    {
        auto *ctx = context();
        if (!ctx)
            return;

        const TextMeasureSpec spec = makeSpec(style);
        if (placeholderLayout_ && !placeholder_dirty &&
            std::abs(availW - lastPhWrapW) <= 0.5f &&
            std::abs(spec.fontSize - lastPhFontSize) <= 0.1f &&
            std::abs(spec.letterSpacing - lastPhLetterSpacing) <= 0.01f &&
            spec.font.id == lastPhFontId &&
            spec.fontStack == lastPhFontStack &&
            spec.direction == lastPhDir)
            return;

        placeholder_dirty = false;
        lastPhWrapW = availW;
        lastPhFontSize = spec.fontSize;
        lastPhLetterSpacing = spec.letterSpacing;
        lastPhFontId = spec.font.id;
        lastPhFontStack = spec.fontStack;
        lastPhDir = spec.direction;

        TextLayoutOptions opts;
        opts.wrap = placeholderWrap_ && (availW > 1.0f);
        opts.maxWidth = opts.wrap ? availW : 0.0f;
        opts.preserveSpaces = true;
        placeholderLayout_ = ctx->textEngine.layoutCached(placeholder, spec, opts);
    }

    int TextArea::cursorIndexFromPos(float localX, float localY, float pl, float pt) const
    {
        if (!textLayout_ || textLayout_->lines.empty())
            return 0;
        const Vec2 vp = viewportSize();
        const float bwr = style_.currentStyle.borderWidth.right.resolveH(rect.width, rect.height, vp);
        const float pr = style_.currentStyle.padding.right.resolveH(rect.width, rect.height, vp) + bwr;
        const float innerW = std::max(0.0f, rect.width - pl - pr - 8.0f);
        return static_cast<int>(TextEngine::hitTestPoint(
            text, *textLayout_, {localX - pl, localY - pt + scrollY}, Align::Start, innerW, true));
    }

    void TextArea::saveHistory()
    {
        if (!undoStack.empty() && undoStack.back().text == text)
            return;
        undoStack.push_back({text, cursorPos});
        if (undoStack.size() > 50)
            undoStack.pop_front();
        redoStack.clear();
    }

    void TextArea::undo()
    {
        if (undoStack.size() > 1)
        {
            redoStack.push_back(undoStack.back());
            undoStack.pop_back();
            text = undoStack.back().text;
            cursorPos = undoStack.back().cursorPos;
            selectionStart = -1;
            text_dirty = true;
            internal_.pendingTransition = 1;
            invalidateLayerCache();
            if (onTextChanged)
                onTextChanged(text);
        }
    }

    void TextArea::redo()
    {
        if (!redoStack.empty())
        {
            undoStack.push_back(redoStack.back());
            text = redoStack.back().text;
            cursorPos = redoStack.back().cursorPos;
            redoStack.pop_back();
            selectionStart = -1;
            text_dirty = true;
            internal_.pendingTransition = 1;
            invalidateLayerCache();
            if (onTextChanged)
                onTextChanged(text);
        }
    }

    void TextArea::selectWordAtCursor()
    {
        if (text.empty())
            return;
        size_t s = Utf8::snapFloor(text, static_cast<size_t>(std::max(0, cursorPos)));
        size_t e = s;
        while (s > 0)
        {
            size_t prev = Utf8::prevCluster(text, s);
            uint32_t cp = 0;
            Utf8::decode(text, prev, cp);
            if (!Utf8::isWordChar(cp))
                break;
            s = prev;
        }
        while (e < text.size())
        {
            uint32_t cp = 0;
            Utf8::decode(text, e, cp);
            if (!Utf8::isWordChar(cp))
                break;
            e = Utf8::nextCluster(text, e);
        }
        if (s != e)
        {
            selectionStart = static_cast<int>(s);
            cursorPos = static_cast<int>(e);
        }
    }
} // namespace ZenitUI::UI