#pragma once

/**
 * \file TextArea.hpp
 * \brief A multi-line UTF-8 editable text area backed by `UIContext::textEngine`.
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
     * \class TextArea
     * \ingroup grp_widgets
     * \brief A multi-line UTF-8 text editor.
     *
     * Style tag: `"TextArea"`. Interactive and focusable.
     * Styleable parts: `::placeholder`, `::selection`, `::cursor`.
     */
    class TextArea : public TLayout<TextArea>
    {
    public:
        TextArea(std::string initial = "", int rows = 3);

        void setText(std::string t);
        const std::string &getText() const { return text; }
        void clear() { setText(""); }

        int getCursorPos() const { return cursorPos; }
        void setCursorPos(int pos);

        const std::string &getCompositionText() const noexcept { return compositionText_; }
        int getCompositionCursor() const noexcept { return compositionCursor_; }
        bool isComposing() const noexcept { return !compositionText_.empty(); }

        void setPlaceholder(std::string p);
        const std::string &getPlaceholder() const { return placeholder; }

        void setPlaceholderWrap(bool w);
        bool getPlaceholderWrap() const { return placeholderWrap_; }

        void setRows(int r);
        int getRows() const { return rows_; }

        void setFont(FontHandle f);

        std::function<void(const std::string &)> onTextChanged;

        static constexpr const char *PART_SELECTION = "selection";
        static constexpr const char *PART_PLACEHOLDER = "placeholder";
        static constexpr const char *PART_CURSOR = "cursor";

    protected:
        Vec2 computeIntrinsicSize(float availW, float availH) override;
        void onEnabledChanged(bool nowEnabled) override;
        void onUpdate(float dt) override;
        void renderContent(float op, const ComputedStyle &style) override;

    private:
        TextMeasureSpec makeSpec(const ComputedStyle &style) const;
        void ensureLines(float availW, const ComputedStyle &style);
        void ensurePlaceholderLines(float availW, const ComputedStyle &style);
        int cursorIndexFromPos(float localX, float localY, float pl, float pt) const;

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
        bool placeholderWrap_{true};
        bool placeholder_dirty{true};
        float lastPhWrapW{-1.0f};
        float lastPhFontSize{-1.0f};
        float lastPhLetterSpacing{-1.0f};
        uint32_t lastPhFontId{0};
        FontStack lastPhFontStack;
        std::shared_ptr<const TextLayout> placeholderLayout_;

        int rows_{3};
        int cursorPos{0};
        int selectionStart{-1};
        std::string compositionText_;
        std::string displayText_;
        int compositionCursor_{0};
        int compositionSelLen_{0};
        bool text_dirty{true};
        bool hasFocusCache{false};
        float cursorBlink{0.0f};
        float scrollY{0.0f};
        float lastWrapW{-1.0f};
        float lastFontSize{-1.0f};
        float lastLetterSpacing{-1.0f};
        uint32_t lastFontId{0};
        FontStack lastFontStack;
        FontHandle defaultFont{0};
        TextDirection lastDir{TextDirection::Auto};
        TextDirection lastPhDir{TextDirection::Auto};

        std::shared_ptr<const TextLayout> textLayout_;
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