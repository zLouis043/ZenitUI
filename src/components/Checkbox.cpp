#include "components/Checkbox.hpp"

#include <algorithm>

namespace ZenitUI::UI
{
    Checkbox::Checkbox(bool state)
        : TLayout<Checkbox>(LayoutType::Stack), isChecked(state)
    {
        setInteractive(true);
        setFocusable(true);
        setKeyboardActivates(true);
        setStyleTag("Checkbox");
        setChecked(state);

        getInlineDefaults().background = Colors::DarkGray;
        getInlineDefaults().radius = Px(6.0f);
        getInlineDefaults().cursor = CursorShape::Pointer;

        onClick = [this]()
        {
            toggle(true);
        };
    }

    void Checkbox::toggle(bool notify)
    {
        const bool next = !getChecked();
        setChecked(next);
        if (notify && onToggle)
            onToggle(next);
    }

    void Checkbox::onCheckedChanged(bool nowChecked)
    {
        isChecked = nowChecked;
    }

    Vec2 Checkbox::computeIntrinsicSize(float /*availW*/, float /*availH*/)
    {
        const Vec2 vp = viewportSize();
        float fs = style_.currentStyle.fontSize.resolveV(vp.x, vp.y, vp);
        return {fs * 1.4f, fs * 1.4f};
    }

    void Checkbox::renderContent(float op, const ComputedStyle &style)
    {
        auto *ctx = context();
        auto *r = ctx ? ctx->renderer : nullptr;
        if (!r)
            return;
        const Vec2 vp = viewportSize();
        Style boxStyle = partStyle(PART_BOX);
        Style markStyle = partStyle(PART_MARK);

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

        const bool checked = getChecked();
        Color box = checked ? Colors::Green : style.background;
        if (!config.enabled)
            box = Color{70, 70, 75, 255};
        if (boxStyle.background.is_set)
            box = boxStyle.background.value;

        float maxR = std::min(innerW, innerH) * 0.5f;
        float rPx = boxStyle.radius.is_set
                        ? std::clamp(boxStyle.radius.value.resolveH(maxR * 2.0f, maxR * 2.0f, vp), 0.0f, maxR)
                        : std::clamp(style.radius.resolveH(maxR * 2.0f, maxR * 2.0f, vp), 0.0f, maxR);

        r->fillRoundedRect(innerRect, rPx, box.withAlpha(op));

        if (boxStyle.borderWidth.is_set)
        {
            const float bw = boxStyle.borderWidth.value.left.resolveH(innerW, innerH, vp);
            if (bw > 0.0f)
            {
                const Color bc = boxStyle.borderColor.is_set ? boxStyle.borderColor.value : style.borderColor;
                r->strokeRoundedRect(innerRect, rPx, bw, bc.withAlpha(op));
            }
        }

        if (checked)
        {
            Color mark = Colors::White;
            if (!config.enabled)
                mark = Color{150, 150, 155, 255};
            if (markStyle.color.is_set)
                mark = markStyle.color.value;

            float innerMark = innerH * 0.35f;
            Rect m = {
                innerX + innerW * 0.5f - innerMark * 0.5f,
                innerY + innerH * 0.5f - innerMark * 0.5f,
                innerMark, innerMark};
            r->fillRoundedRect(m, 3.0f, mark.withAlpha(op));
        }
    }
} // namespace ZenitUI::UI