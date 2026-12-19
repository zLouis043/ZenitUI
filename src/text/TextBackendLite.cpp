#include "text/TextBackend.hpp"
#include "Utf8.hpp"
#include "Logger.hpp"

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#elif defined(_MSC_VER)
#pragma warning(push, 0)
#endif

#define STBTT_STATIC
#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#elif defined(_MSC_VER)
#pragma warning(pop)
#endif

#include <algorithm>
#include <cmath>
#include <cstring>
#include <unordered_map>

namespace ZenitUI::detail
{
    namespace
    {
        struct LiteFontRecord
        {
            std::string name;
            std::vector<uint8_t> data; // Immutable while stbtt_fontinfo references it.
            stbtt_fontinfo info{};
        };
    } // namespace

    // ---- BidiParagraph (LTR-only deterministic fallback in lite mode) ----

    struct TextBackend::BidiParagraph::State
    {
    };

    TextBackend::BidiParagraph::BidiParagraph() = default;
    TextBackend::BidiParagraph::~BidiParagraph() = default;
    TextBackend::BidiParagraph::BidiParagraph(BidiParagraph &&) noexcept = default;
    TextBackend::BidiParagraph &TextBackend::BidiParagraph::operator=(BidiParagraph &&) noexcept = default;

    void TextBackend::BidiParagraph::collectLineRuns(size_t relStart,
                                                     size_t relLen,
                                                     std::vector<BidiRunSpan> &out) const
    {
        out.clear();
        if (relLen > 0)
            out.push_back({relStart, relLen, false});
    }

    // ---- TextBackend::Impl ----

    struct TextBackend::Impl
    {
        std::unordered_map<uint32_t, std::unique_ptr<LiteFontRecord>> fonts;
        mutable std::vector<uint8_t> bitmapScratch;
        mutable bool warnedRtlFallback{false};

        LiteFontRecord *findFont(uint32_t id) const
        {
            auto it = fonts.find(id);
            return it != fonts.end() ? it->second.get() : nullptr;
        }
    };

    TextBackend::TextBackend() : impl_(std::make_unique<Impl>()) {}
    TextBackend::~TextBackend() = default;

    bool TextBackend::loadFont(uint32_t fontId,
                               std::string_view name,
                               std::vector<uint8_t> &&data,
                               FontFaceMetrics &outMetrics)
    {
        if (data.empty())
            return false;

        auto rec = std::make_unique<LiteFontRecord>();
        rec->name = std::string(name);
        rec->data = std::move(data);

        const int offset = stbtt_GetFontOffsetForIndex(rec->data.data(), 0);
        if (offset < 0 || !stbtt_InitFont(&rec->info, rec->data.data(), offset))
        {
            logError("TextEngine", "", 0, 0, "stb_truetype failed to parse font '" + rec->name + "'");
            return false;
        }

        int ascent = 0, descent = 0, lineGap = 0;
        stbtt_GetFontVMetrics(&rec->info, &ascent, &descent, &lineGap);

        const float scaleOnePx = stbtt_ScaleForMappingEmToPixels(&rec->info, 1.0f);
        const int upem = (scaleOnePx > 1e-6f)
                             ? std::max(1, static_cast<int>(std::lround(1.0f / scaleOnePx)))
                             : std::max(1, ascent - descent);

        outMetrics.unitsPerEm = upem;
        outMetrics.ascender = ascent;
        outMetrics.descender = descent;
        outMetrics.height = ascent - descent + lineGap;

        impl_->fonts.emplace(fontId, std::move(rec));
        return true;
    }

    void TextBackend::unloadFont(uint32_t fontId)
    {
        impl_->fonts.erase(fontId);
    }

    TextBackend::BidiParagraph TextBackend::analyzeParagraph(std::string_view /*para*/, TextDirection dir) const
    {
        if (dir == TextDirection::RTL && !impl_->warnedRtlFallback)
        {
            impl_->warnedRtlFallback = true;
            logWarn("TextEngine", "", 0, 0,
                    "TextDirection::RTL requested under ZENITUI_TEXT_BACKEND=lite; "
                    "falling back to deterministic LTR shaping. Rebuild with "
                    "-DZENITUI_TEXT_BACKEND=full for UAX #9 Bidi/RTL support.");
        }
        BidiParagraph out;
        out.isRtl_ = false;
        return out;
    }

    TextDirection TextBackend::detectDirection(std::string_view /*text*/)
    {
        return TextDirection::LTR;
    }

