#pragma once

/**
 * \file Toggle.hpp
 * \brief A boolean on/off switch.
 *
 * The visual is a `Layout` container with a single child `Layout` whose
 * class is `"toggle-knob"`. The knob's position is driven entirely by CSS
 * through the `Toggle:checked .toggle-knob` selector.
 */

#include "Common.hpp"
#include "Layout.hpp"

namespace ZenitUI::UI
{
    /** \addtogroup grp_widgets
     *  @{
     */

    /**
     * \class Toggle
     * \brief A toggle switch.
     *
     * Style tag: `"Toggle"`. Emits `:checked` when active.
     * Keyboard: activated by Enter/Space (`setKeyboardActivates(true)`).
     */
    class Toggle : public TLayout<Toggle>
    {
    public:
        /**
         * \brief Construct with an initial state.
         * \param state Initial checked state.
         */
        Toggle(bool state = false)
            : TLayout<Toggle>(LayoutType::Stack), isChecked(state)
        {
            setInteractive(true);
            setFocusable(true);
            setKeyboardActivates(true);
            setStyleTag("Toggle");

            auto &defs = getInlineDefaults();
            defs.width = Px(44.0f);
            defs.height = Px(24.0f);
            defs.radius = Px(12.0f);
            defs.background = state ? Color{37, 99, 235, 255} : Color{55, 62, 78, 255};
            defs.cursor = CursorShape::Pointer;

            setChecked(state);

            onClick = [this]()
            {
                toggle(true);
            };
        }

        /** \brief Flip the checked state and optionally fire `onToggle`. */
        void toggle(bool notify = true)
        {
            const bool next = !getChecked();
            setChecked(next);
            if (notify && onToggle)
                onToggle(next);
        }

        /** \brief Fired after the checked state changes via user interaction or `toggle(true)`. */
        std::function<void(bool)> onToggle = nullptr;
        /** \brief Legacy mirror of `getChecked()`. Prefer `getChecked()` / `setChecked()`. */
        bool isChecked;

    protected:
        void onCheckedChanged(bool nowChecked) override
        {
            isChecked = nowChecked;
            getInlineDefaults().background = nowChecked ? Color{37, 99, 235, 255} : Color{55, 62, 78, 255};
            if (knob)
                knob->getInlineDefaults().left = nowChecked ? Px(23.0f) : Px(3.0f);
        }

        void onBuild() override
        {
            knob = std::make_shared<Layout>(LayoutType::Stack);
            knob->cls("toggle-knob");
            knob->setInteractive(false);
            knob->setBlocksRaycast(false);
            auto &kdefs = knob->getInlineDefaults();
            kdefs.position = Position::Absolute;
            kdefs.width = Px(18.0f);
            kdefs.height = Px(18.0f);
            kdefs.radius = Px(9.0f);
            kdefs.top = Px(3.0f);
            kdefs.left = getChecked() ? Px(23.0f) : Px(3.0f);
            kdefs.background = Colors::White;
            addChild(knob);
        }

    private:
        std::shared_ptr<Layout> knob;
    };
    /** @} */
} // namespace ZenitUI::UI