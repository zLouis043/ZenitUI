#pragma once

/**
 * \file ImageContainer.hpp
 * \brief A node that draws a single texture into its rect with optional cropping and fit modes.
 *
 * Uses the style's `tint` colour to modulate the texture alpha; the renderer
 * receives the resulting colour. The intrinsic size is zero — the caller
 * must set an explicit size or wrap the container in a layout that does.
 */

#include "Common.hpp"
#include "Layout.hpp"

#include <algorithm>
#include <cmath>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

namespace ZenitUI::UI
{

    /** \addtogroup grp_widgets
     *  @{
     */

    /** \brief How `ImageContainer` fits the source texture into its layout rect. */
    enum class ObjectFit
    {
        Fill,     ///< Stretch to fill the box (ignores aspect ratio).
        Contain,  ///< Scale uniformly to fit entirely inside the box, centered.
        Cover,    ///< Scale uniformly to cover the entire box, centered and cropped.
        None,     ///< Draw at 1:1 source pixels, centered and cropped if larger than the box.
        ScaleDown ///< Like `None` if smaller than the box, otherwise `Contain`.
    };

    /**
     * \class ImageContainer
     * \brief A single-texture node supporting sub-rect cropping (`sourceRect`) and `ObjectFit`.
     *
     * \note Unlike most components, `ImageContainer` does not participate in
     *       hit-testing (`setInteractive(false)`): an image is treated as purely
     *       decorative unless a caller explicitly re-enables interaction. This
     *       matches the behaviour of CSS images.
     */
    class ImageContainer : public TLayout<ImageContainer>
    {
    public:
        /**
         * \brief Construct with a texture.
         * \param tex Texture handle; may be invalid until `setTexture` is called.
         */
        explicit ImageContainer(TextureHandle tex = {})
            : TLayout<ImageContainer>(LayoutType::Stack), tex(tex)
        {
            setInteractive(false);
            setStyleTag("ImageContainer");
        }

        /**
         * \brief Construct with a vector SVG handle.
         * \param svg SVG handle returned by `UIContext::loadSvg` / `loadSvgFromMemory`.
         */
        explicit ImageContainer(SvgHandle svg)
            : TLayout<ImageContainer>(LayoutType::Stack), svg_(svg)
        {
            setInteractive(false);
            setStyleTag("ImageContainer");
        }

        /** \brief Replace the texture (clears any bound SVG or asset name). Takes effect on the next frame. */
        void setTexture(TextureHandle t)
        {
            if (tex.id == t.id && tex.width == t.width && tex.height == t.height &&
                !svg_.valid() && assetName_.empty())
                return;
            tex = t;
            svg_ = {};
            assetName_.clear();
            invalidateLayerCache();
        }

        /** \brief Current texture handle. */
        TextureHandle getTexture() const noexcept { return tex; }

        /** \brief Bind a vector SVG handle (rasterized on demand at HiDPI resolution via `SvgCache`). */
        void setSvg(SvgHandle svg)
        {
            if (svg_ == svg && !tex.valid() && assetName_.empty())
                return;
            svg_ = svg;
            tex = {};
            assetName_.clear();
            invalidateLayerCache();
        }

        /** \brief Current SVG handle. */
        SvgHandle getSvg() const noexcept { return svg_; }

        /**
         * \brief Bind a logical asset name resolved each frame through `UIContext`
         *        (checks `getSvg(name)` first, then falls back to `getTexture(name)`).
         */
        void setAsset(std::string name)
        {
            if (assetName_ == name && !tex.valid() && !svg_.valid())
                return;
            assetName_ = std::move(name);
            tex = {};
            svg_ = {};
            invalidateLayerCache();
        }

        /** \brief Current logical asset name, or empty if bound directly by handle. */
        const std::string &getAsset() const noexcept { return assetName_; }

        /** \brief Set an explicit source sub-rectangle in texture pixels (for sprite sheets / cropping). */
        void setSourceRect(Rect r)
        {
            if (sourceRect_ &&
                sourceRect_->x == r.x && sourceRect_->y == r.y &&
                sourceRect_->width == r.width && sourceRect_->height == r.height)
                return;
            sourceRect_ = r;
            invalidateLayerCache();
        }

