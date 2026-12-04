#include "components/MenuBar.hpp"

#include <algorithm>

namespace ZenitUI::UI
{
    // ---- MenuSeparator ----

    MenuSeparator::MenuSeparator()
        : TLayout<MenuSeparator>(LayoutType::Stack)
    {
        setInteractive(false);
        setFocusable(false);
        setStyleTag("MenuSeparator");
        addClass("menu-separator");
        auto &defs = getInlineDefaults();
        defs.height = Px(1.0f);
        defs.alignH = Align::Stretch;
        defs.margin = Spacing(Px(4.0f), Px(6.0f));
        defs.background = Color{65, 65, 74, 255};
    }

    // ---- MenuItem ----

    MenuItem::MenuItem(std::string label, std::string shortcut, std::string value)
        : TLayout<MenuItem>(LayoutType::Horizontal),
          label_(std::move(label)),
          shortcut_(std::move(shortcut)),
          value_(std::move(value))
    {
        setInteractive(true);
        setFocusable(true);
        setKeyboardActivates(false);
        setStyleTag("MenuItem");
        addClass("menu-item");
        auto &defs = getInlineDefaults();
        defs.alignItems = Align::Center;
        defs.alignH = Align::Stretch;
        defs.gap = Px(8.0f);
        defs.padding = Spacing(Px(5.0f), Px(10.0f));
        defs.radius = Px(4.0f);
        defs.background = Colors::Blank;
        defs.cursor = CursorShape::Pointer;
    }

    void MenuItem::onBuild()
    {
        checkNode_ = Text::create("");
        checkNode_->addClass("menu-check");
        checkNode_->setInteractive(false);
        {
            auto &defs = checkNode_->getInlineDefaults();
            defs.width = Px(14.0f);
            defs.shrink = 0.0f;
            defs.color = Color{130, 190, 255, 255};
        }

        labelNode_ = Text::create(label_);
        labelNode_->addClass("menu-label");
        labelNode_->setInteractive(false);
        labelNode_->getInlineDefaults().grow = 1.0f;

        shortcutNode_ = Text::create(shortcut_);
        shortcutNode_->addClass("menu-shortcut");
        shortcutNode_->setInteractive(false);
        {
            auto &defs = shortcutNode_->getInlineDefaults();
            defs.shrink = 0.0f;
            defs.color = Color{150, 152, 165, 255};
        }

        arrowNode_ = Text::create("");
        arrowNode_->addClass("menu-arrow");
        arrowNode_->setInteractive(false);
        {
            auto &defs = arrowNode_->getInlineDefaults();
            defs.width = Px(12.0f);
            defs.shrink = 0.0f;
            defs.color = Color{170, 172, 185, 255};
        }

        submenuStaging_ = std::make_shared<Layout>(LayoutType::Vertical);
        submenuStaging_->setInteractive(false);
        submenuStaging_->setVisible(false);

        addChild(checkNode_);
        addChild(labelNode_);
        addChild(shortcutNode_);
        addChild(arrowNode_);
        addChild(submenuStaging_);

        std::weak_ptr<MenuItem> weakSelf = self();
        onButtonClick = [weakSelf](MouseButton btn)
        {
            if (btn != MouseButton::Left)
                return;
            auto item = weakSelf.lock();
            if (!item || !item->getEnabled())
                return;
            if (auto owner = item->ownerMenu_.lock())
            {
                owner->handleItemActivated(item, /*invokeOnClick=*/false);
            }
            else
            {
                if (item->isCheckable())
                    item->setItemChecked(!item->isItemChecked(), /*notify=*/true);
                if (item->onTriggered)
                    item->onTriggered();
            }
        };

        syncRowVisuals();
    }

    void MenuItem::setLabel(std::string label)
    {
        if (label_ == label)
            return;
        label_ = std::move(label);
        if (labelNode_)
            labelNode_->setText(label_);
    }

    void MenuItem::setShortcut(std::string shortcut)
    {
        if (shortcut_ == shortcut)
            return;
        shortcut_ = std::move(shortcut);
        syncRowVisuals();
    }

    void MenuItem::setCheckable(bool checkable)
    {
        if (checkable_ == checkable)
            return;
        checkable_ = checkable;
        if (!checkable_)
            Layout::setChecked(false);
        syncRowVisuals();
    }

