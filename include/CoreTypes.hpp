#pragma once

/**
 * \file CoreTypes.hpp
 * \brief Small value types shared by the layout, rendering and input layers.
 *
 * Nothing in this header depends on other ZenitUI headers except
 * `Common.hpp` and `SmallVector.hpp`, so it can be included from anywhere.
 */

#include "Common.hpp"
#include "SmallVector.hpp"

#include <algorithm>
#include <atomic>

namespace ZenitUI
{
    /** \addtogroup grp_core
     *  @{
     */

    /** \brief 2D vector with component-wise arithmetic. */
    struct Vec2
    {
        float x{0.0f}, y{0.0f};
    };
    inline Vec2 operator+(Vec2 a, Vec2 b) { return {a.x + b.x, a.y + b.y}; }
    inline Vec2 operator-(Vec2 a, Vec2 b) { return {a.x - b.x, a.y - b.y}; }
    inline Vec2 operator*(Vec2 a, float k) { return {a.x * k, a.y * k}; }

    /** \brief 3D vector. Used by renderer effect uniforms. */
    struct Vec3
    {
        float x{0.0f}, y{0.0f}, z{0.0f};
    };

    /** \brief 4D vector with an implicit `w = 1` default. Used for RGBA uniforms. */
    struct Vec4
    {
        float x{0.0f}, y{0.0f}, z{0.0f}, w{1.0f};
    };

    /** \brief Axis-aligned rectangle in screen coordinates. */
    struct Rect
    {
        float x{0.0f}, y{0.0f}, width{0.0f}, height{0.0f};

        /** \brief Inclusive point-in-rect test. Touching the edge counts as inside. */
        bool contains(Vec2 p) const
        {
            return p.x >= x && p.x <= x + width && p.y >= y && p.y <= y + height;
        }
        /** \brief Center point of the rectangle. */
        Vec2 center() const { return {x + width * 0.5f, y + height * 0.5f}; }
        /** \brief Same data as a `Vec2`. */
        Vec2 size() const { return {width, height}; }
    };

    /** \brief Four-sided edge inset (used for padding, margin, borders). */
    struct EdgeInsets
    {
        float top{0.0f}, right{0.0f}, bottom{0.0f}, left{0.0f};

        bool empty() const
        {
            return top == 0.0f && right == 0.0f && bottom == 0.0f && left == 0.0f;
        }
        bool operator==(const EdgeInsets &o) const
        {
            return top == o.top && right == o.right && bottom == o.bottom && left == o.left;
        }
        bool operator!=(const EdgeInsets &o) const { return !(*this == o); }
    };

    /** \brief Four-corner pixel radii in CSS order (`topLeft`, `topRight`, `bottomRight`, `bottomLeft`). */
    struct CornerRadii
    {
        float topLeft{0.0f}, topRight{0.0f}, bottomRight{0.0f}, bottomLeft{0.0f};

        CornerRadii() = default;
        CornerRadii(float all) : topLeft(all), topRight(all), bottomRight(all), bottomLeft(all) {}
        CornerRadii(float tl, float tr, float br, float bl)
            : topLeft(tl), topRight(tr), bottomRight(br), bottomLeft(bl) {}

        bool empty() const
        {
            return topLeft <= 0.0f && topRight <= 0.0f && bottomRight <= 0.0f && bottomLeft <= 0.0f;
        }
        bool isUniform() const
        {
            return topLeft == topRight && topRight == bottomRight && bottomRight == bottomLeft;
        }

        /** \brief Clamp each corner radius to `[0, min(w, h) * 0.5]` so arcs stay continuous in both GPU SDF and CPU paths. */
        CornerRadii clamped(float w, float h) const
        {
            const float maxR = std::min(w, h) * 0.5f;
            if (maxR <= 0.0f)
                return {};
            return {
                std::clamp(topLeft, 0.0f, maxR),
                std::clamp(topRight, 0.0f, maxR),
                std::clamp(bottomRight, 0.0f, maxR),
                std::clamp(bottomLeft, 0.0f, maxR)};
        }

        bool operator==(const CornerRadii &o) const
        {
            return topLeft == o.topLeft && topRight == o.topRight &&
                   bottomRight == o.bottomRight && bottomLeft == o.bottomLeft;
        }
        bool operator!=(const CornerRadii &o) const { return !(*this == o); }
    };

    /** \brief 8-bit-per-channel RGBA color, non-premultiplied. */
    struct Color
    {
        uint8_t r{255}, g{255}, b{255}, a{255};

