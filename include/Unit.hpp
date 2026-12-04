#pragma once

/**
 * \file Unit.hpp
 * \brief Length units and the compact 16-byte `Value` expression representation.
 */

#include "Common.hpp"
#include "CoreTypes.hpp"
#include "SmallVector.hpp"

#include <atomic>
#include <cstdint>

namespace ZenitUI
{
    /** \addtogroup grp_core
     *  @{
     */

    /**
     * \enum Unit
     * \brief Unit of a single `Value::Term`.
     *
     * `Auto` is used as a sentinel: a `Value` with no terms and no AST op is "auto".
     */
    enum class Unit : int8_t
    {
        Auto = -1,
        Number = 0,
        Pixel = 1,
        Percent = 2,
        VW = 3,
        VH = 4,
        PW = 5,
        PH = 6
    };

    /** \brief Operator used by a `Value` expression tree when `getOp() != None`. */
    enum class ValueOp : uint8_t
    {
        None,
        Add,
        Sub,
        Mul,
        Div,
        Min,
        Max,
        Clamp,
        Round,
        Floor,
        Ceil,
        Mod
    };

    /**
     * \struct Value
     * \brief A compact (16-byte) length expression: inline fast-path for `auto`
     *        and single-term values, ref-counted heap payload for linear sums
     *        (`50% - 10px`) and AST functions (`clamp(...)`, `min(...)`, ...).
     */
    struct Value
    {
        /** \brief One contribution to a linear `Value`. */
        struct Term
        {
            float coeff{0.0f};
            Unit unit{Unit::Auto};

            bool operator==(const Term &o) const noexcept
            {
                return coeff == o.coeff && unit == o.unit;
            }
        };

    private:
        struct ComplexData
        {
            mutable std::atomic<uint32_t> refCount{1};
            ValueOp op{ValueOp::None};
            SmallVector<Term, 2> terms;
            std::vector<Value> args;
        };

        const ComplexData *complex_{nullptr};
        float scalar_{0.0f};
        Unit unit_{Unit::Auto};

        static void releaseData(const ComplexData *p) noexcept
        {
            if (p && p->refCount.fetch_sub(1u, std::memory_order_acq_rel) == 1u)
                delete p;
        }

        static inline float resolveSingle(float coeff,
                                          Unit u,
                                          float pctBase,
                                          float parentW,
                                          float parentH,
                                          Vec2 viewport) noexcept
        {
            switch (u)
            {
            case Unit::Number:
            case Unit::Pixel:
                return coeff;
            case Unit::Percent:
                return coeff * 0.01f * pctBase;
            case Unit::PW:
                return coeff * 0.01f * parentW;
            case Unit::PH:
                return coeff * 0.01f * parentH;
            case Unit::VW:
                return coeff * 0.01f * viewport.x;
            case Unit::VH:
                return coeff * 0.01f * viewport.y;
            default:
                return 0.0f;
            }
        }

        static Value combineLinear(const Value &a, const Value &b, float bSign)
        {
            if (!a.complex_ && !b.complex_)
            {
                if (a.unit_ == Unit::Auto)
                {
                    if (b.unit_ == Unit::Auto)
                        return autoSize();
                    const float c = bSign * b.scalar_;
                    return (c == 0.0f) ? autoSize() : Value(c, b.unit_);
                }
                if (b.unit_ == Unit::Auto)
                    return (a.scalar_ == 0.0f) ? autoSize() : a;
                if (a.unit_ == b.unit_)
                {
                    const float c = a.scalar_ + bSign * b.scalar_;
                    return (c == 0.0f) ? autoSize() : Value(c, a.unit_);
                }
            }

            float coeffs[7] = {0.0f};
            bool present[7] = {false};

            auto accum = [&](const Value &v, float sign)
            {
                const size_t n = v.termCount();
                for (size_t i = 0; i < n; ++i)
                {
                    const Term t = v.termAt(i);
                    const int idx = static_cast<int>(t.unit);
                    if (idx >= 0 && idx < 7)
                    {
                        coeffs[idx] += sign * t.coeff;
                        present[idx] = true;
                    }
                }
            };

            accum(a, 1.0f);
            accum(b, bSign);

            Term out[7];
            size_t count = 0;
            for (int i = 0; i < 7; ++i)
            {
                if (present[i] && coeffs[i] != 0.0f)
                    out[count++] = {coeffs[i], static_cast<Unit>(i)};
            }
            return fromLinearTerms(out, count);
        }

