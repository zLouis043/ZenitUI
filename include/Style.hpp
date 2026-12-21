#pragma once

/**
 * \file Style.hpp
 * \brief The Style / ComputedStyle pair and all style-related value types.
 *
 * `Style` is a "sparse" style: every property is wrapped in `Opt<T>` so the
 * resolver can tell "unset" apart from "set to the default value". This lets
 * stylesheet rules and inline overrides be layered with `overlay()` without
 * losing the inheritance information.
 *
 * `ComputedStyle` is the "dense" form: every property has a concrete value,
 * either taken from the resolved `Style`, inherited from the parent, or
 * defaulted. The layout and render code only ever sees `ComputedStyle`.
 *
 * `BUBBLE_STYLE_PROPS` is the single source of truth for the property list.
 * Adding a property there propagates to `Style`, `ComputedStyle`, lerp,
 * equality, overlay, serialization, and the `propTable()` used by tooling.
 */

#include "Common.hpp"

#include "Easing.hpp"
#include "Unit.hpp"
#include "UIEnums.hpp"

#include <ostream>
#include <atomic>
#include <cstdint>
#include <initializer_list>

namespace ZenitUI
{
    /** \addtogroup grp_zstyle
     *  @{
     */

    /**
     * \struct Opt
     * \brief Optional wrapper with value semantics used for all style fields.
     *
     * Unlike `std::optional`, `Opt<T>` stores the value inline and is cheap to
     * copy even for large `T`. The `is_set` flag distinguishes "not declared"
     * from "declared to the default". This distinction is what allows the
     * stylesheet cascade to work without a separate presence bitmask.
     */
    template <typename T>
    struct Opt
    {
        T value{};
        bool is_set{false};

        Opt() = default;
        Opt(const T &v) : value(v), is_set(true) {}
        Opt(T &&v) : value(std::move(v)), is_set(true) {}
        Opt &operator=(const T &v)
        {
            value = v;
            is_set = true;
            return *this;
        }
        Opt &operator=(T &&v)
        {
            value = std::move(v);
            is_set = true;
            return *this;
        }
        void reset() { is_set = false; }
        T get_or(const T &fallback) const { return is_set ? value : fallback; }
    };

    /**
     * \class SharedPropMap
     * \brief 8-byte Copy-on-Write wrapper around `std::unordered_map<std::string, std::string>`.
     *
     * Empty maps occupy a single null pointer (zero heap allocation). Copying shares
     * storage in O(1); mutating detaches on write and bumps a monotonic `versionId()`
     * used by `StyleResolver`'s `ThemeCache`.
     */
    class SharedPropMap
    {
    public:
        using Map = std::unordered_map<std::string, std::string>;
        using const_iterator = Map::const_iterator;

    private:
        struct Data
        {
            mutable std::atomic<uint32_t> refCount{1};
            uint64_t id{0};
            Map map;
        };

        Data *data_{nullptr};

        static uint64_t nextId() noexcept
        {
            static std::atomic<uint64_t> counter{1};
            return counter.fetch_add(1u, std::memory_order_relaxed);
        }

        static const Map &emptyMap() noexcept
        {
            static const Map kEmpty{};
            return kEmpty;
        }

        static void release(Data *p) noexcept
        {
            if (p && p->refCount.fetch_sub(1u, std::memory_order_acq_rel) == 1u)
                delete p;
        }

        void detachAndBump()
        {
            if (!data_)
            {
                data_ = new Data();
                data_->id = nextId();
                return;
            }
            if (data_->refCount.load(std::memory_order_acquire) > 1u)
            {
                auto *copy = new Data();
                copy->id = nextId();
                copy->map = data_->map;
                release(data_);
                data_ = copy;
                return;
            }
            data_->id = nextId();
        }

    public:
        SharedPropMap() noexcept = default;
        SharedPropMap(const Map &m)
        {
            if (!m.empty())
            {
                data_ = new Data();
                data_->id = nextId();
                data_->map = m;
            }
        }
        SharedPropMap(Map &&m)
        {
            if (!m.empty())
            {
                data_ = new Data();
                data_->id = nextId();
                data_->map = std::move(m);
            }
        }
        SharedPropMap(const SharedPropMap &o) noexcept : data_(o.data_)
        {
            if (data_)
                data_->refCount.fetch_add(1u, std::memory_order_relaxed);
        }
        SharedPropMap(SharedPropMap &&o) noexcept : data_(o.data_)
        {
            o.data_ = nullptr;
        }
        SharedPropMap &operator=(const SharedPropMap &o) noexcept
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
        SharedPropMap &operator=(SharedPropMap &&o) noexcept
        {
            if (this == &o)
                return *this;
            release(data_);
            data_ = o.data_;
            o.data_ = nullptr;
            return *this;
        }
        SharedPropMap &operator=(const Map &m)
        {
            if (m.empty())
            {
                clear();
                return *this;
            }
            detachAndBump();
            data_->map = m;
            return *this;
        }
        ~SharedPropMap() noexcept { release(data_); }

        bool empty() const noexcept { return !data_ || data_->map.empty(); }
        size_t size() const noexcept { return data_ ? data_->map.size() : 0u; }
        uint64_t versionId() const noexcept { return empty() ? 0ULL : data_->id; }
        bool sharesStorageWith(const SharedPropMap &o) const noexcept { return data_ == o.data_; }

        const Map &asMap() const noexcept { return data_ ? data_->map : emptyMap(); }
        operator const Map &() const noexcept { return asMap(); }

