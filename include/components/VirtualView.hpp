#pragma once

/**
 * \file VirtualView.hpp
 * \brief A virtualized scrolling list with lazy materialization.
 *
 * `VirtualView` renders only the items currently in (or near) the viewport,
 * so it can present lists with tens of thousands of items at 60 fps. It is a
 * `ScrollView` subclass (`Vertical` flow), so it inherits scrolling, clipping
 * and scrollbar rendering from the base.
 *
 * Three data structures drive the virtualization:
 *
 *  - **Cumulative heights** (`cumulativeHeights`): prefix-sum of item
 *    heights, so that "which item is at y?" is an `upper_bound` lookup.
 *    Length is `itemCount + 1`; the last entry is the total content height.
 *    Invalidated by `setItemCount`, `setUniformHeight`, and by width changes.
 *  - **Materialized** (`materialized`): the actual child `Layout` nodes, one
 *    per visible (plus a small overscan) item. Each entry stores both the
 *    node and its index, so insertion / removal is O(visible), not O(n).
 *  - **Uniform height** (`uniformHeight`): optional optimization. When set
 *    to a positive value, `rebuildCumulative` skips measuring — the full
 *    prefix sum is `i * uniformHeight`. This makes 100k-item lists O(1) per
 *    frame for height computation, at the cost of not supporting
 *    variable-height items.
 *
 * The public API (`getFirstVisibleItem`, `getLastVisibleItem`,
 * `scrollToItem`, `setItemCount`, `setUniformHeight`) uses the cumulative
 * heights, which must have been built at least once. Before the first
 * `measure`, they are empty and those methods return `-1` / no-op.
 */

#include "Common.hpp"
#include "Layout.hpp"
#include "ScrollView.hpp"

#include <functional>

namespace ZenitUI::UI
{
    /** \addtogroup grp_widgets
     *  @{
     */

    /**
     * \class VirtualView
     * \brief A virtualized list.
     *
     * Style tag: `"VirtualView"`. Extends `ScrollView` (`Vertical`). Item
     * nodes are added as absolutely-positioned children of the view; the view
     * itself does not lay them out — their `top` and `height` come from
     * `cumulativeHeights` at materialization time.
     */
    class VirtualView : public TLayout<VirtualView, ScrollView>
    {
    public:
        /** \brief Signature for an item factory: index → node. */
        using ItemFactory = std::function<std::shared_ptr<Layout>(int index)>;

        /**
         * \brief Construct with a factory and an item count.
         * \param factory   Called on demand for each item that enters the
         *                  overscan window. Should be cheap; if it is expensive,
         *                  cache externally.
         * \param itemCount Total number of items. Negative is clamped to `0`.
         */
        VirtualView(ItemFactory factory, int itemCount);

        /**
         * \brief Construct with an indexed factory.
         * \note This overload exists to satisfy `TLayout::create`'s
         *       forwarding: it is not intended to be called directly. Use
         *       `create(factory, count)` instead.
         */
        static std::shared_ptr<VirtualView> create(ItemFactory factory, int count);

        /**
         * \brief Construct with an index-agnostic factory.
         *
         * All items share the same factory (no index dispatch). Useful for
         * placeholder skeletons or uniform rows.
         */
        static std::shared_ptr<VirtualView> create(
            std::function<std::shared_ptr<Layout>()> factory,
            int count);

        /** \brief Replace the item factory (useful when instantiating `VirtualView` from ZMarkup). */
        void setItemFactory(ItemFactory factory)
        {
            itemFactory = std::move(factory);
            removeAllChildren();
            cumulativeHeights.clear();
            lastMeasuredWidth = -1.0f;
        }

        /** \brief Number of items in the list. */
        int getItemCount() const noexcept { return itemCount; }

        /**
         * \brief Replace the item count.
         *
         * Invalidates the cumulative heights; they are rebuilt on the next
         * `measure`. If the count is unchanged, no-op.
         */
        void setItemCount(int count);

        /**
         * \brief Return the uniform height, or `0` if variable heights are
         *        being measured.
         */
        float getUniformHeight() const noexcept { return uniformHeight; }

        /**
         * \brief Set a uniform height for all items.
         *
         * When positive, disables measurement — this makes huge lists cheap
         * (O(1) height computation), at the cost of assuming all items have
         * the same height. `0` restores measurement mode.
         */
        void setUniformHeight(float px);

        /**
         * \brief First item whose range overlaps `[scrollY, scrollY+height)`.
         * \return `-1` if there are no items or the heights are not built.
         */
        int getFirstVisibleItem() const;

        /** \brief Last visible item, inclusive. `-1` if none. */
        int getLastVisibleItem() const;

        /**
         * \brief Scroll so that the given item is the first visible.
         *
         * Does not account for the item's height: item \p index is placed at
         * the top of the viewport. `-1` and out-of-range indices are clamped
         * to the nearest valid value.
         */
        void scrollToItem(int index);

        /** \brief Clear the materialized children *and* the materialization
         *         bookkeeping. Called automatically by `Layout::removeAllChildren`. */
        void removeAllChildren() override;

        Vec2 measure(float parent_w, float parent_h) override;

        /**
         * \brief Fired each time an item node is materialized.
         *
         * Useful for wiring per-item callbacks that need to see the node
         * identity. Fired again on re-materialization when scrolling back to
         * an item that was previously unmaterialized.
         */
        std::function<void(Layout *, int)> onItemCreated;

    protected:
        void onBuild() override;
        void arrange(Rect space) override;
        Vec2 computeIntrinsicSize(float availW, float availH) override;

    private:
        ItemFactory itemFactory;
        int itemCount{0};
        float uniformHeight{0.0f};
        float lastParentW_{0.0f};
        float lastParentH_{0.0f};

        std::vector<float> cumulativeHeights; // size = itemCount + 1
        float lastMeasuredWidth{-1.0f};

        /** \brief One materialized item: the node and its index. */
        struct Entry
        {
            std::shared_ptr<Layout> node;
            int index{-1};
            float naturalWidth{0.0f};
            float appliedWidth{-1.0f};
        };
        std::vector<Entry> materialized;

        void rebuildCumulative(float availW);
        int itemAtY(float y) const;
        bool updateMaterialization();
        bool hasMaterialized(int index) const;
        bool addMaterialized(int index);
    };
    /** @} */
} // namespace ZenitUI::UI