        float resolveArg(size_t idx, float pw, float ph, Vec2 viewport, float autoV, int mode) const
        {
            if (!complex_ || idx >= complex_->args.size())
                return 0.0f;
            const auto &a = complex_->args[idx];
            if (mode == 0)
                return a.resolveH(pw, ph, viewport, autoV);
            if (mode == 1)
                return a.resolveV(pw, ph, viewport, autoV);
            if (mode == 2)
                return a.resolveSelfH(pw, ph, viewport);
            return a.resolveSelfV(pw, ph, viewport);
        }

        float resolveAST(float pw, float ph, Vec2 viewport, float autoV, int mode) const
        {
            if (!complex_)
                return 0.0f;
            const auto &args = complex_->args;
            switch (complex_->op)
            {
            case ValueOp::Add:
                return resolveArg(0, pw, ph, viewport, autoV, mode) + resolveArg(1, pw, ph, viewport, autoV, mode);
            case ValueOp::Sub:
                return resolveArg(0, pw, ph, viewport, autoV, mode) - resolveArg(1, pw, ph, viewport, autoV, mode);
            case ValueOp::Mul:
                return resolveArg(0, pw, ph, viewport, autoV, mode) * resolveArg(1, pw, ph, viewport, autoV, mode);
            case ValueOp::Div:
            {
                float b = resolveArg(1, pw, ph, viewport, autoV, mode);
                return b != 0.0f ? resolveArg(0, pw, ph, viewport, autoV, mode) / b : 0.0f;
            }
            case ValueOp::Min:
            {
                if (args.empty())
                    return 0.0f;
                float r = resolveArg(0, pw, ph, viewport, autoV, mode);
                for (size_t i = 1; i < args.size(); ++i)
                    r = std::min(r, resolveArg(i, pw, ph, viewport, autoV, mode));
                return r;
            }
            case ValueOp::Max:
            {
                if (args.empty())
                    return 0.0f;
                float r = resolveArg(0, pw, ph, viewport, autoV, mode);
                for (size_t i = 1; i < args.size(); ++i)
                    r = std::max(r, resolveArg(i, pw, ph, viewport, autoV, mode));
                return r;
            }
            case ValueOp::Clamp:
            {
                if (args.size() >= 3)
                {
                    float minV = resolveArg(0, pw, ph, viewport, autoV, mode);
                    float valV = resolveArg(1, pw, ph, viewport, autoV, mode);
                    float maxV = resolveArg(2, pw, ph, viewport, autoV, mode);
                    return std::clamp(valV, minV, maxV);
                }
                return 0.0f;
            }
            case ValueOp::Round:
                return args.empty() ? 0.0f : std::round(resolveArg(0, pw, ph, viewport, autoV, mode));
            case ValueOp::Floor:
                return args.empty() ? 0.0f : std::floor(resolveArg(0, pw, ph, viewport, autoV, mode));
            case ValueOp::Ceil:
                return args.empty() ? 0.0f : std::ceil(resolveArg(0, pw, ph, viewport, autoV, mode));
            case ValueOp::Mod:
            {
                if (args.size() >= 2)
                {
                    float a = resolveArg(0, pw, ph, viewport, autoV, mode);
                    float b = resolveArg(1, pw, ph, viewport, autoV, mode);
                    return b != 0.0f ? std::fmod(a, b) : 0.0f;
                }
                return 0.0f;
            }
            default:
                return 0.0f;
            }
        }

