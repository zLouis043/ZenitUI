#pragma once

/**
 * \file Tooltip.hpp
 * \brief A hover-triggered floating label.
 *
 * Tooltips are created with `Tooltip::attach(owner, text, delay)`: the
 * returned tooltip is added as a child of \p owner but behaves as a portal,
 * so it draws above everything and does not affect the owner's layout. On
 * hover-enter the tooltip counts down `showDelay`; if the pointer is still
 * over the owner when the timer expires, the tooltip fades in. On
 * hover-exit, it hides immediately.
 */

#include "Common.hpp"
#include "Layout.hpp"
#include "Layouts.hpp"

namespace ZenitUI::UI
{
    /** \addtogroup grp_widgets
     *  @{
     */

    class Text;

    /**
     * \class Tooltip
     * \brief A portal-based hover label.
     *
     * Style tag: `"Tooltip"`. Portal by default. Not interactive, does not
     * block raycast. `arrange()` is a no-op; the tooltip positions itself via
     * `onUpdate` once the label has been measured.
     */
    class Tooltip : public TLayout<Tooltip, Panel>
    {
    public:
        /**
         * \brief Construct a tooltip with the given text.
         * \note Use `Tooltip::attach` unless you are managing the anchor and
         *       parenting manually.
         */
        explicit Tooltip(std::string text);

        /**
         * \brief Attach a tooltip to \p owner.
         *
         * \param owner      Node to attach to. Must be non-null.
         * \param text       Text to display.
         * \param showDelay  Seconds the pointer must remain over the owner
         *                   before the tooltip appears.
         * \return The created tooltip, for further customization.
         */
        static std::shared_ptr<Tooltip> attach(std::shared_ptr<Layout> owner,
                                               std::string text,
                                               float showDelay = 0.4f);

        void setText(std::string text);
        const std::string &getText() const { return text_; }

        /** \brief Change the anchor (advanced). */
        void setAnchor(std::weak_ptr<Layout> a) { anchor_ = std::move(a); }
        /** \brief Change the delay in seconds before the tooltip appears. */
        void setShowDelay(float s) { showDelay_ = s; }

        /** \brief Begin the countdown to show. Idempotent while hovering. */
        void show();
        /** \brief Hide immediately and cancel any pending countdown. */
        void hide();

        /** \brief No-op: the tooltip owns its rect via `onUpdate`. */
        void arrange(Rect) override {}

    protected:
        void onBuild() override;
        void onUpdate(float dt) override;

    private:
        std::string text_;
        std::weak_ptr<Text> label_;
        std::weak_ptr<Layout> anchor_;
        float showDelay_{0.4f};
        float timer_{0.0f};
        bool hovering_{false};
        bool visible_{false};

        void setTargetOpacity(float op);
    };
    /** @} */
} // namespace ZenitUI::UI