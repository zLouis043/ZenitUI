#pragma once

/**
 * \file MenuBar.hpp
 * \brief Application menu bar (`MenuBar`), structured dropdown/context menus (`Menu`),
 *        action/checkable/submenu entries (`MenuItem`), and dividers (`MenuSeparator`).
 */

#include "Common.hpp"
#include "Layout.hpp"
#include "Layouts.hpp"
#include "Button.hpp"
#include "Text.hpp"
#include "Popup.hpp"

#include <functional>
#include <string>
#include <string_view>
#include <vector>

namespace ZenitUI::UI
{
    /** \addtogroup grp_widgets
     *  @{
     */

    class Menu;
    class MenuBar;

    /**
     * \struct MenuEntry
     * \brief Declarative C++ descriptor for populating a `Menu` or structured `ContextMenu`.
     */
    struct MenuEntry
    {
        enum class Kind
        {
            Action,
            Checkbox,
            Separator,
            Submenu
        };

        Kind kind{Kind::Action};
        std::string label;
        std::string shortcut;
        std::string value;
        bool enabled{true};
        bool checked{false};
        std::function<void()> onTrigger;
        std::function<void(bool)> onToggle;
        std::vector<MenuEntry> children;

        static MenuEntry action(std::string label,
                                std::function<void()> onTrigger = nullptr,
                                std::string shortcut = "",
                                bool enabled = true,
                                std::string value = "")
        {
            MenuEntry e;
            e.kind = Kind::Action;
            e.label = std::move(label);
            e.shortcut = std::move(shortcut);
            e.value = std::move(value);
            e.enabled = enabled;
            e.onTrigger = std::move(onTrigger);
            return e;
        }

        static MenuEntry checkbox(std::string label,
                                  bool checked,
                                  std::function<void(bool)> onToggle = nullptr,
                                  std::string shortcut = "",
                                  bool enabled = true,
                                  std::string value = "")
        {
            MenuEntry e;
            e.kind = Kind::Checkbox;
            e.label = std::move(label);
            e.shortcut = std::move(shortcut);
            e.value = std::move(value);
            e.enabled = enabled;
            e.checked = checked;
            e.onToggle = std::move(onToggle);
            return e;
        }

        static MenuEntry separator()
        {
            MenuEntry e;
            e.kind = Kind::Separator;
            return e;
        }

        static MenuEntry submenu(std::string label,
                                 std::vector<MenuEntry> items,
                                 bool enabled = true,
                                 std::string value = "")
        {
            MenuEntry e;
            e.kind = Kind::Submenu;
            e.label = std::move(label);
            e.value = std::move(value);
            e.enabled = enabled;
            e.children = std::move(items);
            return e;
        }
    };

    /**
     * \class MenuSeparator
     * \brief Horizontal divider line inside a `Menu`.
     *
     * Style tag: `"MenuSeparator"`. Non-interactive and skipped by keyboard navigation.
     */
    class MenuSeparator : public TLayout<MenuSeparator>
    {
    public:
        MenuSeparator();
    };

    /**
     * \class MenuItem
     * \brief Interactive row inside a `Menu` (action, checkable item, or submenu trigger).
     *
     * Style tag: `"MenuItem"`. Uses `.active` class for hover/keyboard highlight
     * and `:checked` pseudo-class for checkable items.
     */
    class MenuItem : public TLayout<MenuItem>
    {
    public:
        explicit MenuItem(std::string label = "",
                          std::string shortcut = "",
                          std::string value = "");

        const std::string &getLabel() const noexcept { return label_; }
        void setLabel(std::string label);

        const std::string &getShortcut() const noexcept { return shortcut_; }
        void setShortcut(std::string shortcut);

        const std::string &getValue() const noexcept { return value_; }
        void setValue(std::string value) { value_ = std::move(value); }

        void setCheckable(bool checkable);
        bool isCheckable() const noexcept { return checkable_; }

        /** \brief Set checked state (auto-enables checkable mode) and optionally notify `onToggle`. */
        void setItemChecked(bool checked, bool notify = false);
        bool isItemChecked() const { return getChecked(); }

        /** \brief `true` if this item owns nested submenu entries. */
        bool hasSubmenu() const;

        /** \brief Access or lazily create the child submenu `Menu`. */
        std::shared_ptr<Menu> ensureSubmenu();

