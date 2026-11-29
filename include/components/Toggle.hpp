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
            getInlineDefaults().cursor = CursorShape::Pointer;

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
        }

        void onBuild() override
        {
            knob = std::make_shared<Layout>(LayoutType::Stack);
            knob->cls("toggle-knob");
            knob->setInteractive(false);
            knob->setBlocksRaycast(false);
            addChild(knob);
        }

    private:
        std::shared_ptr<Layout> knob;
    };
    /** @} */
} // namespace ZenitUI::UI