#include "Layout.hpp"
#include "ScrollController.hpp"
#include "Debug.hpp"

namespace ZenitUI
{

    static bool isBarVisible(Overflow o, float maxScroll)
    {
        if (o == Overflow::Scroll)
            return true;
        if (o == Overflow::Auto)
            return maxScroll > 0.0f;
        return false;
    }

    static Vec2 effectiveScrollGutter(const ScrollController &sc)
    {
        return {std::min(sc.measuredGutter.x, sc.activeGutter.x),
                std::min(sc.measuredGutter.y, sc.activeGutter.y)};
    }

    static Vec2 totalScrollContentSize(const Layout &node, Rect space, Vec2 contentSize, Vec2 gutter)
    {
        const auto &st = node.getStyle();
        const Vec2 vp = node.viewportSize();

        float pl = st.padding.left.resolveH(space.width, space.height, vp);
        float pr = st.padding.right.resolveH(space.width, space.height, vp);
        float pt = st.padding.top.resolveV(space.width, space.height, vp);
        float pb = st.padding.bottom.resolveV(space.width, space.height, vp);
        float bwl = st.borderWidth.left.resolveH(space.width, space.height, vp);
        float bwr = st.borderWidth.right.resolveH(space.width, space.height, vp);
        float bwt = st.borderWidth.top.resolveV(space.width, space.height, vp);
        float bwb = st.borderWidth.bottom.resolveV(space.width, space.height, vp);

        return {contentSize.x + pl + pr + bwl + bwr + gutter.x,
                contentSize.y + pt + pb + bwt + bwb + gutter.y};
    }

    bool ScrollController::acceptsAnyInput(const ComputedStyle &style) const
    {
        return acceptsInput(style.overflowX) || acceptsInput(style.overflowY);
    }

    void ScrollController::reset()
    {
        state.reset();
        appliedOffset = {0.0f, 0.0f};
        activeGutter = {0.0f, 0.0f};
        measuredGutter = {0.0f, 0.0f};
        arrangeInitialized = false;
        scrolling = false;
        dragAxis = 0;
    }

    bool ScrollController::needsFullArrange(const Layout &node, bool positionChanged) const
    {
        return !arrangeInitialized || node.internal_.subtreeDirty || positionChanged;
    }

    Rect ScrollController::computeArrangeSpace(const Layout &node, Rect space) const
    {
        const auto &st = node.getStyle();
        const Vec2 total = totalScrollContentSize(node, space, contentSize, effectiveScrollGutter(*this));

        Rect arranged = space;
        if (st.overflowY == Overflow::Scroll || st.overflowY == Overflow::Auto)
            arranged.height = std::max(space.height, total.y);
        if (st.overflowX == Overflow::Scroll || st.overflowX == Overflow::Auto)
            arranged.width = std::max(space.width, total.x);
        return arranged;
    }

    bool ScrollController::applyOffsetDelta(Layout &node)
    {
        const auto *ctx = node.context();
        const float dpiScale = (ctx && ctx->dpiScale > 0.01f) ? ctx->dpiScale : 1.0f;
        const Vec2 target{
            snapToPhysicalPixel(state.offset.x, dpiScale),
            snapToPhysicalPixel(state.offset.y, dpiScale)};
        float dx = appliedOffset.x - target.x;
        float dy = appliedOffset.y - target.y;
        if (dx == 0.0f && dy == 0.0f)
            return false;

        node.translateSubtree(dx, dy);
        appliedOffset = target;
        return true;
    }

    void ScrollController::updateMaxScroll(const Layout &node, Rect space)
    {
        const Vec2 total = totalScrollContentSize(node, space, contentSize, effectiveScrollGutter(*this));
        const float rawX = total.x - node.rect.width;
        const float rawY = total.y - node.rect.height;
        state.maxScroll.x = (rawX > 0.5f) ? rawX : 0.0f;
        state.maxScroll.y = (rawY > 0.5f) ? rawY : 0.0f;
        state.clamp();
    }

