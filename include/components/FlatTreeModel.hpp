#pragma once

/**
 * \file FlatTreeModel.hpp
 * \brief Header-only tree-to-flat-list projection for virtualized trees (e.g. with `VirtualList`).
 *
 * Projects an arbitrary C++ tree into a flat `std::vector<FlatTreeRow>` of
 * currently reachable (expanded) rows without copying user data or creating
 * UI nodes for collapsed/off-screen subtrees.
 */

#include "Common.hpp"

#include <functional>
#include <optional>
#include <type_traits>
#include <unordered_set>
#include <utility>
#include <vector>

namespace ZenitUI::UI
{
    /** \addtogroup grp_widgets
     *  @{
     */

    namespace detail
    {
        template <typename NodeT, typename ElemT>
        const NodeT *unwrapNodePtr(const ElemT &elem) noexcept
        {
            using Decayed = std::decay_t<ElemT>;
            if constexpr (std::is_same_v<Decayed, NodeT>)
                return &elem;
            else if constexpr (std::is_pointer_v<Decayed>)
                return elem;
            else
                return elem.get();
        }
    } // namespace detail

    /** \brief One visible row produced by `FlatTreeModel`. */
    template <typename NodeT, typename KeyT>
    struct FlatTreeRow
    {
        KeyT key{};
        const NodeT *node{nullptr}; ///< Non-owning pointer to the user's C++ tree node.
        int depth{0};               ///< Nesting level (`0` for roots).
        int parentRowIndex{-1};     ///< Index of the parent row in `rows()`, or `-1` for roots.
        bool hasChildren{false};    ///< `true` if the node has at least one child.
        bool expanded{false};       ///< `true` if the branch is currently expanded.
    };

    /**
     * \class FlatTreeModel
     * \tparam NodeT User-defined tree node type (never copied).
     * \tparam KeyT  Hashable, equality-comparable stable node identifier.
     *
     * \brief Maintains expanded state, selection, keyboard navigation, and a flat
     *        projection of visible rows ready to drive `VirtualList`.
     */
    template <typename NodeT, typename KeyT>
    class FlatTreeModel
    {
    public:
        using Row = FlatTreeRow<NodeT, KeyT>;
        using KeyFn = std::function<KeyT(const NodeT &)>;
        using ChildVisitor = std::function<bool(const NodeT &)>;
        using ChildrenInvoker = std::function<void(const NodeT &, const ChildVisitor &)>;

        /**
         * \brief Construct a model from a key extractor and a children range accessor.
         * \param keyFn      `KeyT(const NodeT &)` returning a stable unique key per node.
         * \param childrenFn Returns any iterable range of `NodeT`, `NodeT *`, `unique_ptr<NodeT>`,
         *                   or `shared_ptr<NodeT>`.
         */
        template <typename KeyFnT, typename ChildrenFnT>
        FlatTreeModel(KeyFnT &&keyFn, ChildrenFnT &&childrenFn)
            : keyFn_(std::forward<KeyFnT>(keyFn)),
              visitChildren_([fn = std::forward<ChildrenFnT>(childrenFn)](
                                 const NodeT &node,
                                 const ChildVisitor &visitor)
                             {
                                 for (const auto &ch : fn(node))
                                 {
                                     if (const NodeT *ptr = detail::unwrapNodePtr<NodeT>(ch))
                                     {
                                         if (!visitor(*ptr))
                                             break;
                                     }
                                 }
                             })
        {
        }

        /**
         * \brief Set root nodes from any iterable range of `NodeT` or pointers to `NodeT`.
         *
         * Preserves existing expanded/selected keys across data refreshes.
         */
        template <typename Range>
        void setRoots(const Range &roots, bool notify = true)
        {
            roots_.clear();
            for (const auto &r : roots)
            {
                if (const NodeT *ptr = detail::unwrapNodePtr<NodeT>(r))
                    roots_.push_back(ptr);
            }
            rebuild(notify);
        }

        /** \brief Re-project the flat row list from the current roots and expanded set. */
        void rebuild(bool notify = true)
        {
            rows_.clear();
            for (const NodeT *root : roots_)
            {
                if (root)
                    appendSubtree(*root, 0, -1);
            }
            if (notify && onChanged)
                onChanged();
        }

        size_t count() const noexcept { return rows_.size(); }
        bool empty() const noexcept { return rows_.empty(); }
        const Row &at(size_t index) const { return rows_.at(index); }
        const std::vector<Row> &rows() const noexcept { return rows_; }

        /** \brief Index of \p key in the current flat projection, or `-1` if hidden/absent. */
        int findRowByKey(const KeyT &key) const
        {
            for (size_t i = 0; i < rows_.size(); ++i)
                if (rows_[i].key == key)
                    return static_cast<int>(i);
            return -1;
        }

        bool isExpanded(const KeyT &key) const { return expanded_.count(key) > 0; }

        /** \brief Expand or collapse \p key. Returns `true` if the state changed. */
        bool setExpanded(const KeyT &key, bool expanded, bool notify = true)
        {
            const bool changed = expanded ? expanded_.insert(key).second : (expanded_.erase(key) > 0);
            if (!changed)
                return false;
            rebuild(notify);
            if (notify && onItemToggled)
                onItemToggled(key, expanded);
            return true;
        }

