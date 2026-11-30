#pragma once

/**
 * \file VirtualList.hpp
 * \brief A fixed-height virtualized scrolling list with prefab node recycling.
 *
 * `VirtualList` extends `ScrollView` (`Vertical`) and materializes only the
 * rows intersecting the viewport plus a configurable overscan buffer (default:
 * 2 rows on each side). When rows scroll out of view, their `Layout` instances
 * are recycled in FIFO order and re-bound to incoming indices via `onBindRow`
 * (or `onBindRowNode`), bounding total node allocations to
 * `ceil(viewportHeight / rowHeight) + 2 * bufferRows`.
 */

#include "Common.hpp"
#include "Layout.hpp"
#include "ScrollView.hpp"

#include <deque>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace ZenitUI::ZMarkup
{
    struct BuildContext;
    class Registry;
    class UINode;
}

namespace ZenitUI::UI
{
    /** \addtogroup grp_widgets
     *  @{
     */

    /**
     * \class VirtualList
     * \brief A fixed-height virtualized list that recycles ZMarkup prefab rows.
     *
     * Style tag: `"VirtualList"`. ZMarkup tag:
     * `VirtualList prefab="RowPrefab" items="10000" row-height="24"`.
     */
    class VirtualList : public TLayout<VirtualList, ScrollView>
    {
    public:
        VirtualList(std::string prefabName, int itemCount, float rowHeight = 32.0f);
        ~VirtualList() override;

        /**
         * \brief Create a `VirtualList` backed by a registered ZMarkup prefab.
         * \param prefabName Name of the prefab registered in the active `UIContext` or global `ZMarkup::Registry`.
         * \param itemCount  Total number of items in the model (clamped to `>= 0`).
         * \param rowHeight  Fixed row height in logical pixels (clamped to `>= 1.0f`).
         */
        static std::shared_ptr<VirtualList> create(
            std::string prefabName,
            int itemCount,
            float rowHeight = 32.0f);

        /** \brief Set total item count (clamped to `>= 0`). */
        void setItemCount(int count);
        /** \brief Current item count. */
        int getItemCount() const noexcept { return itemCount_; }

        /** \brief Set fixed row height in pixels (clamped to `>= 1.0f`). */
        void setRowHeight(float px);
        /** \brief Current fixed row height in pixels. */
        float getRowHeight() const noexcept { return rowHeight_; }

        /** \brief Replace the prefab tag name, clearing any pooled/active rows. */
        void setPrefab(std::string prefabName);
        /** \brief Current prefab tag name. */
        const std::string &getPrefab() const noexcept { return prefabName_; }

        /** \brief Set number of overscan rows buffered above and below the viewport (default: 2). */
        void setBufferRows(int rows);
        /** \brief Current overscan buffer size in rows. */
        int getBufferRows() const noexcept { return bufferRows_; }

        /**
         * \brief Optionally pin an explicit `ZMarkup::Registry` for prefab instantiation.
         *
         * When `nullptr` (default), `VirtualList` checks `context()->markupRegistryPtr()`
         * first and falls back to `ZMarkup::getGlobalRegistry()`.
         */
        void setRegistry(const ZMarkup::Registry *reg) noexcept { explicitRegistry_ = reg; }

        /** \brief Force re-binding of all currently active rows on the next arrange pass. */
        void refresh();

        /** \brief Scroll so that \p index sits at the top of the viewport (clamped to valid range). */
        void scrollToRow(int index);

        /** \brief First visible row index, or `-1` if empty or not yet arranged. */
        int getFirstVisibleRow() const;

        /** \brief Last visible row index (inclusive), or `-1` if empty or not yet arranged. */
        int getLastVisibleRow() const;

        /** \brief Number of currently active (mounted) row nodes. */
        size_t activeRowCount() const noexcept { return active_.size(); }

        /** \brief Number of parked row nodes waiting in the FIFO recycle pool. */
        size_t pooledRowCount() const noexcept { return freePool_.size(); }

        /** \brief Clear active rows, the recycle pool, and base children. */
        void removeAllChildren() override;

        /**
         * \brief Called whenever a row is (re)bound to \p index.
         *
         * Runs before the row is measured and arranged. Mutate text, classes,
         * or callbacks here; do not add or remove structural children on \p row.
         */
        std::function<void(int index, Layout *row)> onBindRow;

        /**
         * \brief Called once per pooled row immediately after prefab instantiation.
         */
        std::function<void(Layout *row)> onRowCreated;

        /**
         * \brief Optional `ZMarkup::UINode` counterpart to `onBindRow` for `@ref`-based helpers.
         */
        std::function<void(int index, ZMarkup::UINode &row)> onBindRowNode;

        /**
         * \brief Optional `ZMarkup::UINode` counterpart to `onRowCreated`.
         */
        std::function<void(ZMarkup::UINode &row)> onRowNodeCreated;

    protected:
        void onBuild() override;
        void arrange(Rect space) override;
        Vec2 computeIntrinsicSize(float availW, float availH) override;

    private:
        struct RowSlot
        {
            std::shared_ptr<Layout> node;
            std::shared_ptr<ZMarkup::BuildContext> buildCtx;
            int index{-1};
        };

        const ZMarkup::Registry *resolveRegistry() const;
        bool updatePool();
        void bindSlot(RowSlot &slot, int index);
        void clearAllSlots();

        std::string prefabName_;
        int itemCount_{0};
        float rowHeight_{32.0f};
        int bufferRows_{2};
        bool needsRebindAll_{false};
        const ZMarkup::Registry *explicitRegistry_{nullptr};

        std::vector<RowSlot> active_;
        std::deque<RowSlot> freePool_;
    };
    /** @} */
} // namespace ZenitUI::UI