    void TextBackend::shapeRun(std::string_view para,
                               size_t paraBaseByte,
                               const BidiRunSpan &br,
                               const std::vector<uint32_t> &fontChain,
                               float fontSize,
                               std::vector<ShapedGlyph> &outGlyphs) const
    {
        if (br.length == 0 || br.offset >= para.size() || fontChain.empty())
            return;

        const float fs = std::max(1.0f, fontSize);
        const size_t runStart = br.offset;
        const size_t runEnd = std::min(para.size(), br.offset + br.length);

        auto pickFontAndGlyph = [&](uint32_t cp, uint32_t &outFontId, int &outGid) -> LiteFontRecord *
        {
            for (uint32_t fid : fontChain)
            {
                auto *rec = impl_->findFont(fid);
                if (!rec)
                    continue;
                const int gid = stbtt_FindGlyphIndex(&rec->info, static_cast<int>(cp));
                if (gid != 0)
                {
                    outFontId = fid;
                    outGid = gid;
                    return rec;
                }
            }
            outFontId = fontChain.front();
            auto *fallbackRec = impl_->findFont(outFontId);
            outGid = fallbackRec ? stbtt_FindGlyphIndex(&fallbackRec->info, static_cast<int>(cp)) : 0;
            return fallbackRec;
        };

        uint32_t prevFontId = 0;
        int prevGid = 0;
        float prevScale = 0.0f;
        bool hasPrev = false;

        size_t pos = runStart;
        while (pos < runEnd)
        {
            const size_t clusterStart = pos;
            const size_t clusterEnd = std::min(runEnd, Utf8::nextCluster(para, clusterStart));

            size_t cpPos = clusterStart;
            while (cpPos < clusterEnd)
            {
                uint32_t cp = 0;
                const size_t advBytes = Utf8::decode(para, cpPos, cp);
                cpPos += std::max<size_t>(1, advBytes);

                uint32_t chosenFont = 0;
                int gid = 0;
                LiteFontRecord *rec = pickFontAndGlyph(cp, chosenFont, gid);
                if (!rec)
                    continue;

                const float scale = stbtt_ScaleForMappingEmToPixels(&rec->info, fs);
                if (hasPrev && prevFontId == chosenFont && !outGlyphs.empty())
                {
                    const int kern = stbtt_GetGlyphKernAdvance(&rec->info, prevGid, gid);
                    if (kern != 0)
                        outGlyphs.back().xAdvance += static_cast<float>(kern) * prevScale;
                }

                int advanceW = 0;
                int lsb = 0;
                stbtt_GetGlyphHMetrics(&rec->info, gid, &advanceW, &lsb);

                ShapedGlyph g;
                g.fontId = chosenFont;
                g.glyphId = static_cast<uint32_t>(gid);
                g.cluster = static_cast<uint32_t>(paraBaseByte + clusterStart);
                g.clusterEnd = static_cast<uint32_t>(paraBaseByte + clusterEnd);
                g.xAdvance = static_cast<float>(advanceW) * scale;
                g.xOffset = 0.0f;
                g.yOffset = 0.0f;
                g.rtl = false;
                outGlyphs.push_back(g);

                prevFontId = chosenFont;
                prevGid = gid;
                prevScale = scale;
                hasPrev = true;
            }

            pos = clusterEnd;
        }
    }

    bool TextBackend::rasterizeGlyph(uint32_t fontId,
                                     uint32_t glyphId,
                                     uint16_t pixelSize,
                                     uint8_t subpixelPhase,
                                     RasterizedGlyph &out) const
    {
        auto *rec = impl_->findFont(fontId);
        if (!rec)
            return false;

        const float scale = stbtt_ScaleForMappingEmToPixels(&rec->info, static_cast<float>(pixelSize));
        const float shiftX = static_cast<float>(subpixelPhase & 3u) * 0.25f;

        int ix0 = 0, iy0 = 0, ix1 = 0, iy1 = 0;
        stbtt_GetGlyphBitmapBoxSubpixel(&rec->info, static_cast<int>(glyphId), scale, scale, shiftX, 0.0f, &ix0, &iy0, &ix1, &iy1);

        const int bw = std::max(0, ix1 - ix0);
        const int bh = std::max(0, iy1 - iy0);
        out.width = bw;
        out.height = bh;
        out.bitmapLeft = ix0;
        out.bitmapTop = -iy0; // FreeType convention: positive upward from baseline.
        out.pitch = bw;

        if (bw == 0 || bh == 0)
        {
            out.pixels = nullptr;
            return true;
        }

        impl_->bitmapScratch.assign(static_cast<size_t>(bw) * static_cast<size_t>(bh), 0u);
        stbtt_MakeGlyphBitmapSubpixel(&rec->info,
                                      impl_->bitmapScratch.data(),
                                      bw,
                                      bh,
                                      bw,
                                      scale,
                                      scale,
                                      shiftX,
                                      0.0f,
                                      static_cast<int>(glyphId));
        out.pixels = impl_->bitmapScratch.data();
        return true;
    }
} // namespace ZenitUI::detail