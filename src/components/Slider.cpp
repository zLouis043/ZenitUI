#include "components/Slider.hpp"

#include <algorithm>

namespace ZenitUI::UI
{
    Slider::Slider(float val)
        : TLayout<Slider>(LayoutType::Stack), value(std::clamp(val, 0.0f, 1.0f))
    {
        setInteractive(true);
        setFocusable(true);
        setStyleTag("Slider");
        getInlineDefaults().cursor = CursorShape::Pointer;
    }

    void Slider::setValue(float v, bool notify)
    {
        float clamped = std::clamp(v, 0.0f, 1.0f);
        if (clamped == value)
            return;
        value = clamped;
        internal_.pendingTransition = 1;
        invalidateLayerCache();
        if (notify && onValueChanged)
            onValueChanged(value);
    }

    Vec2 Slider::computeIntrinsicSize(float /*availW*/, float /*availH*/)
    {
        const Vec2 vp = viewportSize();
        float fs = style_.currentStyle.fontSize.resolveV(vp.x, vp.y, vp);
        return {120.0f, std::max(24.0f, fs * 1.2f)};
    }

    void Slider::onUpdate(float /*dt*/)
    {
        auto *ctx = context();
        if (!ctx)
            return;
        if (state.focused)
        {
            auto &ev = ctx->inputEvents;
            constexpr float STEP = 0.05f;
            constexpr float STEP_FINE = 0.01f;

            for (int k : ev.keys)
            {
                float delta = 0.0f;
                if (k == Key::Left)
                    delta = -STEP;
                if (k == Key::Right)
                    delta = +STEP;
                if (delta == 0.0f)
                    continue;

                if (ctx->modifiers.shift)
                    delta *= (STEP_FINE / STEP);
                float nv = std::clamp(value + delta, 0.0f, 1.0f);
                if (nv != value)
                {
                    value = nv;
                    invalidateLayerCache();
                    if (onValueChanged)
                        onValueChanged(value);
                }
            }
        }

        if (state.pressed && !hasPointerCapture())
            capturePointer();

        const Vec2 vp = viewportSize();

        if (hasPointerCapture() && rect.width > 0.0f)
        {
            float bwl = style_.currentStyle.borderWidth.left.resolveH(rect.width, rect.height, vp);
            float bwr = style_.currentStyle.borderWidth.right.resolveH(rect.width, rect.height, vp);
            float pl = style_.currentStyle.padding.left.resolveH(rect.width, rect.height, vp) + bwl;
            float pr = style_.currentStyle.padding.right.resolveH(rect.width, rect.height, vp) + bwr;

            float innerX = rect.x + pl;
            float innerW = std::max(0.0f, rect.width - pl - pr);

            if (innerW > 0.0f)
            {
                float px = ctx->pointer.pos.x;
                float percent = std::clamp((px - innerX) / innerW, 0.0f, 1.0f);
                if (percent != value)
                {
                    value = percent;
                    invalidateLayerCache();
                    if (onValueChanged)
                        onValueChanged(value);
                }
            }
        }
    }

    void Slider::renderContent(float op, const ComputedStyle &style)
    {
        auto *ctx = context();
        auto *r = ctx ? ctx->renderer : nullptr;
        if (!r)
            return;
        const Vec2 vp = viewportSize();

        Style trackStyle = partStyle(PART_TRACK);
        Style fillStyle = partStyle(PART_FILL);
        Style knobStyle = partStyle(PART_KNOB);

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

        float th = innerH * 0.3f;
        Rect trackRect = {innerX, innerY + (innerH - th) * 0.5f, innerW, th};

        Color trackColor = config.enabled ? Colors::DarkGray : Color{55, 55, 60, 255};
        if (trackStyle.background.is_set)
            trackColor = trackStyle.background.value;
        const CornerRadii trackRadius = trackStyle.radius.is_set
                                            ? trackStyle.radius.value.resolve(trackRect.width, trackRect.height, vp)
                                            : CornerRadii(4.0f);
        r->fillRoundedRect(trackRect, trackRadius, trackColor.withAlpha(op));

        Color fillColor = config.enabled ? style.color : Color{100, 100, 105, 255};
        if (fillStyle.background.is_set)
            fillColor = fillStyle.background.value;
        else if (fillStyle.color.is_set)
            fillColor = fillStyle.color.value;
        Rect fillRect = {trackRect.x, trackRect.y, trackRect.width * value, trackRect.height};
        r->fillRoundedRect(fillRect, trackRadius, fillColor.withAlpha(op));

        Color knobColor = config.enabled ? style.color : Color{130, 130, 135, 255};
        if (knobStyle.background.is_set)
            knobColor = knobStyle.background.value;
        else if (knobStyle.color.is_set)
            knobColor = knobStyle.color.value;
        float knobR = knobStyle.radius.is_set
                          ? knobStyle.radius.value.topLeft.resolveH(innerH * 0.5f, innerH * 0.5f, vp)
                          : innerH * 0.5f;
        r->fillCircle({innerX + innerW * value, innerY + innerH * 0.5f},
                      knobR, knobColor.withAlpha(op));
    }
} // namespace ZenitUI::UI