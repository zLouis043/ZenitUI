#include "components/Popup.hpp"
#include "components/Button.hpp"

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

    Popup::Popup() : TLayout<Popup, Panel>()
    {
    }

    void Popup::setContent(std::shared_ptr<Layout> content)
    {
        if (content_ == content)
            return;
        if (content_)
            removeChild(content_.get());
        content_ = std::move(content);
        if (content_)
            addChild(content_);
    }

    void Popup::openBelow(std::shared_ptr<Layout> anchor)
    {
        anchor_ = anchor;
        pos_ = {0.0f, 0.0f};
        above_ = false;
        openInternal();
    }

    void Popup::openAbove(std::shared_ptr<Layout> anchor)
    {
        anchor_ = anchor;
        above_ = true;
        openInternal();
    }

    void Popup::openAt(Vec2 screenPos)
    {
        anchor_.reset();
        pos_ = screenPos;
        above_ = false;
        openInternal();
    }

    void Popup::close()
    {
        closeInternal(true);
    }

    void Popup::closeInternal(bool restoreFocus)
    {
        if (!isOpen_)
            return;
        isOpen_ = false;
        anchor_.reset();

        if (auto *ctx = context())
        {
            auto cur = ctx->focusedNode.lock();
            const bool owned = focusBelongsToSubtree(*this, cur.get());
            if (owned)
                ctx->releaseFocus();

            if (restoreFocus && (owned || !cur))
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

        style_.ensureInlineBase().opacity = 0.0f;
        beginTransition();
        setEnabled(false);
        if (onClose)
            onClose();
    }

    void Popup::onBuild()
    {
        setStyleTag("Popup");
        setPortal(true);
        setInteractive(true);
        setFocusable(true);
        setBlocksRaycast(true);
        auto &ib = style_.ensureInlineBase();
        ib.position = Position::Absolute;
        ib.opacity = 0.0f;
        isOpen_ = false;
        setEnabled(false);
    }

    void Popup::onUpdate(float /*dt*/)
    {
        if (!isOpen_)
            return;
        auto *ctx = context();
        if (!ctx)
            return;
        const Vec2 vp = viewportSize();

        Vec2 size = computePopupSize();
        float x = pos_.x, y = pos_.y;
        if (auto anchor = anchor_.lock())
        {
            Rect a = anchor->getRect();
            x = a.x;

            if (above_)
            {
                y = a.y - size.y - offsetBelow;
                if (y < 0.0f)
                    y = a.y + a.height + offsetBelow;
            }
            else
            {
                y = a.y + a.height + offsetBelow;
                if (y + size.y > vp.y)
                    y = a.y - size.y - offsetBelow;
            }
        }

        if (x < 0.0f)
            x = 0.0f;
        if (y < 0.0f)
            y = 0.0f;
        if (x + size.x > vp.x)
            x = vp.x - size.x;
        if (y + size.y > vp.y)
            y = vp.y - size.y;

        rect = {x, y, size.x, size.y};
        arrangeInto(rect);

        if (closeOnClickOutside && ctx->pointer[MouseButton::Left].pressed)
        {
            if (!rect.contains(ctx->pointer.pos))
            {
                closeInternal(false);
                return;
            }
        }

        if (closeOnClickOutside && ctx->pointer[MouseButton::Right].pressed)
        {
            if (!rect.contains(ctx->pointer.pos))
            {
                closeInternal(false);
                return;
            }
        }

        if (closeOnEscape && consumeEscapeKey(*ctx))
        {
            closeInternal(true);
            return;
        }
    }

    void Popup::openInternal()
    {
        auto *ctx = context();
        if (!ctx)
            return;
        if (!isOpen_)
        {
            auto cur = ctx->focusedNode.lock();
            if (cur && !focusBelongsToSubtree(*this, cur.get()))
                prevFocus_ = cur;
            else
                prevFocus_.reset();
        }
        isOpen_ = true;
        above_ = (above_ && !anchor_.expired());
        setEnabled(true);
        style_.ensureInlineBase().opacity = 1.0f;
        beginTransition();
        if (content_)
            content_->beginTransition();
        ctx->requestFocus(shared_from_this());
        if (onOpen)
            onOpen();
    }

    Vec2 Popup::computePopupSize()
    {
        if (!content_)
            return {100.0f, 40.0f};

        Vec2 s = content_->getMeasuredSize();
        const Vec2 vp = viewportSize();
        if (s.x <= 0.0f && s.y <= 0.0f)
        {
            content_->measure(1000.0f, 1000.0f);
            s = content_->getMeasuredSize();
        }

        float pl = style_.currentStyle.padding.left.resolveH(0.0f, 0.0f, vp);
        float pr = style_.currentStyle.padding.right.resolveH(0.0f, 0.0f, vp);
        float pt = style_.currentStyle.padding.top.resolveV(0.0f, 0.0f, vp);
        float pb = style_.currentStyle.padding.bottom.resolveV(0.0f, 0.0f, vp);
        return {s.x + pl + pr, s.y + pt + pb};
    }

    std::shared_ptr<Popup> ContextMenu(
        std::vector<std::pair<std::string, std::function<void()>>> items)
    {
        auto popup = Popup::create();
        auto stack = VStack();
        stack->getInlineBase().gap = Px(2.0f);

        std::weak_ptr<Popup> weakPopup = popup;
        for (auto &[label, cb] : items)
        {
            auto item = Btn(label, [weakPopup, cb]()
                            {
                if (cb)
                    cb();
                if (auto p = weakPopup.lock())
                    p->close(); });
            item->cls("popup-item");
            item->getInlineBase().width = Percent(100);
            item->getInlineBase().justify = Justify::Start;
            stack->addChild(item);
        }
        popup->setContent(stack);
        return popup;
    }
} // namespace ZenitUI::UI