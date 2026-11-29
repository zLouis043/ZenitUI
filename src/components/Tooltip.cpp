#include "components/Tooltip.hpp"
#include "components/Text.hpp"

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

    void Tooltip::show()
    {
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
        getInlineDefaults().fontSize = VH(2.4f);

        addChild(Label(text_));
    }

    void Tooltip::onUpdate(float dt)
    {
        if (hovering_ && !visible_)
        {
            timer_ += dt;
            if (timer_ >= showDelay_)
            {
                visible_ = true;
                setTargetOpacity(1.0f);
            }
        }

        const Vec2 vp = viewportSize();

        if (auto anchor = anchor_.lock())
        {
            Rect a = anchor->getRect();
            Vec2 ms = getMeasuredSize();
            if (ms.x > 0.0f && ms.y > 0.0f)
            {
                float targetX = a.x + a.width * 0.5f - ms.x * 0.5f;
                float targetY = a.y - ms.y - 6.0f;

                if (targetX < 0.0f)
                    targetX = 0.0f;
                if (targetX + ms.x > vp.x)
                    targetX = vp.x - ms.x;

                if (targetY < 0.0f)
                    targetY = a.y + a.height + 6.0f;
                if (targetY + ms.y > vp.y)
                    targetY = vp.y - ms.y;

                rect = {targetX, targetY, ms.x, ms.y};
                arrangeInto(rect);
            }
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