        /**
         * \brief Return a copy with the alpha channel scaled by \p k.
         * \param k Multiplier in `[0, 1]`, clamped. Multiplies the existing alpha.
         */
        Color withAlpha(float k) const
        {
            float f = std::clamp(k, 0.0f, 1.0f);
            return {r, g, b, static_cast<uint8_t>(std::lround(a * f))};
        }
        bool operator==(const Color &o) const { return r == o.r && g == o.g && b == o.b && a == o.a; }
        bool operator!=(const Color &o) const { return !(*this == o); }
    };

    /** \brief Named color constants. */
    namespace Colors
    {
        inline constexpr Color White{255, 255, 255, 255};
        inline constexpr Color Black{0, 0, 0, 255};
        inline constexpr Color Blank{0, 0, 0, 0};
        inline constexpr Color Red{230, 41, 55, 255};
        inline constexpr Color Maroon{190, 33, 55, 255};
        inline constexpr Color Green{0, 228, 48, 255};
        inline constexpr Color DarkGreen{0, 117, 44, 255};
        inline constexpr Color Blue{0, 121, 241, 255};
        inline constexpr Color Yellow{253, 249, 0, 255};
        inline constexpr Color Gray{130, 130, 130, 255};
        inline constexpr Color DarkGray{80, 80, 80, 255};
        inline constexpr Color LightGray{200, 200, 200, 255};
    }

    /**
     * \brief Interleaved 2D vertex passed to `Renderer::drawGeometry`.
     *
     * Coordinates are in logical pixels. For untextured geometry, set `uv` to
     * `{0.5f, 0.5f}` so backends binding a 1x1 white texture sample cleanly.
     */
    struct Vertex2D
    {
        Vec2 pos{};
        Vec2 uv{0.5f, 0.5f};
        Color color{255, 255, 255, 255};
    };
    static_assert(sizeof(Vertex2D) == 20, "Vertex2D must stay tightly packed (20 bytes)");

    /** \brief Opaque handle to a GPU/software texture owned by the asset provider. */
    struct TextureHandle
    {
        uint32_t id{0};
        int width{0}, height{0};
        bool valid() const { return id != 0; }
    };

    /** \brief Opaque handle to a font loaded by `TextEngine`. */
    struct FontHandle
    {
        uint32_t id{0};
        bool valid() const noexcept { return id != 0; }
    };

    /** \brief Opaque handle to a shader/effect owned by the asset provider. */
    struct EffectHandle
    {
        uint32_t id{0};
        bool valid() const { return id != 0; }
    };

    /**
     * \brief Opaque handle to an off-screen render target.
     *
     * `width` and `height` mirror the logical size of the target and are
     * cached on the handle to let callers avoid an extra query. They are
     * advisory: always check `valid()` before use.
     */
    struct TargetHandle
    {
        uint32_t id{0};
        int width{0}, height{0};
        bool valid() const { return id != 0; }
    };

    /** \brief Opaque handle to a vector SVG document owned by the asset provider. */
    struct SvgHandle
    {
        uint32_t id{0};
        float width{0.0f}, height{0.0f}; ///< Intrinsic viewBox/document size in logical units.
        bool valid() const noexcept { return id != 0; }
        bool operator==(const SvgHandle &o) const noexcept
        {
            return id == o.id && width == o.width && height == o.height;
        }
        bool operator!=(const SvgHandle &o) const noexcept { return !(*this == o); }
    };

    /** \brief Nine-slice inset values for scalable textures. */
    struct NineSlice
    {
        int left{0}, top{0}, right{0}, bottom{0};
    };

    /**
     * \brief 2D affine transform stored as pivot + translate + rotation + scale.
     *
     * Applying: translate the pivot to origin, scale, rotate, then add pivot
     * back and apply the translation. Matches the CSS `transform-origin`
     * convention used by the layout system.
     *
     * \sa applyTransform
     * \sa applyInverseTransform
     */
    struct Transform2D
    {
        Vec2 pivot;
        Vec2 translate;
        float rotationDeg{0.0f};
        float scale{1.0f};
    };

    /**
     * \brief Ordered list of font family names to try, first match wins.
     *
     * Pointer-sized (8-byte) Copy-on-Write wrapper so inheriting `font` across
     * the tree shares storage in O(1) with zero per-node string allocations.
     *
     * \sa TextEngine::resolveFont(const FontStack&, FontHandle)
     */
    class FontStack
    {
    public:
        using Vec = std::vector<std::string>;
        using value_type = std::string;
        using iterator = Vec::iterator;
        using const_iterator = Vec::const_iterator;

    private:
        struct Data
        {
            mutable std::atomic<uint32_t> refCount{1};
            Vec vec;
        };

        Data *data_{nullptr};