        const_iterator begin() const noexcept { return asMap().begin(); }
        const_iterator end() const noexcept { return asMap().end(); }
        const_iterator cbegin() const noexcept { return asMap().cbegin(); }
        const_iterator cend() const noexcept { return asMap().cend(); }

        const_iterator find(const std::string &k) const { return asMap().find(k); }
        size_t count(const std::string &k) const { return data_ ? data_->map.count(k) : 0u; }
        bool contains(const std::string &k) const { return data_ && data_->map.find(k) != data_->map.end(); }
        const std::string &at(const std::string &k) const { return asMap().at(k); }

        std::string &operator[](const std::string &k)
        {
            detachAndBump();
            return data_->map[k];
        }
        std::string &operator[](std::string &&k)
        {
            detachAndBump();
            return data_->map[std::move(k)];
        }

        template <typename... Args>
        auto emplace(Args &&...args)
        {
            detachAndBump();
            return data_->map.emplace(std::forward<Args>(args)...);
        }

        template <typename V>
        auto insert_or_assign(const std::string &k, V &&v)
        {
            detachAndBump();
            return data_->map.insert_or_assign(k, std::forward<V>(v));
        }

        size_t erase(const std::string &k)
        {
            if (!data_ || data_->map.find(k) == data_->map.end())
                return 0u;
            detachAndBump();
            const size_t n = data_->map.erase(k);
            if (data_->map.empty())
            {
                release(data_);
                data_ = nullptr;
            }
            return n;
        }

        void clear() noexcept
        {
            release(data_);
            data_ = nullptr;
        }

        void mergeFrom(const SharedPropMap &other)
        {
            if (other.empty())
                return;
            if (empty())
            {
                *this = other;
                return;
            }
            if (data_ == other.data_)
                return;
            detachAndBump();
            for (const auto &[k, v] : other.asMap())
                data_->map[k] = v;
        }

        bool operator==(const SharedPropMap &o) const
        {
            if (data_ == o.data_)
                return true;
            if (empty() && o.empty())
                return true;
            return asMap() == o.asMap();
        }
        bool operator!=(const SharedPropMap &o) const { return !(*this == o); }
    };

    static_assert(sizeof(SharedPropMap) == sizeof(void *), "SharedPropMap must remain pointer-sized");

    /**
     * \class SharedVector
     * \brief 8-byte Copy-on-Write wrapper around `std::vector<T>` for cold style arrays.
     */
    template <typename T>
    class SharedVector
    {
    public:
        using Vec = std::vector<T>;
        using value_type = T;
        using iterator = typename Vec::iterator;
        using const_iterator = typename Vec::const_iterator;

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
        SharedVector() noexcept = default;
        SharedVector(const Vec &v)
        {
            if (!v.empty())
            {
                data_ = new Data();
                data_->vec = v;
            }
        }
        SharedVector(Vec &&v)
        {
            if (!v.empty())
            {
                data_ = new Data();
                data_->vec = std::move(v);
            }
        }
        SharedVector(std::initializer_list<T> init)
        {
            if (init.size() > 0)
            {
                data_ = new Data();
                data_->vec.assign(init.begin(), init.end());
            }
        }
        SharedVector(const SharedVector &o) noexcept : data_(o.data_)
        {
            if (data_)
                data_->refCount.fetch_add(1u, std::memory_order_relaxed);
        }
        SharedVector(SharedVector &&o) noexcept : data_(o.data_)
        {
            o.data_ = nullptr;
        }
        SharedVector &operator=(const SharedVector &o) noexcept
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
        SharedVector &operator=(SharedVector &&o) noexcept
        {
            if (this == &o)
                return *this;
            release(data_);
            data_ = o.data_;
            o.data_ = nullptr;
            return *this;
        }
        SharedVector &operator=(const Vec &v)
        {
            if (v.empty())
            {
                clear();
                return *this;
            }
            detach() = v;
            return *this;
        }
        SharedVector &operator=(Vec &&v)
        {
            if (v.empty())
            {
                clear();
                return *this;
            }
            detach() = std::move(v);
            return *this;
        }
        ~SharedVector() noexcept { release(data_); }

        bool empty() const noexcept { return !data_ || data_->vec.empty(); }
        size_t size() const noexcept { return data_ ? data_->vec.size() : 0u; }
        bool sharesStorageWith(const SharedVector &o) const noexcept { return data_ == o.data_; }

        const Vec &asVector() const noexcept { return data_ ? data_->vec : emptyVec(); }
        operator const Vec &() const noexcept { return asVector(); }

        const_iterator begin() const noexcept { return asVector().begin(); }
        const_iterator end() const noexcept { return asVector().end(); }
        const_iterator cbegin() const noexcept { return asVector().cbegin(); }
        const_iterator cend() const noexcept { return asVector().cend(); }

        iterator begin() { return empty() ? emptyMutVec().begin() : detach().begin(); }
        iterator end() { return empty() ? emptyMutVec().end() : detach().end(); }

        const T &operator[](size_t i) const { return asVector()[i]; }
        T &operator[](size_t i) { return detach()[i]; }

        const T &front() const { return asVector().front(); }
        T &front() { return detach().front(); }

        const T &back() const { return asVector().back(); }
        T &back() { return detach().back(); }

        void push_back(const T &v) { detach().push_back(v); }
        void push_back(T &&v) { detach().push_back(std::move(v)); }

        template <typename... Args>
        T &emplace_back(Args &&...args)
        {
            return detach().emplace_back(std::forward<Args>(args)...);
        }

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

        bool operator==(const SharedVector &o) const
        {
            if (data_ == o.data_)
                return true;
            if (empty() && o.empty())
                return true;
            return asVector() == o.asVector();
        }
        bool operator!=(const SharedVector &o) const { return !(*this == o); }
    };

