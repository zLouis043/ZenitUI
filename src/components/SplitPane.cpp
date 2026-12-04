#include "components/SplitPane.hpp"
#include "StyleAttr.hpp"

#include <algorithm>
#include <cmath>

namespace ZenitUI::UI
{
    SplitPane::SplitPane(SplitOrientation orientation, float initialRatio)
        : TLayout<SplitPane>(LayoutType::Stack),
          orientation_(orientation),
          ratio_(std::clamp(initialRatio, 0.0f, 1.0f))
    {
        setInteractive(true);
        setFocusable(true);
        setStyleTag("SplitPane");
    }

    void SplitPane::setPanes(std::shared_ptr<Layout> first, std::shared_ptr<Layout> second)
    {
        removeAllChildren();
        if (first)
            addChild(std::move(first));
        if (second)
            addChild(std::move(second));
        markLayoutDirtyUpward();
        invalidateLayerCache();
    }

    void SplitPane::collectPanes(std::shared_ptr<Layout> &outFirst,
                                 std::shared_ptr<Layout> &outSecond) const
    {
        outFirst.reset();
        outSecond.reset();
        for (const auto &c : children)
        {
            if (!c || !c->isVisible() || c->isPortal() ||
                c->getStyle().position == Position::Absolute)
                continue;
            if (!outFirst)
            {
                outFirst = c;
            }
            else
            {
                outSecond = c;
                break;
            }
        }
    }

    std::shared_ptr<Layout> SplitPane::firstPane() const
    {
        std::shared_ptr<Layout> a, b;
        collectPanes(a, b);
        return a;
    }

    std::shared_ptr<Layout> SplitPane::secondPane() const
    {
        std::shared_ptr<Layout> a, b;
        collectPanes(a, b);
        return b;
    }

    void SplitPane::setOrientation(SplitOrientation o)
    {
        if (orientation_ == o)
            return;
        orientation_ = o;
        if (splitterHovered_)
            updateSplitterCursor(true);
        markLayoutDirtyUpward();
        invalidateLayerCache();
    }

    void SplitPane::setRatio(float r, bool notify)
    {
        const float clamped = std::clamp(r, 0.0f, 1.0f);
        if (std::abs(clamped - ratio_) <= 1e-6f)
            return;
        ratio_ = clamped;
        markLayoutDirtyUpward();
        invalidateLayerCache();
        if (notify && onRatioChanged)
            onRatioChanged(ratio_);
    }

    void SplitPane::setSplitterSize(float px)
    {
        const float clamped = std::max(1.0f, px);
        if (std::abs(clamped - splitterSize_) <= 1e-4f)
            return;
        splitterSize_ = clamped;
        markLayoutDirtyUpward();
        invalidateLayerCache();
    }

    void SplitPane::setMinPaneSize(float px)
    {
        setMinPaneSizes(px, px);
    }

    void SplitPane::setMinPaneSizes(float firstPx, float secondPx)
    {
        const float f = std::max(0.0f, firstPx);
        const float s = std::max(0.0f, secondPx);
        if (std::abs(f - minFirst_) <= 1e-4f && std::abs(s - minSecond_) <= 1e-4f)
            return;
        minFirst_ = f;
        minSecond_ = s;
        markLayoutDirtyUpward();
        invalidateLayerCache();
    }

    bool SplitPane::parseOrientation(std::string_view s, SplitOrientation &out) noexcept
    {
        if (s == "horizontal" || s == "row")
        {
            out = SplitOrientation::Horizontal;
            return true;
        }
        if (s == "vertical" || s == "column")
        {
            out = SplitOrientation::Vertical;
            return true;
        }
        return false;
    }

    SplitPane::AxisLayout SplitPane::computeAxisLayout(float totalAxis,
                                                       float ratio,
                                                       float splitterSize,
                                                       float minFirst,
                                                       float minSecond) noexcept
    {
        AxisLayout res;
        if (totalAxis <= 0.0f)
            return res;

        res.splitterSize = std::min(std::max(0.0f, splitterSize), totalAxis);
        const float usable = std::max(0.0f, totalAxis - res.splitterSize);
        if (usable <= 0.0f)
            return res;

        float effMinFirst = std::max(0.0f, minFirst);
        float effMinSecond = std::max(0.0f, minSecond);
        if (effMinFirst + effMinSecond > usable)
        {
            const float scale = usable / (effMinFirst + effMinSecond);
            effMinFirst *= scale;
            effMinSecond *= scale;
        }

        const float maxFirst = std::max(effMinFirst, usable - effMinSecond);
        res.firstSize = std::clamp(usable * std::clamp(ratio, 0.0f, 1.0f), effMinFirst, maxFirst);
        res.secondSize = std::max(0.0f, usable - res.firstSize);
        return res;
    }