    void MenuItem::setItemChecked(bool checked, bool notify)
    {
        if (checked && !checkable_)
            checkable_ = true;
        const bool prev = getChecked();
        Layout::setChecked(checked);
        syncRowVisuals();
        if (notify && prev != checked && onToggle)
            onToggle(checked);
    }

    bool MenuItem::hasSubmenu() const
    {
        if (submenu_ && submenu_->itemsHost_ && !submenu_->itemsHost_->children.empty())
            return true;
        if (submenuStaging_ && !submenuStaging_->children.empty())
            return true;
        return false;
    }

    std::shared_ptr<Menu> MenuItem::ensureSubmenu()
    {
        if (!submenu_)
            submenu_ = Menu::create(label_);
        return submenu_;
    }

    std::shared_ptr<MenuItem> MenuItem::addSubItem(std::string label,
                                                   std::function<void()> onTrigger,
                                                   std::string shortcut)
    {
        auto sub = ensureSubmenu();
        auto child = sub->addItem(std::move(label), std::move(onTrigger), std::move(shortcut));
        syncRowVisuals();
        return child;
    }

    std::shared_ptr<MenuSeparator> MenuItem::addSubSeparator()
    {
        auto sub = ensureSubmenu();
        auto sep = sub->addSeparator();
        syncRowVisuals();
        return sep;
    }

    void MenuItem::trigger()
    {
        if (!getEnabled())
            return;
        if (auto owner = ownerMenu_.lock())
        {
            owner->handleItemActivated(self(), /*invokeOnClick=*/true);
            return;
        }
        if (checkable_)
            setItemChecked(!getChecked(), /*notify=*/true);
        if (onClick)
            onClick();
        if (onTriggered)
            onTriggered();
    }

    void MenuItem::setHighlighted(bool active)
    {
        if (highlighted_ == active)
            return;
        highlighted_ = active;
        if (active)
            addClass("active");
        else
            removeClass("active");
        getInlineDefaults().background = active ? Color{56, 86, 136, 255} : Colors::Blank;
        invalidateLayerCache();
    }

    void MenuItem::syncRowVisuals()
    {
        if (checkNode_)
        {
            const std::string want = (checkable_ && getChecked()) ? "x" : "";
            if (checkNode_->getText() != want)
                checkNode_->setText(want);
        }
        if (shortcutNode_)
        {
            const bool hasSc = !shortcut_.empty();
            shortcutNode_->setVisible(hasSc);
            if (hasSc && shortcutNode_->getText() != shortcut_)
                shortcutNode_->setText(shortcut_);
        }
        if (arrowNode_)
        {
            const bool hasSub = hasSubmenu();
            arrowNode_->setVisible(hasSub);
            const std::string want = hasSub ? ">" : "";
            if (arrowNode_->getText() != want)
                arrowNode_->setText(want);
        }
    }

    // ---- Menu ----

    Menu::Menu(std::string title)
        : TLayout<Menu, Popup>(), title_(std::move(title))
    {
    }

    std::shared_ptr<Menu> Menu::fromEntries(std::vector<MenuEntry> entries, std::string title)
    {
        auto menu = Menu::create(std::move(title));
        menu->populateEntries(std::move(entries));
        return menu;
    }

    void Menu::onBuild()
    {
        Popup::onBuild();
        setStyleTag("Menu");
        addClass("menu-popup");
        offsetBelow = 2.0f;

        itemsHost_ = std::make_shared<Layout>(LayoutType::Vertical);
        itemsHost_->setInteractive(false);
        itemsHost_->setStyleTag("MenuList");
        itemsHost_->addClass("menu-list");
        {
            auto &defs = itemsHost_->getInlineDefaults();
            defs.padding = Spacing(Px(4.0f));
            defs.gap = Px(2.0f);
            defs.minWidth = Px(160.0f);
            defs.background = Color{30, 31, 38, 255};
            defs.radius = Px(6.0f);
            defs.borderWidth = Spacing(Px(1.0f));
            defs.borderColor = Color{62, 64, 76, 255};
        }

        Popup::setContent(itemsHost_);
    }

    void Menu::setTitle(std::string title)
    {
        if (title_ == title)
            return;
        title_ = std::move(title);
        invalidateLayerCache();
    }

