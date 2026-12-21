#include "components/Modal.hpp"
#include "components/Layouts.hpp"

#include <algorithm>

namespace ZenitUI::UI
{
    namespace
    {
        bool focusBelongsToSubtree(const Layout &root, const Layout *focused)
        {
            return focused && (focused == &root || root.isAncestorOf(focused));
        }

        bool consumeEscapeKey(UIContext &ctx)
        {
            auto &keys = ctx.inputEvents.keys;
            auto it = std::find(keys.begin(), keys.end(), Key::Escape);
            if (it == keys.end())
                return false;
            keys.erase(it);
            return true;
        }

        bool isInsideContentChild(const Layout *content, const Layout *topmost, Vec2 pos)
        {
            if (!content)
                return false;
            for (const auto &c : content->children)
            {
                if (!c || !c->isVisible())
                    continue;
                if (c->getRect().contains(pos))
                    return true;
                if (topmost && (topmost == c.get() || c->isAncestorOf(topmost)))
                    return true;
            }
            return false;
        }
    } // namespace

    Modal::Modal() : TLayout<Modal>(LayoutType::Stack)
    {
    }

    void Modal::show()
    {
        auto *ctx = context();
        if (!isOpen_)
        {
            if (ctx)
            {
                auto cur = ctx->focusedNode.lock();
                if (cur && !focusBelongsToSubtree(*this, cur.get()))
                    prevFocus_ = cur;
                else
                    prevFocus_.reset();
            }
        }
        isOpen_ = true;
        setEnabled(true);
        setInteractive(true);
        Style vis;
        vis.opacity = 1.0f;
        setInlineBase(vis);
        if (content)
            content->playAnimation("Intro", false);
        if (onShow)
            onShow();
        backdropPressArmed_ = false;
        if (ctx)
        {
            const auto &left = ctx->pointer[MouseButton::Left];
            ignoreCurrentPress_ = left.pressed || left.down;
        }
        else
        {
            ignoreCurrentPress_ = false;
        }
    }

    void Modal::hide()
    {
        const bool wasOpen = isOpen_;
        isOpen_ = false;
        backdropPressArmed_ = false;
        ignoreCurrentPress_ = false;

        if (wasOpen)
        {
            if (auto *ctx = context())
            {
                auto cur = ctx->focusedNode.lock();
                const bool owned = focusBelongsToSubtree(*this, cur.get());
                if (owned)
                    ctx->releaseFocus();

                if (owned || !cur)
                {
                    if (auto prev = prevFocus_.lock())
                    {
                        if (prev.get() != this &&
                            !isAncestorOf(prev.get()) &&
                            prev->context() == ctx &&
                            prev->isFocusable())
                        {
                            ctx->requestFocus(prev);
                        }
                    }
                }
            }
            prevFocus_.reset();
        }

        setEnabled(false);
        setInteractive(false);
        Style hid;
        hid.opacity = 0.0f;
        setInlineBase(hid);
        if (content)
            content->playAnimation("Intro", true);
        if (onHide)
            onHide();
    }

    Layout *Modal::contentTarget()
    {
        return content ? content.get() : this;
    }

    void Modal::onBuild()
    {
        setInteractive(false);
        setStyleTag("Modal");
        setFocusScope(true);
        getInlineDefaults().background = Colors::Black.withAlpha(0.6f);
        style_.ensureInlineBase().opacity = 0.0f;
        isOpen_ = false;
        setEnabled(false);

        content = VStack()->cls("modal-content");
        addChild(content);

        auto intro = std::make_shared<UIAnimation>(0.4f);
        intro->addTrack<Value>(
            VH(100.0f), Value(0.0f),
            [](Layout *l, Value v)
            { l->getInlineBase().translateY = v; },
            TransitionFunction::EaseOutBack);
        content->addAnimation("Intro", intro);
    }

    void Modal::onUpdate(float /*dt*/)
    {
        if (!isOpen_)
            return;
        auto *ctx = context();
        if (!ctx)
            return;

        if (closeOnEscape && consumeEscapeKey(*ctx))
        {
            hide();
            return;
        }

        if (!closeOnBackdropClick)
        {
            backdropPressArmed_ = false;
            return;
        }

        const auto &left = ctx->pointer[MouseButton::Left];
        if (ignoreCurrentPress_)
        {
            if (!left.down && !left.pressed)
                ignoreCurrentPress_ = false;
            return;
        }

        const bool hitBackdrop =
            (ctx->topmostConsumer == this || ctx->topmostConsumer == content.get()) &&
            !isInsideContentChild(content.get(), ctx->topmostConsumer, ctx->pointer.pos);

        if (left.pressed)
        {
            backdropPressArmed_ = hitBackdrop;
        }
        else if (left.released)
        {
            const bool shouldClose = backdropPressArmed_ && hitBackdrop && !ctx->isDragging();
            backdropPressArmed_ = false;
            if (shouldClose)
                hide();
        }
        else if (!left.down)
        {
            backdropPressArmed_ = false;
        }
    }
} // namespace ZenitUI::UI