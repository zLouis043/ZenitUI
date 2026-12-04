#include "components/TreeView.hpp"

#include <algorithm>
#include <cmath>

namespace ZenitUI::UI
{
    namespace
    {
        std::vector<std::shared_ptr<TreeItem>> collectChildTreeItems(const Layout &host)
        {
            std::vector<std::shared_ptr<TreeItem>> out;
            out.reserve(host.children.size());
            for (const auto &c : host.children)
            {
                if (auto item = std::dynamic_pointer_cast<TreeItem>(c))
                    out.push_back(std::move(item));
            }
            return out;
        }
    } // namespace

    // ---- TreeItem ----

    TreeItem::TreeItem(std::string label, std::string value, bool expanded)
        : TLayout<TreeItem>(LayoutType::Vertical),
          labelText_(std::move(label)),
          value_(std::move(value)),
          expanded_(expanded)
    {
        setInteractive(false);
        setStyleTag("TreeItem");
        getInlineDefaults().alignH = Align::Stretch;
    }

    void TreeItem::onBuild()
    {
        row_ = std::make_shared<Layout>(LayoutType::Horizontal);
        row_->setInteractive(true);
        row_->setFocusable(true);
        row_->setStyleTag("TreeRow");
        row_->addClass("tree-row");
        {
            auto &defs = row_->getInlineDefaults();
            defs.alignItems = Align::Center;
            defs.alignH = Align::Stretch;
            defs.gap = Px(6.0f);
            defs.padding = Spacing(Px(4.0f), Px(8.0f), Px(4.0f), Px(8.0f));
            defs.radius = Px(4.0f);
            defs.cursor = CursorShape::Pointer;
        }

        toggleBtn_ = Button::create(nullptr);
        toggleBtn_->addClass("tree-toggle");
        toggleBtn_->setFocusable(false);
        toggleBtn_->setKeyboardActivates(false);
        {
            auto &tdefs = toggleBtn_->getInlineDefaults();
            tdefs.width = Px(18.0f);
            tdefs.height = Px(18.0f);
            tdefs.shrink = 0.0f;
            tdefs.padding = Spacing(Px(0.0f));
            tdefs.justify = Justify::Center;
            tdefs.alignItems = Align::Center;
            tdefs.background = Colors::Blank;
            tdefs.radius = Px(3.0f);
        }
        toggleBtn_->setText("");

        labelNode_ = Text::create(labelText_);
        labelNode_->addClass("tree-label");
        labelNode_->setInteractive(false);
        labelNode_->getInlineDefaults().grow = 1.0f;

        row_->addChild(toggleBtn_);
        row_->addChild(labelNode_);

        childrenHost_ = std::make_shared<Layout>(LayoutType::Vertical);
        childrenHost_->setInteractive(false);
        childrenHost_->setStyleTag("TreeChildren");
        childrenHost_->addClass("tree-children");
        childrenHost_->getInlineDefaults().alignH = Align::Stretch;
        childrenHost_->setVisible(false);

        addChild(row_);
        addChild(childrenHost_);
    }

    void TreeItem::setLabel(std::string label)
    {
        if (labelText_ == label)
            return;
        labelText_ = std::move(label);
        if (labelNode_)
            labelNode_->setText(labelText_);
    }

    std::shared_ptr<TreeItem> TreeItem::addItem(std::string label, std::string value, bool expanded)
    {
        auto child = TreeItem::create(std::move(label), std::move(value), expanded);
        addChildItem(child);
        return child;
    }

    void TreeItem::addChildItem(std::shared_ptr<TreeItem> child)
    {
        if (!child || !childrenHost_)
            return;
        childrenHost_->addChild(std::move(child));
        if (auto owner = owner_.lock())
            owner->syncTree();
        markLayoutDirtyUpward();
    }

    bool TreeItem::removeChildItem(const TreeItem *child)
    {
        if (!child || !childrenHost_)
            return false;
        const bool removed = childrenHost_->removeChild(child);
        if (removed)
        {
            if (auto owner = owner_.lock())
                owner->syncTree();
            markLayoutDirtyUpward();
        }
        return removed;
    }

    void TreeItem::clearChildItems()
    {
        if (!childrenHost_)
            return;
        childrenHost_->removeAllChildren();
        if (auto owner = owner_.lock())
            owner->syncTree();
        markLayoutDirtyUpward();
    }

    std::vector<std::shared_ptr<TreeItem>> TreeItem::childItems() const
    {
        if (!childrenHost_)
            return {};
        return collectChildTreeItems(*childrenHost_);
    }

    bool TreeItem::hasChildItems() const
    {
        if (!childrenHost_)
            return false;
        for (const auto &c : childrenHost_->children)
        {
            if (c && c->isVisible() && std::dynamic_pointer_cast<TreeItem>(c))
                return true;
        }
        return false;
    }