    public:
        Value() noexcept = default;
        /** \brief Construct a pixel value. */
        Value(float pixels) noexcept : scalar_(pixels), unit_(Unit::Pixel) {}
        /** \brief Construct from an amount and a unit. */
        Value(float amount, Unit u) noexcept
            : scalar_(u == Unit::Auto ? 0.0f : amount), unit_(u) {}

        Value(const Value &o) noexcept
            : complex_(o.complex_), scalar_(o.scalar_), unit_(o.unit_)
        {
            if (complex_)
                complex_->refCount.fetch_add(1u, std::memory_order_relaxed);
        }

        Value(Value &&o) noexcept
            : complex_(o.complex_), scalar_(o.scalar_), unit_(o.unit_)
        {
            o.complex_ = nullptr;
            o.scalar_ = 0.0f;
            o.unit_ = Unit::Auto;
        }

        Value &operator=(const Value &o) noexcept
        {
            if (this == &o)
                return *this;
            const ComplexData *old = complex_;
            complex_ = o.complex_;
            scalar_ = o.scalar_;
            unit_ = o.unit_;
            if (complex_)
                complex_->refCount.fetch_add(1u, std::memory_order_relaxed);
            releaseData(old);
            return *this;
        }

        Value &operator=(Value &&o) noexcept
        {
            if (this == &o)
                return *this;
            releaseData(complex_);
            complex_ = o.complex_;
            scalar_ = o.scalar_;
            unit_ = o.unit_;
            o.complex_ = nullptr;
            o.scalar_ = 0.0f;
            o.unit_ = Unit::Auto;
            return *this;
        }

        ~Value() noexcept
        {
            releaseData(complex_);
        }

        static Value autoSize() noexcept { return {}; }
        static Value number(float n) noexcept { return Value(n, Unit::Number); }
        static Value px(float p) noexcept { return Value(p, Unit::Pixel); }
        static Value percent(float p) noexcept { return Value(p, Unit::Percent); }
        static Value vw(float p) noexcept { return Value(p, Unit::VW); }
        static Value vh(float p) noexcept { return Value(p, Unit::VH); }
        static Value pw(float p) noexcept { return Value(p, Unit::PW); }
        static Value ph(float p) noexcept { return Value(p, Unit::PH); }

        /** \brief Construct an AST node with operator \p op and operand list \p args. */
        static Value makeOp(ValueOp op, std::vector<Value> args)
        {
            if (op == ValueOp::None)
                return autoSize();
            auto *cd = new ComplexData();
            cd->op = op;
            cd->args = std::move(args);
            Value v;
            v.complex_ = cd;
            return v;
        }

        /** \brief Construct a linear `Value` from a sequence of `Term`s (collapsing 0/1 terms inline). */
        static Value fromLinearTerms(const Term *data, size_t count)
        {
            if (count == 0 || !data)
                return autoSize();
            if (count == 1)
                return Value(data[0].coeff, data[0].unit);
            auto *cd = new ComplexData();
            cd->op = ValueOp::None;
            cd->terms.reserve(count);
            for (size_t i = 0; i < count; ++i)
                cd->terms.push_back(data[i]);
            Value v;
            v.complex_ = cd;
            return v;
        }

        /** \brief `true` if the value represents CSS `auto`. */
        bool isAuto() const noexcept { return !complex_ && unit_ == Unit::Auto; }
        /** \brief `true` if the value is a single inline term. */
        bool isSimple() const noexcept { return !complex_ && unit_ != Unit::Auto; }
        /** \brief `true` if the value uses heap storage (multi-term sum or AST expression). */
        bool isComplex() const noexcept { return complex_ != nullptr; }
        /** \brief `true` if the value is a unitless number. */
        bool isNumber() const noexcept { return !complex_ && unit_ == Unit::Number; }
        /** \brief Return the scalar coefficient, or 0 if not a number. */
        float asNumber() const noexcept { return isNumber() ? scalar_ : 0.0f; }

