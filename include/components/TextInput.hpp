#pragma once

/**
 * \file TextInput.hpp
 * \brief A single-line UTF-8 editable text field backed by `UIContext::textEngine`.
 */

#include "Common.hpp"
#include "Layout.hpp"

#include <deque>

namespace ZenitUI::UI
{
    /** \addtogroup grp_widgets
     *  @{
     */

    /**
     * \class TextInput
     * \brief A single-line text editor.
     *
     * Style tag: `"TextInput"`. Focusable, interactive. Parts: `::selection`,
     * `::cursor`, `::placeholder`.
     */
    class TextInput : public TLayout<TextInput>
    {
    public:
        /**
         * \brief Construct with initial text.
         * \param initial Initial content. The cursor is placed at the end.
         */
        TextInput(std::string initial = "");

        /** \brief Replace the content, snap cursor to a valid UTF-8 boundary, clear selection, and save undo history. */
        void setText(std::string t);
        /** \brief Current content. */
        const std::string &getText() const { return text; }
        /** \brief Reset to empty content. */
        void clear() { setText(""); }

        /** \brief Placeholder shown when body is empty. */
        void setPlaceholder(std::string p);
        /** \brief Current placeholder text. */
        const std::string &getPlaceholder() const { return placeholder; }
        /** \brief Enable or disable multi-line wrapping for the placeholder. */
        void setPlaceholderWrap(bool w);
        /** \brief `true` if placeholder wrapping is enabled. */
        bool getPlaceholderWrap() const { return placeholderWrap; }

        /** \brief Current cursor position in bytes from the start. */
        int getCursorPos() const { return cursorPos; }
        /** \brief Move the cursor (clamped and snapped to a valid UTF-8 boundary); clears selection. */
        void setCursorPos(int pos);

        const std::string &getCompositionText() const noexcept { return compositionText_; }
        int getCompositionCursor() const noexcept { return compositionCursor_; }
        bool isComposing() const noexcept { return !compositionText_.empty(); }

        /** \brief Override the font used for measurement and rendering. */
        void setFont(FontHandle f);

        /** \brief Fired on every content change (typing, paste, delete, cut, undo, redo). */
        std::function<void(const std::string &)> onTextChanged;
        /** \brief Fired on Enter; the field loses focus immediately after. */
        std::function<void(const std::string &)> onSubmit;

        static constexpr const char *PART_SELECTION = "selection";
        static constexpr const char *PART_PLACEHOLDER = "placeholder";
        static constexpr const char *PART_CURSOR = "cursor";

    protected:
        Vec2 computeIntrinsicSize(float availW, float availH) override;
        void onEnabledChanged(bool nowEnabled) override;
        void onUpdate(float dt) override;
        void renderContent(float op, const ComputedStyle &style) override;

    private:
        TextMeasureSpec makeSpec(const ComputedStyle &style, float lineHeight = 0.0f) const;
        int cursorIndexFromX(float localX);

        struct HistoryState
        {
            std::string text;
            int cursorPos;
        };
        std::deque<HistoryState> undoStack;
        std::deque<HistoryState> redoStack;

        void saveHistory();
        void undo();
        void redo();
        void selectWordAtCursor();

        std::string text;
        std::string placeholder;
        bool placeholderWrap{false};
        int cursorPos{0};
        int selectionStart{-1};
        std::string compositionText_;
        int compositionCursor_{0};
        int compositionSelLen_{0};
        bool hasFocusCache{false};
        float cursorBlink{0.0f};
        float scrollX{0.0f};
        FontHandle defaultFont{0};

        int clickCount{0};
        double lastClickTime{0.0};

        struct RepeatState
        {
            float holdTime{0.0f};
            float nextFireTime{0.0f};
        };
        std::unordered_map<int, RepeatState> repeatStates;
    };
    /** @} */
} // namespace ZenitUI::UI