        /** \brief Return the child submenu `Menu`, or `nullptr` if none exists. */
        std::shared_ptr<Menu> submenu() const { return submenu_; }

        /** \brief Convenience: add a nested action item under this item's submenu. */
        std::shared_ptr<MenuItem> addSubItem(std::string label,
                                             std::function<void()> onTrigger = nullptr,
                                             std::string shortcut = "");

        /** \brief Convenience: add a separator under this item's submenu. */
        std::shared_ptr<MenuSeparator> addSubSeparator();

        /** \brief Programmatically trigger this item (fires callbacks and closes menu hierarchy). */
        void trigger();

        std::shared_ptr<Text> labelNode() const { return labelNode_; }
        std::shared_ptr<Text> shortcutNode() const { return shortcutNode_; }

        /** \brief Fired when triggered by click, keyboard, or `trigger()`. */
        std::function<void()> onTriggered;

        /** \brief Fired when a checkable item changes its checked state. */
        std::function<void(bool)> onToggle;

        Layout *contentTarget() override { return submenuStaging_ ? submenuStaging_.get() : this; }

    protected:
        void onBuild() override;

    private:
        friend class Menu;

        void setHighlighted(bool active);
        void syncRowVisuals();

        std::string label_;
        std::string shortcut_;
        std::string value_;
        bool checkable_{false};
        bool highlighted_{false};

        std::shared_ptr<Text> checkNode_;
        std::shared_ptr<Text> labelNode_;
        std::shared_ptr<Text> shortcutNode_;
        std::shared_ptr<Text> arrowNode_;
        std::shared_ptr<Layout> submenuStaging_;
        std::shared_ptr<Menu> submenu_;
        std::weak_ptr<Menu> ownerMenu_;
    };

    /**
     * \class Menu
     * \brief Structured floating menu built on `Popup`, supporting separators,
     *        shortcuts, checkable items, nested submenus, and keyboard navigation.
     *
     * Style tag: `"Menu"`. Can be placed inside a `MenuBar` or used standalone as
     * a context menu (`openAt`, `openBelow`, `openAbove`).
     */
    class Menu : public TLayout<Menu, Popup>
    {
    public:
        explicit Menu(std::string title = "");

        /** \brief Build a `Menu` populated from declarative `MenuEntry` descriptors. */
        static std::shared_ptr<Menu> fromEntries(std::vector<MenuEntry> entries,
                                                 std::string title = "");

        const std::string &getTitle() const noexcept { return title_; }
        void setTitle(std::string title);

        /** \brief Populate/append entries from `MenuEntry` descriptors. */
        void populateEntries(std::vector<MenuEntry> entries);

        /** \brief Append an action `MenuItem` and return it. */
        std::shared_ptr<MenuItem> addItem(std::string label,
                                          std::function<void()> onTrigger = nullptr,
                                          std::string shortcut = "",
                                          std::string value = "");

        /** \brief Append a checkable `MenuItem` and return it. */
        std::shared_ptr<MenuItem> addCheckItem(std::string label,
                                               bool checked,
                                               std::function<void(bool)> onToggle = nullptr,
                                               std::string shortcut = "",
                                               std::string value = "");

        /** \brief Append a `MenuSeparator` and return it. */
        std::shared_ptr<MenuSeparator> addSeparator();

        /** \brief Append a submenu `MenuItem` and return it. */
        std::shared_ptr<MenuItem> addSubmenu(std::string label,
                                             std::vector<MenuEntry> entries = {});

        /** \brief Append an existing `MenuItem` or `MenuSeparator`. */
        void addMenuChild(std::shared_ptr<Layout> child);

        /** \brief Remove all items and close any active submenu. */
        void clearItems();

        /** \brief Direct `MenuItem` children (excluding separators). */
        std::vector<std::shared_ptr<MenuItem>> items() const;

        /** \brief Currently highlighted item index among `items()`, or `-1`. */
        int getHighlightedIndex() const noexcept { return highlightedIndex_; }

        /** \brief Currently open child submenu, or `nullptr`. */
        std::shared_ptr<Menu> activeSubmenu() const { return activeSubmenu_.lock(); }

        void openBelow(std::shared_ptr<Layout> anchor);
        void openAbove(std::shared_ptr<Layout> anchor);
        void openAt(Vec2 screenPos);
        void close();

