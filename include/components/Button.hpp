#pragma once

/**
 * \file Button.hpp
 * \brief A clickable button with an optional text label.
 *
 * The visual is delegated to the base `Panel` (background, border, radius,
 * shadow all come from `Panel` / `Button` theme rules). The button tracks its
 * `Text` label child via a `weak_ptr` fallback scan, so placing icons or other
 * children before the label does not break `text()` or `setText()`.
 */

#include "Common.hpp"
#include "Layout.hpp"
#include "Text.hpp"
#include "Layouts.hpp"

namespace ZenitUI::UI
{
    /** \addtogroup grp_widgets
     *  @{
     */

    /**
     * \class Button
     * \brief A push button.
     *
     * Style tag: `"Button"`. Inherits from `Panel` so it shares its raycast and
     * chrome behaviour. Keyboard-activatable (`Enter` / `Space` fire `onClick`).
     */
    class Button : public TLayout<Button, Panel>
    {
    public:
        /**
         * \brief Construct a button with the given click handler.
         * \param cb Handler fired on click. May be empty; `setText` can still be
         *           used to add a label later.
         */
        Button(std::function<void()> cb)
        {
            onClick = std::move(cb);
            setInteractive(true);
            setFocusable(true);
            setKeyboardActivates(true);
            setStyleTag("Button");
            getInlineDefaults().alignItems = Align::Center;
            getInlineDefaults().cursor = CursorShape::Pointer;
        }

        /** \brief Return the current label text, or `""` if no `Text` child exists. */
        std::string text() const
        {
            auto t = labelChild();
            return t ? t->getText() : std::string{};
        }

        /**
         * \brief Update the label text, creating a `"btn-text"` `Text` child if none exists.
         */
        void setText(const std::string &s)
        {
            if (auto t = labelChild())
            {
                t->setText(s);
                return;
            }
            auto lbl = Label(s)->cls("btn-text");
            label_ = lbl;
            addChild(std::move(lbl));
        }

    private:
        std::shared_ptr<Text> labelChild() const
        {
            if (auto cached = label_.lock())
            {
                if (cached->getParent().get() == this)
                    return cached;
                label_.reset();
            }
            for (const auto &c : children)
            {
                if (auto t = std::dynamic_pointer_cast<Text>(c))
                {
                    label_ = t;
                    return t;
                }
            }
            return nullptr;
        }

        mutable std::weak_ptr<Text> label_;
    };

    /**
     * \brief Convenience factory: a `Button` with a `Text` label and a click handler.
     */
    inline std::shared_ptr<Button> Btn(std::string text, std::function<void()> cb = nullptr)
    {
        auto b = Button::create(std::move(cb));
        b->setText(text);
        return b;
    }
    /** @} */
} // namespace ZenitUI::UI