    void ScrollController::tickInput(Layout &node)
    {
        const auto &st = node.style_.currentStyle;
        if (!acceptsAnyInput(st) || node.getEffectiveLayoutType() == LayoutType::Stack)
            return;

        auto *ctx = node.context();
        if (!ctx)
            return;
        auto &pointer = ctx->pointer;
        const Rect &rect = node.rect;

        const bool canScrollY = state.maxScroll.y > 0.0f && st.overflowY != Overflow::Hidden;
        const bool canScrollX = state.maxScroll.x > 0.0f && st.overflowX != Overflow::Hidden;

        // Accept click and wheel only when topmostConsumer is this scroll container
        // or one of its descendants (respects z-index, modals, and portals).
        const bool pointerInsideScroll =
            (ctx->topmostConsumer == &node) ||
            (ctx->topmostConsumer && node.isAncestorOf(ctx->topmostConsumer));

        if (!node.hasPointerCapture())
        {
            if (pointer[MouseButton::Left].pressed && pointerInsideScroll)
            {
                bool handled = false;

                const float reservedH = canScrollX ? (TRACK_THICKNESS + TRACK_MARGIN) : 0.0f;
                const float reservedV = canScrollY ? (TRACK_THICKNESS + TRACK_MARGIN) : 0.0f;

                if (canScrollY)
                {
                    Rect thumb = verticalThumb(node);
                    Rect track = {
                        rect.x + rect.width - TRACK_THICKNESS - TRACK_MARGIN,
                        rect.y + TRACK_MARGIN,
                        TRACK_THICKNESS,
                        rect.height - TRACK_MARGIN * 2.0f - reservedH};

                    if (thumb.contains(pointer.pos))
                    {
                        node.capturePointer();
                        state.dragStartMouseY = pointer.pos.y;
                        state.dragStartOffsetY = state.offset.y;
                        state.velocity = {0.0f, 0.0f};
                        handled = true;
                        dragAxis = 1;
                    }
                    else if (track.contains(pointer.pos))
                    {
                        float ratio = (rect.height > 0.0f) ? ((pointer.pos.y - rect.y) / rect.height) : 0.0f;
                        state.offset.y = std::clamp(ratio * contentSize.y - rect.height * 0.5f, 0.0f, state.maxScroll.y);
                        handled = true;
                    }
                }

                if (!handled && canScrollX)
                {
                    Rect thumb = horizontalThumb(node);
                    Rect track = {
                        rect.x + TRACK_MARGIN,
                        rect.y + rect.height - TRACK_THICKNESS - TRACK_MARGIN,
                        rect.width - TRACK_MARGIN * 2.0f - reservedV,
                        TRACK_THICKNESS};

                    if (thumb.contains(pointer.pos))
                    {
                        node.capturePointer();
                        state.dragStartMouseX = pointer.pos.x;
                        state.dragStartOffsetX = state.offset.x;
                        state.velocity = {0.0f, 0.0f};
                        handled = true;
                        dragAxis = 2;
                    }
                    else if (track.contains(pointer.pos))
                    {
                        float ratio = (rect.width > 0.0f) ? ((pointer.pos.x - rect.x) / rect.width) : 0.0f;
                        state.offset.x = std::clamp(ratio * contentSize.x - rect.width * 0.5f, 0.0f, state.maxScroll.x);
                        handled = true;
                    }
                }
            }
        }
        else if (pointer[MouseButton::Left].down)
        {
            if (dragAxis == 1 && canScrollY)
            {
                float dy = pointer.pos.y - state.dragStartMouseY;
                float ratio = (rect.height > 0.0f) ? (contentSize.y / rect.height) : 1.0f;
                state.offset.y = std::clamp(
                    state.dragStartOffsetY + dy * ratio, 0.0f, state.maxScroll.y);
            }
            else if (dragAxis == 2 && canScrollX)
            {
                float dx = pointer.pos.x - state.dragStartMouseX;
                float ratio = (rect.width > 0.0f) ? (contentSize.x / rect.width) : 1.0f;
                state.offset.x = std::clamp(
                    state.dragStartOffsetX + dx * ratio, 0.0f, state.maxScroll.x);
            }
        }
        else
        {
            dragAxis = 0;
        }

        if (!ctx->wheelConsumedThisFrame && node.config.interactive &&
            !node.hasPointerCapture() && pointerInsideScroll && rect.contains(pointer.pos))
        {
            if (pointer.wheelY != 0.0f)
            {
                if (ctx->modifiers.shift && canScrollX)
                {
                    state.velocity.x -= pointer.wheelY * ScrollState::WHEEL_IMPULSE;
                    ctx->wheelConsumedThisFrame = true;
                }
                else if (!ctx->modifiers.shift && canScrollY)
                {
                    state.velocity.y -= pointer.wheelY * ScrollState::WHEEL_IMPULSE;
                    ctx->wheelConsumedThisFrame = true;
                }
            }
        }

        state.tickInertia(ctx->dt);

        if ((state.offset.x <= 0.0f && state.velocity.x < 0.0f) ||
            (state.offset.x >= state.maxScroll.x && state.velocity.x > 0.0f))
            state.velocity.x = 0.0f;
        if ((state.offset.y <= 0.0f && state.velocity.y < 0.0f) ||
            (state.offset.y >= state.maxScroll.y && state.velocity.y > 0.0f))
            state.velocity.y = 0.0f;

        scrolling = node.hasPointerCapture() || std::abs(state.velocity.x) > ScrollState::VELOCITY_MIN || std::abs(state.velocity.y) > ScrollState::VELOCITY_MIN;
    }

