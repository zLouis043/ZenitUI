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
    } // namespace

    Modal::Modal() : TLayout<Modal>(LayoutType::Stack)
    {
    }

    void Modal::show()
    {
        if (!isOpen_)
        {
            if (auto *ctx = context())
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
    }

    void Modal::hide()
    {
        const bool wasOpen = isOpen_;
        isOpen_ = false;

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
        if (!isOpen_ || !closeOnEscape)
            return;
        auto *ctx = context();
        if (!ctx)
            return;
        if (consumeEscapeKey(*ctx))
            hide();
    }
} // namespace ZenitUI::UI