    void Menu::populateEntries(std::vector<MenuEntry> entries)
    {
        for (auto &e : entries)
        {
            switch (e.kind)
            {
            case MenuEntry::Kind::Action:
            {
                auto it = addItem(std::move(e.label), std::move(e.onTrigger),
                                  std::move(e.shortcut), std::move(e.value));
                it->setEnabled(e.enabled);
                break;
            }
            case MenuEntry::Kind::Checkbox:
            {
                auto it = addCheckItem(std::move(e.label), e.checked, std::move(e.onToggle),
                                       std::move(e.shortcut), std::move(e.value));
                it->setEnabled(e.enabled);
                break;
            }
            case MenuEntry::Kind::Separator:
                addSeparator();
                break;
            case MenuEntry::Kind::Submenu:
            {
                auto it = addSubmenu(std::move(e.label), std::move(e.children));
                it->setValue(std::move(e.value));
                it->setEnabled(e.enabled);
                break;
            }
            }
        }
    }

    std::shared_ptr<MenuItem> Menu::addItem(std::string label,
                                            std::function<void()> onTrigger,
                                            std::string shortcut,
                                            std::string value)
    {
        auto item = MenuItem::create(std::move(label), std::move(shortcut), std::move(value));
        item->onTriggered = std::move(onTrigger);
        addMenuChild(item);
        return item;
    }

    std::shared_ptr<MenuItem> Menu::addCheckItem(std::string label,
                                                 bool checked,
                                                 std::function<void(bool)> onToggle,
                                                 std::string shortcut,
                                                 std::string value)
    {
        auto item = MenuItem::create(std::move(label), std::move(shortcut), std::move(value));
        item->setCheckable(true);
        item->setItemChecked(checked, /*notify=*/false);
        item->onToggle = std::move(onToggle);
        addMenuChild(item);
        return item;
    }

    std::shared_ptr<MenuSeparator> Menu::addSeparator()
    {
        auto sep = MenuSeparator::create();
        addMenuChild(sep);
        return sep;
    }

    std::shared_ptr<MenuItem> Menu::addSubmenu(std::string label,
                                               std::vector<MenuEntry> entries)
    {
        auto item = MenuItem::create(std::move(label));
        auto sub = item->ensureSubmenu();
        sub->populateEntries(std::move(entries));
        addMenuChild(item);
        return item;
    }

    void Menu::addMenuChild(std::shared_ptr<Layout> child)
    {
        if (!child || !itemsHost_)
            return;
        itemsHost_->addChild(std::move(child));
        syncItems();
        markLayoutDirtyUpward();
    }

    void Menu::clearItems()
    {
        closeSubmenu();
        highlightedIndex_ = -1;
        if (itemsHost_)
            itemsHost_->removeAllChildren();
        markLayoutDirtyUpward();
        invalidateLayerCache();
    }

    std::vector<std::shared_ptr<MenuItem>> Menu::items() const
    {
        std::vector<std::shared_ptr<MenuItem>> out;
        if (!itemsHost_)
            return out;
        out.reserve(itemsHost_->children.size());
        for (const auto &c : itemsHost_->children)
        {
            if (auto item = std::dynamic_pointer_cast<MenuItem>(c))
                out.push_back(std::move(item));
        }
        return out;
    }

    void Menu::syncItems()
    {
        if (!itemsHost_)
            return;

        std::weak_ptr<Menu> weakSelf = self();
        for (const auto &c : itemsHost_->children)
        {
            auto item = std::dynamic_pointer_cast<MenuItem>(c);
            if (!item)
                continue;

            item->ownerMenu_ = weakSelf;

            // Migrate any ZMarkup-staged submenu children into a real child Menu portal
            if (item->submenuStaging_ && !item->submenuStaging_->children.empty())
            {
                auto sub = item->ensureSubmenu();
                auto staged = item->submenuStaging_->children;
                item->submenuStaging_->removeAllChildren();
                for (auto &ch : staged)
                    sub->addMenuChild(std::move(ch));
            }

            if (item->submenu_)
            {
                item->submenu_->parentMenu_ = weakSelf;
                if (item->submenu_->getParent().get() != this)
                    addChild(item->submenu_);
                item->submenu_->syncItems();
            }

            item->syncRowVisuals();
        }
    }

