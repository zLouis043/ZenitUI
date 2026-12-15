#include "components/ProgressBar.hpp"

#include <algorithm>

namespace ZenitUI::UI
{
    ProgressBar::ProgressBar(float v)
        : TLayout<ProgressBar>(LayoutType::Stack), value(std::clamp(v, 0.0f, 1.0f))
    {
        setInteractive(false);
        setStyleTag("ProgressBar");
        getInlineDefaults().background = Colors::DarkGray;
        getInlineDefaults().radius = Px(4.0f);
    }

    void ProgressBar::setValue(float v)
    {
        float clamped = std::clamp(v, 0.0f, 1.0f);
        if (clamped == value)
            return;
        value = clamped;
        internal_.pendingTransition = 1;
        invalidateLayerCache();
    }

    Vec2 ProgressBar::computeIntrinsicSize(float /*availW*/, float /*availH*/)
    {
        const Vec2 vp = viewportSize();
        float fs = style_.currentStyle.fontSize.resolveV(vp.x, vp.y, vp);
        return {120.0f, std::max(16.0f, fs * 0.8f)};
    }

    void ProgressBar::renderContent(float op, const ComputedStyle &style)
    {
        auto *ctx = context();
        auto *r = ctx ? ctx->renderer : nullptr;
        if (!r)
            return;
        const Vec2 vp = viewportSize();
        Style trackStyle = partStyle(PART_TRACK);
        Style fillStyle = partStyle(PART_FILL);

        float bwl = style.borderWidth.left.resolveH(rect.width, rect.height, vp);
        float bwr = style.borderWidth.right.resolveH(rect.width, rect.height, vp);
        float bwt = style.borderWidth.top.resolveV(rect.width, rect.height, vp);
        float bwb = style.borderWidth.bottom.resolveV(rect.width, rect.height, vp);

        float pl = style.padding.left.resolveH(rect.width, rect.height, vp) + bwl;
        float pr = style.padding.right.resolveH(rect.width, rect.height, vp) + bwr;
        float pt = style.padding.top.resolveV(rect.width, rect.height, vp) + bwt;
        float pb = style.padding.bottom.resolveV(rect.width, rect.height, vp) + bwb;

        float innerX = rect.x + pl;
        float innerY = rect.y + pt;
        float innerW = std::max(0.0f, rect.width - pl - pr);
        float innerH = std::max(0.0f, rect.height - pt - pb);
        Rect innerRect = {innerX, innerY, innerW, innerH};

        float maxR = std::min(innerW, innerH) * 0.5f;
        Color trackColor = style.background;
        if (trackStyle.background.is_set)
            trackColor = trackStyle.background.value;

        float rPx = trackStyle.radius.is_set
                        ? std::clamp(trackStyle.radius.value.resolveH(maxR * 2.0f, maxR * 2.0f, vp), 0.0f, maxR)
                        : std::clamp(style.radius.resolveH(maxR * 2.0f, maxR * 2.0f, vp), 0.0f, maxR);

        r->fillRoundedRect(innerRect, rPx, trackColor.withAlpha(op));

        float w = innerW * value;
        if (w > 0.5f)
        {
            Color fillColor = config.enabled ? style.color : Color{90, 90, 95, 255};
            if (fillStyle.background.is_set)
                fillColor = fillStyle.background.value;
            else if (fillStyle.color.is_set)
                fillColor = fillStyle.color.value;
            Rect fill = {innerX, innerY, w, innerH};
            r->fillRoundedRect(fill, rPx, fillColor.withAlpha(op));
        }
    }
} // namespace ZenitUI::UI