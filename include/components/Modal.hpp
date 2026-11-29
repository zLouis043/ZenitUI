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
         * Fires `onShow`. Note: this does not request focus; if the modal is
         * meant to be modal-with-focus, add a focusable child and call
         * `context()->requestFocus(child)` in `onShow`.
         */
        void show();

        /**
         * \brief Hide the modal: fade out, play the intro animation in reverse.
         *
         * Fires `onHide`. The modal is disabled (which releases focus and
         * pointer capture if held) after the fade-out begins.
         */
        void hide();

        /**
         * \brief Return the internal content panel (`VStack` with class `"modal-content"`).
         */
        Layout *contentTarget() override;

        /** \brief Fired after `show()`. */
        std::function<void()> onShow;
        /** \brief Fired after `hide()`. */
        std::function<void()> onHide;

    protected:
        void onBuild() override;

        std::shared_ptr<Layout> content;
    };
    /** @} */
} // namespace ZenitUI::UI