    void Menu::openBelow(std::shared_ptr<Layout> anchor)
    {
        syncItems();
        closeSubmenu();
        setHighlightedIndex(-1);
        Popup::openBelow(std::move(anchor));
    }

    void Menu::openAbove(std::shared_ptr<Layout> anchor)
    {
        syncItems();
        closeSubmenu();
        setHighlightedIndex(-1);
        Popup::openAbove(std::move(anchor));
    }

    void Menu::openAt(Vec2 screenPos)
    {
        syncItems();
        closeSubmenu();
        setHighlightedIndex(-1);
        Popup::openAt(screenPos);
    }

    void Menu::close()
    {
        closeSubmenu();
        setHighlightedIndex(-1);
        Popup::close();
    }

    Menu *Menu::rootMenu()
    {
        Menu *cur = this;
        while (auto p = cur->parentMenu_.lock())
            cur = p.get();
        return cur;
    }

    void Menu::closeHierarchy()
    {
        Menu *root = rootMenu();
        if (auto bar = root->ownerBar_.lock())
            bar->closeMenus();
        else
            root->close();
    }

    void Menu::setHighlightedIndex(int idx)
    {
        auto list = items();
        if (idx < 0 || idx >= static_cast<int>(list.size()))
            idx = -1;
        highlightedIndex_ = idx;
        for (size_t i = 0; i < list.size(); ++i)
            list[i]->setHighlighted(static_cast<int>(i) == highlightedIndex_);
    }

    void Menu::openSubmenuFor(const std::shared_ptr<MenuItem> &item, bool highlightFirst)
    {
        if (!item || !item->hasSubmenu() || !item->getEnabled())
        {
            closeSubmenu();
            return;
        }

        auto sub = item->submenu_;
        if (!sub)
            return;

        if (activeSubmenu_.lock().get() == sub.get() && sub->isOpen())
        {
            if (highlightFirst)
            {
                auto subList = sub->items();
                sub->setHighlightedIndex(sub->findEdgeEnabled(subList, true));
            }
            return;
        }

        closeSubmenu();
        sub->syncItems();

        const Rect r = item->getRect();
        const Vec2 vp = viewportSize();
        const Vec2 subSz = sub->measure(vp.x > 0.0f ? vp.x : 800.0f,
                                        vp.y > 0.0f ? vp.y : 600.0f);

        float sx = r.x + r.width + 2.0f;
        if (vp.x > 0.0f && sx + subSz.x > vp.x)
            sx = std::max(0.0f, r.x - subSz.x - 2.0f);
        float sy = r.y;
        if (vp.y > 0.0f && sy + subSz.y > vp.y)
            sy = std::max(0.0f, vp.y - subSz.y);

        activeSubmenu_ = sub;
        activeSubmenuOwner_ = item;
        sub->openAt({sx, sy});

        if (highlightFirst)
        {
            auto subList = sub->items();
            sub->setHighlightedIndex(sub->findEdgeEnabled(subList, true));
        }
    }

    void Menu::closeSubmenu()
    {
        if (auto sub = activeSubmenu_.lock())
        {
            if (sub->isOpen())
                sub->close();
        }
        activeSubmenu_.reset();
        activeSubmenuOwner_.reset();
    }

    bool Menu::hasOpenSubmenu() const
    {
        auto sub = activeSubmenu_.lock();
        return sub && sub->isOpen();
    }

    bool Menu::isPointInsideOpenSubmenu(Vec2 p) const
    {
        auto sub = activeSubmenu_.lock();
        if (!sub || !sub->isOpen())
            return false;
        if (sub->getRect().contains(p))
            return true;
        return sub->isPointInsideOpenSubmenu(p);
    }

    void Menu::handleItemActivated(const std::shared_ptr<MenuItem> &item, bool invokeOnClick)
    {
        if (!item || !item->getEnabled())
            return;

        if (item->hasSubmenu())
        {
            openSubmenuFor(item, /*highlightFirst=*/true);
            return;
        }

        if (item->isCheckable())
            item->setItemChecked(!item->isItemChecked(), /*notify=*/true);
        if (invokeOnClick && item->onClick)
            item->onClick();
        if (item->onTriggered)
            item->onTriggered();
        if (Menu *root = rootMenu(); root && root->onItemTriggered)
            root->onItemTriggered(item);

        closeHierarchy();
    }

