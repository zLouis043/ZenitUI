#pragma once

#include "TextEngine.hpp"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string_view>
#include <vector>

namespace ZenitUI::detail
{
    struct BidiRunSpan
    {
        size_t offset{0}; // Byte offset relative to paragraph start.
        size_t length{0}; // Byte length.
        bool rtl{false};
    };

    struct FontFaceMetrics
    {
        int unitsPerEm{1000};
        int ascender{800};
        int descender{-200};
        int height{1000};
    };

    struct RasterizedGlyph
    {
        int width{0};
        int height{0};
        int bitmapLeft{0}; // Bearing X in (possibly horizontally oversampled) physical px.
        int bitmapTop{0};  // Bearing Y upward from baseline in physical px.
        int pitch{0};
        const uint8_t *pixels{nullptr}; // 8-bit grayscale coverage; valid until next rasterizeGlyph call.
    };

    /**
     * Internal text-shaping, Bidi, and glyph-rasterization backend.
     * Exactly one of `TextBackendFull.cpp` or `TextBackendLite.cpp` is compiled
     * into `ZenitUI` according to `ZENITUI_TEXT_BACKEND`.
     */
    class TextBackend
    {
    public:
        struct Impl;

        class BidiParagraph
        {
        public:
            BidiParagraph();
            ~BidiParagraph();
            BidiParagraph(BidiParagraph &&) noexcept;
            BidiParagraph &operator=(BidiParagraph &&) noexcept;
            BidiParagraph(const BidiParagraph &) = delete;
            BidiParagraph &operator=(const BidiParagraph &) = delete;

            bool isRtl() const noexcept { return isRtl_; }
            void collectLineRuns(size_t relStart, size_t relLen, std::vector<BidiRunSpan> &out) const;

        private:
            friend class TextBackend;
            struct State;
            std::unique_ptr<State> state_;
            bool isRtl_{false};
        };

        TextBackend();
        ~TextBackend();

        TextBackend(const TextBackend &) = delete;
        TextBackend &operator=(const TextBackend &) = delete;

        bool loadFont(uint32_t fontId,
                      std::string_view name,
                      std::vector<uint8_t> &&data,
                      FontFaceMetrics &outMetrics);

        void unloadFont(uint32_t fontId);

        BidiParagraph analyzeParagraph(std::string_view para, TextDirection dir) const;

        static TextDirection detectDirection(std::string_view text);

        // Appends shaped glyphs for one visual run (called only when fontChain is non-empty).
        void shapeRun(std::string_view para,
                      size_t paraBaseByte,
                      const BidiRunSpan &run,
                      const std::vector<uint32_t> &fontChain,
                      float fontSize,
                      std::vector<ShapedGlyph> &outGlyphs) const;

        bool rasterizeGlyph(uint32_t fontId,
                            uint32_t glyphId,
                            uint16_t pixelSize,
                            uint8_t subpixelPhase,
                            RasterizedGlyph &out) const;

    private:
        std::unique_ptr<Impl> impl_;
    };
} // namespace ZenitUI::detail