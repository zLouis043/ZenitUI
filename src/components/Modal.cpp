#include "components/Modal.hpp"
#include "components/Layouts.hpp"

namespace ZenitUI::UI
{
    Modal::Modal() : TLayout<Modal>(LayoutType::Stack)
    {
    }

    void Modal::show()
    {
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
} // namespace ZenitUI::UI