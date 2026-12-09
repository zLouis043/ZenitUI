#pragma once

#include "RenderTypes.hpp"
#include "../CoreTypes.hpp"
#include "../Geometry2D.hpp"

#include <algorithm>
#include <cmath>
#include <span>
#include <string_view>

namespace ZenitUI
{
    /** \addtogroup grp_core
     *  @{
     */

    /**
     * \class IRenderer
     * \brief Abstract 2D rendering backend.
     *
     * All coordinates, rectangles, radii, and font sizes are expressed in
     * **logical pixels** (post-DPI). Backends apply `dpiScale` internally when
     * configuring the GPU transform or physical scissor rect.
     *
     * See \ref page_custom_backends for the full porting guide and
     * \ref grp_backends for reference implementations (`RaylibRenderer`, `MockRenderer`).
     */
    class IRenderer
    {
    public:
        virtual ~IRenderer() = default;

        /// \name Low-Level Indexed Geometry
        /// @{

        /**
         * \brief Draw an indexed triangle list in logical screen coordinates.
         *
         * This is the single mandatory geometry primitive for backends. When
         * `tex.valid()` is `false`, backends should sample a 1x1 opaque white
         * texture so solid-colored vertices render unmodified.
         *
         * Triangles are emitted counter-clockwise in NDC (Y-down screen space)
         * by all `Geometry2D` builders.
         */
        virtual void drawGeometry(std::span<const Vertex2D> vertices,
                                  std::span<const uint32_t> indices,
                                  TextureHandle tex = {}) = 0;
        /// @}

        /// \name Shape Primitives
        /// @{

        /** \brief Fill an axis-aligned rectangle `r` with solid color `c`. */
        virtual void fillRect(Rect r, Color c)
        {
            const auto m = Geometry2D::buildQuad(r, c);
            if (!m.empty())
                drawGeometry(m.vertexSpan(), m.indexSpan());
        }

        /** \brief Fill a rectangle `r` with corner radius `radiusPx` (clamped to half the shorter side). */
        virtual void fillRoundedRect(Rect r, float radiusPx, Color c)
        {
            const auto m = Geometry2D::buildRoundedRectFill(r, radiusPx, c);
            if (!m.empty())
                drawGeometry(m.vertexSpan(), m.indexSpan());
        }

        /** \brief Fill a circle centered at `center` with the given logical `radius`. */
        virtual void fillCircle(Vec2 center, float radius, Color c)
        {
            const auto m = Geometry2D::buildCircle(center, radius, c);
            if (!m.empty())
                drawGeometry(m.vertexSpan(), m.indexSpan());
        }

        /**
         * \brief Stroke a rectangular border strictly **inside** `r` (CSS border-box).
         *
         * Drawing inward keeps the border flush against `fillRect(r, ...)` without
         * anti-aliasing seams or layout overflow.
         */
        virtual void strokeRect(Rect r, float thickness, Color c)
        {
            const auto m = Geometry2D::buildRectStroke(r, thickness, c);
            if (!m.empty())
                drawGeometry(m.vertexSpan(), m.indexSpan());
        }

        /**
         * \brief Stroke a rounded border strictly **inside** `r` (CSS border-box).
         *
         * Outer radius is `radiusPx`; inner radius shrinks by `thickness`
         * (clamped at 0) so the border stays flush against `fillRoundedRect(r, ...)`.
         */
        virtual void strokeRoundedRect(Rect r, float radiusPx, float thickness, Color c)
        {
            const auto m = Geometry2D::buildRoundedRectStroke(r, radiusPx, thickness, c);
            if (!m.empty())
                drawGeometry(m.vertexSpan(), m.indexSpan());
        }

        /**
         * \brief Draw a rectangular ring with per-edge widths in a single indexed draw call.
         */
        virtual void fillBorder(Rect r, EdgeInsets sides, Color c)
        {
            const auto m = Geometry2D::buildBorder(r, sides, c);
            if (!m.empty())
                drawGeometry(m.vertexSpan(), m.indexSpan());
        }