    /**
     * \brief Four-sided `Value` tuple used for padding, margin and border-width.
     *
     * Follows the CSS shorthand convention: `1` value sets all sides, `2` sets
     * vertical/horizontal, `3` sets top/horizontal/bottom, `4` sets all sides
     * individually.
     */
    struct Spacing
    {
        Value top{0.0f}, right{0.0f}, bottom{0.0f}, left{0.0f};

        Spacing() = default;
        Spacing(float all) : top(all), right(all), bottom(all), left(all) {}
        Spacing(Value all) : top(all), right(all), bottom(all), left(all) {}
        Spacing(Value v, Value h) : top(v), right(h), bottom(v), left(h) {}
        Spacing(Value v, Value h, Value b) : top(v), right(h), bottom(b), left(h) {}
        Spacing(Value t, Value r, Value b, Value l) : top(t), right(r), bottom(b), left(l) {}

        bool operator==(const Spacing &o) const
        {
            return top == o.top && right == o.right && bottom == o.bottom && left == o.left;
        }
        bool operator!=(const Spacing &o) const { return !(*this == o); }
    };

    /**
     * \brief Four-corner `Value` tuple used for `radius` (`border-radius`).
     *
     * Follows the CSS `border-radius` shorthand convention:
     *  - `1` value sets all corners;
     *  - `2` values set `(top-left & bottom-right, top-right & bottom-left)`;
     *  - `3` values set `(top-left, top-right & bottom-left, bottom-right)`;
     *  - `4` values set `(top-left, top-right, bottom-right, bottom-left)`.
     */
    struct CornerRadius
    {
        Value topLeft{0.0f}, topRight{0.0f}, bottomRight{0.0f}, bottomLeft{0.0f};

        CornerRadius() = default;
        CornerRadius(float all) : topLeft(all), topRight(all), bottomRight(all), bottomLeft(all) {}
        CornerRadius(Value all) : topLeft(all), topRight(all), bottomRight(all), bottomLeft(all) {}
        CornerRadius(Value tlBr, Value trBl) : topLeft(tlBr), topRight(trBl), bottomRight(tlBr), bottomLeft(trBl) {}
        CornerRadius(Value tl, Value trBl, Value br) : topLeft(tl), topRight(trBl), bottomRight(br), bottomLeft(trBl) {}
        CornerRadius(Value tl, Value tr, Value br, Value bl)
            : topLeft(tl), topRight(tr), bottomRight(br), bottomLeft(bl) {}

        bool isUniform() const
        {
            return topLeft == topRight && topRight == bottomRight && bottomRight == bottomLeft;
        }

        CornerRadii resolve(float w, float h, Vec2 vp) const
        {
            const float ref = std::min(w, h);
            CornerRadii r{
                topLeft.resolveH(ref, ref, vp),
                topRight.resolveH(ref, ref, vp),
                bottomRight.resolveH(ref, ref, vp),
                bottomLeft.resolveH(ref, ref, vp)};
            return r.clamped(w, h);
        }

        bool operator==(const CornerRadius &o) const
        {
            return topLeft == o.topLeft && topRight == o.topRight &&
                   bottomRight == o.bottomRight && bottomLeft == o.bottomLeft;
        }
        bool operator!=(const CornerRadius &o) const { return !(*this == o); }
    };

    /** \brief `std::ostream` operator for `FontStack`, used by debug output. */
    inline std::ostream &operator<<(std::ostream &os, const FontStack &stack)
    {
        os << "[";
        for (size_t i = 0; i < stack.size(); ++i)
        {
            if (i)
                os << ", ";
            os << stack[i];
        }
        os << "]";
        return os;
    }

    /**
     * \brief One entry in the `transitions` list of a `Style`.
     *
     * The `prop` string matches the macro-expanded field name (`"opacity"`,
     * `"background"`, …) or the wildcard `"all"`. See
     * `StyleResolver::tick` for how it is consumed.
     */
    struct TransitionSpec
    {
        std::string prop;
        float duration{0.15f};
        TransitionFunction ease{TransitionFunction::Linear};
        float delay{0.0f};
    };

    /**
     * \brief One entry in the `animations` list of a `Style`.
     *
     * Resolved into an `ActiveCssAnimation` by `AnimationPlayer::syncCss`
     * whenever the target style's `animations` field changes.
     */
    struct AnimationRef
    {
        std::string name;
        float duration{1.0f};
        TransitionFunction ease{TransitionFunction::Linear};
        float delay{0.0f};
        int iterations{1};
        bool alternate{false};
        bool fillForwards{false};
        bool blocksInput{false};
    };

    /** \brief CSS-style `position` modes supported by the layout system. */
    enum class Position : uint8_t
    {
        Static,
        Relative,
        Absolute
    };

    /**
     * \brief CSS `z-index` with an explicit "auto" state.
     */
    struct ZIndex
    {
        bool isAuto{true};
        int value{0};

        ZIndex() = default;
        ZIndex(int v) : isAuto(false), value(v) {}

        static ZIndex Auto() { return ZIndex(); }

        bool operator==(const ZIndex &o) const { return isAuto == o.isAuto && value == o.value; }
        bool operator!=(const ZIndex &o) const { return !(*this == o); }
    };

    /**
     * \brief CSS `overflow` modes for one axis.
     */
    enum class Overflow : uint8_t
    {
        Visible,
        Hidden,
        Scroll,
        Auto
    };

    /** \brief CSS `white-space` values relevant to text layout. */
    enum class WhiteSpace : uint8_t
    {
        Normal,
        Nowrap
    };