    int Menu::findNextEnabled(const std::vector<std::shared_ptr<MenuItem>> &list, int from, int dir) const
    {
        const int n = static_cast<int>(list.size());
        if (n == 0)
            return -1;
        if (from < 0 || from >= n)
            return findEdgeEnabled(list, dir > 0);
        for (int step = 1; step <= n; ++step)
        {
            int idx = (from + dir * step) % n;
            if (idx < 0)
                idx += n;
            if (list[static_cast<size_t>(idx)]->isVisible() && list[static_cast<size_t>(idx)]->getEnabled())
                return idx;
        }
        return -1;
    }

    int Menu::findEdgeEnabled(const std::vector<std::shared_ptr<MenuItem>> &list, bool first) const
    {
        const int n = static_cast<int>(list.size());
        if (first)
        {
            for (int i = 0; i < n; ++i)
                if (list[static_cast<size_t>(i)]->isVisible() && list[static_cast<size_t>(i)]->getEnabled())
                    return i;
        }
        else
        {
            for (int i = n - 1; i >= 0; --i)
                if (list[static_cast<size_t>(i)]->isVisible() && list[static_cast<size_t>(i)]->getEnabled())
                    return i;
        }
        return -1;
    }

    Vec2 Menu::measure(float parent_w, float parent_h)
    {
        syncItems();
        return Popup::measure(parent_w, parent_h);
    }

    void Menu::markKeyConsumed()
    {
        for (auto p = parentMenu_.lock(); p; p = p->parentMenu_.lock())
            p->childConsumedKeyThisFrame_ = true;
        if (auto bar = rootMenu()->ownerBar_.lock())
            bar->keyConsumedThisFrame_ = true;
    }

    void Menu::onUpdate(float dt)
    {
        syncItems();

        const bool childConsumedKey = childConsumedKeyThisFrame_;
        childConsumedKeyThisFrame_ = false;

        auto *ctx = context();
        const bool origOutside = closeOnClickOutside;
        const bool origEscape = closeOnEscape;

        if (isOpen())
        {
            if (origOutside && ctx && isPointInsideOpenSubmenu(ctx->pointer.pos))
                closeOnClickOutside = false;
            if (origEscape && (childConsumedKey || hasOpenSubmenu()))
                closeOnEscape = false;
        }

        Popup::onUpdate(dt);

        closeOnClickOutside = origOutside;
        closeOnEscape = origEscape;

        if (wasOpen_ && !isOpen())
        {
            closeSubmenu();
            setHighlightedIndex(-1);
            if (ctx)
            {
                const bool hadEscape = std::find(ctx->inputEvents.keys.begin(),
                                                 ctx->inputEvents.keys.end(),
                                                 Key::Escape) != ctx->inputEvents.keys.end();
                if (hadEscape)
                    markKeyConsumed();
            }
            wasOpen_ = false;
            return;
        }

        wasOpen_ = isOpen();
        if (!isOpen())
            return;

        auto list = items();

        // Pointer hover tracking & submenu auto-open/close
        for (size_t i = 0; i < list.size(); ++i)
        {
            const auto &it = list[i];
            if (it->isVisible() && it->getEnabled() && it->isHoveredState())
            {
                if (highlightedIndex_ != static_cast<int>(i))
                    setHighlightedIndex(static_cast<int>(i));

                if (it->hasSubmenu())
                    openSubmenuFor(it, /*highlightFirst=*/false);
                else if (activeSubmenuOwner_.lock().get() != it.get())
                    closeSubmenu();
                break;
            }
        }

        const bool barConsumedKey = [this]()
        {
            auto bar = rootMenu()->ownerBar_.lock();
            return bar && bar->keyConsumedThisFrame_;
        }();

        // Only the deepest open menu consumes keyboard navigation, once per frame
        if (!ctx || ctx->inputEvents.keys.empty() || hasOpenSubmenu() ||
            childConsumedKey || barConsumedKey)
            return;

        for (int k : ctx->inputEvents.keys)
        {
            if (k == Key::Down)
            {
                setHighlightedIndex(findNextEnabled(list, highlightedIndex_, +1));
                markKeyConsumed();
            }
            else if (k == Key::Up)
            {
                setHighlightedIndex(findNextEnabled(list, highlightedIndex_, -1));
                markKeyConsumed();
            }
            else if (k == Key::Home)
            {
                setHighlightedIndex(findEdgeEnabled(list, true));
                markKeyConsumed();
            }
            else if (k == Key::End)
            {
                setHighlightedIndex(findEdgeEnabled(list, false));
                markKeyConsumed();
            }
            else if (k == Key::Right)
            {
                markKeyConsumed();
                if (highlightedIndex_ >= 0 && highlightedIndex_ < static_cast<int>(list.size()) &&
                    list[static_cast<size_t>(highlightedIndex_)]->hasSubmenu())
                {
                    openSubmenuFor(list[static_cast<size_t>(highlightedIndex_)], /*highlightFirst=*/true);
                    return;
                }
                if (auto bar = rootMenu()->ownerBar_.lock())
                {
                    bar->switchAdjacentMenu(+1);
                    return;
                }
            }
            else if (k == Key::Left)
            {
                markKeyConsumed();
                if (!parentMenu_.expired())
                {
                    close();
                    return;
                }
                if (auto bar = ownerBar_.lock())
                {
                    bar->switchAdjacentMenu(-1);
                    return;
                }
            }
            else if (k == Key::Enter || k == Key::Space)
            {
                if (highlightedIndex_ >= 0 && highlightedIndex_ < static_cast<int>(list.size()))
                {
                    markKeyConsumed();
                    handleItemActivated(list[static_cast<size_t>(highlightedIndex_)], /*invokeOnClick=*/true);
                    return;
                }
            }
        }
    }

