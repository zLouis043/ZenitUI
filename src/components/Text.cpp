#include "components/Text.hpp"

#include <algorithm>

namespace ZenitUI::UI
{
    Text::Text(std::string text)
        : TLayout<Text>(LayoutType::Stack), text(std::move(text))
    {
        setInteractive(false);
        setStyleTag("Text");
    }

    void Text::setText(std::string new_text)
    {
        if (text == new_text)
            return;
        text = std::move(new_text);
        text_dirty = true;
        internal_.pendingTransition = 1;
        invalidateLayerCache();
    }

    void Text::setFont(FontHandle f)
    {
        if (defaultFont.id == f.id)
            return;
        defaultFont = f;
        text_dirty = true;
        internal_.pendingTransition = 1;
        invalidateLayerCache();
    }

    void Text::setWrap(bool w)
    {
        if (wrap_ == w)
            return;
        wrap_ = w;
        text_dirty = true;
        internal_.pendingTransition = 1;
        invalidateLayerCache();
    }

    Vec2 Text::computeIntrinsicSize(float availW, float /*availH*/)
    {
        const bool effectiveWrap =
            wrap_ && style_.currentStyle.whiteSpace != WhiteSpace::Nowrap;
        const float wrapW = (effectiveWrap && availW > 0.0f) ? availW : -1.0f;
        ensureLayout(wrapW, style_.currentStyle);
        return layout_ ? layout_->size : Vec2{0.0f, 0.0f};
    }

    void Text::renderContent(float op, const ComputedStyle &style)
    {
        auto *ctx = context();
        auto *r = ctx ? ctx->renderer : nullptr;
        if (!r)
            return;

        const Vec2 vp = viewportSize();

        const float bwl = style.borderWidth.left.resolveH(rect.width, rect.height, vp);
        const float bwr = style.borderWidth.right.resolveH(rect.width, rect.height, vp);
        const float bwt = style.borderWidth.top.resolveV(rect.width, rect.height, vp);
        const float bwb = style.borderWidth.bottom.resolveV(rect.width, rect.height, vp);

        const float pl = style.padding.left.resolveH(rect.width, rect.height, vp) + bwl;
        const float pr = style.padding.right.resolveH(rect.width, rect.height, vp) + bwr;
        const float pt = style.padding.top.resolveV(rect.width, rect.height, vp) + bwt;
        const float pb = style.padding.bottom.resolveV(rect.width, rect.height, vp) + bwb;

        const float availW = std::max(0.0f, rect.width - pl - pr);
        const float availH = std::max(0.0f, rect.height - pt - pb);

        const bool effectiveWrap = wrap_ && style.whiteSpace != WhiteSpace::Nowrap;
        const float wrapW = (effectiveWrap && availW > 0.0f) ? availW : -1.0f;
        ensureLayout(wrapW, style);

        if (!layout_ || layout_->lines.empty())
            return;

        const TextMeasureSpec spec = makeSpec(style);
        std::shared_ptr<const TextLayout> activeLayout = layout_;

        const bool isSingleLine = activeLayout->lines.size() == 1;
        const bool applyEllipsis =
            isSingleLine &&
            style.textOverflow == TextOverflow::Ellipsis &&
            activeLayout->lines[0].width > availW;

        if (applyEllipsis)
        {
            TextLayoutOptions ellOpts;
            ellOpts.maxWidth = availW;
            ellOpts.wrap = false;
            ellOpts.ellipsis = true;
            ellOpts.ellipsisText = "...";
            activeLayout = ctx->textEngine.layoutCached(text, spec, ellOpts);
        }

        Vec2 pos = {rect.x + pl, rect.y + pt};
        const Align ha = (style.textAlign == Align::Auto) ? style.alignItems : style.textAlign;

        if (style.verticalAlign == Align::Center)
            pos.y += (availH - activeLayout->size.y) * 0.5f;
        else if (style.verticalAlign == Align::End)
            pos.y += availH - activeLayout->size.y;

        const bool needsClip =
            (activeLayout->size.x > availW + 0.5f) ||
            (activeLayout->size.y > availH + 0.5f);

        if (needsClip)
            r->pushClip(rect);
        ctx->textEngine.draw(*r, *activeLayout,
                             {pos.x, pos.y, availW, availH},
                             style.color.withAlpha(op),
                             spec, ha, text);
        if (needsClip)
            r->popClip();
    }

    void Text::onLayout()
    {
        if (!wrap_ || style_.currentStyle.whiteSpace == WhiteSpace::Nowrap)
            return;

        const Vec2 vp = viewportSize();
        const float bwl = style_.currentStyle.borderWidth.left.resolveH(rect.width, rect.height, vp);
        const float bwr = style_.currentStyle.borderWidth.right.resolveH(rect.width, rect.height, vp);
        const float pl = style_.currentStyle.padding.left.resolveH(rect.width, rect.height, vp) + bwl;
        const float pr = style_.currentStyle.padding.right.resolveH(rect.width, rect.height, vp) + bwr;
        const float newAvailW = std::max(0.0f, rect.width - pl - pr);

        if (newAvailW > 0.0f && newAvailW != cachedWrapW)
            ensureLayout(newAvailW, style_.currentStyle);
    }

    TextMeasureSpec Text::makeSpec(const ComputedStyle &style) const
    {
        const Vec2 vp = viewportSize();
        TextMeasureSpec spec;
        spec.fontStack = style.font;
        spec.font = resolveFont(style, defaultFont);
        spec.fontSize = style.fontSize.resolveV(vp.x, vp.y, vp);
        spec.letterSpacing = style.letterSpacing.resolveH(vp.x, vp.y, vp);
        spec.direction = style.dir;
        return spec;
    }

    void Text::ensureLayout(float wrapW, const ComputedStyle &style)
    {
        auto *ctx = context();
        if (!ctx)
            return;

        const TextMeasureSpec spec = makeSpec(style);
        if (layout_ && !text_dirty &&
            spec.font.id == cachedFontId &&
            spec.fontStack == cachedFontStack &&
            spec.fontSize == cachedFs &&
            spec.letterSpacing == cachedSp &&
            spec.direction == cachedDir &&
            wrapW == cachedWrapW)
            return;

        TextLayoutOptions opts;
        opts.wrap = (wrapW > 0.0f);
        opts.maxWidth = opts.wrap ? wrapW : 0.0f;
        opts.preserveSpaces = false;

        layout_ = ctx->textEngine.layoutCached(text, spec, opts);
        cachedFs = spec.fontSize;
        cachedSp = spec.letterSpacing;
        cachedWrapW = wrapW;
        cachedFontId = spec.font.id;
        cachedFontStack = spec.fontStack;
        cachedDir = spec.direction;
        text_dirty = false;
    }
} // namespace ZenitUI::UI