        static const Vec &emptyVec() noexcept
        {
            static const Vec kEmpty{};
            return kEmpty;
        }

        static Vec &emptyMutVec() noexcept
        {
            static Vec kEmpty{};
            return kEmpty;
        }

        static void release(Data *p) noexcept
        {
            if (p && p->refCount.fetch_sub(1u, std::memory_order_acq_rel) == 1u)
                delete p;
        }

        Vec &detach()
        {
            if (!data_)
            {
                data_ = new Data();
                return data_->vec;
            }
            if (data_->refCount.load(std::memory_order_acquire) > 1u)
            {
                auto *copy = new Data();
                copy->vec = data_->vec;
                release(data_);
                data_ = copy;
            }
            return data_->vec;
        }

    public:
        FontStack() noexcept = default;
        FontStack(const char *s)
        {
            if (s && *s)
            {
                data_ = new Data();
                data_->vec.emplace_back(s);
            }
        }
        FontStack(std::string s)
        {
            if (!s.empty())
            {
                data_ = new Data();
                data_->vec.push_back(std::move(s));
            }
        }
        FontStack(std::string_view s)
        {
            if (!s.empty())
            {
                data_ = new Data();
                data_->vec.emplace_back(s);
            }
        }
        FontStack(std::initializer_list<std::string> init)
        {
            if (init.size() > 0)
            {
                data_ = new Data();
                data_->vec.assign(init.begin(), init.end());
            }
        }
        FontStack(const FontStack &o) noexcept : data_(o.data_)
        {
            if (data_)
                data_->refCount.fetch_add(1u, std::memory_order_relaxed);
        }
        FontStack(FontStack &&o) noexcept : data_(o.data_)
        {
            o.data_ = nullptr;
        }
        FontStack &operator=(const FontStack &o) noexcept
        {
            if (this == &o)
                return *this;
            Data *old = data_;
            data_ = o.data_;
            if (data_)
                data_->refCount.fetch_add(1u, std::memory_order_relaxed);
            release(old);
            return *this;
        }
        FontStack &operator=(FontStack &&o) noexcept
        {
            if (this == &o)
                return *this;
            release(data_);
            data_ = o.data_;
            o.data_ = nullptr;
            return *this;
        }
        ~FontStack() noexcept { release(data_); }

        bool empty() const noexcept { return !data_ || data_->vec.empty(); }
        size_t size() const noexcept { return data_ ? data_->vec.size() : 0u; }
        bool sharesStorageWith(const FontStack &o) const noexcept { return data_ == o.data_; }

        const Vec &asVector() const noexcept { return data_ ? data_->vec : emptyVec(); }

        const_iterator begin() const noexcept { return asVector().begin(); }
        const_iterator end() const noexcept { return asVector().end(); }
        const_iterator cbegin() const noexcept { return asVector().cbegin(); }
        const_iterator cend() const noexcept { return asVector().cend(); }
        iterator begin() { return empty() ? emptyMutVec().begin() : detach().begin(); }
        iterator end() { return empty() ? emptyMutVec().end() : detach().end(); }

        const std::string &operator[](size_t i) const { return asVector()[i]; }
        std::string &operator[](size_t i) { return detach()[i]; }
        const std::string &front() const { return asVector().front(); }
        std::string &front() { return detach().front(); }
        const std::string &back() const { return asVector().back(); }
        std::string &back() { return detach().back(); }

        void push_back(const std::string &s) { detach().push_back(s); }
        void push_back(std::string &&s) { detach().push_back(std::move(s)); }
        template <typename... Args>
        std::string &emplace_back(Args &&...args) { return detach().emplace_back(std::forward<Args>(args)...); }

        void reserve(size_t n)
        {
            if (n > 0)
                detach().reserve(n);
        }

        void clear() noexcept
        {
            release(data_);
            data_ = nullptr;
        }

        bool operator==(const FontStack &o) const
        {
            if (data_ == o.data_)
                return true;
            if (empty() && o.empty())
                return true;
            return asVector() == o.asVector();
        }
        bool operator!=(const FontStack &o) const { return !(*this == o); }
    };
    static_assert(sizeof(FontStack) == sizeof(void *), "FontStack must remain pointer-sized");

    /** \brief Mouse buttons tracked by the input system. `Count` is the sentinel. */
    enum class MouseButton : uint8_t
    {
        Left,
        Right,
        Middle,
        Count
    };

    /** \brief Per-button state snapshot for the current frame. */
    struct ButtonState
    {
        bool down{false};     ///< Button is currently held.
        bool pressed{false};  ///< Button transitioned from up to down this frame.
        bool released{false}; ///< Button transitioned from down to up this frame.
    };