        /** \brief Reset to drawing the full texture. */
        void clearSourceRect()
        {
            if (!sourceRect_)
                return;
            sourceRect_.reset();
            invalidateLayerCache();
        }

        /** \brief Current source sub-rectangle, or `nullopt` if using the full texture. */
        const std::optional<Rect> &getSourceRect() const noexcept { return sourceRect_; }

        /** \brief Set how the texture fits inside the node rect (default: `ObjectFit::Fill`). */
        void setObjectFit(ObjectFit fit)
        {
            if (fit_ == fit)
                return;
            fit_ = fit;
            invalidateLayerCache();
        }

        /** \brief Current fit mode. */
        ObjectFit getObjectFit() const noexcept { return fit_; }

        /** \brief Parse a fit keyword (`"fill"`, `"contain"`, `"cover"`, `"none"`, `"scale-down"`). */
        static bool parseObjectFit(std::string_view s, ObjectFit &out) noexcept
        {
            if (s == "fill")
            {
                out = ObjectFit::Fill;
                return true;
            }
            if (s == "contain")
            {
                out = ObjectFit::Contain;
                return true;
            }
            if (s == "cover")
            {
                out = ObjectFit::Cover;
                return true;
            }
            if (s == "none")
            {
                out = ObjectFit::None;
                return true;
            }
            if (s == "scale-down")
            {
                out = ObjectFit::ScaleDown;
                return true;
            }
            return false;
        }

        /**
         * \brief Compute the final `(srcRect, dstRect)` pair for \p src drawn into \p dst.
         *
         * Handles cropping mathematically on `srcRect` for `Cover` and `None`, so
         * the draw stays strictly inside \p dst without requiring extra clip pushes.
         */
        static std::pair<Rect, Rect> computeFitRects(Rect src, Rect dst, ObjectFit fit) noexcept
        {
            if (src.width <= 0.0f || src.height <= 0.0f || dst.width <= 0.0f || dst.height <= 0.0f)
                return {src, dst};

            ObjectFit effective = fit;
            if (effective == ObjectFit::ScaleDown)
            {
                effective = (src.width <= dst.width && src.height <= dst.height)
                                ? ObjectFit::None
                                : ObjectFit::Contain;
            }

            switch (effective)
            {
            case ObjectFit::Fill:
                return {src, dst};

            case ObjectFit::Contain:
            {
                const float scale = std::min(dst.width / src.width, dst.height / src.height);
                const float w = src.width * scale;
                const float h = src.height * scale;
                Rect outDst{
                    dst.x + (dst.width - w) * 0.5f,
                    dst.y + (dst.height - h) * 0.5f,
                    w,
                    h};
                return {src, outDst};
            }

            case ObjectFit::Cover:
            {
                const float scale = std::max(dst.width / src.width, dst.height / src.height);
                const float visW = dst.width / scale;
                const float visH = dst.height / scale;
                Rect outSrc{
                    src.x + (src.width - visW) * 0.5f,
                    src.y + (src.height - visH) * 0.5f,
                    visW,
                    visH};
                return {outSrc, dst};
            }

            case ObjectFit::None:
            {
                const float drawW = std::min(src.width, dst.width);
                const float drawH = std::min(src.height, dst.height);
                Rect outSrc{
                    src.x + (src.width - drawW) * 0.5f,
                    src.y + (src.height - drawH) * 0.5f,
                    drawW,
                    drawH};
                Rect outDst{
                    dst.x + (dst.width - drawW) * 0.5f,
                    dst.y + (dst.height - drawH) * 0.5f,
                    drawW,
                    drawH};
                return {outSrc, outDst};
            }

            case ObjectFit::ScaleDown:
                break;
            }
            return {src, dst};
        }

