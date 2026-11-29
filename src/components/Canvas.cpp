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

        const float snapX = std::floor(rect.x);
        const float snapY = std::floor(rect.y);
        const int tw = std::max(1, static_cast<int>(std::ceil(rect.x + rect.width) - snapX));
        const int th = std::max(1, static_cast<int>(std::ceil(rect.y + rect.height) - snapY));
        const Rect snapRect{snapX, snapY, static_cast<float>(tw), static_cast<float>(th)};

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
        offsetTr.translate = {-snapX, -snapY};

        ctx->pushLayerTarget(target);
        r->pushTransform(offsetTr);

        renderChrome(1.0f, style_.currentStyle);
        renderContent(1.0f, style_.currentStyle);
        for (auto &c : children)
            if (c)
                c->draw(1.0f);

        r->popTransform();
        ctx->popLayerTarget();

        Transform2D tr;
        tr.pivot = snapRect.center();
        tr.translate = {
            style_.currentStyle.translateX.resolveSelfH(rect.width, rect.height, vp),
            style_.currentStyle.translateY.resolveSelfV(rect.width, rect.height, vp)};
        tr.rotationDeg = style_.currentStyle.rotation;
        tr.scale = style_.currentStyle.scale;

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