        /**
         * \brief Draw a drop shadow behind \p r with corner radius \p radiusPx, offset \p offset, and blur radius \p blurPx.
         *
         * Default implementation emits a multi-layer CPU fallback via `fillRoundedRect` / `fillRect`;
         * GPU SDF backends override this to draw an analytical Gaussian shadow in a single quad.
         */
        virtual void drawBoxShadow(Rect r, float radiusPx, Vec2 offset, float blurPx, Color c)
        {
            if (c.a == 0 || r.width <= 0.0f || r.height <= 0.0f)
                return;

            const float blur = std::max(0.0f, blurPx);
            const int layers = (blur > 0.5f)
                                   ? std::clamp(static_cast<int>(std::ceil(blur * 0.5f)), 2, 12)
                                   : 1;

            for (int i = layers - 1; i >= 0; --i)
            {
                const float t = (layers > 1)
                                    ? (static_cast<float>(i) / static_cast<float>(layers - 1))
                                    : 0.0f;
                const float expand = blur * t;
                const float alphaFactor = (layers > 1)
                                              ? ((1.0f - t * 0.85f) / static_cast<float>(layers))
                                              : 1.0f;
                Color lc = c;
                lc.a = static_cast<uint8_t>(std::clamp(
                    std::lround(static_cast<float>(c.a) * alphaFactor), 0L, 255L));
                if (lc.a == 0)
                    continue;

                const Rect sr{
                    r.x + offset.x - expand,
                    r.y + offset.y - expand,
                    r.width + expand * 2.0f,
                    r.height + expand * 2.0f};
                if (radiusPx > 0.0f || expand > 0.0f)
                    fillRoundedRect(sr, radiusPx + expand, lc);
                else
                    fillRect(sr, lc);
            }
        }
        /// @}

        /// \name Textures & Nine-Slice
        /// @{

        /** \brief Draw sub-rectangle `src` (texture pixels) of texture `t` into logical rect `dst`, multiplied by `tint`. */
        virtual void drawTexture(TextureHandle t, Rect src, Rect dst, Color tint)
        {
            const auto m = Geometry2D::buildTexturedQuad(t, src, dst, tint);
            if (!m.empty())
                drawGeometry(m.vertexSpan(), m.indexSpan(), t);
        }

        /** \brief Draw texture `t` stretched into `dst` using the 9-slice insets `s` (fixed corners, stretched edges/center). */
        virtual void drawNineSlice(TextureHandle t, NineSlice s, Rect dst, Color tint)
        {
            const auto m = Geometry2D::buildNineSlice(t, s, dst, tint);
            if (!m.empty())
                drawGeometry(m.vertexSpan(), m.indexSpan(), t);
        }

        /**
         * \brief Allocate a dynamic RGBA8 2D texture of \p w x \p h pixels.
         *
         * When \p rgbaPixels is `nullptr`, the texture is initialized to transparent black.
         * Used by `TextEngine` to manage dynamic glyph atlas pages.
         */
        virtual TextureHandle createTexture(int /*w*/, int /*h*/, const uint8_t * /*rgbaPixels*/ = nullptr)
        {
            return {};
        }

        /**
         * \brief Upload tightly-packed RGBA8 pixels into sub-rectangle \p region of texture \p t.
         *
         * Implementations must flush any pending draw batch referencing \p t before mutating texels.
         */
        virtual void updateTexture(TextureHandle /*t*/, Rect /*region*/, const uint8_t * /*rgbaPixels*/) {}

        /** \brief Release a dynamic texture previously created by `createTexture`. */
        virtual void destroyTexture(TextureHandle /*t*/) {}

        /// @}

        /// \name State Stacks
        /// @{

        /** \brief Push a 2D pivot-based transform onto the transform stack. */
        virtual void pushTransform(const Transform2D &t) = 0;

        /** \brief Pop the most recently pushed transform from the stack. */
        virtual void popTransform() = 0;

        /** \brief Bind shader effect `e` and push it onto the effect stack (used when `Feature::Effects` is supported). */
        virtual void pushEffect(EffectHandle e) = 0;

        /** \brief Pop the active shader effect and restore the previous one (if any). */
        virtual void popEffect() = 0;

        /**
         * \brief Switch the active color-blending mode.
         *
         * Implementations must flush any pending geometry batch before changing
         * GPU blend state. Backends that do not support `Feature::Effects` may
         * keep the default no-op.
         */
        virtual void setBlendMode(BlendMode /*mode*/) {}

        /**
         * \brief Push a local-space clip rectangle `r`, intersecting it with the current clip.
         *
         * Implementations must transform `r` through the active transform stack
         * before intersecting so scissoring matches rotated/scaled subtrees.
         */
        virtual void pushClip(Rect r) = 0;

        /** \brief Pop the current clip rectangle and restore the previous scissor region. */
        virtual void popClip() = 0;