    void TreeItem::setForceExpandable(bool force)
    {
        if (forceExpandable_ == force)
            return;
        forceExpandable_ = force;
        if (auto owner = owner_.lock())
            owner->syncTree();
        markLayoutDirtyUpward();
        invalidateLayerCache();
    }

    void TreeItem::setExpanded(bool expanded, bool notify)
    {
        if (expanded_ == expanded)
            return;
        expanded_ = expanded;

        const bool hasChildren = hasChildItems();
        const bool expandable = isExpandable();
        if (childrenHost_)
            childrenHost_->setVisible(expanded_ && hasChildren);
        if (toggleBtn_ && expandable)
            toggleBtn_->setText(expanded_ ? "v" : ">");
        syncedExpanded_ = expanded_;
        syncedHasChildren_ = hasChildren;
        syncedExpandable_ = expandable;

        markLayoutDirtyUpward();
        invalidateLayerCache();

        if (notify)
        {
            if (auto owner = owner_.lock())
                owner->notifyToggled(self(), expanded_);
        }
    }

    void TreeItem::syncVisuals(TreeView *owner,
                               const std::shared_ptr<TreeItem> &parentItem,
                               int depth,
                               float indentPx,
                               float basePadLeftPx,
                               bool isSelected)
    {
        depth_ = depth;
        parentItem_ = parentItem;
        selected_ = isSelected;

        if (owner && boundOwner_ != owner)
        {
            owner_ = owner->self();
            boundOwner_ = owner;
            std::weak_ptr<TreeView> weakOwner = owner_;
            std::weak_ptr<TreeItem> weakItem = self();

            if (row_)
            {
                row_->onClick = [weakOwner, weakItem]()
                {
                    auto tv = weakOwner.lock();
                    auto it = weakItem.lock();
                    if (tv && it)
                        tv->handleRowClick(it);
                };
            }
            if (toggleBtn_)
            {
                toggleBtn_->onClick = [weakOwner, weakItem]()
                {
                    auto tv = weakOwner.lock();
                    auto it = weakItem.lock();
                    if (tv && it)
                        tv->handleToggleClick(it);
                };
            }
        }

        const bool hasChildren = hasChildItems();
        const bool expandable = isExpandable();

        if (!syncedVisualsOnce_ || syncedDepth_ != depth || std::abs(syncedIndent_ - indentPx) > 1e-4f)
        {
            if (row_)
            {
                row_->getInlineDefaults().padding = Spacing(
                    Px(4.0f),
                    Px(8.0f),
                    Px(4.0f),
                    Px(basePadLeftPx + static_cast<float>(depth) * indentPx));
            }
            syncedDepth_ = depth;
            syncedIndent_ = indentPx;
        }

        if (!syncedVisualsOnce_ || syncedHasChildren_ != hasChildren ||
            syncedExpandable_ != expandable || syncedExpanded_ != expanded_)
        {
            if (toggleBtn_)
            {
                toggleBtn_->setInteractive(expandable);
                toggleBtn_->setText(expandable ? (expanded_ ? "v" : ">") : "");
            }
            if (childrenHost_)
                childrenHost_->setVisible(hasChildren && expanded_);

            syncedHasChildren_ = hasChildren;
            syncedExpandable_ = expandable;
            syncedExpanded_ = expanded_;
        }

        if (!syncedVisualsOnce_ || syncedSelected_ != isSelected)
        {
            if (row_)
            {
                row_->setChecked(isSelected);
                row_->getInlineDefaults().background =
                    isSelected ? Color{56, 86, 136, 255} : Colors::Blank;
            }
            syncedSelected_ = isSelected;
        }

        syncedVisualsOnce_ = true;
    }

    // ---- TreeView ----

    TreeView::TreeView(float indent)
        : TLayout<TreeView, ScrollView>(LayoutType::Vertical),
          indent_(std::max(0.0f, indent))
    {
        setFocusable(true);
        setStyleTag("TreeView");
        auto &defs = getInlineDefaults();
        defs.padding = Spacing(Px(4.0f));
        defs.gap = Px(2.0f);
    }

    std::shared_ptr<TreeItem> TreeView::addItem(std::string label, std::string value, bool expanded)
    {
        auto item = TreeItem::create(std::move(label), std::move(value), expanded);
        addRootItem(item);
        return item;
    }

    void TreeView::addRootItem(std::shared_ptr<TreeItem> item)
    {
        if (!item)
            return;
        addChild(std::move(item));
        syncTree();
        markLayoutDirtyUpward();
    }