    /** \brief CSS `text-overflow` modes supported by the text renderer. */
    enum class TextOverflow : uint8_t
    {
        Visible,
        Ellipsis
    };

    /**
     * \brief Reference to a texture asset with optional nine-slice insets.
     */
    struct TextureRef
    {
        std::string name;
        int16_t left{0}, top{0}, right{0}, bottom{0};

        bool isNineSlice() const { return left || top || right || bottom; }

        bool operator==(const TextureRef &o) const
        {
            return name == o.name &&
                   left == o.left && top == o.top &&
                   right == o.right && bottom == o.bottom;
        }
        bool operator!=(const TextureRef &o) const { return !(*this == o); }
    };

    /** \brief Relationship between a selector and the preceding selector in a chain. */
    enum class SelectorCombinator : uint8_t
    {
        Descendant,      ///< `A B` (any ancestor).
        Child,           ///< `A > B` (direct parent).
        AdjacentSibling, ///< `A + B` (immediately preceding sibling).
        GeneralSibling   ///< `A ~ B` (any preceding sibling).
    };

    /**
     * \brief One component of a CSS selector chain.
     */
    struct SimpleSelector
    {
        enum class Kind : uint8_t
        {
            Tag,
            Class,
            Id,
            Any ///< Universal selector `*` or implicit base for standalone `:not(...)` / `:hover`.
        };

        /** \brief Single compound argument inside a `:not(...)` pseudo-class. */
        struct NegatedItem
        {
            std::string name;
            Kind kind{Kind::Any};
            std::vector<std::pair<Kind, std::string>> extras;

            bool requireHover{false};
            bool requirePressed{false};
            bool requireFocus{false};
            bool requireDisabled{false};
            bool requireChecked{false};
        };

        /** \brief One `:not(a, b, ...)` clause; matches when none of `items` match. */
        struct Negation
        {
            std::vector<NegatedItem> items;
        };

        std::string name;
        Kind kind{Kind::Tag};
        SelectorCombinator combinator{SelectorCombinator::Descendant};

        std::vector<std::pair<Kind, std::string>> extras;
        std::vector<Negation> negations;

        bool requireHover{false};
        bool requirePressed{false};
        bool requireFocus{false};
        bool requireDisabled{false};
        bool requireChecked{false};
    };

    /**
     * \brief One filter in the `filters` list of a `Style`.
     */
    struct FilterRef
    {
        std::string name;
        std::vector<std::string> args;

        bool operator==(const FilterRef &o) const { return name == o.name && args == o.args; }
        bool operator!=(const FilterRef &o) const { return !(*this == o); }
    };

    inline bool operator==(const std::vector<FilterRef> &a, const std::vector<FilterRef> &b)
    {
        if (a.size() != b.size())
            return false;
        for (size_t i = 0; i < a.size(); ++i)
            if (!(a[i] == b[i]))
                return false;
        return true;
    }
    inline bool operator!=(const std::vector<FilterRef> &a, const std::vector<FilterRef> &b)
    {
        return !(a == b);
    }

    /**
     * \brief CSS `box-shadow` payload.
     */
    struct BoxShadow
    {
        Value x{0.0f}, y{0.0f}, blur{0.0f};
        Color color{Colors::Blank};
        bool enabled{false};

        bool operator==(const BoxShadow &o) const
        {
            return x == o.x && y == o.y && blur == o.blur && color == o.color && enabled == o.enabled;
        }
        bool operator!=(const BoxShadow &o) const { return !(*this == o); }
    };

    enum class Direction : uint8_t
    {
        Auto,
        Row,
        Column
    };

    /** \brief One track definition in `grid-template-columns` or `grid-template-rows`. */
    struct GridTrack
    {
        enum class Kind : uint8_t
        {
            Auto,  ///< Size to content.
            Fixed, ///< Explicit length (`px`, `%`, `vw`, `vh`, `calc(...)`).
            Flex   ///< Flexible fraction (`fr`).
        };

        Kind kind{Kind::Auto};
        Value size{Value::autoSize()}; ///< Used when `kind == Kind::Fixed`.
        float fr{0.0f};                ///< Used when `kind == Kind::Flex`.

        static GridTrack Auto() { return GridTrack{Kind::Auto, Value::autoSize(), 0.0f}; }
        static GridTrack Fixed(Value v) { return GridTrack{Kind::Fixed, std::move(v), 0.0f}; }
        static GridTrack Fr(float f) { return GridTrack{Kind::Flex, Value::autoSize(), f}; }

        bool operator==(const GridTrack &o) const
        {
            return kind == o.kind && size == o.size && fr == o.fr;
        }
        bool operator!=(const GridTrack &o) const { return !(*this == o); }
    };

    inline bool operator==(const std::vector<GridTrack> &a, const std::vector<GridTrack> &b)
    {
        if (a.size() != b.size())
            return false;
        for (size_t i = 0; i < a.size(); ++i)
            if (!(a[i] == b[i]))
                return false;
        return true;
    }
    inline bool operator!=(const std::vector<GridTrack> &a, const std::vector<GridTrack> &b)
    {
        return !(a == b);
    }

    /** \brief Item placement along one grid axis (`grid-column` or `grid-row`). */
    struct GridPlacement
    {
        int16_t start{0}; ///< 1-based start line (`0` = auto-place).
        int16_t span{1};  ///< Number of tracks spanned (`>= 1`).

        static GridPlacement Auto(int sp = 1)
        {
            return GridPlacement{0, static_cast<int16_t>(sp < 1 ? 1 : sp)};
        }
        static GridPlacement Line(int line, int sp = 1)
        {
            return GridPlacement{static_cast<int16_t>(line), static_cast<int16_t>(sp < 1 ? 1 : sp)};
        }

