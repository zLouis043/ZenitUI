#pragma once

/**
 * \file Text.hpp
 * \brief A read-only text node backed by `UIContext::textEngine`.
 *
 * Wrapping, ellipsis truncation, shaping, and batched rendering are delegated
 * to `TextEngine`. Ellipsis (`text-overflow: ellipsis`) is applied at draw time
 * only, leaving the layout box unaffected.
 */

#include "Common.hpp"
#include "Layout.hpp"

namespace ZenitUI::UI
{

    /** \addtogroup grp_widgets
     *  @{
     */

    /**
     * \class Text
     * \brief A read-only text node.
     *
     * Style tag: `"Text"`. Not interactive. Emits no `:hover` / `:pressed`
     * states — wrap the text in a `Panel` or a `Button` if you need those.
     */
    class Text : public TLayout<Text>
    {
    public:
        /** \brief Construct with initial content. */
        explicit Text(std::string text);

        /** \brief Replace the content. Triggers a re-measure and re-wrap next frame. */
        void setText(std::string new_text);

        /** \brief Current content. */
        const std::string &getText() const { return text; }

        /** \brief Override the font used for measurement and rendering. */
        void setFont(FontHandle f);

        /** \brief Enable or disable word wrapping. */
        void setWrap(bool w);

        /** \brief Whether word wrapping is enabled. */
        bool getWrap() const { return wrap_; }

    protected:
        Vec2 computeIntrinsicSize(float availW, float availH) override;
        void renderContent(float op, const ComputedStyle &style) override;
        void onLayout() override;

    private:
        TextMeasureSpec makeSpec(const ComputedStyle &style) const;
        void ensureLayout(float wrapW, const ComputedStyle &style);

        std::string text;
        FontHandle defaultFont{0};
        bool text_dirty{true};
        bool wrap_{false};
        float cachedFs{-1.0f};
        float cachedSp{-1.0f};
        float cachedWrapW{-2.0f};
        uint32_t cachedFontId{0};
        FontStack cachedFontStack;
        TextDirection cachedDir{TextDirection::Auto};
        std::shared_ptr<const TextLayout> layout_;
    };

    /** \brief Convenience factory: a `Text` node. */
    inline std::shared_ptr<Text> Label(std::string t) { return Text::create(std::move(t)); }
    /** @} */
} // namespace ZenitUI::UI