    // ---- MenuBar ----

    MenuBar::MenuBar()
        : TLayout<MenuBar>(LayoutType::Horizontal)
    {
        setInteractive(false);
        setBlocksRaycast(true);
        setStyleTag("MenuBar");
        auto &defs = getInlineDefaults();
        defs.padding = Spacing(Px(2.0f), Px(6.0f));
        defs.gap = Px(2.0f);
        defs.shrink = 0.0f;
        defs.alignItems = Align::Center;
        defs.background = Color{24, 24, 28, 255};
    }

    std::shared_ptr<Menu> MenuBar::addMenu(std::string title)
    {
        auto menu = Menu::create(std::move(title));
        addMenu(menu);
        return menu;
    }

    std::shared_ptr<Menu> MenuBar::addMenu(std::string title, std::vector<MenuEntry> entries)
    {
        auto menu = Menu::fromEntries(std::move(entries), std::move(title));
        addMenu(menu);
        return menu;
    }

    void MenuBar::addMenu(std::shared_ptr<Menu> menu)
    {
        if (!menu)
            return;
        addChild(std::move(menu));
        syncMenus();
        markLayoutDirtyUpward();
    }

    bool MenuBar::removeMenu(int index)
    {
        syncMenus();
        auto menus = collectMenus();
        if (index < 0 || index >= static_cast<int>(menus.size()))
            return false;

        if (openIndex_ == index)
            closeMenus();
        else if (index < openIndex_)
            --openIndex_;

        removeChild(menus[static_cast<size_t>(index)].get());
        syncMenus();
        markLayoutDirtyUpward();
        return true;
    }

    void MenuBar::clearMenus()
    {
        closeMenus();
        entries_.clear();
        removeAllChildren();
        markLayoutDirtyUpward();
        invalidateLayerCache();
    }

    std::vector<std::shared_ptr<Menu>> MenuBar::collectMenus() const
    {
        std::vector<std::shared_ptr<Menu>> out;
        for (const auto &c : children)
        {
            if (auto m = std::dynamic_pointer_cast<Menu>(c))
                out.push_back(std::move(m));
        }
        return out;
    }

    int MenuBar::menuCount() const
    {
        int count = 0;
        for (const auto &c : children)
        {
            if (std::dynamic_pointer_cast<Menu>(c))
                ++count;
        }
        return count;
    }

    std::shared_ptr<Menu> MenuBar::menuAt(int index) const
    {
        auto menus = collectMenus();
        if (index < 0 || index >= static_cast<int>(menus.size()))
            return nullptr;
        return menus[static_cast<size_t>(index)];
    }

    std::shared_ptr<Button> MenuBar::menuButton(int index)
    {
        syncMenus();
        if (index < 0 || index >= static_cast<int>(entries_.size()))
            return nullptr;
        return entries_[static_cast<size_t>(index)].button;
    }