        /** \brief Return the active screen-space clip rectangle in logical pixels (used for culling). */
        virtual Rect getClipRect() const = 0;
        /// @}

        /// \name Off-Screen Render Targets
        /// @{

        /** \brief Allocate an off-screen RGBA render target of `w x h` pixels (used when `Feature::NestedTargets` is supported). */
        virtual TargetHandle createTarget(int w, int h) = 0;

        /** \brief Release a render target previously allocated by `createTarget`. */
        virtual void destroyTarget(TargetHandle t) = 0;

        /**
         * \brief Redirect subsequent draw calls to target `t` and clear it to transparent black.
         *
         * Must save and reset the current clip and transform stacks so rendering
         * inside `t` starts cleanly, then restore them on `popTarget`.
         */
        virtual void pushTarget(TargetHandle t) = 0;

        /** \brief Finish drawing into the active target and restore the previous target (or main framebuffer) and stacks. */
        virtual void popTarget() = 0;

        /** \brief Composite the entire render target `t` into logical destination rect `dst`, multiplied by `tint`. */
        virtual void drawTarget(TargetHandle t, Rect dst, Color tint) = 0;

        /**
         * \brief Composite sub-rectangle `src` (target pixels) of `t` into logical rect `dst`.
         *
         * Used by `TargetPool` when `supports(Feature::TargetSubRect)` is `true`.
         * Default falls back to full-target `drawTarget(t, dst, tint)`.
         */
        virtual void drawTarget(TargetHandle t, Rect /*src*/, Rect dst, Color tint)
        {
            drawTarget(t, dst, tint);
        }

        /** \brief Clear render target `t` to solid color `c`. */
        virtual void clearTarget(TargetHandle t, Color c) = 0;

        /** \brief Return `true` while a `pushTarget` is active without a matching `popTarget`. */
        virtual bool inTarget() const = 0;

        /// @}

        /// \name Shader Effects
        /// @{

        /**
         * \brief Compile and allocate a shader effect from GLSL/backend source strings.
         *
         * When \p vsSource is empty, backends supply their default 2D vertex shader.
         */
        virtual EffectHandle createEffect(std::string_view /*fsSource*/,
                                          std::string_view /*vsSource*/ = {})
        {
            return {};
        }

        /** \brief Release a shader effect previously created by `createEffect`. */
        virtual void destroyEffect(EffectHandle /*e*/) {}

        /// @}

        /// \name Shader Uniforms
        /// @{

        /** \brief Set a `float` uniform named `name` on effect `e`. */
        virtual void setEffectFloat(EffectHandle e, const char *name, float value) = 0;

        /** \brief Set a `vec2` uniform named `name` on effect `e`. */
        virtual void setEffectVec2(EffectHandle e, const char *name, Vec2 value) = 0;

        /** \brief Set a `vec3` uniform named `name` on effect `e`. */
        virtual void setEffectVec3(EffectHandle e, const char *name, Vec3 value) = 0;

        /** \brief Set a `vec4` uniform named `name` on effect `e`. */
        virtual void setEffectVec4f(EffectHandle e, const char *name, Vec4 value) = 0;

        /** \brief Set a normalized RGBA `vec4` uniform (0..1 per channel) named `name` on effect `e`. */
        virtual void setEffectVec4(EffectHandle e, const char *name, Color value) = 0;

        /// @}

        /// \name Capabilities & Frame Lifecycle
        /// @{

        /** \brief Query whether this backend implements an optional `Feature`. */
        virtual bool supports(Feature f) const = 0;

        /** \brief Return the shading language expected by `IAssetProvider::loadEffect` on this renderer. */
        virtual ShaderLanguage shaderLanguage() const { return ShaderLanguage::None; }

        /** \brief Called at the start of `Layout::renderFrame` before any draw calls (e.g. to push a DPI scale matrix). */
        virtual void beginFrame() = 0;

        /** \brief Called at the end of `Layout::renderFrame` after all draw calls and portals have rendered. */
        virtual void endFrame() = 0;

        /** \brief Notify the renderer of the active logical-to-physical DPI scale factor for the current frame. */
        virtual void setDpiScale(float scale) = 0;

        /** \brief Select CPU-tessellated or GPU SDF geometry rendering (no-op on CPU-only backends). */
        virtual void setGeometryMode(GeometryMode /*mode*/) {}

        /** \brief Return the active geometry rendering mode of this backend. */
        virtual GeometryMode geometryMode() const { return GeometryMode::CpuTessellated; }
        /// @}
    };

    /// @}

}