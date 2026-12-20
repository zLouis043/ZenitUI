#include "components/Canvas.hpp"

#include <algorithm>
#include <cmath>

namespace ZenitUI::UI
{
    CanvasLayout::CanvasLayout() : TLayout<CanvasLayout>(LayoutType::Stack)
    {
        setInteractive(true);
        setStyleTag("Canvas");
    }

    CanvasLayout::~CanvasLayout()
    {
        if (target.valid())
        {
            auto *ctx = context();
            if (!ctx)
                return;
            if (auto *r = ctx->renderer)
                r->destroyTarget(target);
            target = {};
        }
    }

    void CanvasLayout::draw(float parentOp)
    {
        if (!config.visible)
            return;

        auto *ctx = context();
        auto *r = ctx ? ctx->renderer : nullptr;
        if (!r || rect.width <= 0.0f || rect.height <= 0.0f)
            return;

        const float op = style_.currentStyle.opacity * parentOp;
        if (op <= 0.001f)
            return;

        const float layerScale = (ctx->dpiScale > 1.01f) ? ctx->dpiScale : 1.0f;
        const float invScale = 1.0f / layerScale;

        const float leftPx = std::floor(rect.x * layerScale);
        const float topPx = std::floor(rect.y * layerScale);
        const float rightPx = std::ceil((rect.x + rect.width) * layerScale);
        const float bottomPx = std::ceil((rect.y + rect.height) * layerScale);

        const int tw = std::max(1, static_cast<int>(rightPx - leftPx));
        const int th = std::max(1, static_cast<int>(bottomPx - topPx));
        const Rect snapRect{
            leftPx * invScale,
            topPx * invScale,
            static_cast<float>(tw) * invScale,
            static_cast<float>(th) * invScale};

        if (!target.valid() || target.width != tw || target.height != th)
        {
            if (target.valid())
                r->destroyTarget(target);
            target = r->createTarget(tw, th);
            if (!target.valid())
                return;
        }

        const Vec2 vp = viewportSize();

        Transform2D offsetTr;
        offsetTr.pivot = {0.0f, 0.0f};
        offsetTr.translate = {-snapRect.x, -snapRect.y};

        const bool hasLayerScale = (layerScale != 1.0f);

        ctx->pushLayerTarget(target, layerScale);
        if (hasLayerScale)
        {
            Transform2D scaleTr;
            scaleTr.pivot = {0.0f, 0.0f};
            scaleTr.scale = layerScale;
            r->pushTransform(scaleTr);
        }
        r->pushTransform(offsetTr);

        renderChrome(1.0f, style_.currentStyle);
        renderContent(1.0f, style_.currentStyle);
        for (auto &c : children)
            if (c)
                c->draw(1.0f);

        r->popTransform();
        if (hasLayerScale)
            r->popTransform();
        ctx->popLayerTarget();

        Transform2D tr;
        tr.pivot = snapRect.center();
        tr.translate = {
            style_.currentStyle.translateX.resolveSelfH(rect.width, rect.height, vp),
            style_.currentStyle.translateY.resolveSelfV(rect.width, rect.height, vp)};
        tr.rotationDeg = style_.currentStyle.rotation;
        tr.scale = style_.currentStyle.scale;

        if (tr.scale == 1.0f && tr.rotationDeg == 0.0f &&
            (tr.translate.x != 0.0f || tr.translate.y != 0.0f))
        {
            const float pxScale = ctx->effectivePixelScale();
            tr.translate.x = snapToPhysicalPixel(tr.translate.x, pxScale);
            tr.translate.y = snapToPhysicalPixel(tr.translate.y, pxScale);
        }

        const bool identity =
            tr.translate.x == 0.0f && tr.translate.y == 0.0f &&
            tr.rotationDeg == 0.0f && tr.scale == 1.0f;

        EffectHandle fx = resolveActiveEffect();
        const bool applyFx = fx.valid() && r->supports(Feature::Effects);

        if (!identity)
            r->pushTransform(tr);
        if (applyFx)
            r->pushEffect(fx);
        r->drawTarget(target, snapRect, Colors::White.withAlpha(op));
        if (applyFx)
            r->popEffect();
        if (!identity)
            r->popTransform();
    }

    void CanvasLayout::onDetachContext(UIContext *oldCtx)
    {
        if (target.valid())
        {
            if (oldCtx && oldCtx->renderer)
                oldCtx->renderer->destroyTarget(target);
            target = {};
        }
    }
} // namespace ZenitUI::UI