    Vec2 SplitPane::computeIntrinsicSize(float availW, float availH)
    {
        std::shared_ptr<Layout> first, second;
        collectPanes(first, second);

        if (!first)
            return {0.0f, 0.0f};
        if (!second)
            return first->measure(availW, availH);

        const Vec2 a = first->measure(availW, availH);
        const Vec2 b = second->measure(availW, availH);
        if (orientation_ == SplitOrientation::Horizontal)
        {
            return {
                std::max(a.x, minFirst_) + splitterSize_ + std::max(b.x, minSecond_),
                std::max(a.y, b.y)};
        }
        return {
            std::max(a.x, b.x),
            std::max(a.y, minFirst_) + splitterSize_ + std::max(b.y, minSecond_)};
    }

    void SplitPane::arrange(Rect space)
    {
        rect = space;
        const Vec2 vp = viewportSize();
        const auto &st = style_.currentStyle;

        const float bwl = st.borderWidth.left.resolveH(rect.width, rect.height, vp);
        const float bwr = st.borderWidth.right.resolveH(rect.width, rect.height, vp);
        const float bwt = st.borderWidth.top.resolveV(rect.width, rect.height, vp);
        const float bwb = st.borderWidth.bottom.resolveV(rect.width, rect.height, vp);

        const float pl = st.padding.left.resolveH(rect.width, rect.height, vp) + bwl;
        const float pr = st.padding.right.resolveH(rect.width, rect.height, vp) + bwr;
        const float pt = st.padding.top.resolveV(rect.width, rect.height, vp) + bwt;
        const float pb = st.padding.bottom.resolveV(rect.width, rect.height, vp) + bwb;

        innerRect_ = {
            rect.x + pl,
            rect.y + pt,
            std::max(0.0f, rect.width - pl - pr),
            std::max(0.0f, rect.height - pt - pb)};

        std::shared_ptr<Layout> first, second;
        collectPanes(first, second);

        if (!first)
        {
            splitterRect_ = {0, 0, 0, 0};
            usableAxis_ = 0.0f;
            onLayout();
            return;
        }

        if (!second)
        {
            splitterRect_ = {0, 0, 0, 0};
            usableAxis_ = 0.0f;
            first->measure(innerRect_.width, innerRect_.height);
            first->arrange(innerRect_);
            onLayout();
            return;
        }

        const bool horiz = (orientation_ == SplitOrientation::Horizontal);
        const float totalAxis = horiz ? innerRect_.width : innerRect_.height;
        const AxisLayout axis = computeAxisLayout(totalAxis, ratio_, splitterSize_, minFirst_, minSecond_);
        usableAxis_ = std::max(0.0f, totalAxis - axis.splitterSize);

        Rect r1, r2;
        if (horiz)
        {
            r1 = {innerRect_.x, innerRect_.y, axis.firstSize, innerRect_.height};
            splitterRect_ = {innerRect_.x + axis.firstSize, innerRect_.y, axis.splitterSize, innerRect_.height};
            r2 = {innerRect_.x + axis.firstSize + axis.splitterSize, innerRect_.y, axis.secondSize, innerRect_.height};
        }
        else
        {
            r1 = {innerRect_.x, innerRect_.y, innerRect_.width, axis.firstSize};
            splitterRect_ = {innerRect_.x, innerRect_.y + axis.firstSize, innerRect_.width, axis.splitterSize};
            r2 = {innerRect_.x, innerRect_.y + axis.firstSize + axis.splitterSize, innerRect_.width, axis.secondSize};
        }

        first->measure(r1.width, r1.height);
        first->arrange(r1);

        second->measure(r2.width, r2.height);
        second->arrange(r2);

        onLayout();
    }

    void SplitPane::updateSplitterCursor(bool active)
    {
        auto &defs = getInlineDefaults();
        if (active)
        {
            ZenitUI::applyStyleAttr(
                defs,
                "cursor",
                orientation_ == SplitOrientation::Horizontal ? "ew-resize" : "ns-resize");
            if (defs.cursor.is_set)
                style_.currentStyle.cursor = defs.cursor.value;
        }
        else
        {
            defs.cursor.is_set = false;
            style_.currentStyle.cursor = ComputedStyle{}.cursor;
        }
        style_.invalidateCache();
        internal_.pendingTransition = 1;
    }
    
    void SplitPane::onEnabledChanged(bool nowEnabled)
    {
        if (!nowEnabled)
        {
            dragging_ = false;
            if (splitterHovered_)
            {
                splitterHovered_ = false;
                updateSplitterCursor(false);
            }
            invalidateLayerCache();
        }
    }