    /** \brief Pointer position, wheel delta, and per-button state for one frame. */
    struct PointerState
    {
        Vec2 pos;
        float wheelY{0.0f};

        std::array<ButtonState, (size_t)MouseButton::Count> buttons{};

        ButtonState &operator[](MouseButton b) { return buttons[(size_t)b]; }
        const ButtonState &operator[](MouseButton b) const { return buttons[(size_t)b]; }
    };

    /** \brief Keyboard modifier snapshot. */
    struct ModifierState
    {
        bool shift{false};
        bool ctrl{false};
        bool alt{false};
        bool super{false};
    };

    /** \brief Global viewport metrics, updated once per frame from the platform. */
    /*struct Metrics
    {
        static inline Vec2 viewport{1280.0f, 720.0f};
    };*/

    /**
     * \brief Platform-agnostic key constants.
     *
     * Printable characters are delivered through `InputEvents::chars`; these
     * constants cover navigation and modifier keys only. Values are stable
     * across platforms.
     */
    namespace Key
    {
        constexpr int Backspace = 1;
        constexpr int Delete = 2;
        constexpr int Enter = 3;
        constexpr int Escape = 4;
        constexpr int Left = 5;
        constexpr int Right = 6;
        constexpr int Home = 7;
        constexpr int End = 8;
        constexpr int Tab = 9;
        constexpr int Space = 10;

        constexpr int Up = 11;
        constexpr int Down = 12;

        constexpr int A = 65;
        constexpr int C = 67;
        constexpr int V = 86;
        constexpr int X = 88;

        constexpr int Y = 89;
        constexpr int Z = 90;
    }

    /** \brief One frame's worth of keyboard input. */
    struct InputEvents
    {
        std::vector<int> chars;
        std::vector<int> keys;
        std::vector<int> held;

        /// IME pre-edit (composition) state update for this frame (§6.3).
        bool hasCompositionUpdate{false};  ///< `true` if IME pre-edit state changed this frame.
        std::string compositionText;       ///< UTF-8 pre-edit text (empty when cancelled/ended).
        int compositionCursor{0};          ///< Caret offset in codepoints inside `compositionText` (or -1).
        int compositionSelectionLen{0};    ///< Highlighted clause length in codepoints inside `compositionText`.
        bool compositionCommitted{false};  ///< `true` when active composition was committed into `chars`.
    };

    /** \brief Cross-axis alignment for flex items and content. */
    enum class Align: uint8_t
    {
        Auto,   ///< Defer to the parent's `alignItems`.
        Start,  ///< Pack at the leading edge.
        Center, ///< Center within the available space.
        End,    ///< Pack at the trailing edge.
        Stretch ///< Stretch to fill the cross axis.
    };

    /** \brief Main-axis distribution for flex containers. */
    enum class Justify: uint8_t
    {
        Start,       ///< Pack at the leading edge.
        Center,      ///< Center the whole set.
        End,         ///< Pack at the trailing edge.
        SpaceBetween ///< Distribute leftover space between items.
    };

    /**
     * \brief Apply a `Transform2D` to a point.
     * \param t The transform.
     * \param p Point in the transform's local space.
     * \return Point in the transform's destination space.
     */
    inline Vec2 applyTransform(const Transform2D &t, Vec2 p)
    {
        float dx = p.x - t.pivot.x;
        float dy = p.y - t.pivot.y;
        dx *= t.scale;
        dy *= t.scale;

        float rad = t.rotationDeg * 3.14159265358979323846f / 180.0f;
        float c = std::cos(rad), s = std::sin(rad);
        float rx = dx * c - dy * s;
        float ry = dx * s + dy * c;

        return {rx + t.pivot.x + t.translate.x, ry + t.pivot.y + t.translate.y};
    }

    /**
     * \brief Invert a `Transform2D` and apply it to a point.
     *
     * Used by hit-testing: given the pointer position in destination space,
     * recover the position in the transform's local space.
     *
     * \pre `t.scale != 0` (division by scale).
     */
    inline Vec2 applyInverseTransform(const Transform2D &t, Vec2 p)
    {
        p.x -= t.translate.x;
        p.y -= t.translate.y;
        float dx = p.x - t.pivot.x, dy = p.y - t.pivot.y;
        float rad = -t.rotationDeg * 3.14159265358979323846f / 180.0f;
        float c = std::cos(rad), s = std::sin(rad);
        float rx = dx * c - dy * s;
        float ry = dx * s + dy * c;
        rx /= t.scale;
        ry /= t.scale;
        return {rx + t.pivot.x, ry + t.pivot.y};
    }

    /** @} */
}