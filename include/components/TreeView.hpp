#pragma once

/**
 * \file TreeView.hpp
 * \brief Scrollable hierarchical tree view (`TreeView`) and nested item (`TreeItem`).
 */

#include "Common.hpp"
#include "Layout.hpp"
#include "ScrollView.hpp"
#include "Button.hpp"
#include "Text.hpp"

#include <functional>
#include <string>
#include <string_view>
#include <vector>

namespace ZenitUI::UI
{
    /** \addtogroup grp_widgets
     *  @{
     */

    class TreeView;

    /**
     * \class TreeItem
     * \brief Single hierarchical item inside a `TreeView` or another `TreeItem`.
     *
     * Style tag: `"TreeItem"`. Child sub-nodes:
     *  - `TreeRow` (`.tree-row`, `:checked` when selected): full-width clickable row.
     *  - `Button` (`.tree-toggle`): expand/collapse indicator (`>` / `v`).
     *  - `Text` (`.tree-label`): item label.
     *  - `TreeChildren` (`.tree-children`): vertical container holding nested `TreeItem`s.
     */
    class TreeItem : public TLayout<TreeItem>
    {
    public:
        explicit TreeItem(std::string label = "",
                          std::string value = "",
                          bool expanded = false);

        const std::string &getLabel() const noexcept { return labelText_; }
        void setLabel(std::string label);

        const std::string &getValue() const noexcept { return value_; }
        void setValue(std::string value) { value_ = std::move(value); }

        bool isExpanded() const noexcept { return expanded_; }
        void setExpanded(bool expanded, bool notify = false);
        void toggleExpanded(bool notify = false) { setExpanded(!expanded_, notify); }

        bool isSelected() const noexcept { return selected_; }

        /** \brief Mark this item to become initially selected when attached to a `TreeView`. */
        void requestInitialSelection(bool s = true) noexcept { initialSelected_ = s; }

        /** \brief Create, attach, and return a nested `TreeItem`. */
        std::shared_ptr<TreeItem> addItem(std::string label,
                                          std::string value = "",
                                          bool expanded = false);

        /** \brief Attach an existing `TreeItem` as a child. */
        void addChildItem(std::shared_ptr<TreeItem> child);

        /** \brief Detach a direct child `TreeItem`. */
        bool removeChildItem(const TreeItem *child);

        /** \brief Remove all direct child `TreeItem`s. */
        void clearChildItems();

        /** \brief Direct child `TreeItem`s in order. */
        std::vector<std::shared_ptr<TreeItem>> childItems() const;

        /** \brief `true` if this item has at least one visible child `TreeItem`. */
        bool hasChildItems() const;

        /**
         * \brief Force this item to display as an expandable branch even with zero mounted children.
         *
         * Useful for lazy-loading children inside `TreeView::onItemToggled` (e.g. with `Each` or I/O).
         */
        void setForceExpandable(bool force);
        bool isForceExpandable() const noexcept { return forceExpandable_; }

        /** \brief `true` if this item has visible child items or `isForceExpandable()` is enabled. */
        bool isExpandable() const { return forceExpandable_ || hasChildItems(); }

        /** \brief Parent `TreeItem`, or `nullptr` if this is a root item. */
        std::shared_ptr<TreeItem> parentItem() const { return parentItem_.lock(); }

        /** \brief Nesting depth (`0` for root items). */
        int depth() const noexcept { return depth_; }

        std::shared_ptr<Layout> row() const { return row_; }
        std::shared_ptr<Button> toggleButton() const { return toggleBtn_; }
        std::shared_ptr<Text> labelNode() const { return labelNode_; }
        std::shared_ptr<Layout> childrenHost() const { return childrenHost_; }

        Layout *contentTarget() override { return childrenHost_ ? childrenHost_.get() : this; }

    protected:
        void onBuild() override;

    private:
        friend class TreeView;

        void syncVisuals(TreeView *owner,
                         const std::shared_ptr<TreeItem> &parentItem,
                         int depth,
                         float indentPx,
                         float basePadLeftPx,
                         bool isSelected);

        std::string labelText_;
        std::string value_;
        bool expanded_{false};
        bool selected_{false};
        bool initialSelected_{false};
        bool forceExpandable_{false};
        bool syncedExpandable_{false};
        int depth_{0};

        std::shared_ptr<Layout> row_;
        std::shared_ptr<Button> toggleBtn_;
        std::shared_ptr<Text> labelNode_;
        std::shared_ptr<Layout> childrenHost_;

        std::weak_ptr<TreeView> owner_;
        std::weak_ptr<TreeItem> parentItem_;

