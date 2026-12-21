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
        pos_ = {0.0f, 0.0f};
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
        suppressOutsideClickThisFrame_ = false;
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

        const Vec2 size = computePopupSize();
        float x = pos_.x, y = pos_.y;
        if (auto anchor = anchor_.lock())
        {
            const Rect a = anchor->getRect();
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
                if (vp.y > 0.0f && y + size.y > vp.y)
                    y = a.y - size.y - offsetBelow;
            }
        }

        if (vp.x > 0.0f && x + size.x > vp.x)
            x = vp.x - size.x;
        if (vp.y > 0.0f && y + size.y > vp.y)
            y = vp.y - size.y;
        if (x < 0.0f)
            x = 0.0f;
        if (y < 0.0f)
            y = 0.0f;

        rect = {x, y, size.x, size.y};
        arrangeInto(rect);

        const bool skipOutsideClick = suppressOutsideClickThisFrame_;
        suppressOutsideClickThisFrame_ = false;

        if (!skipOutsideClick && closeOnClickOutside &&
            (ctx->pointer[MouseButton::Left].pressed || ctx->pointer[MouseButton::Right].pressed))
        {
            if (!rect.contains(ctx->pointer.pos))
            {
                closeInternal(false);
                return;
            }
        }

        if (!skipOutsideClick && closeOnScrollOutside &&
            ctx->pointer.wheelY != 0.0f &&
            !rect.contains(ctx->pointer.pos))
        {
            closeInternal(false);
            return;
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
        suppressOutsideClickThisFrame_ =
            ctx->pointer[MouseButton::Left].pressed ||
            ctx->pointer[MouseButton::Right].pressed;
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
        const Vec2 vp = viewportSize();
        const float vpW = vp.x > 0.0f ? vp.x : 1000.0f;
        const float vpH = vp.y > 0.0f ? vp.y : 1000.0f;
        const ComputedStyle &cs = style_.currentStyle;

        const float pl = cs.padding.left.resolveH(vpW, 0.0f, vp);
        const float pr = cs.padding.right.resolveH(vpW, 0.0f, vp);
        const float pt = cs.padding.top.resolveV(vpH, 0.0f, vp);
        const float pb = cs.padding.bottom.resolveV(vpH, 0.0f, vp);
        const float padH = pl + pr;
        const float padV = pt + pb;

        const bool hasExplicitW = !cs.width.isAuto();
        const bool hasExplicitH = !cs.height.isAuto();
        const float explicitW = hasExplicitW ? cs.width.resolveH(vpW, 0.0f, vp) : 0.0f;
        const float explicitH = hasExplicitH ? cs.height.resolveV(vpH, 0.0f, vp) : 0.0f;

        const float minW = cs.minWidth.isAuto() ? 0.0f : cs.minWidth.resolveH(vpW, 0.0f, vp);
        const float minH = cs.minHeight.isAuto() ? 0.0f : cs.minHeight.resolveV(vpH, 0.0f, vp);
        float maxW = cs.maxWidth.isAuto() ? vpW : std::min(vpW, cs.maxWidth.resolveH(vpW, 0.0f, vp));
        float maxH = cs.maxHeight.isAuto() ? vpH : std::min(vpH, cs.maxHeight.resolveV(vpH, 0.0f, vp));
        if (maxW < minW)
            maxW = minW;
        if (maxH < minH)
            maxH = minH;

        if (!content_)
        {
            const float w = hasExplicitW ? explicitW : 100.0f;
            const float h = hasExplicitH ? explicitH : 40.0f;
            return {std::clamp(w, minW, maxW), std::clamp(h, minH, maxH)};
        }

        const float availW = std::max(0.0f, (hasExplicitW ? std::clamp(explicitW, minW, maxW) : maxW) - padH);
        const float availH = std::max(0.0f, (hasExplicitH ? std::clamp(explicitH, minH, maxH) : maxH) - padV);
        content_->measure(availW, availH);
        const Vec2 s = content_->getMeasuredSize();

        const float w = std::clamp(hasExplicitW ? explicitW : (s.x + padH), minW, maxW);
        const float h = std::clamp(hasExplicitH ? explicitH : (s.y + padV), minH, maxH);
        return {w, h};
    }

    std::shared_ptr<Popup> ContextMenu(
        std::vector<std::pair<std::string, std::function<void()>>> items)
    {
        auto popup = Popup::create();
        auto stack = VStack();
        stack->getInlineBase().gap = Px(2.0f);
        stack->getInlineBase().alignItems = Align::Stretch;

        std::weak_ptr<Popup> weakPopup = popup;
        for (auto &[label, cb] : items)
        {
            auto item = Btn(label, [weakPopup, cb]()
                            {
                auto callback = cb;
                if (auto p = weakPopup.lock())
                    p->close();
                if (callback)
                    callback(); });
            item->cls("popup-item");
            item->getInlineBase().justify = Justify::Start;
            stack->addChild(item);
        }
        popup->setContent(stack);
        return popup;
    }
} // namespace ZenitUI::UI