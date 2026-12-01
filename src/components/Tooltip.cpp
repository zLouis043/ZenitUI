#include "components/Tooltip.hpp"
#include "components/Text.hpp"

#include <algorithm>

namespace ZenitUI::UI
{
    Tooltip::Tooltip(std::string text)
        : TLayout<Tooltip, Panel>(), text_(std::move(text))
    {
    }

    std::shared_ptr<Tooltip> Tooltip::attach(std::shared_ptr<Layout> owner,
                                             std::string text,
                                             float showDelay)
    {
        auto tip = Tooltip::create(std::move(text));
        tip->anchor_ = owner;
        tip->showDelay_ = showDelay;

        auto prevEnter = owner->onHoverEnter;
        auto prevExit = owner->onHoverExit;
        std::weak_ptr<Tooltip> weakTip = tip;

        owner->onHoverEnter = [weakTip, prevEnter]()
        {
            if (prevEnter)
                prevEnter();
            if (auto t = weakTip.lock())
                t->show();
        };
        owner->onHoverExit = [weakTip, prevExit]()
        {
            if (prevExit)
                prevExit();
            if (auto t = weakTip.lock())
                t->hide();
        };

        owner->addChild(tip);
        return tip;
    }

    void Tooltip::setText(std::string text)
    {
        if (text_ == text)
            return;
        text_ = std::move(text);
        if (auto lbl = label_.lock())
            lbl->setText(text_);
    }

    void Tooltip::show()
    {
        if (hovering_)
            return;
        hovering_ = true;
        timer_ = 0.0f;
    }

    void Tooltip::hide()
    {
        hovering_ = false;
        visible_ = false;
        timer_ = 0.0f;
        setTargetOpacity(0.0f);
    }

    void Tooltip::onBuild()
    {
        setStyleTag("Tooltip");
        setPortal(true);
        setInteractive(false);
        setBlocksRaycast(false);
        auto &ib = style_.ensureInlineBase();
        ib.position = Position::Absolute;
        ib.opacity = 0.0f;

        auto &def = getInlineDefaults();
        def.background = Color{24, 24, 30, 245};
        def.borderColor = Color{90, 90, 110, 255};
        def.borderWidth = Px(1.0f);
        def.radius = Px(6.0f);
        def.padding = Spacing(Px(6.0f), Px(10.0f));
        def.color = Color{243, 244, 246, 255};
        def.fontSize = Px(13.0f);

        auto lbl = Label(text_);
        lbl->setAutoEllipsisTooltip(false);
        label_ = lbl;
        addChild(std::move(lbl));
    }

    void Tooltip::onUpdate(float dt)
    {
        auto anchor = anchor_.lock();
        if (!anchor || !anchor->isVisible() || !anchor->getEnabled())
        {
            if (hovering_ || visible_)
                hide();
            return;
        }

        if (hovering_ && !visible_)
        {
            timer_ += dt;
            if (timer_ >= showDelay_)
            {
                visible_ = true;
                setTargetOpacity(1.0f);
            }
        }

        if (!visible_ && !hovering_ && style_.currentStyle.opacity <= 0.001f)
            return;

        const Vec2 vp = viewportSize();
        const Rect a = anchor->getRect();
        const Vec2 ms = getMeasuredSize();
        if (ms.x > 0.0f && ms.y > 0.0f)
        {
            const float margin = 8.0f;
            const float tipW = std::min(ms.x, std::max(40.0f, vp.x - margin * 2.0f));
            float targetX = a.x + a.width * 0.5f - tipW * 0.5f;
            float targetY = a.y - ms.y - 6.0f;

            if (targetX < margin)
                targetX = margin;
            if (targetX + tipW > vp.x - margin)
                targetX = std::max(margin, vp.x - tipW - margin);

            if (targetY < margin)
                targetY = a.y + a.height + 6.0f;
            if (targetY + ms.y > vp.y - margin)
                targetY = std::max(margin, vp.y - ms.y - margin);

            rect = {targetX, targetY, tipW, ms.y};
            arrangeInto(rect);
        }
    }

    void Tooltip::setTargetOpacity(float op)
    {
        if (const Style *ib = style_.inlineBasePtr();
            ib && ib->opacity.is_set && ib->opacity.value == op)
            return;
        style_.ensureInlineBase().opacity = op;
        beginTransition();
    }
} // namespace ZenitUI::UI