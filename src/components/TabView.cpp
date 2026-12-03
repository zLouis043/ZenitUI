#include "components/TabView.hpp"

#include <algorithm>

namespace ZenitUI::UI
{
    namespace
    {
        bool isTabPaneNode(const std::shared_ptr<Layout> &c)
        {
            return c && c->getStyleTag() != "EachAnchor";
        }
    } // namespace

    // ---- Tab ----

    Tab::Tab(std::string title)
        : TLayout<Tab>(LayoutType::Vertical), title_(std::move(title))
    {
        setInteractive(false);
        setStyleTag("Tab");
        auto &defs = getInlineDefaults();
        defs.alignH = Align::Stretch;
        defs.alignV = Align::Stretch;
    }

    void Tab::setTitle(std::string title)
    {
        if (title_ == title)
            return;
        title_ = std::move(title);
        invalidateLayerCache();
    }

    // ---- TabView ----

    TabView::TabView(int initialSelected, TabBarPosition position)
        : TLayout<TabView>(LayoutType::Vertical),
          barPosition_(position),
          requestedInitialIndex_(std::max(0, initialSelected))
    {
        setInteractive(false);
        setStyleTag("TabView");
    }

    void TabView::onBuild()
    {
        tabBar_ = std::make_shared<Layout>(LayoutType::Horizontal);
        tabBar_->setInteractive(false);
        tabBar_->setStyleTag("TabBar");
        tabBar_->addClass("tab-bar");
        {
            auto &defs = tabBar_->getInlineDefaults();
            defs.gap = Px(4.0f);
            defs.shrink = 0.0f;
            defs.padding = Spacing(Px(4.0f));
            defs.alignItems = Align::Center;
            defs.background = Color{24, 24, 28, 255};
        }

        contentHost_ = std::make_shared<Layout>(LayoutType::Stack);
        contentHost_->setInteractive(false);
        contentHost_->setStyleTag("TabContent");
        contentHost_->addClass("tab-content");
        {
            auto &defs = contentHost_->getInlineDefaults();
            defs.grow = 1.0f;
            defs.shrink = 1.0f;
            defs.alignH = Align::Stretch;
            defs.alignV = Align::Stretch;
            defs.padding = Spacing(Px(8.0f));
        }

        if (barPosition_ == TabBarPosition::Top)
        {
            addChild(tabBar_);
            addChild(contentHost_);
        }
        else
        {
            addChild(contentHost_);
            addChild(tabBar_);
        }
    }

    std::shared_ptr<Tab> TabView::addTab(std::string title, std::shared_ptr<Layout> content)
    {
        std::shared_ptr<Tab> tab;
        if (auto existing = std::dynamic_pointer_cast<Tab>(content))
        {
            tab = std::move(existing);
            if (!title.empty())
                tab->setTitle(std::move(title));
        }
        else
        {
            tab = Tab::create(std::move(title));
            if (content)
                tab->addChild(std::move(content));
        }

        if (contentHost_)
            contentHost_->addChild(tab);
        syncTabs();
        markLayoutDirtyUpward();
        return tab;
    }

    bool TabView::removeTab(int index)
    {
        syncTabs();
        auto panes = collectPanes();
        if (index < 0 || index >= static_cast<int>(panes.size()))
            return false;

        const int prevActive = activeIndex_;
        contentHost_->removeChild(panes[static_cast<size_t>(index)].get());

        if (panes.size() == 1)
        {
            activeIndex_ = -1;
        }
        else if (index < activeIndex_)
        {
            --activeIndex_;
        }
        else if (activeIndex_ >= static_cast<int>(panes.size()) - 1)
        {
            activeIndex_ = static_cast<int>(panes.size()) - 2;
        }

        syncTabs();
        markLayoutDirtyUpward();
        invalidateLayerCache();

        if (activeIndex_ != prevActive && activeIndex_ >= 0 && onTabChanged)
            onTabChanged(activeIndex_);
        return true;
    }

    void TabView::clearTabs()
    {
        if (contentHost_)
            contentHost_->removeAllChildren();
        if (tabBar_)
            tabBar_->removeAllChildren();
        entries_.clear();
        activeIndex_ = -1;
        markLayoutDirtyUpward();
        invalidateLayerCache();
    }

    std::vector<std::shared_ptr<Layout>> TabView::collectPanes() const
    {
        std::vector<std::shared_ptr<Layout>> out;
        if (!contentHost_)
            return out;
        out.reserve(contentHost_->children.size());
        for (const auto &c : contentHost_->children)
        {
            if (isTabPaneNode(c))
                out.push_back(c);
        }
        return out;
    }

    std::string TabView::resolvePaneTitle(const Layout &pane, int index) const
    {
        if (const auto *tab = dynamic_cast<const Tab *>(&pane))
        {
            if (!tab->getTitle().empty())
                return tab->getTitle();
        }
        return "Tab " + std::to_string(index + 1);
    }

    int TabView::tabCount() const
    {
        if (!contentHost_)
            return 0;
        int count = 0;
        for (const auto &c : contentHost_->children)
        {
            if (isTabPaneNode(c))
                ++count;
        }
        return count;
    }

