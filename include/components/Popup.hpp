#pragma once

/**
 * \file Popup.hpp
 * \brief An anchored floating panel with close-on-outside and close-on-Escape.
 *
 * A `Popup` is a `Panel` subclass that:
 *  - sets `portal = true` (draws and hit-tests above everything else);
 *  - is hidden by default (`enabled = false`, `opacity = 0`);
 *  - on open, sizes itself to its content's measured size and positions
 *    itself adjacent to an anchor widget (or at a screen position);
 *  - auto-flips above / below the anchor when there is not enough room;
 *  - closes itself on outside-click or Escape when configured to do so.
 */

#include "Common.hpp"
#include "Layout.hpp"
#include "Layouts.hpp"

namespace ZenitUI::UI
{
    /** \addtogroup grp_widgets
     *  @{
     */

    /**
     * \class Popup
     * \brief A floating, anchored panel.
     *
     * Style tag: `"Popup"`. Portal by default. Content is whatever you pass
     * to `setContent`.
     */
    class Popup : public TLayout<Popup, Panel>
    {
    public:
        Popup();

        /**
         * \brief Set the popup's content. Replaces any previous content.
         */
        void setContent(std::shared_ptr<Layout> content);

        /** \brief Open the popup just below \p anchor. */
        void openBelow(std::shared_ptr<Layout> anchor);

        /** \brief Open the popup just above \p anchor (auto-flips below if clipped). */
        void openAbove(std::shared_ptr<Layout> anchor);

        /** \brief Open the popup at an absolute screen position. */
        void openAt(Vec2 screenPos);

        /** \brief Close the popup if open, fading out and firing `onClose`. */
        void close();

        /** \brief `true` while the popup is visible. */
        bool isOpen() const { return isOpen_; }

        bool closeOnClickOutside{true}; ///< Close on any button press outside the popup.
        bool closeOnScrollOutside{true}; ///< Close on any scroll happening outside the popup.
        bool closeOnEscape{true};       ///< Close on Escape.
        float offsetBelow{4.0f};        ///< Gap between the anchor and the popup.
        std::function<void()> onOpen;   ///< Fired after `open*`.
        std::function<void()> onClose;  ///< Fired after `close`.

        /** \brief No-op: the popup owns its rect via `onUpdate`. */
        void arrange(Rect) override {}

    protected:
        void onBuild() override;
        void onUpdate(float dt) override;

    private:
        std::shared_ptr<Layout> content_;
        std::weak_ptr<Layout> anchor_;
        std::weak_ptr<Layout> prevFocus_;
        Vec2 pos_{0.0f, 0.0f};
        bool isOpen_{false};
        bool above_{false};
        bool suppressOutsideClickThisFrame_{false};

        void openInternal();
        void closeInternal(bool restoreFocus);
        Vec2 computePopupSize();
    };

    /**
     * \brief Convenience factory: a vertical context menu popup.
     *
     * Each item is a full-width, left-aligned button. Clicking an item
     * closes the popup and fires its callback.
     *
     * \param items List of (label, callback) pairs.
     */
    std::shared_ptr<Popup> ContextMenu(
        std::vector<std::pair<std::string, std::function<void()>>> items);
    /** @} */
} // namespace ZenitUI::UI