    void MenuBar::openMenu(int index, bool highlightFirst)
    {
        syncMenus();
        if (index < 0 || index >= static_cast<int>(entries_.size()))
            return;

        auto targetMenu = entries_[static_cast<size_t>(index)].menu.lock();
        auto targetBtn = entries_[static_cast<size_t>(index)].button;
        if (!targetMenu || !targetBtn || !targetBtn->getEnabled())
            return;

        if (openIndex_ == index && targetMenu->isOpen())
            return;

        const int prevOpen = openIndex_;
        if (prevOpen >= 0 && prevOpen < static_cast<int>(entries_.size()))
        {
            if (auto prevMenu = entries_[static_cast<size_t>(prevOpen)].menu.lock())
                prevMenu->close();
        }

        openIndex_ = index;
        suppressReopenIdx_ = -1;
        targetMenu->openBelow(targetBtn);
        if (highlightFirst)
        {
            auto list = targetMenu->items();
            targetMenu->setHighlightedIndex(targetMenu->findEdgeEnabled(list, true));
        }

        applyButtonStates();
        if (prevOpen >= 0 && prevOpen != openIndex_ && onMenuClosed)
            onMenuClosed(prevOpen);
        if (onMenuOpened)
            onMenuOpened(openIndex_);
    }

    void MenuBar::closeMenus()
    {
        if (openIndex_ < 0)
            return;
        const int closedIdx = openIndex_;
        if (closedIdx < static_cast<int>(entries_.size()))
        {
            if (auto m = entries_[static_cast<size_t>(closedIdx)].menu.lock())
                m->close();
        }
        openIndex_ = -1;
        applyButtonStates();
        if (onMenuClosed)
            onMenuClosed(closedIdx);
    }

    void MenuBar::switchAdjacentMenu(int dir)
    {
        syncMenus();
        const int n = static_cast<int>(entries_.size());
        if (n <= 1 || openIndex_ < 0)
            return;
        for (int step = 1; step <= n; ++step)
        {
            int next = (openIndex_ + dir * step) % n;
            if (next < 0)
                next += n;
            if (entries_[static_cast<size_t>(next)].button &&
                entries_[static_cast<size_t>(next)].button->getEnabled())
            {
                openMenu(next, /*highlightFirst=*/true);
                return;
            }
        }
    }

    void MenuBar::syncMenus()
    {
        auto menus = collectMenus();

        bool changed = (menus.size() != entries_.size());
        if (!changed)
        {
            for (size_t i = 0; i < menus.size(); ++i)
            {
                if (entries_[i].menu.lock().get() != menus[i].get())
                {
                    changed = true;
                    break;
                }
            }
        }

        std::weak_ptr<MenuBar> weakSelf =
            std::static_pointer_cast<MenuBar>(weak_from_this().lock());

        if (changed)
        {
            std::vector<BarEntry> nextEntries;
            nextEntries.reserve(menus.size());

            for (size_t i = 0; i < menus.size(); ++i)
            {
                const auto &menu = menus[i];
                menu->ownerBar_ = weakSelf;

                std::shared_ptr<Button> btn;
                for (const auto &old : entries_)
                {
                    if (old.menu.lock().get() == menu.get())
                    {
                        btn = old.button;
                        break;
                    }
                }

                if (!btn)
                {
                    std::weak_ptr<Menu> weakMenu = menu;
                    const std::string lbl = menu->getTitle().empty()
                                                ? ("Menu " + std::to_string(i + 1))
                                                : menu->getTitle();
                    btn = Btn(lbl, [weakSelf, weakMenu]()
                              {
                                  auto bar = weakSelf.lock();
                                  auto m = weakMenu.lock();
                                  if (!bar || !m)
                                      return;
                                  int idx = -1;
                                  for (size_t k = 0; k < bar->entries_.size(); ++k)
                                  {
                                      if (bar->entries_[k].menu.lock().get() == m.get())
                                      {
                                          idx = static_cast<int>(k);
                                          break;
                                      }
                                  }
                                  if (idx < 0)
                                      return;
                                  if (bar->suppressReopenIdx_ == idx)
                                  {
                                      bar->suppressReopenIdx_ = -1;
                                      return;
                                  }
                                  if (bar->openIndex_ == idx)
                                      bar->closeMenus();
                                  else
                                      bar->openMenu(idx);
                              });
                    btn->addClass("menubar-button");
                    auto &bdefs = btn->getInlineDefaults();
                    bdefs.padding = Spacing(Px(4.0f), Px(10.0f));
                    bdefs.radius = Px(4.0f);
                    bdefs.background = Colors::Blank;
                }

                nextEntries.push_back({menu, std::move(btn)});
            }

            // Remove stale buttons
            for (const auto &old : entries_)
            {
                bool kept = std::any_of(nextEntries.begin(), nextEntries.end(),
                                        [&](const BarEntry &ne)
                                        { return ne.button.get() == old.button.get(); });
                if (!kept && old.button)
                    removeChild(old.button.get());
            }

            // Place buttons in order before portal menus
            for (const auto &ne : nextEntries)
            {
                if (ne.button->getParent().get() == this)
                    moveChildBefore(nullptr, ne.button.get());
                else
                    addChild(ne.button);
            }

            entries_ = std::move(nextEntries);
        }

        for (size_t i = 0; i < entries_.size(); ++i)
        {
            const auto &menu = menus[i];
            const auto &btn = entries_[i].button;
            menu->ownerBar_ = weakSelf;
            const std::string title = menu->getTitle().empty()
                                          ? ("Menu " + std::to_string(i + 1))
                                          : menu->getTitle();
            if (btn->text() != title)
                btn->setText(title);
        }

        applyButtonStates();
    }

