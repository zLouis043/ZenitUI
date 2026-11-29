#pragma once

/**
 * \file Dropdown.hpp
 * \brief A select-style dropdown with a popup list.
 *
 * The dropdown is a `Vertical` container with two children:
 *  1. A `Button` (class `"dropdown-trigger"`) whose label shows the currently
 *     selected option.
 *  2. A `ScrollView` (portal) that contains one `Label` (class
 *     `"dropdown-item"`) per option.
 *
 * The list is always a portal, so it draws above everything else and is not
 * clipped by ancestors. It is shown / hidden by toggling its `enabled` flag
 * and opacity, and its size is computed dynamically in `arrange` from the
 * available space below the trigger, with automatic flip above if there is
 * not enough room.
 *
 * Interaction:
 *  - Click on the trigger toggles the list.
 *  - Click on an item selects it and closes the list.
 *  - Click outside the trigger and list closes the list.
 *  - Escape closes the list when open and restores previous focus.
 *  - Up / Down navigate options when the dropdown has focus and the list is
 *    open; Down also opens the list from the closed state.
 *  - Enter / Space toggle the list.
 *
 * \note `setSelected` fires `onChange` **even when the index is unchanged**.
 *       This differs from the usual "only fire on change" convention but is
 *       relied upon by some tests (`Dropdown_basic.setSelected_same_value_fires_onChange`).
 */

#include "Common.hpp"
#include "Layout.hpp"
#include "Button.hpp"
#include "Text.hpp"
#include "ScrollView.hpp"

namespace ZenitUI::UI
{
    /** \addtogroup grp_widgets
     *  @{
     */

    /**
     * \class Dropdown
     * \brief A single-select dropdown.
     *
     * Style tag: `"Dropdown"`. Focusable, keyboard-activatable. The list is
     * a portal and stays out of the parent's layout flow.
     */
    class Dropdown : public TLayout<Dropdown>
    {
    public:
        /**
         * \brief Construct with options and an initial selection.
         * \param options  List of option strings.
         * \param selected Initially selected index. Values outside the valid
         *                 range are clamped to `0` on the first `setSelected`
         *                 call — the constructor itself does not validate.
         */
        Dropdown(std::vector<std::string> options, int selected = 0);

        /** \brief Currently selected index. */
        int getSelected() const { return selected; }

        /** \brief Currently selected option string, or empty if none. */
        const std::string &getSelectedText() const;

        /** \brief Current option list. */
        const std::vector<std::string> &getOptions() const { return options; }

        /** \brief Replace the option list at runtime and rebuild the popup items. */
        void setOptions(std::vector<std::string> newOptions, int newSelected = 0, bool fireChange = false);

        /** \brief Select the option at \p idx. */
        void setSelected(int idx, bool fireChange = true);

        /**
         * \brief Select the first option whose label equals \p value.
         * \return `true` if found.
         */
        bool setSelectedByText(const std::string &value, bool fireChange = false);

        /** \brief `true` while the option list is visible. */
        bool getOpen() const { return isOpen; }

        /**
         * \brief Open or close the option list.
         *
         * No-op if \p o matches the current state. Fires `onOpenChanged`.
         */
        void setOpen(bool o);

        /** \brief Fired when an item is selected. Second argument is the option text. */
        std::function<void(int, const std::string &)> onChange;
        /** \brief Fired when the list is opened or closed. */
        std::function<void(bool)> onOpenChanged;

    protected:
        void onEnabledChanged(bool nowEnabled) override;
        void onUpdate(float dt) override;
        void onBuild() override;
        void arrange(Rect space) override;
        void translateSubtree(float dx, float dy) override;

    private:
        std::vector<std::string> options;
        int selected{0};
        bool isOpen{false};
        std::shared_ptr<Button> button;
        std::shared_ptr<ScrollView> listContainer;
        std::weak_ptr<Layout> prevFocus_;

        void toggleOpen();
        void closeInternal(bool restoreFocus);
        void applyOpenState();
        void rebuildList();
        void positionList(float scrollX, float scrollY);
        void refreshButtonText();
        void updateListStyles();
    };
    /** @} */
} // namespace ZenitUI::UI