        /** \brief Inline scalar coefficient (valid when `isSimple()`). */
        float scalar() const noexcept { return scalar_; }
        /** \brief Inline unit (valid when `!isComplex()`). */
        Unit unit() const noexcept { return unit_; }
        /** \brief AST operator, or `ValueOp::None` for `auto` and linear values. */
        ValueOp getOp() const noexcept { return complex_ ? complex_->op : ValueOp::None; }
        /** \brief Pointer to AST operands when `getOp() != ValueOp::None`, else `nullptr`. */
        const std::vector<Value> *astArgs() const noexcept
        {
            return (complex_ && complex_->op != ValueOp::None) ? &complex_->args : nullptr;
        }

        /** \brief Number of linear terms (`0` for `auto` or AST expressions). */
        size_t termCount() const noexcept
        {
            if (complex_)
                return (complex_->op == ValueOp::None) ? complex_->terms.size() : 0u;
            return (unit_ == Unit::Auto) ? 0u : 1u;
        }

        /** \brief Read the \p idx-th linear term (`idx < termCount()`). */
        Term termAt(size_t idx) const noexcept
        {
            if (complex_)
                return complex_->terms[idx];
            return Term{scalar_, unit_};
        }

        float resolveH(float parentW, float parentH, Vec2 viewport, float autoValue = 0.0f) const
        {
            if (!complex_)
                return (unit_ == Unit::Auto) ? autoValue : resolveSingle(scalar_, unit_, parentW, parentW, parentH, viewport);
            if (complex_->op != ValueOp::None)
                return resolveAST(parentW, parentH, viewport, autoValue, 0);
            if (complex_->terms.empty())
                return autoValue;
            float result = 0.0f;
            for (const auto &t : complex_->terms)
                result += resolveSingle(t.coeff, t.unit, parentW, parentW, parentH, viewport);
            return result;
        }

        float resolveV(float parentW, float parentH, Vec2 viewport, float autoValue = 0.0f) const
        {
            if (!complex_)
                return (unit_ == Unit::Auto) ? autoValue : resolveSingle(scalar_, unit_, parentH, parentW, parentH, viewport);
            if (complex_->op != ValueOp::None)
                return resolveAST(parentW, parentH, viewport, autoValue, 1);
            if (complex_->terms.empty())
                return autoValue;
            float result = 0.0f;
            for (const auto &t : complex_->terms)
                result += resolveSingle(t.coeff, t.unit, parentH, parentW, parentH, viewport);
            return result;
        }

        float resolveSelfH(float selfW, float selfH, Vec2 viewport) const
        {
            if (!complex_)
                return (unit_ == Unit::Auto) ? 0.0f : resolveSingle(scalar_, unit_, selfW, selfW, selfH, viewport);
            if (complex_->op != ValueOp::None)
                return resolveAST(selfW, selfH, viewport, 0.0f, 2);
            float result = 0.0f;
            for (const auto &t : complex_->terms)
                result += resolveSingle(t.coeff, t.unit, selfW, selfW, selfH, viewport);
            return result;
        }

        float resolveSelfV(float selfW, float selfH, Vec2 viewport) const
        {
            if (!complex_)
                return (unit_ == Unit::Auto) ? 0.0f : resolveSingle(scalar_, unit_, selfH, selfW, selfH, viewport);
            if (complex_->op != ValueOp::None)
                return resolveAST(selfW, selfH, viewport, 0.0f, 3);
            float result = 0.0f;
            for (const auto &t : complex_->terms)
                result += resolveSingle(t.coeff, t.unit, selfH, selfW, selfH, viewport);
            return result;
        }

        Value operator+(const Value &o) const
        {
            if (getOp() != ValueOp::None || o.getOp() != ValueOp::None)
                return makeOp(ValueOp::Add, {*this, o});
            return combineLinear(*this, o, 1.0f);
        }

        Value operator-(const Value &o) const
        {
            if (getOp() != ValueOp::None || o.getOp() != ValueOp::None)
                return makeOp(ValueOp::Sub, {*this, o});
            return combineLinear(*this, o, -1.0f);
        }