    int TabView::getActiveTab() const
    {
        const int count = tabCount();
        if (count == 0)
            return -1;
        if (activeIndex_ >= 0 && activeIndex_ < count)
            return activeIndex_;
        return std::clamp(requestedInitialIndex_, 0, count - 1);
    }

    void TabView::setActiveTab(int index, bool notify)
    {
        syncTabs();
        if (entries_.empty())
        {
            requestedInitialIndex_ = std::max(0, index);
            return;
        }

        const int clamped = std::clamp(index, 0, static_cast<int>(entries_.size()) - 1);
        if (clamped == activeIndex_)
            return;

        activeIndex_ = clamped;
        applyActiveVisuals();
        markLayoutDirtyUpward();
        invalidateLayerCache();

        if (notify && onTabChanged)
            onTabChanged(activeIndex_);
    }

    void TabView::setTabTitle(int index, std::string title)
    {
        syncTabs();
        auto panes = collectPanes();
        if (index < 0 || index >= static_cast<int>(panes.size()))
            return;
        if (auto tab = std::dynamic_pointer_cast<Tab>(panes[static_cast<size_t>(index)]))
            tab->setTitle(title);
        if (index < static_cast<int>(entries_.size()) && entries_[static_cast<size_t>(index)].button)
            entries_[static_cast<size_t>(index)].button->setText(title);
    }

    std::string TabView::getTabTitle(int index) const
    {
        auto panes = collectPanes();
        if (index < 0 || index >= static_cast<int>(panes.size()))
            return {};
        return resolvePaneTitle(*panes[static_cast<size_t>(index)], index);
    }

    void TabView::setTabEnabled(int index, bool enabled)
    {
        syncTabs();
        auto panes = collectPanes();
        if (index < 0 || index >= static_cast<int>(panes.size()))
            return;
        panes[static_cast<size_t>(index)]->setEnabled(enabled);
        if (index < static_cast<int>(entries_.size()) && entries_[static_cast<size_t>(index)].button)
            entries_[static_cast<size_t>(index)].button->setEnabled(enabled);
    }

    std::shared_ptr<Layout> TabView::getTabPage(int index) const
    {
        auto panes = collectPanes();
        if (index < 0 || index >= static_cast<int>(panes.size()))
            return nullptr;
        return panes[static_cast<size_t>(index)];
    }

    std::shared_ptr<Button> TabView::tabButton(int index)
    {
        syncTabs();
        if (index < 0 || index >= static_cast<int>(entries_.size()))
            return nullptr;
        return entries_[static_cast<size_t>(index)].button;
    }

    void TabView::setTabBarPosition(TabBarPosition pos)
    {
        if (barPosition_ == pos)
            return;
        barPosition_ = pos;
        if (tabBar_ && contentHost_)
        {
            if (barPosition_ == TabBarPosition::Top)
                moveChildBefore(contentHost_.get(), tabBar_.get());
            else
                moveChildBefore(tabBar_.get(), contentHost_.get());
        }
        markLayoutDirtyUpward();
        invalidateLayerCache();
    }

    bool TabView::parseTabBarPosition(std::string_view s, TabBarPosition &out) noexcept
    {
        if (s == "top")
        {
            out = TabBarPosition::Top;
            return true;
        }
        if (s == "bottom")
        {
            out = TabBarPosition::Bottom;
            return true;
        }
        return false;
    }