    bool TreeView::removeRootItem(const TreeItem *item)
    {
        if (!item)
            return false;
        const bool removed = removeChild(item);
        if (removed)
        {
            syncTree();
            markLayoutDirtyUpward();
        }
        return removed;
    }

    void TreeView::clearItems()
    {
        const bool hadSelection = !selected_.expired();
        selected_.reset();
        lastClicked_.reset();
        removeAllChildren();
        markLayoutDirtyUpward();
        invalidateLayerCache();
        if (hadSelection && onSelectionChanged)
            onSelectionChanged(nullptr);
    }

    std::vector<std::shared_ptr<TreeItem>> TreeView::rootItems() const
    {
        return collectChildTreeItems(*this);
    }

    std::vector<std::shared_ptr<TreeItem>> TreeView::visibleItems() const
    {
        std::vector<std::shared_ptr<TreeItem>> out;
        std::function<void(const std::shared_ptr<TreeItem> &)> walk =
            [&](const std::shared_ptr<TreeItem> &item)
        {
            if (!item || !item->isVisible())
                return;
            out.push_back(item);
            if (item->isExpanded())
            {
                for (const auto &ch : item->childItems())
                    walk(ch);
            }
        };
        for (const auto &r : rootItems())
            walk(r);
        return out;
    }

    void TreeView::setIndent(float px)
    {
        const float clamped = std::max(0.0f, px);
        if (std::abs(clamped - indent_) <= 1e-4f)
            return;
        indent_ = clamped;
        syncTree();
        markLayoutDirtyUpward();
        invalidateLayerCache();
    }

    void TreeView::selectItem(const std::shared_ptr<TreeItem> &item, bool notify)
    {
        auto prev = selected_.lock();
        if (prev.get() == item.get())
            return;

        selected_ = item;
        syncTree();
        invalidateLayerCache();

        if (notify && onSelectionChanged)
            onSelectionChanged(item);
    }

    void TreeView::setExpandedRecursive(const std::shared_ptr<TreeItem> &item, bool expanded)
    {
        if (!item)
            return;
        if (item->hasChildItems())
            item->setExpanded(expanded, /*notify=*/false);
        for (const auto &ch : item->childItems())
            setExpandedRecursive(ch, expanded);
    }

    void TreeView::expandAll()
    {
        for (const auto &r : rootItems())
            setExpandedRecursive(r, true);
        syncTree();
    }

    void TreeView::collapseAll()
    {
        for (const auto &r : rootItems())
            setExpandedRecursive(r, false);
        syncTree();
    }

    std::shared_ptr<TreeItem> TreeView::findByValueRecursive(const std::shared_ptr<TreeItem> &item,
                                                             std::string_view value)
    {
        if (!item)
            return nullptr;
        if (item->getValue() == value)
            return item;
        for (const auto &ch : item->childItems())
        {
            if (auto found = findByValueRecursive(ch, value))
                return found;
        }
        return nullptr;
    }

    std::shared_ptr<TreeItem> TreeView::findItemByValue(std::string_view value) const
    {
        for (const auto &r : rootItems())
        {
            if (auto found = findByValueRecursive(r, value))
                return found;
        }
        return nullptr;
    }

    void TreeView::syncSubtree(const std::shared_ptr<TreeItem> &item,
                               const std::shared_ptr<TreeItem> &parentItem,
                               int depth,
                               bool ancestorExpanded,
                               std::vector<std::shared_ptr<TreeItem>> &outVisible)
    {
        if (!item)
            return;

        if (item->initialSelected_)
        {
            item->initialSelected_ = false;
            if (selected_.expired())
                selected_ = item;
        }

        const bool isSelected = (selected_.lock().get() == item.get());
        item->syncVisuals(this, parentItem, depth, indent_, basePadLeft_, isSelected);

        const bool itemVisible = ancestorExpanded && item->isVisible();
        if (itemVisible)
            outVisible.push_back(item);

        const bool childrenVisible = itemVisible && item->isExpanded();
        for (const auto &ch : item->childItems())
            syncSubtree(ch, item, depth + 1, childrenVisible, outVisible);
    }

    void TreeView::syncTree()
    {
        if (auto sel = selected_.lock())
        {
            if (!isAncestorOf(sel.get()))
                selected_.reset();
        }

        std::vector<std::shared_ptr<TreeItem>> vis;
        for (const auto &r : rootItems())
            syncSubtree(r, nullptr, 0, true, vis);
    }

    void TreeView::handleRowClick(const std::shared_ptr<TreeItem> &item)
    {
        if (!item || !item->getEnabled())
            return;

        selectItem(item, /*notify=*/true);

        if (auto *ctx = context())
        {
            const double now = ctx->platform ? ctx->platform->time() : ctx->time;
            const bool isDoubleClick =
                (lastClicked_.lock().get() == item.get()) && (now - lastClickTime_ < 0.4);
            lastClicked_ = item;
            lastClickTime_ = now;

            if (isDoubleClick)
            {
                if (toggleOnDoubleClick && item->isExpandable())
                    item->toggleExpanded(/*notify=*/true);
                if (onItemActivated)
                    onItemActivated(item);
            }
        }
    }

