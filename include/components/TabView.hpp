#pragma once

/**
 * \file TabView.hpp
 * \brief Tabbed container (`TabView`) and page element (`Tab`).
 */

#include "Common.hpp"
#include "Layout.hpp"
#include "Layouts.hpp"
#include "Button.hpp"

#include <functional>
#include <string>
#include <string_view>
#include <vector>

namespace ZenitUI::UI
{
    /** \addtogroup grp_widgets
     *  @{
     */

    /** \brief Placement of the tab strip relative to the content area. */
    enum class TabBarPosition
    {
        Top,   ///< Tab bar above the active page (default).
        Bottom ///< Tab bar below the active page.
    };

    /**
     * \class Tab
     * \brief Single page inside a `TabView`.
     *
     * Style tag: `"Tab"`. Vertical flex container stretched to fill the
     * `TabView` content area.
     */
    class Tab : public TLayout<Tab>
    {
    public:
        explicit Tab(std::string title = "");

        const std::string &getTitle() const noexcept { return title_; }
        void setTitle(std::string title);

    private:
        std::string title_;
    };

    /**
     * \class TabView
     * \brief Container displaying a strip of selectable tabs and one active page at a time.
     *
     * Style tag: `"TabView"`. Child sub-nodes use tags/classes:
     *  - `TabBar` (`.tab-bar`): horizontal bar holding tab buttons.
     *  - `Button` (`.tab-button`, `:checked` when active): individual tab triggers.
     *  - `TabContent` (`.tab-content`): stack container hosting the active `Tab` page.
     *
     * Supports mouse clicks and keyboard navigation (`Left`/`Right`/`Home`/`End`)
     * while a tab button has focus, automatically skipping disabled tabs.
     */
    class TabView : public TLayout<TabView>
    {
    public:
        /**
         * \brief Construct a `TabView`.
         * \param initialSelected 0-based index of the tab to activate once pages are present.
         * \param position        Tab bar placement (`Top` or `Bottom`).
         */
        explicit TabView(int initialSelected = 0,
                         TabBarPosition position = TabBarPosition::Top);

        /**
         * \brief Append a tab page and return its `Tab` wrapper node.
         *
         * If \p content is already a `Tab`, its title is updated (when non-empty)
         * and it is added directly; otherwise \p content is wrapped in a new `Tab`.
         */
        std::shared_ptr<Tab> addTab(std::string title, std::shared_ptr<Layout> content = nullptr);

        /** \brief Remove the tab at \p index. Returns `false` if out of range. */
        bool removeTab(int index);

        /** \brief Remove every tab page and tab button. */
        void clearTabs();

        /** \brief Number of tab pages currently inside this `TabView`. */
        int tabCount() const;

        /** \brief Index of the active tab, or `-1` if empty. */
        int getActiveTab() const;

        /**
         * \brief Activate the tab at \p index.
         * \param index  0-based tab index (clamped when tabs exist).
         * \param notify Fire `onTabChanged` if the active index changed.
         */
        void setActiveTab(int index, bool notify = false);

        /** \brief Update the title of the tab at \p index. */
        void setTabTitle(int index, std::string title);

        /** \brief Return the title of the tab at \p index, or `""` if out of range. */
        std::string getTabTitle(int index) const;

        /** \brief Enable or disable the tab at \p index. */
        void setTabEnabled(int index, bool enabled);

        /** \brief Return the page node at \p index, or `nullptr` if out of range. */
        std::shared_ptr<Layout> getTabPage(int index) const;

        /** \brief Return the `Button` corresponding to tab \p index, or `nullptr` if out of range. */
        std::shared_ptr<Button> tabButton(int index);

        void setTabBarPosition(TabBarPosition pos);
        TabBarPosition getTabBarPosition() const noexcept { return barPosition_; }

        /** \brief Access the internal `TabBar` container. */
        std::shared_ptr<Layout> tabBar() const { return tabBar_; }

        /** \brief Access the internal `TabContent` container. */
        std::shared_ptr<Layout> contentHost() const { return contentHost_; }

        /** \brief Parse `"top"` or `"bottom"`. */
        static bool parseTabBarPosition(std::string_view s, TabBarPosition &out) noexcept;

        /** \brief Fired whenever the active tab changes via user interaction or `setActiveTab(i, true)`. */
        std::function<void(int)> onTabChanged;

        Layout *contentTarget() override { return contentHost_ ? contentHost_.get() : this; }
        Vec2 measure(float parent_w, float parent_h) override;

    protected:
        void onBuild() override;
        void onUpdate(float dt) override;

    private:
        struct TabEntry
        {
            std::weak_ptr<Layout> pane;
            std::shared_ptr<Button> button;
        };

        std::vector<std::shared_ptr<Layout>> collectPanes() const;
        std::string resolvePaneTitle(const Layout &pane, int index) const;
        void syncTabs();
        void applyActiveVisuals();
        int findNextEnabled(int from, int dir) const;
        int findEdgeEnabled(bool first) const;

        std::shared_ptr<Layout> tabBar_;
        std::shared_ptr<Layout> contentHost_;
        std::vector<TabEntry> entries_;

        TabBarPosition barPosition_{TabBarPosition::Top};
        int requestedInitialIndex_{0};
        int activeIndex_{-1};
    };

    /** @} */
} // namespace ZenitUI::UI