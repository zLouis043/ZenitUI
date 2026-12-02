#pragma once

/**
 * \file Checkbox.hpp
 * \brief A boolean checkbox with a drawn check mark.
 *
 * The visual is drawn directly by `renderContent` (a filled rounded rect for
 * the box, plus a small white square for the check mark when checked). Theme
 * rules can override both through the `::box` and `::mark` pseudo-elements.
 */

#include "Common.hpp"
#include "Layout.hpp"

namespace ZenitUI::UI
{
    /** \addtogroup grp_widgets
     *  @{
     */

    /**
     * \class Checkbox
     * \brief A checkbox with a custom-painted check mark.
     *
     * Style tag: `"Checkbox"`. Default intrinsic size: `1.4 * fontSize` square.
     * Parts: `::box` (the outer square), `::mark` (the check mark glyph).
     */
    class Checkbox : public TLayout<Checkbox>
    {
    public:
        /**
         * \brief Construct with an initial state.
         * \param state Initial checked state.
         */
        explicit Checkbox(bool state = false);

        /** \brief Flip the checked state and optionally fire `onToggle`. */
        void toggle(bool notify = true);

        /** \brief Fired after the checked state changes via user interaction or `toggle(true)`. */
        std::function<void(bool)> onToggle = nullptr;
        /** \brief Legacy mirror of `getChecked()`. Prefer `getChecked()` / `setChecked()`. */
        bool isChecked;

        static constexpr const char *PART_BOX = "box";
        static constexpr const char *PART_MARK = "mark";

    protected:
        void onCheckedChanged(bool nowChecked) override;
        Vec2 computeIntrinsicSize(float availW, float availH) override;
        void renderContent(float op, const ComputedStyle &style) override;
    };
    /** @} */
} // namespace ZenitUI::UI