        bool isAuto() const noexcept { return start <= 0; }

        bool operator==(const GridPlacement &o) const
        {
            return start == o.start && span == o.span;
        }
        bool operator!=(const GridPlacement &o) const { return !(*this == o); }
    };

// ---------------------------------------------------------------------------
// Master property list.
//
// X(TYPE, NAME, DEFAULT) is expanded by every consumer of the style system:
// Opt<T> field declarations in `Style`, plain T fields in `ComputedStyle`,
// equality/lerp/overlay implementations, the `propTable()` reflection table,
// and the `transitionDirtyMask_` static_assert in StyleResolver.cpp.
// ---------------------------------------------------------------------------
#define BUBBLE_STYLE_PROPS(X)                                                  \
    /* ---- 8-byte aligned ---- */                                             \
    X(Spacing, margin, Spacing())                                              \
    X(Spacing, padding, Spacing())                                             \
    X(Spacing, borderWidth, Spacing())                                         \
    X(BoxShadow, boxShadow, BoxShadow{})                                       \
    X(TextureRef, backgroundTexture, TextureRef{})                             \
    X(std::string, effect, "")                                                 \
    X(SharedVector<FilterRef>, filters, SharedVector<FilterRef>{})             \
    X(SharedVector<GridTrack>, gridTemplateColumns, SharedVector<GridTrack>{}) \
    X(SharedVector<GridTrack>, gridTemplateRows, SharedVector<GridTrack>{})    \
    X(Value, width, Value::autoSize())                                         \
    X(Value, height, Value::autoSize())                                        \
    X(Value, minWidth, Value::autoSize())                                      \
    X(Value, minHeight, Value::autoSize())                                     \
    X(Value, maxWidth, Value::autoSize())                                      \
    X(Value, maxHeight, Value::autoSize())                                     \
    X(Value, flexBasis, Value::autoSize())                                     \
    X(Value, gap, Value(0.0f))                                                 \
    X(Value, columnGap, Value::autoSize())                                     \
    X(Value, rowGap, Value::autoSize())                                        \
    X(CornerRadius, radius, CornerRadius())                                    \
    X(Value, translateX, Value(0.0f))                                          \
    X(Value, translateY, Value(0.0f))                                          \
    X(Value, fontSize, Value(20.0f))                                           \
    X(Value, letterSpacing, Value(2.0f))                                       \
    X(Value, top, Value::autoSize())                                           \
    X(Value, left, Value::autoSize())                                          \
    X(Value, right, Value::autoSize())                                         \
    X(Value, bottom, Value::autoSize())                                        \
    X(FontStack, font, FontStack{})                                            \
    /* ---- 4-byte aligned ---- */                                             \
    X(ZIndex, zIndex, ZIndex::Auto())                                          \
    X(float, grow, 0.0f)                                                       \
    X(float, shrink, 1.0f)                                                     \
    X(float, opacity, 1.0f)                                                    \
    X(float, scale, 1.0f)                                                      \
    X(float, rotation, 0.0f)                                                   \
    X(float, transitionTime, 0.0f)                                             \
    X(TransitionFunction, ease, TransitionFunction::Linear)                    \
    X(Color, background, Colors::Blank)                                        \
    X(Color, color, Colors::White)                                             \
    X(Color, tint, Colors::White)                                              \
    X(Color, borderColor, Colors::Blank)                                       \
    /* ---- 2-byte aligned ---- */                                             \
    X(GridPlacement, gridColumn, GridPlacement{})                              \
    X(GridPlacement, gridRow, GridPlacement{})                                 \
    /* ---- 1-byte aligned ---- */                                             \
    X(Align, alignH, Align::Auto)                                              \
    X(Align, alignV, Align::Auto)                                              \
    X(Align, alignItems, Align::Stretch)                                       \
    X(Align, verticalAlign, Align::Auto)                                       \
    X(Align, textAlign, Align::Auto)                                           \
    X(Justify, justify, Justify::Start)                                        \
    X(Overflow, overflowX, Overflow::Visible)                                  \
    X(Overflow, overflowY, Overflow::Visible)                                  \
    X(Position, position, Position::Static)                                    \
    X(WhiteSpace, whiteSpace, WhiteSpace::Normal)                              \
    X(TextOverflow, textOverflow, TextOverflow::Visible)                       \
    X(Direction, direction, Direction::Auto)                                   \
    X(CursorShape, cursor, CursorShape::Auto)                                  \
    X(TextDirection, dir, TextDirection::Auto)                                 \
    X(bool, wrap, false)

    /**
     * \brief `true` if the named property inherits from parent to child.
     */
    inline bool isInheritedProp(std::string_view name)
    {
        switch (name.size())
        {
        case 3:
            return name == "dir";
        case 4:
            return name == "font";
        case 5:
            return name == "color";
        case 6:
            return name == "cursor";
        case 8:
            return name == "fontSize";
        case 9:
            return name == "textAlign";
        case 13:
            return name == "letterSpacing";
        default:
            return false;
        }
    }

    struct Style;
    inline bool clearStyleProp(Style &s, std::string_view name);

    inline std::string kebabToCamel(std::string_view s)
    {
        std::string out;
        out.reserve(s.size());
        bool upperNext = false;
        for (char c : s)
        {
            if (c == '-')
                upperNext = true;
            else
            {
                out.push_back(upperNext && c >= 'a' && c <= 'z'
                                  ? static_cast<char>(c - 'a' + 'A')
                                  : c);
                upperNext = false;
            }
        }
        return out;
    }