        /** \brief Close this menu and walk up to close the root menu and `MenuBar` state. */
        void closeHierarchy();

        /** \brief Fired when any leaf item in this menu (or its submenus) is triggered. */
        std::function<void(std::shared_ptr<MenuItem>)> onItemTriggered;

        Layout *contentTarget() override { return itemsHost_ ? itemsHost_.get() : this; }
        Vec2 measure(float parent_w, float parent_h) override;

    protected:
        void onBuild() override;
        void onUpdate(float dt) override;

    private:
        friend class MenuItem;
        friend class MenuBar;

        void syncItems();
        void setHighlightedIndex(int idx);
        void openSubmenuFor(const std::shared_ptr<MenuItem> &item, bool highlightFirst);
        void closeSubmenu();
        bool hasOpenSubmenu() const;
        bool isPointInsideOpenSubmenu(Vec2 p) const;
        void handleItemActivated(const std::shared_ptr<MenuItem> &item, bool invokeOnClick);
        Menu *rootMenu();
        int findNextEnabled(const std::vector<std::shared_ptr<MenuItem>> &list, int from, int dir) const;
        int findEdgeEnabled(const std::vector<std::shared_ptr<MenuItem>> &list, bool first) const;

        std::string title_;
        std::shared_ptr<Layout> itemsHost_;
        std::weak_ptr<Menu> parentMenu_;
        std::weak_ptr<MenuBar> ownerBar_;
        std::weak_ptr<Menu> activeSubmenu_;
        std::weak_ptr<MenuItem> activeSubmenuOwner_;

        int highlightedIndex_{-1};
        bool wasOpen_{false};
        void markKeyConsumed();
        bool childConsumedKeyThisFrame_{false};
    };

    /**
     * \class MenuBar
     * \brief Horizontal application menu bar managing top-level `Menu` dropdowns.
     *
     * Style tag: `"MenuBar"`. Supports click-to-toggle, hover-switching while a
     * menu is open, and `Left`/`Right` keyboard menu switching.
     */
    class MenuBar : public TLayout<MenuBar>
    {
    public:
        MenuBar();

        /** \brief Create, attach, and return a top-level `Menu`. */
        std::shared_ptr<Menu> addMenu(std::string title);

        /** \brief Create, populate, attach, and return a top-level `Menu`. */
        std::shared_ptr<Menu> addMenu(std::string title, std::vector<MenuEntry> entries);

        /** \brief Attach an existing `Menu` to this bar. */
        void addMenu(std::shared_ptr<Menu> menu);

        /** \brief Remove the menu at \p index. */
        bool removeMenu(int index);

        /** \brief Remove all menus and trigger buttons. */
        void clearMenus();

        int menuCount() const;
        std::shared_ptr<Menu> menuAt(int index) const;
        std::shared_ptr<Button> menuButton(int index);

        /** \brief Open the menu at \p index (closing any other open menu). */
        void openMenu(int index, bool highlightFirst = false);

        /** \brief Close whichever menu is currently open. */
        void closeMenus();

        int getOpenMenuIndex() const noexcept { return openIndex_; }
        bool isMenuOpen() const noexcept { return openIndex_ >= 0; }

        std::function<void(int)> onMenuOpened;
        std::function<void(int)> onMenuClosed;

        Vec2 measure(float parent_w, float parent_h) override;

    protected:
        void onUpdate(float dt) override;

    private:
        friend class Menu;

        struct BarEntry
        {
            std::weak_ptr<Menu> menu;
            std::shared_ptr<Button> button;
        };

        std::vector<std::shared_ptr<Menu>> collectMenus() const;
        void syncMenus();
        void applyButtonStates();
        void switchAdjacentMenu(int dir);

        std::vector<BarEntry> entries_;
        int openIndex_{-1};
        int suppressReopenIdx_{-1};
        bool keyConsumedThisFrame_{false};
    };

    /**
     * \brief Convenience factory: create a structured context `Menu` from `MenuEntry` items.
     *
     * Supports separators, shortcuts, checkable items, and nested submenus.
     */
    std::shared_ptr<Menu> ContextMenu(std::vector<MenuEntry> entries);

    /** @} */
} // namespace ZenitUI::UI