    protected:
        void renderContent(float op, const ComputedStyle &style) override
        {
            auto *ctx = context();
            auto *r = ctx ? ctx->renderer : nullptr;
            if (!r || rect.width <= 0.0f || rect.height <= 0.0f)
                return;

            SvgHandle activeSvg = svg_;
            TextureHandle activeTex = tex;
            if (!activeSvg.valid() && !activeTex.valid() && !assetName_.empty() && ctx->assets)
            {
                activeSvg = ctx->assets->getSvg(assetName_);
                if (!activeSvg.valid())
                    activeTex = ctx->assets->getTexture(assetName_);
            }

            if (activeSvg.valid() && ctx->assets)
            {
                const float svgW = (activeSvg.width > 0.0f) ? activeSvg.width : rect.width;
                const float svgH = (activeSvg.height > 0.0f) ? activeSvg.height : rect.height;
                const Rect baseSrc = (sourceRect_ && sourceRect_->width > 0.0f && sourceRect_->height > 0.0f)
                                         ? *sourceRect_
                                         : Rect{0.0f, 0.0f, svgW, svgH};

                const auto [drawSrc, drawDst] = computeFitRects(baseSrc, rect, fit_);
                if (drawSrc.width <= 0.0f || drawSrc.height <= 0.0f ||
                    drawDst.width <= 0.0f || drawDst.height <= 0.0f)
                    return;

                const float pxScale = ctx->effectivePixelScale();
                const Rect snappedDst = snapRectToPixels(drawDst, pxScale);
                if (snappedDst.width <= 0.0f || snappedDst.height <= 0.0f)
                    return;

                const float scaleX = (snappedDst.width / drawSrc.width) * pxScale;
                const float scaleY = (snappedDst.height / drawSrc.height) * pxScale;
                const int rasterW = std::max(1, static_cast<int>(std::lround(svgW * scaleX)));
                const int rasterH = std::max(1, static_cast<int>(std::lround(svgH * scaleY)));

                const TextureHandle rasterTex = ctx->svgCache.acquire(*ctx->assets, *r, activeSvg, rasterW, rasterH);
                if (!rasterTex.valid())
                    return;

                const float texScaleX = static_cast<float>(rasterTex.width) / svgW;
                const float texScaleY = static_cast<float>(rasterTex.height) / svgH;
                const Rect texSrc{
                    drawSrc.x * texScaleX,
                    drawSrc.y * texScaleY,
                    drawSrc.width * texScaleX,
                    drawSrc.height * texScaleY};

                const Color straightTint = style.tint.withAlpha(op);
                const float alphaF = static_cast<float>(straightTint.a) / 255.0f;
                const Color premulTint{
                    static_cast<uint8_t>(std::lround(static_cast<float>(straightTint.r) * alphaF)),
                    static_cast<uint8_t>(std::lround(static_cast<float>(straightTint.g) * alphaF)),
                    static_cast<uint8_t>(std::lround(static_cast<float>(straightTint.b) * alphaF)),
                    straightTint.a};

                const BlendMode prevBlend = r->blendMode();
                r->setBlendMode(BlendMode::Premultiplied);
                r->drawTexture(rasterTex, texSrc, snappedDst, premulTint, /*gammaCorrectAlpha=*/true);
                r->setBlendMode(prevBlend);
                return;
            }

            if (!activeTex.valid())
                return;

            const Rect baseSrc = (sourceRect_ && sourceRect_->width > 0.0f && sourceRect_->height > 0.0f)
                                     ? *sourceRect_
                                     : Rect{0.0f, 0.0f, static_cast<float>(activeTex.width), static_cast<float>(activeTex.height)};

            const auto [drawSrc, drawDst] = computeFitRects(baseSrc, rect, fit_);
            r->drawTexture(activeTex, drawSrc, drawDst, style.tint.withAlpha(op));
        }

    private:
        TextureHandle tex;
        SvgHandle svg_{};
        std::string assetName_;
        std::optional<Rect> sourceRect_;
        ObjectFit fit_{ObjectFit::Fill};
    };
    /** @} */
} // namespace ZenitUI::UI