    void SplitPane::onUpdate(float /*dt*/)
    {
        auto *ctx = context();
        if (!ctx)
            return;

        const bool horiz = (orientation_ == SplitOrientation::Horizontal);

        // Keyboard adjustment while focused
        if (state.focused)
        {
            constexpr float STEP = 0.05f;
            constexpr float STEP_FINE = 0.01f;
            for (int k : ctx->inputEvents.keys)
            {
                float delta = 0.0f;
                if (horiz)
                {
                    if (k == Key::Left)
                        delta = -STEP;
                    else if (k == Key::Right)
                        delta = +STEP;
                }
                else
                {
                    if (k == Key::Up)
                        delta = -STEP;
                    else if (k == Key::Down)
                        delta = +STEP;
                }
                if (delta == 0.0f)
                    continue;
                if (ctx->modifiers.shift)
                    delta *= (STEP_FINE / STEP);

                // Clamp step to effective min-size bounds when laid out
                float nextRatio = std::clamp(ratio_ + delta, 0.0f, 1.0f);
                if (usableAxis_ > 0.0f)
                {
                    const AxisLayout ax = computeAxisLayout(
                        usableAxis_ + (horiz ? splitterRect_.width : splitterRect_.height),
                        nextRatio,
                        horiz ? splitterRect_.width : splitterRect_.height,
                        minFirst_,
                        minSecond_);
                    nextRatio = std::clamp(ax.firstSize / usableAxis_, 0.0f, 1.0f);
                }
                setRatio(nextRatio, /*notify=*/true);
            }
        }

        const bool hasSplitter = (splitterRect_.width > 0.0f && splitterRect_.height > 0.0f);
        const Vec2 mouse = ctx->pointer.pos;

        if (hasSplitter && state.pressed && !hasPointerCapture() && splitterRect_.contains(mouse))
        {
            capturePointer();
            dragging_ = true;
            dragGrabOffset_ = horiz ? (mouse.x - splitterRect_.x) : (mouse.y - splitterRect_.y);
            invalidateLayerCache();
        }

        if (!hasPointerCapture())
        {
            if (dragging_)
            {
                dragging_ = false;
                invalidateLayerCache();
            }
        }
        else if (dragging_ && usableAxis_ > 0.0f)
        {
            const float rawFirst = horiz
                                       ? (mouse.x - innerRect_.x - dragGrabOffset_)
                                       : (mouse.y - innerRect_.y - dragGrabOffset_);
            const float desiredRatio = std::clamp(rawFirst / usableAxis_, 0.0f, 1.0f);
            const float totalAxis = horiz ? innerRect_.width : innerRect_.height;
            const AxisLayout ax = computeAxisLayout(totalAxis, desiredRatio, splitterSize_, minFirst_, minSecond_);
            const float clampedRatio = std::clamp(ax.firstSize / usableAxis_, 0.0f, 1.0f);
            setRatio(clampedRatio, /*notify=*/true);
        }

        const bool overSplitter = config.enabled && hasSplitter &&
                                  (dragging_ || (state.hovered && splitterRect_.contains(mouse)));
        if (overSplitter != splitterHovered_)
        {
            splitterHovered_ = overSplitter;
            updateSplitterCursor(splitterHovered_);
            invalidateLayerCache();
        }
    }

    void SplitPane::renderContent(float op, const ComputedStyle & /*style*/)
    {
        if (splitterRect_.width <= 0.0f || splitterRect_.height <= 0.0f)
            return;

        auto *ctx = context();
        auto *r = ctx ? ctx->renderer : nullptr;
        if (!r)
            return;

        const Vec2 vp = viewportSize();
        const Style spStyle = partStyle(PART_SPLITTER);

        Color barColor = Color{55, 55, 62, 255};
        if (!config.enabled)
            barColor = Color{45, 45, 50, 255};
        else if (dragging_ || splitterHovered_)
            barColor = Color{92, 96, 114, 255};
        if (spStyle.background.is_set)
            barColor = spStyle.background.value;

        const float minDim = std::min(splitterRect_.width, splitterRect_.height);
        const float radius = spStyle.radius.is_set
                                 ? std::clamp(spStyle.radius.value.resolveH(minDim, minDim, vp), 0.0f, minDim * 0.5f)
                                 : 0.0f;

        if (radius > 0.0f)
            r->fillRoundedRect(splitterRect_, radius, barColor.withAlpha(op));
        else
            r->fillRect(splitterRect_, barColor.withAlpha(op));

        // Subtle centered grip indicator
        Color gripColor = spStyle.color.is_set
                              ? spStyle.color.value
                              : (dragging_ || splitterHovered_ ? Color{210, 215, 230, 220} : Color{130, 130, 145, 160});
        const bool horiz = (orientation_ == SplitOrientation::Horizontal);
        if (horiz && splitterRect_.width >= 4.0f && splitterRect_.height >= 12.0f)
        {
            const float gw = std::min(2.0f, splitterRect_.width * 0.4f);
            const float gh = std::min(28.0f, splitterRect_.height * 0.35f);
            Rect grip{
                splitterRect_.x + (splitterRect_.width - gw) * 0.5f,
                splitterRect_.y + (splitterRect_.height - gh) * 0.5f,
                gw,
                gh};
            r->fillRoundedRect(grip, gw * 0.5f, gripColor.withAlpha(op));
        }
        else if (!horiz && splitterRect_.height >= 4.0f && splitterRect_.width >= 12.0f)
        {
            const float gw = std::min(28.0f, splitterRect_.width * 0.35f);
            const float gh = std::min(2.0f, splitterRect_.height * 0.4f);
            Rect grip{
                splitterRect_.x + (splitterRect_.width - gw) * 0.5f,
                splitterRect_.y + (splitterRect_.height - gh) * 0.5f,
                gw,
                gh};
            r->fillRoundedRect(grip, gh * 0.5f, gripColor.withAlpha(op));
        }
    }
} // namespace ZenitUI::UI