    inline std::string camelToKebab(std::string_view s)
    {
        std::string out;
        out.reserve(s.size() + 4);
        for (char c : s)
        {
            if (c >= 'A' && c <= 'Z')
            {
                out.push_back('-');
                out.push_back(static_cast<char>(c - 'A' + 'a'));
            }
            else
            {
                out.push_back(c);
            }
        }
        return out;
    }

    /**
     * \struct Style
     * \brief Sparse style: every property is `Opt<T>`, unset by default.
     */
    struct Style
    {
#define X(T, name, def) Opt<T> name;
        BUBBLE_STYLE_PROPS(X)
#undef X

        Opt<SharedVector<TransitionSpec>> transitions;
        Opt<SharedVector<AnimationRef>> animations;
        SharedPropMap customProps;
        SharedPropMap unresolvedProps;

        /** \brief Merge \p o into `*this`; every set field of \p o wins. */
        Style &overlay(const Style &o)
        {
            const bool hadUnresolved = !unresolvedProps.empty();
#define X(T, name, def)                     \
    if (o.name.is_set)                      \
    {                                       \
        name = o.name;                      \
        if (hadUnresolved)                  \
            eraseUnresolvedForProp_(#name); \
    }
            BUBBLE_STYLE_PROPS(X)
#undef X
            if (hadUnresolved)
            {
                if (o.overflowX.is_set && o.overflowY.is_set)
                    unresolvedProps.erase("overflow");
                if (o.grow.is_set && o.shrink.is_set && o.flexBasis.is_set)
                    unresolvedProps.erase("flex");
            }
            if (o.transitions.is_set)
                transitions = o.transitions;
            if (o.animations.is_set)
                animations = o.animations;

            if (!o.customProps.empty())
                customProps.mergeFrom(o.customProps);
            if (!o.unresolvedProps.empty())
                for (const auto &[k, v] : o.unresolvedProps)
                {
                    unresolvedProps[k] = v;
                    clearStyleProp(*this, k);
                }

            return *this;
        }

    private:
        void eraseUnresolvedForProp_(std::string_view camelName)
        {
            if (unresolvedProps.empty())
                return;
            unresolvedProps.erase(std::string(camelName));
            unresolvedProps.erase(camelToKebab(camelName));
            if (camelName == "filters")
                unresolvedProps.erase("filter");
            else if (camelName == "direction")
                unresolvedProps.erase("flex-direction");
        }
    };

