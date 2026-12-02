#pragma once

/**
 * \file ProgressBar.hpp
 * \brief A horizontal progress bar.
 *
 * The visual is drawn directly by `renderContent`: a rounded track plus a
 * rounded fill whose width is `innerW * value`. Theme rules can override
 * both through the `::track` and `::fill` pseudo-elements.
 */

#include "Common.hpp"
#include "Layout.hpp"

namespace ZenitUI::UI
{
    /** \addtogroup grp_widgets
     *  @{
     */

    /**
     * \class ProgressBar
     * \brief A value-in-`[0, 1]` progress indicator.
     *
     * Style tag: `"ProgressBar"`. Default intrinsic size: `120 x max(16, 0.8*fontSize)`.
     * Not interactive. Parts: `::track` (background), `::fill` (foreground).
     */
    class ProgressBar : public TLayout<ProgressBar>
    {
    public:
        /** \brief Construct with an initial value, clamped to `[0, 1]`. */
        explicit ProgressBar(float v = 0.0f);

        /** \brief Set the value, clamped to `[0, 1]`. */
        void setValue(float v);

        /** \brief Current value in `[0, 1]`. */
        float getValue() const { return value; }

        static constexpr const char *PART_TRACK = "track";
        static constexpr const char *PART_FILL = "fill";

    protected:
        Vec2 computeIntrinsicSize(float availW, float availH) override;
        void renderContent(float op, const ComputedStyle &style) override;

    private:
        float value;
    };
    /** @} */
} // namespace ZenitUI::UI