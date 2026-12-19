#include "text/TextBackend.hpp"
#include "Utf8.hpp"
#include "Logger.hpp"

#include <ft2build.h>
#include FT_FREETYPE_H

#include <hb.h>
#include <hb-ot.h>

extern "C"
{
#if __has_include(<SheenBidi/SheenBidi.h>)
#include <SheenBidi/SheenBidi.h>
#else
#include <SheenBidi.h>
#endif
}

#include <algorithm>
#include <cmath>
#include <unordered_map>

namespace ZenitUI::detail
{
    namespace
    {
        struct FullFontRecord
        {
            std::string name;
            std::vector<uint8_t> data; // Immutable while FT/HB reference it.
            FT_Face ftFace{nullptr};
            hb_face_t *hbFace{nullptr};
            hb_font_t *hbFont{nullptr};
        };

        void destroyFullFont(FullFontRecord &rec)
        {
            if (rec.hbFont)
            {
                hb_font_destroy(rec.hbFont);
                rec.hbFont = nullptr;
            }
            if (rec.hbFace)
            {
                hb_face_destroy(rec.hbFace);
                rec.hbFace = nullptr;
            }
            if (rec.ftFace)
            {
                FT_Done_Face(rec.ftFace);
                rec.ftFace = nullptr;
            }
            rec.data.clear();
        }

        SBLevel toSbBaseLevel(TextDirection dir) noexcept
        {
            if (dir == TextDirection::LTR)
                return 0;
            if (dir == TextDirection::RTL)
                return 1;
            return SBLevelDefaultLTR;
        }
    } // namespace

    // ---- BidiParagraph ----

    struct TextBackend::BidiParagraph::State
    {
        SBAlgorithmRef algo{nullptr};
        SBParagraphRef para{nullptr};

        ~State()
        {
            if (para)
                SBParagraphRelease(para);
            if (algo)
                SBAlgorithmRelease(algo);
        }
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
        if (relLen == 0)
            return;

        if (state_ && state_->para)
        {
            if (SBLineRef sbLine = SBParagraphCreateLine(
                    state_->para,
                    static_cast<SBUInteger>(relStart),
                    static_cast<SBUInteger>(relLen)))
            {
                const SBUInteger rc = SBLineGetRunCount(sbLine);
                const SBRun *raw = SBLineGetRunsPtr(sbLine);
                out.reserve(static_cast<size_t>(rc));
                for (SBUInteger i = 0; i < rc; ++i)
                {
                    out.push_back({static_cast<size_t>(raw[i].offset),
                                   static_cast<size_t>(raw[i].length),
                                   (raw[i].level & 1u) != 0});
                }
                SBLineRelease(sbLine);
            }
        }

        if (out.empty())
            out.push_back({relStart, relLen, isRtl_});
    }

    // ---- TextBackend::Impl ----

    struct TextBackend::Impl
    {
        FT_Library ftLib{nullptr};
        hb_buffer_t *hbBuf{nullptr};
        std::unordered_map<uint32_t, std::unique_ptr<FullFontRecord>> fonts;

        Impl()
        {
            if (FT_Init_FreeType(&ftLib) != 0)
            {
                ftLib = nullptr;
                logError("TextEngine", "", 0, 0, "FT_Init_FreeType failed");
            }
            hbBuf = hb_buffer_create();
        }

        ~Impl()
        {
            for (auto &[id, rec] : fonts)
            {
                if (rec)
                    destroyFullFont(*rec);
            }
            fonts.clear();
            if (hbBuf)
            {
                hb_buffer_destroy(hbBuf);
                hbBuf = nullptr;
            }
            if (ftLib)
            {
                FT_Done_FreeType(ftLib);
                ftLib = nullptr;
            }
        }

        FullFontRecord *findFont(uint32_t id) const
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
        if (!impl_->ftLib || data.empty())
            return false;

        auto rec = std::make_unique<FullFontRecord>();
        rec->name = std::string(name);
        rec->data = std::move(data);

        if (FT_New_Memory_Face(impl_->ftLib,
                               rec->data.data(),
                               static_cast<FT_Long>(rec->data.size()),
                               0,
                               &rec->ftFace) != 0 ||
            !rec->ftFace)
        {
            logError("TextEngine", "", 0, 0, "FreeType failed to parse font '" + rec->name + "'");
            return false;
        }