    void MenuBar::applyButtonStates()
    {
        for (size_t i = 0; i < entries_.size(); ++i)
        {
            const bool isOpen = (static_cast<int>(i) == openIndex_);
            if (const auto &btn = entries_[i].button)
            {
                btn->setChecked(isOpen);
                const Color wantBg = isOpen ? Color{56, 86, 136, 255} : Colors::Blank;
                auto &bdefs = btn->getInlineDefaults();
                if (!bdefs.background.is_set ||
                    bdefs.background.value.r != wantBg.r ||
                    bdefs.background.value.g != wantBg.g ||
                    bdefs.background.value.b != wantBg.b ||
                    bdefs.background.value.a != wantBg.a)
                {
                    bdefs.background = wantBg;
                }
            }
        }
    }

    Vec2 MenuBar::measure(float parent_w, float parent_h)
    {
        syncMenus();
        return Layout::measure(parent_w, parent_h);
    }

    void MenuBar::onUpdate(float /*dt*/)
    {
        syncMenus();

        keyConsumedThisFrame_ = false;

        // Detect external close (Escape or outside click)
        if (openIndex_ >= 0 && openIndex_ < static_cast<int>(entries_.size()))
        {
            auto m = entries_[static_cast<size_t>(openIndex_)].menu.lock();
            if (!m || !m->isOpen())
            {
                const int closedIdx = openIndex_;
                const auto &btn = entries_[static_cast<size_t>(closedIdx)].button;
                if (btn && (btn->isHoveredState() || btn->isPressedState()))
                    suppressReopenIdx_ = closedIdx;
                openIndex_ = -1;
                applyButtonStates();
                if (onMenuClosed)
                    onMenuClosed(closedIdx);
            }
        }

        // Clear reopen suppression once pointer leaves the trigger button
        if (suppressReopenIdx_ >= 0)
        {
            if (suppressReopenIdx_ >= static_cast<int>(entries_.size()) ||
                (!entries_[static_cast<size_t>(suppressReopenIdx_)].button->isHoveredState() &&
                 !entries_[static_cast<size_t>(suppressReopenIdx_)].button->isPressedState()))
            {
                suppressReopenIdx_ = -1;
            }
        }

        // Hover-switching while a menu is already open
        if (openIndex_ >= 0)
        {
            for (size_t i = 0; i < entries_.size(); ++i)
            {
                if (static_cast<int>(i) == openIndex_)
                    continue;
                const auto &btn = entries_[i].button;
                if (btn && btn->getEnabled() && btn->isHoveredState())
                {
                    openMenu(static_cast<int>(i));
                    break;
                }
            }
        }
    }

    // ---- Free factory ----

    std::shared_ptr<Menu> ContextMenu(std::vector<MenuEntry> entries)
    {
        return Menu::fromEntries(std::move(entries));
    }
} // namespace ZenitUI::UI