#pragma once

/**
 * \file Slider.hpp
 * \brief A horizontal value slider in `[0, 1]`.
 *
 * Drawn entirely by `renderContent`: a rounded track, a rounded fill, and a
 * circular knob. The three pieces can be styled independently through the
 * `::track`, `::fill` and `::knob` pseudo-elements.
 */

#include "Common.hpp"
#include "Layout.hpp"

namespace ZenitUI::UI
{
    /** \addtogroup grp_widgets
     *  @{
     */

    /**
     * \class Slider
     * \brief A `[0, 1]` slider with keyboard and pointer control.
     *
     * Style tag: `"Slider"`. Default intrinsic size: `120 x max(24, 1.2*fontSize)`.
     * Parts: `::track`, `::fill`, `::knob`.
     */
    class Slider : public TLayout<Slider>
    {
    public:
        /**
         * \brief Construct with an initial value, clamped to `[0, 1]`.
         */
        explicit Slider(float val = 0.5f);

        /** \brief Fired whenever the value changes, with the new value in `[0, 1]`. */
        std::function<void(float)> onValueChanged = nullptr;

        /** \brief Current value in `[0, 1]`. */
        float getValue() const { return value; }

        /**
         * \brief Set the value and optionally fire `onValueChanged`.
         * \param v      New value; clamped to `[0, 1]`.
         * \param notify When `true` (default), fires `onValueChanged` if the
         *               value actually changed.
         */
        void setValue(float v, bool notify = true);

        static constexpr const char *PART_TRACK = "track";
        static constexpr const char *PART_FILL = "fill";
        static constexpr const char *PART_KNOB = "knob";

    protected:
        Vec2 computeIntrinsicSize(float availW, float availH) override;
        void onUpdate(float dt) override;
        void renderContent(float op, const ComputedStyle &style) override;

    private:
        float value;
    };
    /** @} */
} // namespace ZenitUI::UI