        Value operator-() const
        {
            if (getOp() != ValueOp::None)
                return makeOp(ValueOp::Mul, {*this, Value::number(-1.0f)});
            if (!complex_)
                return (unit_ == Unit::Auto) ? autoSize() : Value(-scalar_, unit_);
            auto *cd = new ComplexData();
            cd->op = ValueOp::None;
            cd->terms.reserve(complex_->terms.size());
            for (const auto &t : complex_->terms)
                cd->terms.push_back({-t.coeff, t.unit});
            Value v;
            v.complex_ = cd;
            return v;
        }

        Value operator*(float k) const
        {
            if (getOp() != ValueOp::None)
                return makeOp(ValueOp::Mul, {*this, Value::number(k)});
            if (!complex_)
                return (unit_ == Unit::Auto) ? autoSize() : Value(scalar_ * k, unit_);
            auto *cd = new ComplexData();
            cd->op = ValueOp::None;
            cd->terms.reserve(complex_->terms.size());
            for (const auto &t : complex_->terms)
                cd->terms.push_back({t.coeff * k, t.unit});
            Value v;
            v.complex_ = cd;
            return v;
        }

        Value operator/(float k) const
        {
            if (k == 0.0f)
                return *this;
            if (getOp() != ValueOp::None)
                return makeOp(ValueOp::Div, {*this, Value::number(k)});
            return (*this) * (1.0f / k);
        }

        Value mulWith(const Value &o) const
        {
            if (getOp() != ValueOp::None || o.getOp() != ValueOp::None)
                return makeOp(ValueOp::Mul, {*this, o});
            if (isNumber())
                return o * scalar_;
            if (o.isNumber())
                return *this * o.scalar_;
            return *this;
        }

        Value divWith(const Value &o) const
        {
            if (getOp() != ValueOp::None || o.getOp() != ValueOp::None)
                return makeOp(ValueOp::Div, {*this, o});
            if (o.isNumber() && o.scalar_ != 0.0f)
                return *this * (1.0f / o.scalar_);
            return *this;
        }

        bool operator==(const Value &o) const noexcept
        {
            if (!complex_ && !o.complex_)
                return unit_ == o.unit_ && (unit_ == Unit::Auto || scalar_ == o.scalar_);
            if (complex_ == o.complex_)
                return true;
            if (getOp() != o.getOp())
                return false;
            if (getOp() != ValueOp::None)
            {
                const auto &a = complex_->args;
                const auto &b = o.complex_->args;
                if (a.size() != b.size())
                    return false;
                for (size_t i = 0; i < a.size(); ++i)
                    if (!(a[i] == b[i]))
                        return false;
                return true;
            }
            const size_t n = termCount();
            if (n != o.termCount())
                return false;
            for (size_t i = 0; i < n; ++i)
                if (!(termAt(i) == o.termAt(i)))
                    return false;
            return true;
        }
        bool operator!=(const Value &o) const noexcept { return !(*this == o); }

        /** \brief Collapse duplicate unit terms into one coefficient per unit. */
        void normalize()
        {
            if (getOp() != ValueOp::None)
                return;
            if (!complex_)
            {
                if (unit_ != Unit::Auto && scalar_ == 0.0f)
                {
                    unit_ = Unit::Auto;
                    scalar_ = 0.0f;
                }
                return;
            }
            *this = combineLinear(*this, autoSize(), 1.0f);
        }
    };

    static_assert(sizeof(Value) <= 16, "Value must remain compact (<= 16 bytes)");

    // ---- Factory helpers ----

    inline Value Auto() noexcept { return Value::autoSize(); }
    inline Value Px(float p) noexcept { return Value::px(p); }
    inline Value Percent(float p) noexcept { return Value::percent(p); }
    inline Value VW(float p) noexcept { return Value::vw(p); }
    inline Value VH(float p) noexcept { return Value::vh(p); }
    inline Value PW(float p) noexcept { return Value::pw(p); }
    inline Value PH(float p) noexcept { return Value::ph(p); }
    inline Value Num(float p) noexcept { return Value::number(p); }

    /** @} */
} // namespace ZenitUI