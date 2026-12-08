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

    static Vec2 totalScrollContentSize(const Layout &node, Rect space, Vec2 contentSize)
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

        return {contentSize.x + pl + pr + bwl + bwr,
                contentSize.y + pt + pb + bwt + bwb};
    }

    bool ScrollController::acceptsAnyInput(const ComputedStyle &style) const
    {
        return acceptsInput(style.overflowX) || acceptsInput(style.overflowY);
    }

    void ScrollController::reset()
    {
        state.reset();
        appliedOffset = {0.0f, 0.0f};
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
        const Vec2 total = totalScrollContentSize(node, space, contentSize);

        Rect arranged = space;
        if (st.overflowY == Overflow::Scroll || st.overflowY == Overflow::Auto)
            arranged.height = std::max(space.height, total.y);
        if (st.overflowX == Overflow::Scroll || st.overflowX == Overflow::Auto)
            arranged.width = std::max(space.width, total.x);
        return arranged;
    }

    bool ScrollController::applyOffsetDelta(Layout &node)
    {
        float dx = appliedOffset.x - state.offset.x;
        float dy = appliedOffset.y - state.offset.y;
        if (dx == 0.0f && dy == 0.0f)
            return false;

        node.translateSubtree(dx, dy);
        appliedOffset = state.offset;
        return true;
    }

    void ScrollController::updateMaxScroll(const Layout &node, Rect space)
    {
        const Vec2 total = totalScrollContentSize(node, space, contentSize);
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

                const float MARGIN = 4.0f;
                const float TRACK_W = 6.0f;
                const float reservedH = canScrollX ? (TRACK_W + MARGIN) : 0.0f;
                const float reservedV = canScrollY ? (TRACK_W + MARGIN) : 0.0f;

                if (canScrollY)
                {
                    Rect thumb = verticalThumb(node);
                    Rect track = {
                        rect.x + rect.width - TRACK_W - MARGIN,
                        rect.y + MARGIN,
                        TRACK_W,
                        rect.height - MARGIN * 2.0f - reservedH};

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
                        rect.x + MARGIN,
                        rect.y + rect.height - TRACK_W - MARGIN,
                        rect.width - MARGIN * 2.0f - reservedV,
                        TRACK_W};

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

    void ScrollController::drawScrollbar(const Layout &node, float parentOpacity) const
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

        const float MARGIN = 4.0f;
        const float TRACK_W = 6.0f;

        r->pushClip(rect);

        const float reservedV = wantV ? (TRACK_W + MARGIN) : 0.0f;
        const float reservedH = wantH ? (TRACK_W + MARGIN) : 0.0f;

        if (wantV)
        {
            Rect track = {
                rect.x + rect.width - TRACK_W - MARGIN,
                rect.y + MARGIN,
                TRACK_W,
                rect.height - MARGIN * 2 - reservedH};
            r->fillRoundedRect(track, TRACK_W * 0.5f, Color{40, 40, 40, 180}.withAlpha(op));

            Rect thumb = verticalThumb(node);
            Color thumbColor = node.hasPointerCapture()
                                   ? Color{180, 180, 180, 255}
                                   : Color{130, 130, 130, 220};
            r->fillRoundedRect(thumb, TRACK_W * 0.5f, thumbColor.withAlpha(op));
        }

        if (wantH)
        {
            Rect track = {
                rect.x + MARGIN,
                rect.y + rect.height - TRACK_W - MARGIN,
                rect.width - MARGIN * 2 - reservedV,
                TRACK_W};
            r->fillRoundedRect(track, TRACK_W * 0.5f, Color{40, 40, 40, 180}.withAlpha(op));

            Rect thumb = horizontalThumb(node);
            Color thumbColor = node.hasPointerCapture()
                                   ? Color{180, 180, 180, 255}
                                   : Color{130, 130, 130, 220};
            r->fillRoundedRect(thumb, TRACK_W * 0.5f, thumbColor.withAlpha(op));
        }

        r->popClip();
    }

    Rect ScrollController::verticalThumb(const Layout &node) const
    {
        const auto &st = node.style_.currentStyle;
        const Rect &rect = node.rect;

        const float TRACK_W = 6.0f;
        const float MARGIN = 4.0f;

        const bool wantH = isBarVisible(st.overflowX, state.maxScroll.x);
        const float reservedH = wantH ? (TRACK_W + MARGIN) : 0.0f;

        float trackH = std::max(0.0f, rect.height - MARGIN * 2.0f - reservedH);
        float contentH = totalScrollContentSize(node, rect, contentSize).y;
        float viewportRatio = (contentH > 0.0f) ? (rect.height / contentH) : 1.0f;
        float thumbH = std::min(trackH, std::max(30.0f, trackH * viewportRatio));
        float scrollRatio = (state.maxScroll.y > 0.0f)
                                ? (state.offset.y / state.maxScroll.y)
                                : 0.0f;
        float available = std::max(0.0f, trackH - thumbH);
        float thumbY = rect.y + MARGIN + std::clamp(scrollRatio * available, 0.0f, available);

        return {rect.x + rect.width - TRACK_W - MARGIN, thumbY, TRACK_W, thumbH};
    }

    Rect ScrollController::horizontalThumb(const Layout &node) const
    {
        const auto &st = node.style_.currentStyle;
        const Rect &rect = node.rect;

        const float TRACK_H = 6.0f;
        const float MARGIN = 4.0f;

        const bool wantV = isBarVisible(st.overflowY, state.maxScroll.y);
        const float reservedV = wantV ? (TRACK_H + MARGIN) : 0.0f;

        float trackW = std::max(0.0f, rect.width - MARGIN * 2.0f - reservedV);
        float contentW = totalScrollContentSize(node, rect, contentSize).x;
        float viewportRatio = (contentW > 0.0f) ? (rect.width / contentW) : 1.0f;
        float thumbW = std::min(trackW, std::max(30.0f, trackW * viewportRatio));
        float scrollRatio = (state.maxScroll.x > 0.0f)
                                ? (state.offset.x / state.maxScroll.x)
                                : 0.0f;
        float available = std::max(0.0f, trackW - thumbW);
        float thumbX = rect.x + MARGIN + std::clamp(scrollRatio * available, 0.0f, available);

        return {thumbX, rect.y + rect.height - TRACK_H - MARGIN, thumbW, TRACK_H};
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

} // namespace ZenitUI