    void TreeView::handleToggleClick(const std::shared_ptr<TreeItem> &item)
    {
        if (!item || !item->getEnabled() || !item->isExpandable())
            return;
        item->toggleExpanded(/*notify=*/true);
    }

    void TreeView::notifyToggled(const std::shared_ptr<TreeItem> &item, bool expanded)
    {
        if (onItemToggled)
            onItemToggled(item, expanded);
    }

    Vec2 TreeView::measure(float parent_w, float parent_h)
    {
        syncTree();
        return ScrollView::measure(parent_w, parent_h);
    }

    void TreeView::onUpdate(float /*dt*/)
    {
        syncTree();

        auto *ctx = context();
        if (!ctx || ctx->inputEvents.keys.empty())
            return;

        auto vis = visibleItems();
        if (vis.empty())
            return;

        const bool treeFocused = ctx->hasFocus(this);
        std::shared_ptr<TreeItem> focusedItem;
        for (const auto &it : vis)
        {
            if (it->row() && ctx->hasFocus(it->row().get()))
            {
                focusedItem = it;
                break;
            }
        }

        if (!treeFocused && !focusedItem)
            return;

        const bool rowWasFocused = (focusedItem != nullptr);

        auto findIndex = [&](const std::shared_ptr<TreeItem> &target) -> int
        {
            if (!target)
                return -1;
            for (size_t i = 0; i < vis.size(); ++i)
                if (vis[i].get() == target.get())
                    return static_cast<int>(i);
            return -1;
        };

        auto moveFocusAndScroll = [&](const std::shared_ptr<TreeItem> &target)
        {
            if (!target)
                return;
            selectItem(target, /*notify=*/true);
            if (target->row())
            {
                target->row()->scrollIntoView(4.0f);
                if (rowWasFocused)
                    ctx->requestFocus(target->row());
            }
        };

        auto findEnabledInDir = [&](int from, int dir) -> std::shared_ptr<TreeItem>
        {
            const int n = static_cast<int>(vis.size());
            for (int i = from + dir; i >= 0 && i < n; i += dir)
            {
                if (vis[static_cast<size_t>(i)]->getEnabled())
                    return vis[static_cast<size_t>(i)];
            }
            return nullptr;
        };

        for (int k : ctx->inputEvents.keys)
        {
            auto cur = selected_.lock();
            if (!cur && focusedItem)
                cur = focusedItem;
            const int curIdx = findIndex(cur);

            if (k == Key::Down)
            {
                auto next = (curIdx < 0)
                                ? findEnabledInDir(-1, +1)
                                : findEnabledInDir(curIdx, +1);
                if (next)
                    moveFocusAndScroll(next);
            }
            else if (k == Key::Up)
            {
                auto prev = (curIdx < 0)
                                ? findEnabledInDir(static_cast<int>(vis.size()), -1)
                                : findEnabledInDir(curIdx, -1);
                if (prev)
                    moveFocusAndScroll(prev);
            }
            else if (k == Key::Home)
            {
                if (auto first = findEnabledInDir(-1, +1))
                    moveFocusAndScroll(first);
            }
            else if (k == Key::End)
            {
                if (auto last = findEnabledInDir(static_cast<int>(vis.size()), -1))
                    moveFocusAndScroll(last);
            }
            else if (k == Key::Right && cur && cur->getEnabled())
            {
                if (cur->isExpandable())
                {
                    if (!cur->isExpanded())
                    {
                        cur->setExpanded(true, /*notify=*/true);
                        vis = visibleItems();
                    }
                    else
                    {
                        for (const auto &ch : cur->childItems())
                        {
                            if (ch->isVisible() && ch->getEnabled())
                            {
                                moveFocusAndScroll(ch);
                                break;
                            }
                        }
                    }
                }
            }
            else if (k == Key::Left && cur && cur->getEnabled())
            {
                if (cur->isExpandable() && cur->isExpanded()) 
                {
                    cur->setExpanded(false, /*notify=*/true);
                    vis = visibleItems();
                }
                else if (auto parentNode = cur->parentItem(); parentNode && parentNode->getEnabled())
                {
                    moveFocusAndScroll(parentNode);
                }
            }
            else if (k == Key::Enter && cur && cur->getEnabled())
            {
                if (onItemActivated)
                    onItemActivated(cur);
            }
        }
    }
} // namespace ZenitUI::UI