        // Sync cache to avoid redundant style invalidation on unchanged frames
        TreeView *boundOwner_{nullptr};
        int syncedDepth_{-1};
        float syncedIndent_{-1.0f};
        bool syncedHasChildren_{false};
        bool syncedExpanded_{false};
        bool syncedSelected_{false};
        bool syncedVisualsOnce_{false};
    };

    /**
     * \class TreeView
     * \brief Scrollable tree container with selection, expand/collapse, and keyboard navigation.
     *
     * Style tag: `"TreeView"`. Inherits scrolling and clipping from `ScrollView`.
     *
     * Keyboard navigation (when the `TreeView` or any `TreeRow` holds focus):
     *  - `Up` / `Down`: move selection across visible enabled items.
     *  - `Home` / `End`: jump to first / last visible enabled item.
     *  - `Right`: expand a collapsed branch, or move to its first enabled child.
     *  - `Left`: collapse an expanded branch, or move to its parent item.
     *  - `Enter`: activate the selected item (`onItemActivated`).
     */
    class TreeView : public TLayout<TreeView, ScrollView>
    {
    public:
        explicit TreeView(float indent = 18.0f);

        /** \brief Create, attach, and return a root-level `TreeItem`. */
        std::shared_ptr<TreeItem> addItem(std::string label,
                                          std::string value = "",
                                          bool expanded = false);

        /** \brief Attach an existing `TreeItem` at root level. */
        void addRootItem(std::shared_ptr<TreeItem> item);

        /** \brief Detach a root-level `TreeItem`. */
        bool removeRootItem(const TreeItem *item);

        /** \brief Remove every item and clear selection. */
        void clearItems();

        /** \brief Direct root-level `TreeItem`s in order. */
        std::vector<std::shared_ptr<TreeItem>> rootItems() const;

        /** \brief Currently visible `TreeItem`s in depth-first display order. */
        std::vector<std::shared_ptr<TreeItem>> visibleItems() const;

        void setIndent(float px);
        float getIndent() const noexcept { return indent_; }

        /** \brief Select \p item (or clear selection if null). */
        void selectItem(const std::shared_ptr<TreeItem> &item, bool notify = false);

        /** \brief Clear the current selection. */
        void clearSelection(bool notify = false) { selectItem(nullptr, notify); }

        /** \brief Currently selected item, or `nullptr` if none. */
        std::shared_ptr<TreeItem> getSelectedItem() const { return selected_.lock(); }

        /** \brief Expand every branch item in the tree. */
        void expandAll();

        /** \brief Collapse every branch item in the tree. */
        void collapseAll();

        /** \brief Depth-first search for the first item whose `getValue() == value`. */
        std::shared_ptr<TreeItem> findItemByValue(std::string_view value) const;

        /** \brief Toggle branch expansion on row double-click (default: `true`). */
        bool toggleOnDoubleClick{true};

        /** \brief Fired when the selected item changes (argument may be `nullptr` on clear). */
        std::function<void(std::shared_ptr<TreeItem>)> onSelectionChanged;

        /** \brief Fired on `Enter` or double-click on an item. */
        std::function<void(std::shared_ptr<TreeItem>)> onItemActivated;

        /** \brief Fired when a branch item is expanded or collapsed. */
        std::function<void(std::shared_ptr<TreeItem>, bool)> onItemToggled;

        Vec2 measure(float parent_w, float parent_h) override;

    protected:
        void onUpdate(float dt) override;

    private:
        friend class TreeItem;

        void syncTree();
        void syncSubtree(const std::shared_ptr<TreeItem> &item,
                         const std::shared_ptr<TreeItem> &parentItem,
                         int depth,
                         bool ancestorExpanded,
                         std::vector<std::shared_ptr<TreeItem>> &outVisible);
        void handleRowClick(const std::shared_ptr<TreeItem> &item);
        void handleToggleClick(const std::shared_ptr<TreeItem> &item);
        void notifyToggled(const std::shared_ptr<TreeItem> &item, bool expanded);
        void setExpandedRecursive(const std::shared_ptr<TreeItem> &item, bool expanded);
        static std::shared_ptr<TreeItem> findByValueRecursive(const std::shared_ptr<TreeItem> &item,
                                                              std::string_view value);

        float indent_{18.0f};
        float basePadLeft_{8.0f};
        std::weak_ptr<TreeItem> selected_;
        std::weak_ptr<TreeItem> lastClicked_;
        double lastClickTime_{-10.0};
    };

    /** @} */
} // namespace ZenitUI::UI