    void TabView::syncTabs()
    {
        if (!tabBar_ || !contentHost_)
            return;

        auto panes = collectPanes();

        bool structureChanged = (panes.size() != entries_.size());
        if (!structureChanged)
        {
            for (size_t i = 0; i < panes.size(); ++i)
            {
                if (entries_[i].pane.lock().get() != panes[i].get())
                {
                    structureChanged = true;
                    break;
                }
            }
        }

        if (structureChanged)
        {
            std::vector<TabEntry> nextEntries;
            nextEntries.reserve(panes.size());

            std::weak_ptr<TabView> weakSelf =
                std::static_pointer_cast<TabView>(weak_from_this().lock());

            for (size_t i = 0; i < panes.size(); ++i)
            {
                const auto &pane = panes[i];
                std::shared_ptr<Button> existingBtn;
                for (const auto &old : entries_)
                {
                    if (old.pane.lock().get() == pane.get())
                    {
                        existingBtn = old.button;
                        break;
                    }
                }

                if (!existingBtn)
                {
                    std::weak_ptr<Layout> weakPane = pane;
                    existingBtn = Btn(resolvePaneTitle(*pane, static_cast<int>(i)),
                                      [weakSelf, weakPane]()
                                      {
                                          auto self = weakSelf.lock();
                                          auto p = weakPane.lock();
                                          if (!self || !p || !p->getEnabled())
                                              return;
                                          for (size_t idx = 0; idx < self->entries_.size(); ++idx)
                                          {
                                              if (self->entries_[idx].pane.lock().get() == p.get())
                                              {
                                                  self->setActiveTab(static_cast<int>(idx), /*notify=*/true);
                                                  return;
                                              }
                                          }
                                      });
                    existingBtn->addClass("tab-button");
                    auto &bdefs = existingBtn->getInlineDefaults();
                    bdefs.padding = Spacing(Px(6.0f), Px(12.0f));
                    bdefs.radius = Px(4.0f);
                    bdefs.background = Color{36, 36, 42, 255};
                }

                nextEntries.push_back({pane, std::move(existingBtn)});
            }

            // Rebuild tabBar_ child order without detaching retained buttons unnecessarily
            for (const auto &old : entries_)
            {
                bool stillUsed = std::any_of(nextEntries.begin(), nextEntries.end(),
                                             [&](const TabEntry &ne)
                                             { return ne.button.get() == old.button.get(); });
                if (!stillUsed && old.button)
                    tabBar_->removeChild(old.button.get());
            }
            for (const auto &ne : nextEntries)
            {
                if (ne.button->getParent().get() == tabBar_.get())
                    tabBar_->moveChildBefore(nullptr, ne.button.get());
                else
                    tabBar_->addChild(ne.button);
            }

            entries_ = std::move(nextEntries);
        }

        // Reconcile activeIndex_
        if (entries_.empty())
        {
            activeIndex_ = -1;
        }
        else if (activeIndex_ < 0)
        {
            activeIndex_ = std::clamp(requestedInitialIndex_, 0, static_cast<int>(entries_.size()) - 1);
            if (!panes[static_cast<size_t>(activeIndex_)]->getEnabled())
            {
                int firstEn = findEdgeEnabled(true);
                if (firstEn >= 0)
                    activeIndex_ = firstEn;
            }
        }
        else if (activeIndex_ >= static_cast<int>(entries_.size()))
        {
            activeIndex_ = static_cast<int>(entries_.size()) - 1;
        }

        // Sync titles and enabled states
        for (size_t i = 0; i < entries_.size(); ++i)
        {
            const auto &pane = panes[i];
            const auto &btn = entries_[i].button;
            const std::string title = resolvePaneTitle(*pane, static_cast<int>(i));
            if (btn->text() != title)
                btn->setText(title);
            if (btn->getEnabled() != pane->getEnabled())
                btn->setEnabled(pane->getEnabled());
        }

        applyActiveVisuals();
    }

    void TabView::applyActiveVisuals()
    {
        for (size_t i = 0; i < entries_.size(); ++i)
        {
            const bool isActive = (static_cast<int>(i) == activeIndex_);
            if (auto pane = entries_[i].pane.lock())
                pane->setVisible(isActive);

            if (const auto &btn = entries_[i].button)
            {
                btn->setChecked(isActive);
                const Color wantBg = isActive ? Color{64, 68, 86, 255} : Color{36, 36, 42, 255};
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

    int TabView::findNextEnabled(int from, int dir) const
    {
        const int n = static_cast<int>(entries_.size());
        if (n == 0)
            return -1;
        for (int step = 1; step <= n; ++step)
        {
            int idx = (from + dir * step) % n;
            if (idx < 0)
                idx += n;
            if (auto p = entries_[static_cast<size_t>(idx)].pane.lock(); p && p->getEnabled())
                return idx;
        }
        return -1;
    }

    int TabView::findEdgeEnabled(bool first) const
    {
        const int n = static_cast<int>(entries_.size());
        if (first)
        {
            for (int i = 0; i < n; ++i)
                if (auto p = entries_[static_cast<size_t>(i)].pane.lock(); p && p->getEnabled())
                    return i;
        }
        else
        {
            for (int i = n - 1; i >= 0; --i)
                if (auto p = entries_[static_cast<size_t>(i)].pane.lock(); p && p->getEnabled())
                    return i;
        }
        return -1;
    }

    Vec2 TabView::measure(float parent_w, float parent_h)
    {
        syncTabs();
        return Layout::measure(parent_w, parent_h);
    }

    void TabView::onUpdate(float /*dt*/)
    {
        syncTabs();

        auto *ctx = context();
        if (!ctx || entries_.empty())
            return;

        int focusedIdx = -1;
        for (size_t i = 0; i < entries_.size(); ++i)
        {
            if (entries_[i].button && ctx->hasFocus(entries_[i].button.get()))
            {
                focusedIdx = static_cast<int>(i);
                break;
            }
        }
        if (focusedIdx < 0)
            return;

        for (int k : ctx->inputEvents.keys)
        {
            int target = -1;
            if (k == Key::Right)
                target = findNextEnabled(focusedIdx, +1);
            else if (k == Key::Left)
                target = findNextEnabled(focusedIdx, -1);
            else if (k == Key::Home)
                target = findEdgeEnabled(true);
            else if (k == Key::End)
                target = findEdgeEnabled(false);

            if (target >= 0 && target != focusedIdx)
            {
                setActiveTab(target, /*notify=*/true);
                if (entries_[static_cast<size_t>(target)].button)
                    ctx->requestFocus(entries_[static_cast<size_t>(target)].button);
                focusedIdx = target;
            }
        }
    }
} // namespace ZenitUI::UI