    namespace
    {
        bool isLightBackdrop(const Layout &node)
        {
            const Layout *cur = &node;
            std::shared_ptr<Layout> guard;
            while (cur)
            {
                const Color &bg = cur->getStyle().background;
                if (bg.a > 20)
                {
                    const float lum = 0.2126f * bg.r + 0.7152f * bg.g + 0.0722f * bg.b;
                    return lum > 140.0f;
                }
                guard = cur->getStyleParent();
                cur = guard.get();
            }
            return false;
        }

        Color adjustThumbStateColor(const Color &base, bool lightBg, bool hovered, bool dragging)
        {
            if (!hovered && !dragging)
                return base;
            const float amount = dragging ? 0.24f : 0.12f;
            const float target = lightBg ? 0.0f : 255.0f;
            auto blend = [&](uint8_t c) -> uint8_t
            {
                float v = static_cast<float>(c) + (target - static_cast<float>(c)) * amount;
                return static_cast<uint8_t>(std::clamp(v, 0.0f, 255.0f));
            };
            const uint8_t alpha = dragging
                                      ? static_cast<uint8_t>(std::min(255, static_cast<int>(base.a) + 45))
                                      : static_cast<uint8_t>(std::min(255, static_cast<int>(base.a) + 25));
            return Color{blend(base.r), blend(base.g), blend(base.b), alpha};
        }
    } // namespace

    void ScrollController::drawScrollbar(Layout &node, float parentOpacity) const
    {
        const auto &st = node.style_.currentStyle;
        const Rect &rect = node.rect;

        const bool wantV = isBarVisible(st.overflowY, state.maxScroll.y);
        const bool wantH = isBarVisible(st.overflowX, state.maxScroll.x);
        if (!wantV && !wantH)
            return;

        auto *ctx = node.context();
        auto *r = ctx ? ctx->renderer : nullptr;
        if (!r)
            return;

        float op = st.opacity * parentOpacity;
        if (op <= 0.001f)
            return;

        const Vec2 vp = node.viewportSize();

        const Style trackStyle = node.partStyle(PART_TRACK);
        const Style thumbStyle = node.partStyle(PART_THUMB);
        const bool lightBg = isLightBackdrop(node);

        const Color trackColor = trackStyle.background.is_set
                                     ? trackStyle.background.value
                                     : (lightBg ? Color{0, 0, 0, 26} : Color{255, 255, 255, 22});

        const float trackRadius = trackStyle.radius.is_set
                                      ? std::clamp(trackStyle.radius.value.resolveH(TRACK_THICKNESS, TRACK_THICKNESS, vp), 0.0f, TRACK_THICKNESS * 0.5f)
                                      : (TRACK_THICKNESS * 0.5f);
        const float thumbRadius = thumbStyle.radius.is_set
                                      ? std::clamp(thumbStyle.radius.value.resolveH(TRACK_THICKNESS, TRACK_THICKNESS, vp), 0.0f, TRACK_THICKNESS * 0.5f)
                                      : (TRACK_THICKNESS * 0.5f);

        auto resolveThumbColor = [&](const Rect &thumbRect, int axis) -> Color
        {
            const bool dragging = node.hasPointerCapture() && (dragAxis == axis);
            const bool hovered = !dragging && thumbRect.contains(ctx->pointer.pos);

            if (thumbStyle.background.is_set)
            {
                if ((dragging || hovered) && thumbStyle.color.is_set)
                    return thumbStyle.color.value;
                return adjustThumbStateColor(thumbStyle.background.value, lightBg, hovered, dragging);
            }

            if (lightBg)
            {
                if (dragging)
                    return Color{0, 0, 0, 165};
                if (hovered)
                    return Color{0, 0, 0, 125};
                return Color{0, 0, 0, 88};
            }
            else
            {
                if (dragging)
                    return Color{255, 255, 255, 190};
                if (hovered)
                    return Color{255, 255, 255, 140};
                return Color{255, 255, 255, 95};
            }
        };

        const float pxScale = ctx->effectivePixelScale();

        r->pushClip(rect);

        const float reservedV = wantV ? (TRACK_THICKNESS + TRACK_MARGIN) : 0.0f;
        const float reservedH = wantH ? (TRACK_THICKNESS + TRACK_MARGIN) : 0.0f;

        if (wantV)
        {
            Rect track = {
                rect.x + rect.width - TRACK_THICKNESS - TRACK_MARGIN,
                rect.y + TRACK_MARGIN,
                TRACK_THICKNESS,
                rect.height - TRACK_MARGIN * 2 - reservedH};
            r->fillRoundedRect(snapRectToPixels(track, pxScale), trackRadius, trackColor.withAlpha(op));

            Rect thumb = verticalThumb(node);
            Color thumbColor = resolveThumbColor(thumb, 1);
            r->fillRoundedRect(snapRectToPixels(thumb, pxScale), thumbRadius, thumbColor.withAlpha(op));
        }

        if (wantH)
        {
            Rect track = {
                rect.x + TRACK_MARGIN,
                rect.y + rect.height - TRACK_THICKNESS - TRACK_MARGIN,
                rect.width - TRACK_MARGIN * 2 - reservedV,
                TRACK_THICKNESS};
            r->fillRoundedRect(snapRectToPixels(track, pxScale), trackRadius, trackColor.withAlpha(op));

            Rect thumb = horizontalThumb(node);
            Color thumbColor = resolveThumbColor(thumb, 2);
            r->fillRoundedRect(snapRectToPixels(thumb, pxScale), thumbRadius, thumbColor.withAlpha(op));
        }

        r->popClip();
    }

