#pragma once

/**
 * \file Modal.hpp
 * \brief A full-screen overlay with an animated content panel.
 *
 * `Modal` is a `Stack` that covers the screen (once sized to `100%` by the
 * caller), paints a semi-transparent black backdrop, and hosts a single
 * content panel in its `content` slot. Show / hide animate both the backdrop
 * opacity (via inline style transition) and a slide-in of the content (via
 * an imperative `UIAnimation` named `"Intro"`).
 */

#include "Common.hpp"
#include "Layout.hpp"

namespace ZenitUI::UI
{
    /** \addtogroup grp_widgets
     *  @{
     */

    /**
     * \class Modal
     * \brief A backdrop + content overlay.
     *
     * Style tag: `"Modal"`. Content slot: `contentTarget()` returns the
     * internal `content` VStack, so children added via `ZMarkup::create_impl`
     * are reparented into it automatically.
     */
    class Modal : public TLayout<Modal>
    {
    public:
        Modal();

        /**
         * \brief Show the modal: enable, fade in, play the intro animation.
         *
         * Fires `onShow`. Saves the previously focused external node so it can
         * be restored when the modal closes.
         */
        void show();

        /**
         * \brief Hide the modal: fade out, play the intro animation in reverse.
         *
         * Fires `onHide`, disables the modal, and restores previous focus if
         * focus was still inside the modal (or cleared).
         */
        void hide();

        /** \brief `true` while the modal is open. */
        bool isOpen() const { return isOpen_; }

        /**
         * \brief Return the internal content panel (`VStack` with class `"modal-content"`).
         */
        Layout *contentTarget() override;

        bool closeOnEscape{true}; ///< Close when Escape is pressed while open.
        bool closeOnBackdropClick{true}; ///< Close when clicking the backdrop outside content children.

        /** \brief Fired after `show()`. */
        std::function<void()> onShow;
        /** \brief Fired after `hide()`. */
        std::function<void()> onHide;

    protected:
        void onBuild() override;
        void onUpdate(float dt) override;

        std::shared_ptr<Layout> content;

    private:
        bool isOpen_{false};
        bool backdropPressArmed_{false};
        bool ignoreCurrentPress_{false};
        std::weak_ptr<Layout> prevFocus_;
    };
    /** @} */
} // namespace ZenitUI::UI