        hb_blob_t *blob = hb_blob_create(
            reinterpret_cast<const char *>(rec->data.data()),
            static_cast<unsigned int>(rec->data.size()),
            HB_MEMORY_MODE_READONLY,
            nullptr,
            nullptr);
        rec->hbFace = hb_face_create(blob, 0);
        hb_blob_destroy(blob);

        if (!rec->hbFace)
        {
            destroyFullFont(*rec);
            logError("TextEngine", "", 0, 0, "HarfBuzz failed to create face for '" + std::string(name) + "'");
            return false;
        }

        rec->hbFont = hb_font_create(rec->hbFace);
        hb_ot_font_set_funcs(rec->hbFont);

        outMetrics.unitsPerEm = rec->ftFace->units_per_EM > 0 ? static_cast<int>(rec->ftFace->units_per_EM) : 1000;
        outMetrics.ascender = static_cast<int>(rec->ftFace->ascender);
        outMetrics.descender = static_cast<int>(rec->ftFace->descender);
        outMetrics.height = static_cast<int>(rec->ftFace->height);

        impl_->fonts.emplace(fontId, std::move(rec));
        return true;
    }

    void TextBackend::unloadFont(uint32_t fontId)
    {
        auto it = impl_->fonts.find(fontId);
        if (it == impl_->fonts.end())
            return;
        if (it->second)
            destroyFullFont(*it->second);
        impl_->fonts.erase(it);
    }

    TextBackend::BidiParagraph TextBackend::analyzeParagraph(std::string_view para, TextDirection dir) const
    {
        BidiParagraph out;
        out.isRtl_ = (dir == TextDirection::RTL);
        if (para.empty())
            return out;

        auto st = std::make_unique<BidiParagraph::State>();
        SBCodepointSequence seq{
            SBStringEncodingUTF8,
            const_cast<char *>(para.data()),
            static_cast<SBUInteger>(para.size())};
        st->algo = SBAlgorithmCreate(&seq);
        if (st->algo)
        {
            st->para = SBAlgorithmCreateParagraph(
                st->algo, 0, static_cast<SBUInteger>(para.size()), toSbBaseLevel(dir));
        }
        if (st->para)
            out.isRtl_ = (SBParagraphGetBaseLevel(st->para) & 1u) != 0;

        out.state_ = std::move(st);
        return out;
    }