    /**
     * \brief Clear the property named \p name on \p s.
     * \return `true` if a property was matched and cleared.
     */
    inline bool clearStyleProp(Style &s, std::string_view name)
    {
        if (name == "overflow")
        {
            s.overflowX.reset();
            s.overflowY.reset();
            return true;
        }
        if (name == "flex")
        {
            s.grow.reset();
            s.shrink.reset();
            s.flexBasis.reset();
            return true;
        }

        std::string normalized = kebabToCamel(name);
        if (normalized == "filter")
            normalized = "filters";
        else if (normalized == "flexDirection")
            normalized = "direction";

        bool cleared = false;
#define X(T, n, def)                  \
    if (!cleared && normalized == #n) \
    {                                 \
        s.n.reset();                  \
        cleared = true;               \
    }
        BUBBLE_STYLE_PROPS(X)
#undef X
        return cleared;
    }

    /**
     * \struct ComputedStyle
     * \brief Dense style: every property has a concrete value.
     */
    struct ComputedStyle
    {
#define X(T, name, def) T name = def;
        BUBBLE_STYLE_PROPS(X)
#undef X

        SharedVector<TransitionSpec> transitions;
        SharedVector<AnimationRef> animations;
        SharedPropMap customProps;

        /**
         * \brief Build a `ComputedStyle` from a sparse `Style` and its context.
         */
        static ComputedStyle from(const Style &s,
                                  const ComputedStyle *parent = nullptr,
                                  const Style *root = nullptr)
        {
            ComputedStyle c;
#define X(T, name, def)                        \
    if (s.name.is_set)                         \
        c.name = s.name.value;                 \
    else if (parent && isInheritedProp(#name)) \
        c.name = parent->name;                 \
    else if (root && root->name.is_set)        \
        c.name = root->name.value;             \
    else                                       \
        c.name = def;
            BUBBLE_STYLE_PROPS(X)
#undef X
            if (c.overflowX == Overflow::Visible && c.overflowY != Overflow::Visible)
                c.overflowX = Overflow::Auto;
            else if (c.overflowY == Overflow::Visible && c.overflowX != Overflow::Visible)
                c.overflowY = Overflow::Auto;

            if (s.transitions.is_set)
                c.transitions = s.transitions.value;
            if (s.animations.is_set)
                c.animations = s.animations.value;

            if (parent)
                c.customProps = parent->customProps;
            else if (root)
                c.customProps = root->customProps;
            c.customProps.mergeFrom(s.customProps);
            return c;
        }
    };

    /** \brief Field-wise equality; used to detect layout-affecting style changes. */
    inline bool operator==(const ComputedStyle &a, const ComputedStyle &b)
    {
#define X(T, name, def)      \
    if (!(a.name == b.name)) \
        return false;
        BUBBLE_STYLE_PROPS(X)
#undef X
        return true;
    }
    inline bool operator!=(const ComputedStyle &a, const ComputedStyle &b) { return !(a == b); }

    // ---- Interpolation helpers ----

    inline float lerpProp(float a, float b, float t) { return a + (b - a) * t; }

    inline Color lerpProp(const Color &a, const Color &b, float t)
    {
        if (t == 0.0f || a == b)
            return a;
        if (t == 1.0f)
            return b;

        auto toByte = [](float v) -> uint8_t
        {
            return static_cast<uint8_t>(std::clamp(v, 0.0f, 255.0f) + 0.5f);
        };

        const float aA = static_cast<float>(a.a) / 255.0f;
        const float bA = static_cast<float>(b.a) / 255.0f;
        const float outA = aA + (bA - aA) * t;

        if (outA <= 1e-6f)
            return Color{0, 0, 0, 0};

        const float invA = 1.0f / outA;
        const float pR = static_cast<float>(a.r) * aA + (static_cast<float>(b.r) * bA - static_cast<float>(a.r) * aA) * t;
        const float pG = static_cast<float>(a.g) * aA + (static_cast<float>(b.g) * bA - static_cast<float>(a.g) * aA) * t;
        const float pB = static_cast<float>(a.b) * aA + (static_cast<float>(b.b) * bA - static_cast<float>(a.b) * aA) * t;

        return Color{
            toByte(pR * invA),
            toByte(pG * invA),
            toByte(pB * invA),
            toByte(outA * 255.0f),
        };
    }

    inline FontStack lerpProp(const FontStack &a, const FontStack &b, float t)
    {
        return t > 0.0f ? b : a;
    }

    inline Value lerpProp(const Value &a, const Value &b, float t)
    {
        if (a.isAuto() && b.isAuto())
            return Value::autoSize();
        if (a.isAuto() || b.isAuto())
            return t > 0.0f ? b : a;

        if (!a.isComplex() && !b.isComplex() && a.unit() == b.unit())
            return Value(a.scalar() + (b.scalar() - a.scalar()) * t, a.unit());

        if (a.getOp() != ValueOp::None || b.getOp() != ValueOp::None)
            return a + (b - a).mulWith(Value::number(t));

        float ca[7] = {0}, cb[7] = {0};
        for (size_t i = 0; i < a.termCount(); ++i)
        {
            const auto term = a.termAt(i);
            int idx = static_cast<int>(term.unit);
            if (idx >= 0 && idx < 7)
                ca[idx] += term.coeff;
        }
        for (size_t i = 0; i < b.termCount(); ++i)
        {
            const auto term = b.termAt(i);
            int idx = static_cast<int>(term.unit);
            if (idx >= 0 && idx < 7)
                cb[idx] += term.coeff;
        }

        Value::Term buf[7];
        size_t count = 0;
        for (int i = 0; i < 7; ++i)
        {
            float v = ca[i] + (cb[i] - ca[i]) * t;
            if (v != 0.0f)
                buf[count++] = {v, static_cast<Unit>(i)};
        }
        return Value::fromLinearTerms(buf, count);
    }

    inline Spacing lerpProp(const Spacing &a, const Spacing &b, float t)
    {
        return Spacing(lerpProp(a.top, b.top, t), lerpProp(a.right, b.right, t),
                       lerpProp(a.bottom, b.bottom, t), lerpProp(a.left, b.left, t));
    }

    inline CornerRadius lerpProp(const CornerRadius &a, const CornerRadius &b, float t)
    {
        return CornerRadius(lerpProp(a.topLeft, b.topLeft, t), lerpProp(a.topRight, b.topRight, t),
                            lerpProp(a.bottomRight, b.bottomRight, t), lerpProp(a.bottomLeft, b.bottomLeft, t));
    }

    template <typename E, typename = std::enable_if_t<std::is_enum_v<E>>>
    inline E lerpProp(E a, E b, float t) { return t > 0.0f ? b : a; }

    inline ZIndex lerpProp(const ZIndex &a, const ZIndex &b, float t) { return t > 0.0f ? b : a; }

    inline std::string lerpProp(const std::string &a, const std::string &b, float t)
    {
        return t > 0.0f ? b : a;
    }

    inline SharedVector<FilterRef> lerpProp(const SharedVector<FilterRef> &a,
                                            const SharedVector<FilterRef> &b,
                                            float t)
    {
        return t > 0.0f ? b : a;
    }

    inline TextureRef lerpProp(const TextureRef &a, const TextureRef &b, float t)
    {
        return t > 0.0f ? b : a;
    }

    inline BoxShadow lerpProp(const BoxShadow &a, const BoxShadow &b, float t)
    {
        return t > 0.0f ? b : a;
    }

    inline SharedVector<GridTrack> lerpProp(const SharedVector<GridTrack> &a,
                                            const SharedVector<GridTrack> &b,
                                            float t)
    {
        return t > 0.0f ? b : a;
    }

    inline GridPlacement lerpProp(const GridPlacement &a, const GridPlacement &b, float t)
    {
        return t > 0.0f ? b : a;
    }

    /** \brief Field-wise lerp of two `ComputedStyle`. */
    inline ComputedStyle lerpStyle(const ComputedStyle &a, const ComputedStyle &b, float t)
    {
        ComputedStyle r;
#define X(T, name, def) r.name = lerpProp(a.name, b.name, t);
        BUBBLE_STYLE_PROPS(X)
#undef X
        r.transitions = b.transitions;
        r.customProps = b.customProps;
        return r;
    }

    /**
     * \brief Field-wise lerp using per-property durations from \p b's transition list.
     */
    inline ComputedStyle lerpStyleTimed(const ComputedStyle &a, const ComputedStyle &b, float realElapsed)
    {
        ComputedStyle r;

        auto timingFor = [&](const char *propName) -> std::pair<float, TransitionFunction>
        {
            for (const auto &spec : b.transitions)
            {
                if (spec.prop == propName || spec.prop == "all")
                    return {spec.duration, spec.ease};
            }
            return {b.transitionTime, b.ease};
        };

#define X(T, name, def)                                                                 \
    {                                                                                   \
        if (a.name == b.name)                                                           \
        {                                                                               \
            r.name = a.name;                                                            \
        }                                                                               \
        else                                                                            \
        {                                                                               \
            auto [dur, ease] = timingFor(#name);                                        \
            float tp = (dur > 0.0f) ? std::clamp(realElapsed / dur, 0.0f, 1.0f) : 1.0f; \
            r.name = lerpProp(a.name, b.name, getRatio(tp, ease));                      \
        }                                                                               \
    }
        BUBBLE_STYLE_PROPS(X)
#undef X

        r.transitions = b.transitions;
        r.customProps = b.customProps;
        return r;
    }

    /**
     * \brief Compare two sparse `Style` values for "would this change anything".
     */
    inline bool stylesDiffer(const Style &a, const Style &b)
    {
#define X(T, name, def)                                   \
    if (a.name.is_set != b.name.is_set)                   \
        return true;                                      \
    if (a.name.is_set && !(a.name.value == b.name.value)) \
        return true;
        BUBBLE_STYLE_PROPS(X)
#undef X

        if (a.animations.is_set != b.animations.is_set)
            return true;
        if (a.animations.is_set)
        {
            const auto &av = a.animations.value;
            const auto &bv = b.animations.value;
            if (av.size() != bv.size())
                return true;
            for (size_t i = 0; i < av.size(); ++i)
            {
                if (av[i].name != bv[i].name ||
                    av[i].duration != bv[i].duration ||
                    av[i].delay != bv[i].delay ||
                    av[i].iterations != bv[i].iterations ||
                    av[i].alternate != bv[i].alternate ||
                    av[i].fillForwards != bv[i].fillForwards ||
                    av[i].ease != bv[i].ease)
                    return true;
            }
        }
        return false;
    }

    template <typename T>
    inline Opt<T> lerpOpt(const Opt<T> &a, const Opt<T> &b, float t)
    {
        if (a.is_set && b.is_set)
            return Opt<T>(lerpProp(a.value, b.value, t));
        return b;
    }

    inline Style lerpStyleParts(const Style &a, const Style &b, float t)
    {
        Style r;
#define X(T, name, def) r.name = lerpOpt(a.name, b.name, t);
        BUBBLE_STYLE_PROPS(X)
#undef X
        r.transitions = b.transitions;
        r.animations = b.animations;
        r.customProps = b.customProps;
        r.unresolvedProps = b.unresolvedProps;
        return r;
    }

    inline void overlayComputed(ComputedStyle &dst, const Style &src)
    {
#define X(T, name, def)  \
    if (src.name.is_set) \
        dst.name = src.name.value;
        BUBBLE_STYLE_PROPS(X)
#undef X
        if (!src.customProps.empty())
            dst.customProps.mergeFrom(src.customProps);
    }

    template <typename F>
    inline void forEachSetStyleProp(const Style &s, F &&fn)
    {
#define X(T, name, def) \
    if (s.name.is_set)  \
        fn(#name);
        BUBBLE_STYLE_PROPS(X)
#undef X
    }

    inline bool copyStyleProp(Style &dst, const Style &src, std::string_view name)
    {
#define X(T, n, def)       \
    if (name == #n)        \
    {                      \
        if (src.n.is_set)  \
        {                  \
            dst.n = src.n; \
            return true;   \
        }                  \
        return false;      \
    }
        BUBBLE_STYLE_PROPS(X)
#undef X
        return false;
    }

    inline bool hasStyleProp(const Style &s, std::string_view name)
    {
#define X(T, n, def) \
    if (name == #n)  \
        return s.n.is_set;
        BUBBLE_STYLE_PROPS(X)
#undef X
        return false;
    }

    using PropValue = std::variant<bool, float, Value, Color, Spacing, CornerRadius, Align, Justify,
                            TransitionFunction, Overflow, Position, ZIndex,
                            std::string, FontStack, TextureRef,
                            SharedVector<FilterRef>, BoxShadow,
                            WhiteSpace, TextOverflow, Direction, CursorShape, TextDirection,
                            SharedVector<GridTrack>, GridPlacement>;

    struct PropDesc
    {
        const char *name;        ///< camelCase C++ name, e.g. "fontSize".
        const char *type;        ///< Stringified C++ type, e.g. "Value".
        const char *defaultExpr; ///< Stringified default expression, e.g. "Value::autoSize()".
        PropValue (*get)(const ComputedStyle &);
        void (*set)(ComputedStyle &, const PropValue &);
    };

    inline const std::vector<PropDesc> &propTable()
    {
        static const std::vector<PropDesc> table = {
#define X(T, name, def) PropDesc{#name, #T, #def,                                            \
                                 [](const ComputedStyle &c) -> PropValue { return c.name; }, \
                                 [](ComputedStyle &c, const PropValue &v) { if (const T* p = std::get_if<T>(&v)) c.name = *p; }},
            BUBBLE_STYLE_PROPS(X)
#undef X
        };
        return table;
    }

    inline const PropDesc *findProp(std::string_view name)
    {
        for (const auto &d : propTable())
        {
            if (name == d.name)
                return &d;
        }
        return nullptr;
    }

    inline PropValue lerpValue(const PropValue &a, const PropValue &b, float t)
    {
        return std::visit([&](const auto &x) -> PropValue
                          {
            using T = std::decay_t<decltype(x)>;
            if (const T* y = std::get_if<T>(&b)) return lerpProp(x, *y, t);
            return x; }, a);
    }

    /** @} */
}