        /** \brief Toggle the expanded state of \p key. */
        bool toggle(const KeyT &key, bool notify = true)
        {
            return setExpanded(key, !isExpanded(key), notify);
        }

        /** \brief Expand every branch reachable from the current roots. */
        void expandAll(bool notify = true)
        {
            for (const NodeT *root : roots_)
            {
                if (root)
                    expandAllRecursive(*root);
            }
            rebuild(notify);
        }

        /** \brief Collapse every branch. */
        void collapseAll(bool notify = true)
        {
            if (expanded_.empty())
                return;
            expanded_.clear();
            rebuild(notify);
        }

        void select(const KeyT &key, bool notify = true)
        {
            if (selected_.has_value() && *selected_ == key)
                return;
            selected_ = key;
            if (notify && onSelectionChanged)
                onSelectionChanged(selected_);
        }

        void clearSelection(bool notify = true)
        {
            if (!selected_.has_value())
                return;
            selected_.reset();
            if (notify && onSelectionChanged)
                onSelectionChanged(selected_);
        }

        bool isSelected(const KeyT &key) const
        {
            return selected_.has_value() && *selected_ == key;
        }

        const std::optional<KeyT> &selectedKey() const noexcept { return selected_; }

        /** \brief Flat index of the selected row, or `-1` if nothing is selected or it is collapsed. */
        int selectedRowIndex() const
        {
            return selected_.has_value() ? findRowByKey(*selected_) : -1;
        }

        /**
         * \brief Handle standard tree navigation keys (`Up`, `Down`, `Left`, `Right`, `Home`, `End`, `Enter`).
         * \return `true` if the key was consumed.
         */
        bool handleKey(int key)
        {
            if (rows_.empty())
                return false;

            const int curIdx = selectedRowIndex();
            const int n = static_cast<int>(rows_.size());

            switch (key)
            {
            case Key::Down:
                if (curIdx < 0)
                    select(rows_.front().key, true);
                else if (curIdx + 1 < n)
                    select(rows_[static_cast<size_t>(curIdx + 1)].key, true);
                return true;

            case Key::Up:
                if (curIdx < 0)
                    select(rows_.back().key, true);
                else if (curIdx > 0)
                    select(rows_[static_cast<size_t>(curIdx - 1)].key, true);
                return true;

            case Key::Home:
                select(rows_.front().key, true);
                return true;

            case Key::End:
                select(rows_.back().key, true);
                return true;

            case Key::Right:
                if (curIdx >= 0)
                {
                    const Row cur = rows_[static_cast<size_t>(curIdx)];
                    if (cur.hasChildren)
                    {
                        if (!cur.expanded)
                            setExpanded(cur.key, true, true);
                        else if (curIdx + 1 < n && rows_[static_cast<size_t>(curIdx + 1)].parentRowIndex == curIdx)
                            select(rows_[static_cast<size_t>(curIdx + 1)].key, true);
                    }
                }
                return true;

            case Key::Left:
                if (curIdx >= 0)
                {
                    const Row cur = rows_[static_cast<size_t>(curIdx)];
                    if (cur.hasChildren && cur.expanded)
                        setExpanded(cur.key, false, true);
                    else if (cur.parentRowIndex >= 0)
                        select(rows_[static_cast<size_t>(cur.parentRowIndex)].key, true);
                }
                return true;

            case Key::Enter:
                if (curIdx >= 0 && onItemActivated)
                    onItemActivated(rows_[static_cast<size_t>(curIdx)]);
                return true;

            default:
                return false;
            }
        }

        std::function<void()> onChanged;
        std::function<void(const std::optional<KeyT> &)> onSelectionChanged;
        std::function<void(const Row &)> onItemActivated;
        std::function<void(const KeyT &, bool)> onItemToggled;

    private:
        bool nodeHasChildren(const NodeT &node) const
        {
            bool found = false;
            visitChildren_(node, [&](const NodeT &) -> bool
                           {
                               found = true;
                               return false; // O(1) stop after first child
                           });
            return found;
        }

        void appendSubtree(const NodeT &node, int depth, int parentRowIndex)
        {
            KeyT key = keyFn_(node);
            const bool hasKids = nodeHasChildren(node);
            const bool exp = hasKids && isExpanded(key);

            const int myIndex = static_cast<int>(rows_.size());
            rows_.push_back(Row{std::move(key), &node, depth, parentRowIndex, hasKids, exp});

            if (exp)
            {
                visitChildren_(node, [&](const NodeT &child) -> bool
                               {
                                   appendSubtree(child, depth + 1, myIndex);
                                   return true;
                               });
            }
        }

        void expandAllRecursive(const NodeT &node)
        {
            bool hasKids = false;
            visitChildren_(node, [&](const NodeT &child) -> bool
                           {
                               hasKids = true;
                               expandAllRecursive(child);
                               return true;
                           });
            if (hasKids)
                expanded_.insert(keyFn_(node));
        }

        KeyFn keyFn_;
        ChildrenInvoker visitChildren_;
        std::vector<const NodeT *> roots_;
        std::vector<Row> rows_;
        std::unordered_set<KeyT> expanded_;
        std::optional<KeyT> selected_;
    };

    /** @} */
} // namespace ZenitUI::UI