    Rect ScrollController::verticalThumb(const Layout &node) const
    {
        const auto &st = node.style_.currentStyle;
        const Rect &rect = node.rect;

        const bool wantH = isBarVisible(st.overflowX, state.maxScroll.x);
        const float reservedH = wantH ? (TRACK_THICKNESS + TRACK_MARGIN) : 0.0f;

        float trackH = std::max(0.0f, rect.height - TRACK_MARGIN * 2.0f - reservedH);
        float contentH = totalScrollContentSize(node, rect, contentSize, effectiveScrollGutter(*this)).y;
        float viewportRatio = (contentH > 0.0f) ? (rect.height / contentH) : 1.0f;
        float thumbH = std::min(trackH, std::max(30.0f, trackH * viewportRatio));
        float scrollRatio = (state.maxScroll.y > 0.0f)
                                ? (state.offset.y / state.maxScroll.y)
                                : 0.0f;
        float available = std::max(0.0f, trackH - thumbH);
        float thumbY = rect.y + TRACK_MARGIN + std::clamp(scrollRatio * available, 0.0f, available);

        return {rect.x + rect.width - TRACK_THICKNESS - TRACK_MARGIN, thumbY, TRACK_THICKNESS, thumbH};
    }

    Rect ScrollController::horizontalThumb(const Layout &node) const
    {
        const auto &st = node.style_.currentStyle;
        const Rect &rect = node.rect;

        const bool wantV = isBarVisible(st.overflowY, state.maxScroll.y);
        const float reservedV = wantV ? (TRACK_THICKNESS + TRACK_MARGIN) : 0.0f;

        float trackW = std::max(0.0f, rect.width - TRACK_MARGIN * 2.0f - reservedV);
        float contentW = totalScrollContentSize(node, rect, contentSize, effectiveScrollGutter(*this)).x;
        float viewportRatio = (contentW > 0.0f) ? (rect.width / contentW) : 1.0f;
        float thumbW = std::min(trackW, std::max(30.0f, trackW * viewportRatio));
        float scrollRatio = (state.maxScroll.x > 0.0f)
                                ? (state.offset.x / state.maxScroll.x)
                                : 0.0f;
        float available = std::max(0.0f, trackW - thumbW);
        float thumbX = rect.x + TRACK_MARGIN + std::clamp(scrollRatio * available, 0.0f, available);

        return {thumbX, rect.y + rect.height - TRACK_THICKNESS - TRACK_MARGIN, thumbW, TRACK_THICKNESS};
    }

    void ScrollController::resetIfOverflowChanged(const Layout &node)
    {
        const auto &cur = node.style_.currentStyle;

        if (!overflowInitialized)
        {
            lastOverflowX = cur.overflowX;
            lastOverflowY = cur.overflowY;
            overflowInitialized = true;
            return;
        }

        if (cur.overflowX != lastOverflowX || cur.overflowY != lastOverflowY)
        {
            lastOverflowX = cur.overflowX;
            lastOverflowY = cur.overflowY;
            reset();
        }
    }

    Vec2 ScrollController::reservedGutter(const ComputedStyle &style, LayoutType effType) const
    {
        if (effType == LayoutType::Stack)
            return {0.0f, 0.0f};
        return {
            isBarVisible(style.overflowY, state.maxScroll.y) ? BAR_GUTTER : 0.0f,
            isBarVisible(style.overflowX, state.maxScroll.x) ? BAR_GUTTER : 0.0f};
    }

    bool ScrollController::syncGutter(Layout &node)
    {
        const Vec2 next = reservedGutter(node.style_.currentStyle, node.getEffectiveLayoutType());
        if (next.x == activeGutter.x && next.y == activeGutter.y)
            return false;

        activeGutter = next;
        node.internal_.layoutDirty = 1;
        node.internal_.subtreeDirty = 1;
        for (auto p = node.getParent(); p; p = p->getParent())
            p->internal_.subtreeDirty = 1;
        return true;
    }

} // namespace ZenitUI