    TextDirection TextBackend::detectDirection(std::string_view text)
    {
        if (text.empty())
            return TextDirection::LTR;

        SBCodepointSequence seq{
            SBStringEncodingUTF8,
            const_cast<char *>(text.data()),
            static_cast<SBUInteger>(text.size())};
        SBAlgorithmRef algo = SBAlgorithmCreate(&seq);
        if (!algo)
            return TextDirection::LTR;

        SBParagraphRef para = SBAlgorithmCreateParagraph(
            algo, 0, static_cast<SBUInteger>(text.size()), SBLevelDefaultLTR);
        const bool isRtl = para && ((SBParagraphGetBaseLevel(para) & 1u) != 0);

        if (para)
            SBParagraphRelease(para);
        SBAlgorithmRelease(algo);
        return isRtl ? TextDirection::RTL : TextDirection::LTR;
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

        auto pickFontForCodepoint = [&](uint32_t cp) -> uint32_t
        {
            for (uint32_t fid : fontChain)
            {
                auto *rec = impl_->findFont(fid);
                if (!rec || !rec->hbFont)
                    continue;
                hb_codepoint_t gid = 0;
                if (hb_font_get_nominal_glyph(rec->hbFont, cp, &gid) && gid != 0)
                    return fid;
            }
            return fontChain.front();
        };

        struct FontRun
        {
            size_t start{0};
            size_t end{0};
            uint32_t fontId{0};
        };

        const size_t runStart = br.offset;
        const size_t runEnd = std::min(para.size(), br.offset + br.length);
        const int scale266 = static_cast<int>(std::lround(std::max(1.0f, fontSize) * 64.0f));
        const unsigned int ppem = static_cast<unsigned int>(std::max<long>(1L, std::lround(fontSize)));

        std::vector<FontRun> fontRuns;
        size_t pos = runStart;
        while (pos < runEnd)
        {
            uint32_t baseCp = 0;
            Utf8::decode(para, pos, baseCp);
            const size_t next = std::min(runEnd, Utf8::nextCluster(para, pos));
            const uint32_t chosenFont = pickFontForCodepoint(baseCp);

            if (!fontRuns.empty() && fontRuns.back().fontId == chosenFont)
                fontRuns.back().end = next;
            else
                fontRuns.push_back({pos, next, chosenFont});
            pos = next;
        }

        if (br.rtl)
            std::reverse(fontRuns.begin(), fontRuns.end());

        for (const auto &fr : fontRuns)
        {
            auto *rec = impl_->findFont(fr.fontId);
            if (!rec || !rec->hbFont || !impl_->hbBuf)
                continue;

            hb_font_set_scale(rec->hbFont, scale266, scale266);
            hb_font_set_ppem(rec->hbFont, ppem, ppem);

            hb_buffer_clear_contents(impl_->hbBuf);
            hb_buffer_add_utf8(impl_->hbBuf,
                               para.data(),
                               static_cast<int>(para.size()),
                               static_cast<unsigned int>(fr.start),
                               static_cast<int>(fr.end - fr.start));
            hb_buffer_set_direction(impl_->hbBuf, br.rtl ? HB_DIRECTION_RTL : HB_DIRECTION_LTR);
            hb_buffer_guess_segment_properties(impl_->hbBuf);
            hb_shape(rec->hbFont, impl_->hbBuf, nullptr, 0);

            unsigned int count = 0;
            const hb_glyph_info_t *infos = hb_buffer_get_glyph_infos(impl_->hbBuf, &count);
            const hb_glyph_position_t *positions = hb_buffer_get_glyph_positions(impl_->hbBuf, &count);

            outGlyphs.reserve(outGlyphs.size() + count);
            for (unsigned int i = 0; i < count; ++i)
            {
                const uint32_t curCluster = infos[i].cluster;
                uint32_t cEndRel = static_cast<uint32_t>(fr.end);

                if (!br.rtl)
                {
                    for (unsigned int j = i + 1; j < count; ++j)
                    {
                        if (infos[j].cluster != curCluster)
                        {
                            cEndRel = infos[j].cluster;
                            break;
                        }
                    }
                }
                else
                {
                    for (unsigned int j = i; j > 0; --j)
                    {
                        if (infos[j - 1].cluster != curCluster)
                        {
                            cEndRel = infos[j - 1].cluster;
                            break;
                        }
                    }
                }

                ShapedGlyph g;
                g.fontId = fr.fontId;
                g.glyphId = infos[i].codepoint;
                g.cluster = static_cast<uint32_t>(paraBaseByte + curCluster);
                g.clusterEnd = static_cast<uint32_t>(paraBaseByte + std::max(curCluster, cEndRel));
                g.xAdvance = static_cast<float>(positions[i].x_advance) / 64.0f;
                g.xOffset = static_cast<float>(positions[i].x_offset) / 64.0f;
                g.yOffset = static_cast<float>(positions[i].y_offset) / 64.0f;
                g.rtl = br.rtl;
                outGlyphs.push_back(g);
            }
        }
    }

    bool TextBackend::rasterizeGlyph(uint32_t fontId,
                                     uint32_t glyphId,
                                     uint16_t pixelSize,
                                     uint8_t subpixelPhase,
                                     RasterizedGlyph &out) const
    {
        auto *rec = impl_->findFont(fontId);
        if (!rec || !rec->ftFace)
            return false;

        FT_Set_Pixel_Sizes(rec->ftFace,
                           static_cast<FT_UInt>(pixelSize),
                           static_cast<FT_UInt>(pixelSize));

        const FT_Pos shiftX = static_cast<FT_Pos>(subpixelPhase & 3u) * 16; // 0, 0.25, 0.50, 0.75 px in 26.6
        FT_Vector delta{shiftX, 0};
        FT_Set_Transform(rec->ftFace, nullptr, (shiftX != 0) ? &delta : nullptr);

        const FT_Int32 loadFlags = FT_LOAD_RENDER | FT_LOAD_TARGET_LIGHT;
        const FT_Error err = FT_Load_Glyph(rec->ftFace, glyphId, loadFlags);

        if (shiftX != 0)
            FT_Set_Transform(rec->ftFace, nullptr, nullptr);

        if (err != 0)
            return false;

        FT_GlyphSlot slot = rec->ftFace->glyph;
        const FT_Bitmap &bm = slot->bitmap;
        out.width = static_cast<int>(bm.width);
        out.height = static_cast<int>(bm.rows);
        out.bitmapLeft = slot->bitmap_left;
        out.bitmapTop = slot->bitmap_top;
        out.pitch = bm.pitch;
        out.pixels = bm.buffer;
        return true;
    }
} // namespace ZenitUI::detail