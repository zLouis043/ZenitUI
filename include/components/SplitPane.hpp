#pragma once

/**
 * \file SplitPane.hpp
 * \brief Two-pane resizable split container with a draggable divider.
 */

#include "Common.hpp"
#include "Layout.hpp"

#include <functional>
#include <string_view>

namespace ZenitUI::UI
{
    /** \addtogroup grp_widgets
     *  @{
     */

    /** \brief Split axis of a `SplitPane`. */
    enum class SplitOrientation
    {
        Horizontal, ///< Panes arranged left and right (vertical divider).
        Vertical    ///< Panes arranged top and bottom (horizontal divider).
    };

    /**
     * \class SplitPane
     * \brief Container dividing its area between two resizable child panes.
     *
     * Style tag: `"SplitPane"`. Exposes the `::splitter` pseudo-element part
     * (`PART_SPLITTER`) for styling the divider bar (`background`, `color` for
     * the grip handle, `radius`).
     *
     * Supports mouse dragging with pointer capture, keyboard adjustment when
     * focused (`Left`/`Right` or `Up`/`Down`, hold `Shift` for fine steps),
     * and minimum pane sizes.
     */
    class SplitPane : public TLayout<SplitPane>
    {
    public:
        static constexpr const char *PART_SPLITTER = "splitter";

        /** \brief Result of splitting a 1D axis into first pane, divider, and second pane. */
        struct AxisLayout
        {
            float firstSize{0.0f};
            float splitterSize{0.0f};
            float secondSize{0.0f};
        };

        /**
         * \brief Construct a split container.
         * \param orientation  `Horizontal` (left/right) or `Vertical` (top/bottom).
         * \param initialRatio Initial share of the first pane in `[0, 1]`.
         */
        explicit SplitPane(SplitOrientation orientation = SplitOrientation::Horizontal,
                           float initialRatio = 0.5f);

        /** \brief Replace all children with \p first and \p second. */
        void setPanes(std::shared_ptr<Layout> first, std::shared_ptr<Layout> second);

        /** \brief First visible normal-flow pane, or `nullptr`. */
        std::shared_ptr<Layout> firstPane() const;

        /** \brief Second visible normal-flow pane, or `nullptr`. */
        std::shared_ptr<Layout> secondPane() const;

        void setOrientation(SplitOrientation o);
        SplitOrientation getOrientation() const noexcept { return orientation_; }

        /** \brief Set the split ratio in `[0, 1]`; fires `onRatioChanged` if \p notify is true. */
        void setRatio(float r, bool notify = false);
        float getRatio() const noexcept { return ratio_; }

        /** \brief Set divider thickness in pixels (clamped to `>= 1`). */
        void setSplitterSize(float px);
        float getSplitterSize() const noexcept { return splitterSize_; }

        /** \brief Set the same minimum size in pixels for both panes. */
        void setMinPaneSize(float px);

        /** \brief Set independent minimum sizes in pixels for the first and second pane. */
        void setMinPaneSizes(float firstPx, float secondPx);

        float getMinFirstSize() const noexcept { return minFirst_; }
        float getMinSecondSize() const noexcept { return minSecond_; }

        /** \brief Screen-space rect of the divider bar (zero when fewer than 2 visible panes). */
        Rect getSplitterRect() const noexcept { return splitterRect_; }

        /** \brief `true` while the user is actively dragging the divider. */
        bool isDragging() const noexcept { return dragging_; }

        /** \brief Parse `"horizontal"` or `"vertical"`. */
        static bool parseOrientation(std::string_view s, SplitOrientation &out) noexcept;

        /**
         * \brief Pure 1D split computation respecting divider thickness and min pane sizes.
         *
         * If `totalAxis` is smaller than `minFirst + minSecond + splitterSize`,
         * minimum constraints are scaled proportionally so sizes never go negative.
         */
        static AxisLayout computeAxisLayout(float totalAxis,
                                            float ratio,
                                            float splitterSize,
                                            float minFirst,
                                            float minSecond) noexcept;

        /** \brief Fired whenever the user drags, steps via keyboard, or calls `setRatio(r, true)`. */
        std::function<void(float)> onRatioChanged;

        void arrange(Rect space) override;

    protected:
        Vec2 computeIntrinsicSize(float availW, float availH) override;
        void onUpdate(float dt) override;
        void onEnabledChanged(bool nowEnabled) override;
        void renderContent(float op, const ComputedStyle &style) override;

    private:
        void collectPanes(std::shared_ptr<Layout> &outFirst,
                          std::shared_ptr<Layout> &outSecond) const;
        void updateSplitterCursor(bool active);

        SplitOrientation orientation_{SplitOrientation::Horizontal};
        float ratio_{0.5f};
        float splitterSize_{6.0f};
        float minFirst_{40.0f};
        float minSecond_{40.0f};

        Rect innerRect_{0, 0, 0, 0};
        Rect splitterRect_{0, 0, 0, 0};
        float usableAxis_{0.0f};

        bool dragging_{false};
        bool splitterHovered_{false};
        float dragGrabOffset_{0.0f};
    };

    /** @} */
} // namespace ZenitUI::UI