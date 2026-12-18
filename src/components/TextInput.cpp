#include "components/TextInput.hpp"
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

    TextInput::TextInput(std::string initial)
        : TLayout<TextInput>(LayoutType::Stack), text(std::move(initial))
    {
        setInteractive(true);
        setFocusable(true);
        setStyleTag("TextInput");
        cursorPos = (int)text.size();
        saveHistory();

        auto &defs = style_.ensureInlineDefaults();
        defs.background = Color{30, 30, 36, 255};
        defs.color = Colors::White;
        defs.radius = Px(6.0f);
        defs.padding = Spacing(VH(1.2f), VW(1.5f));
        defs.borderColor = Color{60, 60, 70, 255};
        defs.borderWidth = Px(1.0f);
        defs.cursor = CursorShape::Text;
        internal_.pendingTransition = 1;
    }

    void TextInput::setText(std::string t)
    {
        text = std::move(t);
        cursorPos = static_cast<int>(
            Utf8::snapFloor(text, std::min<size_t>(static_cast<size_t>(std::max(0, cursorPos)), text.size())));
        selectionStart = -1;
        internal_.pendingTransition = 1;
        compositionText_.clear();
        compositionCursor_ = 0;
        compositionSelLen_ = 0;
        invalidateLayerCache();
        saveHistory();
    }

    void TextInput::setPlaceholder(std::string p)
    {
        placeholder = std::move(p);
        internal_.pendingTransition = 1;
        invalidateLayerCache();
    }

    void TextInput::setPlaceholderWrap(bool w)
    {
        placeholderWrap = w;
        internal_.pendingTransition = 1;
        invalidateLayerCache();
    }

    void TextInput::setCursorPos(int pos)
    {
        size_t clamped = static_cast<size_t>(std::clamp(pos, 0, static_cast<int>(text.size())));
        cursorPos = static_cast<int>(Utf8::snapFloor(text, clamped));
        selectionStart = -1;
        internal_.pendingTransition = 1;
        invalidateLayerCache();
    }

    void TextInput::setFont(FontHandle f)
    {
        defaultFont = f;
        internal_.pendingTransition = 1;
        invalidateLayerCache();
    }

    Vec2 TextInput::computeIntrinsicSize(float availW, float /*availH*/)
    {
        auto *ctx = context();
        if (!ctx)
            return {0.0f, 0.0f};

        TextMeasureSpec mSpec = makeSpec(style_.currentStyle);
        mSpec.letterSpacing = 0.0f;
        float charW = ctx->textEngine.measureText("M", mSpec).x;
        if (charW <= 0.0f)
            charW = mSpec.fontSize * 0.6f;

        float w = std::max(120.0f, charW * 12.0f);
        float h = mSpec.fontSize * 1.6f;

        if (placeholderWrap && text.empty() && !placeholder.empty() && availW > 1.0f)
        {
            TextMeasureSpec phSpec = makeSpec(style_.currentStyle, mSpec.fontSize * 1.35f);
            TextLayoutOptions opts;
            opts.wrap = true;
            opts.maxWidth = availW;
            auto phLo = ctx->textEngine.layoutCached(placeholder, phSpec, opts);
            h = std::max(h, phLo->size.y);
        }

        return {w, h};
    }

    void TextInput::onEnabledChanged(bool nowEnabled)
    {
        if (!nowEnabled)
        {
            hasFocusCache = false;
            repeatStates.clear();
            cursorBlink = 0.0f;
            selectionStart = -1;
            compositionText_.clear();
            compositionCursor_ = 0;
            compositionSelLen_ = 0;
            invalidateLayerCache();
        }
    }

    void TextInput::onUpdate(float dt)
    {
        auto *ctx = context();
        if (!ctx)
            return;

        const int cursor0 = cursorPos;
        const int sel0 = selectionStart;
        const float scroll0 = scrollX;
        const bool focus0 = hasFocusCache;
        const bool blink0 = (cursorBlink < 0.5f);
        const std::string comp0 = compositionText_;
        const int compCur0 = compositionCursor_;
        const int compSel0 = compositionSelLen_;
        bool changed = false;

        struct CacheGuard
        {
            TextInput &self;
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
                    std::abs(self.scrollX - scroll0) > 0.01f ||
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

        float bwl = style_.currentStyle.borderWidth.left.resolveH(rect.width, rect.height, vp);
        float bwr = style_.currentStyle.borderWidth.right.resolveH(rect.width, rect.height, vp);
        float bwt = style_.currentStyle.borderWidth.top.resolveV(rect.width, rect.height, vp);
        float bwb = style_.currentStyle.borderWidth.bottom.resolveV(rect.width, rect.height, vp);
        float pl = style_.currentStyle.padding.left.resolveH(rect.width, rect.height, vp) + bwl;
        float pr = style_.currentStyle.padding.right.resolveH(rect.width, rect.height, vp) + bwr;
        float pt = style_.currentStyle.padding.top.resolveV(rect.width, rect.height, vp) + bwt;
        float pb = style_.currentStyle.padding.bottom.resolveV(rect.width, rect.height, vp) + bwb;
        float innerW = std::max(0.0f, rect.width - pl - pr);
        float innerH = std::max(0.0f, rect.height - pt - pb);
        float availW = std::max(0.0f, innerW - 4.0f);

        auto clearComposition = [&]()
        {
            compositionText_.clear();
            compositionCursor_ = 0;
            compositionSelLen_ = 0;
        };

        if (state.pressed && !hasPointerCapture())
        {
            clearComposition();
            capturePointer();
            ctx->requestFocus(shared_from_this());

            double now = ctx->platform ? ctx->platform->time() : ctx->time;
            if (now - lastClickTime < 0.4)
                clickCount++;
            else
                clickCount = 1;
            lastClickTime = now;

            cursorPos = cursorIndexFromX(ctx->pointer.pos.x - rect.x);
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
            int newPos = cursorIndexFromX(ctx->pointer.pos.x - rect.x);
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
                changed = true;
                return true;
            }
            selectionStart = -1;
            return false;
        };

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
                cursorBlink = 0.0f;
                internal_.pendingTransition = 1;
            }
            else
            {
                clearComposition();
                internal_.pendingTransition = 1;
            }
        }

        // 2. Insert committed chars (typing or IME commit).
        // On Windows, AltGr sets both Ctrl and Alt; treat only non-Alt Ctrl (or Super) as a command shortcut.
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
                changed = true;
                inserted = true;
            }
            if (inserted)
                saveHistory();
        }

        const bool composingNow = !compositionText_.empty();
        const bool suppressNavKeys = composingNow || (wasComposing && (ev.hasCompositionUpdate || ev.compositionCommitted || !ev.chars.empty()));

        auto syncScrollAndImeRect = [&]()
        {
            const TextMeasureSpec spec = makeSpec(style_.currentStyle);
            const bool activeComp = !compositionText_.empty();
            const std::string displayStr = activeComp
                                               ? (text.substr(0, static_cast<size_t>(cursorPos)) +
                                                  compositionText_ +
                                                  text.substr(static_cast<size_t>(cursorPos)))
                                               : std::string{};
            const std::string &src = activeComp ? displayStr : text;
            const size_t caretByte = activeComp
                                         ? (static_cast<size_t>(cursorPos) +
                                            (compositionCursor_ >= 0
                                                 ? utf8ByteOffsetForCodepoints(compositionText_, compositionCursor_)
                                                 : compositionText_.size()))
                                         : static_cast<size_t>(cursorPos);

            auto lo = ctx->textEngine.layoutCached(src, spec);
            const float boxW = std::max(innerW, lo->size.x);
            const float lineOffX = (!lo->lines.empty() && lo->lines[0].isRtl)
                                       ? (boxW - lo->lines[0].width)
                                       : 0.0f;
            const float prefixW = lineOffX +
                                  (!lo->lines.empty()
                                       ? TextEngine::caretXOnLine(lo->lines[0], caretByte)
                                       : 0.0f);
            const float fullW = lo->size.x;

            if (prefixW - scrollX > availW)
                scrollX = prefixW - availW;
            if (prefixW - scrollX < 0.0f)
                scrollX = prefixW;
            const float maxScroll = std::max(0.0f, fullW - availW);
            scrollX = std::clamp(scrollX, 0.0f, maxScroll);

            if (hasFocusCache && config.enabled)
            {
                const float cursorOffset = std::clamp(prefixW - scrollX, 0.0f, innerW);
                ctx->setTextInputRect({rect.x + pl, rect.y + pt, innerW, innerH}, cursorOffset);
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
            syncScrollAndImeRect();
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
                        }
                    }
                }
                else if (k == Key::V)
                {
                    deleteSelection();
                    std::string clean = ctx->platform
                                            ? Utf8::sanitizeSingleLine(ctx->platform->getClipboardText())
                                            : std::string{};
                    if (!clean.empty())
                    {
                        text.insert(static_cast<size_t>(cursorPos), clean);
                        cursorPos += static_cast<int>(clean.size());
                        changed = true;
                    }
                    if (changed)
                        saveHistory();
                }
                else if (k == Key::Z)
                {
                    if (ctx->modifiers.shift)
                        redo();
                    else
                        undo();
                }
                else if (k == Key::Y)
                {
                    redo();
                }
            }
        }

        auto doAction = [&](int key)
        {
            bool actionChanged = false;
            const bool wordJump = shortcutMod;
            switch (key)
            {
            case Key::Backspace:
                if (deleteSelection())
                {
                    actionChanged = true;
                }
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
                {
                    actionChanged = true;
                }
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
            }
            if (actionChanged)
            {
                changed = true;
                if (key == Key::Backspace || key == Key::Delete)
                    saveHistory();
            }
            cursorBlink = 0.0f;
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

        for (int k : ev.keys)
        {
            switch (k)
            {
            case Key::Enter:
                if (onSubmit)
                    onSubmit(text);
                ctx->releaseFocus();
                hasFocusCache = false;
                repeatStates.clear();
                return;
            case Key::Escape:
                ctx->releaseFocus();
                hasFocusCache = false;
                repeatStates.clear();
                return;
            case Key::Home:
                if (ctx->modifiers.shift)
                {
                    if (selectionStart == -1)
                        selectionStart = cursorPos;
                }
                else
                    selectionStart = -1;
                cursorPos = 0;
                internal_.pendingTransition = 1;
                break;
            case Key::End:
                if (ctx->modifiers.shift)
                {
                    if (selectionStart == -1)
                        selectionStart = cursorPos;
                }
                else
                    selectionStart = -1;
                cursorPos = (int)text.size();
                internal_.pendingTransition = 1;
                break;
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

        syncScrollAndImeRect();
    }

    void TextInput::renderContent(float op, const ComputedStyle &style)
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

        const float innerW = std::max(0.0f, rect.width - pl - pr);
        const float innerH = std::max(0.0f, rect.height - pt - pb);

        const Rect innerRect = {rect.x + pl, rect.y + pt, innerW, innerH};
        r->pushClip(innerRect);

        const bool composing = hasFocusCache && !compositionText_.empty();
        const std::string displayStr = composing
                                           ? (text.substr(0, static_cast<size_t>(cursorPos)) +
                                              compositionText_ +
                                              text.substr(static_cast<size_t>(cursorPos)))
                                           : std::string{};
        const std::string &renderStr = composing ? displayStr : text;

        // <-- Calcolo layout e metriche prima di pos
        auto lo = ctx->textEngine.layoutCached(renderStr, spec);
        const float mAsc = (lo->metrics.ascent > 0.0f) ? lo->metrics.ascent : fs * 0.80f;
        const float mDesc = (lo->metrics.descent > 0.0f) ? lo->metrics.descent : fs * 0.20f;
        const float lineH = !lo->lines.empty()
                                ? lo->lines[0].height
                                : (lo->metrics.lineHeight > 0.0f ? lo->metrics.lineHeight : fs);
        const float baseOff = !lo->lines.empty()
                                  ? lo->lines[0].baselineOffset
                                  : ((lineH - (mAsc + mDesc)) * 0.5f + mAsc);

        const Vec2 pos = {rect.x + pl - scrollX, rect.y + pt + (innerH - lineH) * 0.5f};

        const float boxW = std::max(innerW, lo->size.x);
        const float lineOffX = (!lo->lines.empty() && lo->lines[0].isRtl)
                                   ? (boxW - lo->lines[0].width)
                                   : 0.0f;

        if (hasFocusCache && !composing && selectionStart != -1 && selectionStart != cursorPos && !lo->lines.empty())
        {
            const size_t s1 = static_cast<size_t>(std::min(selectionStart, cursorPos));
            const size_t s2 = static_cast<size_t>(std::max(selectionStart, cursorPos));
            Style selStyle = partStyle(PART_SELECTION);
            Color selColor = selStyle.background.is_set ? selStyle.background.value : Color{50, 130, 220, 128};
            for (const auto &sr : TextEngine::selectionRects(*lo, s1, s2, Align::Start, boxW))
                r->fillRect({pos.x + sr.x, pos.y, sr.width, lineH}, selColor.withAlpha(op));
        }

        const Color textColor = config.enabled ? style.color : Color{120, 120, 125, 255};
        if (renderStr.empty() && !placeholder.empty())
        {
            Style phStyle = partStyle(PART_PLACEHOLDER);
            const Color phColor = phStyle.color.is_set ? phStyle.color.value : Color{115, 115, 125, 255};

            if (placeholderWrap && innerW > 1.0f)
            {
                TextMeasureSpec phSpec = spec;
                phSpec.lineHeight = fs * 1.35f;
                TextLayoutOptions phOpts;
                phOpts.wrap = true;
                phOpts.maxWidth = innerW;
                auto phLo = ctx->textEngine.layoutCached(placeholder, phSpec, phOpts);
                const float startY = rect.y + pt + std::max(0.0f, (innerH - phLo->size.y) * 0.5f);
                ctx->textEngine.draw(*r, *phLo,
                                     {rect.x + pl, startY, innerW, innerH},
                                     phColor.withAlpha(op),
                                     phSpec, Align::Start, placeholder, &innerRect);
            }
            else
            {
                TextLayoutOptions phOpts;
                phOpts.wrap = false;
                phOpts.ellipsis = (innerW > 1.0f);
                phOpts.maxWidth = innerW;
                phOpts.ellipsisText = "...";
                auto phLo = ctx->textEngine.layoutCached(placeholder, spec, phOpts);
                ctx->textEngine.draw(*r, *phLo,
                                     {pos.x, pos.y, innerW, lineH},
                                     phColor.withAlpha(op),
                                     spec, Align::Start, placeholder);
            }
        }
        else if (!renderStr.empty())
        {
            ctx->textEngine.draw(*r, *lo,
                                 {pos.x, pos.y, std::max(innerW, lo->size.x), lineH},
                                 textColor.withAlpha(op),
                                 spec, Align::Start, renderStr);

            if (composing && !lo->lines.empty())
            {
                const size_t compStart = static_cast<size_t>(cursorPos);
                const size_t compEnd = compStart + compositionText_.size();
                const float ulY = pos.y + baseOff + 1.5f;
                for (const auto &sr : TextEngine::selectionRects(*lo, compStart, compEnd, Align::Start, boxW))
                    r->fillRect({pos.x + sr.x, ulY, sr.width, 1.5f}, textColor.withAlpha(op * 0.85f));

                if (compositionSelLen_ > 0)
                {
                    const int startCp = std::max(0, compositionCursor_);
                    const size_t clStart = compStart + utf8ByteOffsetForCodepoints(compositionText_, startCp);
                    const size_t clEnd = compStart + utf8ByteOffsetForCodepoints(compositionText_, startCp + compositionSelLen_);
                    if (clEnd > clStart)
                    {
                        for (const auto &sr : TextEngine::selectionRects(*lo, clStart, clEnd, Align::Start, boxW))
                            r->fillRect({pos.x + sr.x, ulY - 0.5f, sr.width, 2.5f}, textColor.withAlpha(op));
                    }
                }
            }
        }

        if (hasFocusCache && config.enabled && cursorBlink < 0.5f &&
            (composing || selectionStart == -1 || selectionStart == cursorPos))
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
            const float cx = pos.x + lineOffX +
                             (!lo->lines.empty()
                                  ? TextEngine::caretXOnLine(lo->lines[0], caretByte)
                                  : 0.0f);

            const float caretAsc = std::min(mAsc, fs * 0.80f);
            const float caretDesc = std::min(mDesc, fs * 0.22f);
            const float caretY = pos.y + baseOff - caretAsc;
            const float caretH = std::max(1.0f, caretAsc + caretDesc);
            r->fillRect({cx, caretY, cursorW, caretH}, cursorColor.withAlpha(op));
        }

        r->popClip();
    }

    TextMeasureSpec TextInput::makeSpec(const ComputedStyle &style, float lineHeight) const
    {
        const Vec2 vp = viewportSize();
        TextMeasureSpec spec;
        spec.fontStack = style.font;
        spec.font = resolveFont(style, defaultFont);
        spec.fontSize = style.fontSize.resolveV(vp.x, vp.y, vp);
        spec.letterSpacing = style.letterSpacing.resolveH(vp.x, vp.y, vp);
        spec.lineHeight = lineHeight;
        spec.direction = style.dir;
        return spec;
    }

    int TextInput::cursorIndexFromX(float localX)
    {
        auto *ctx = context();
        if (!ctx)
            return cursorPos;

        const Vec2 vp = viewportSize();
        const float bwl = style_.currentStyle.borderWidth.left.resolveH(rect.width, rect.height, vp);
        const float bwr = style_.currentStyle.borderWidth.right.resolveH(rect.width, rect.height, vp);
        const float pl = style_.currentStyle.padding.left.resolveH(rect.width, rect.height, vp) + bwl;
        const float pr = style_.currentStyle.padding.right.resolveH(rect.width, rect.height, vp) + bwr;
        const float innerW = std::max(0.0f, rect.width - pl - pr);
        const float targetX = localX - pl + scrollX;

        const TextMeasureSpec spec = makeSpec(style_.currentStyle);
        auto lo = ctx->textEngine.layoutCached(text, spec);
        if (lo->lines.empty())
            return 0;
        const float boxW = std::max(innerW, lo->size.x);
        const float lineOffX = lo->lines[0].isRtl ? (boxW - lo->lines[0].width) : 0.0f;
        return static_cast<int>(TextEngine::hitTestLine(text, lo->lines[0], targetX - lineOffX, false));
    }

    void TextInput::saveHistory()
    {
        if (!undoStack.empty() && undoStack.back().text == text)
            return;
        undoStack.push_back({text, cursorPos});
        if (undoStack.size() > 50)
            undoStack.pop_front();
        redoStack.clear();
    }

    void TextInput::undo()
    {
        if (undoStack.size() > 1)
        {
            redoStack.push_back(undoStack.back());
            undoStack.pop_back();
            text = undoStack.back().text;
            cursorPos = undoStack.back().cursorPos;
            selectionStart = -1;
            internal_.pendingTransition = 1;
            invalidateLayerCache();
            if (onTextChanged)
                onTextChanged(text);
        }
    }

    void TextInput::redo()
    {
        if (!redoStack.empty())
        {
            undoStack.push_back(redoStack.back());
            text = redoStack.back().text;
            cursorPos = redoStack.back().cursorPos;
            redoStack.pop_back();
            selectionStart = -1;
            internal_.pendingTransition = 1;
            invalidateLayerCache();
            if (onTextChanged)
                onTextChanged(text);
        }
    }

    void TextInput::selectWordAtCursor()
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