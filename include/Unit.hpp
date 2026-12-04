#pragma once

/**
 * \file Unit.hpp
 * \brief Length units and the compact 8-byte tagged `Value` expression representation.
 */

#include "Common.hpp"
#include "CoreTypes.hpp"
#include "SmallVector.hpp"

#include <atomic>
#include <bit>
#include <cstdint>

namespace ZenitUI
{
    /** \addtogroup grp_core
     *  @{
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
     * \brief 8-byte tagged length expression:
     *  - `bits_ == 1`: CSS `auto`
     *  - `(bits_ & 1) == 1`: inline single term (`float` in high 32 bits, `Unit` in bits 1..7)
     *  - `(bits_ & 1) == 0`: non-null pointer to ref-counted `ComplexData` (linear sums / AST)
     */
    struct Value
    {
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

        static_assert(alignof(ComplexData) >= 2, "ComplexData must be >= 2-byte aligned for tag bit");

        static constexpr uint64_t kAutoBits = 1ULL;
        uint64_t bits_{kAutoBits};

        static uint64_t packInline(float amount, Unit u) noexcept
        {
            if (u == Unit::Auto)
                return kAutoBits;
            if (amount == 0.0f)
                amount = 0.0f; // canonicalize -0.0f
            const uint64_t uBits = static_cast<uint64_t>(static_cast<int>(u) + 1) & 0x7Fu;
            const uint64_t fBits = static_cast<uint64_t>(std::bit_cast<uint32_t>(amount));
            return (fBits << 32) | (uBits << 1) | 1ULL;
        }

        static uint64_t packComplex(const ComplexData *p) noexcept
        {
            return static_cast<uint64_t>(reinterpret_cast<uintptr_t>(p));
        }

        const ComplexData *complexPtr() const noexcept
        {
            return reinterpret_cast<const ComplexData *>(static_cast<uintptr_t>(bits_));
        }

        Unit inlineUnit() const noexcept
        {
            return static_cast<Unit>(static_cast<int>((bits_ >> 1) & 0x7Fu) - 1);
        }

        float inlineScalar() const noexcept
        {
            return std::bit_cast<float>(static_cast<uint32_t>(bits_ >> 32));
        }

        static void releaseBits(uint64_t b) noexcept
        {
            if ((b & 1ULL) == 0ULL)
            {
                const auto *p = reinterpret_cast<const ComplexData *>(static_cast<uintptr_t>(b));
                if (p->refCount.fetch_sub(1u, std::memory_order_acq_rel) == 1u)
                    delete p;
            }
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
            if (!a.isComplex() && !b.isComplex())
            {
                if (a.isAuto())
                {
                    if (b.isAuto())
                        return autoSize();
                    const float c = bSign * b.inlineScalar();
                    return (c == 0.0f) ? autoSize() : Value(c, b.inlineUnit());
                }
                if (b.isAuto())
                    return (a.inlineScalar() == 0.0f) ? autoSize() : a;
                if (a.inlineUnit() == b.inlineUnit())
                {
                    const float c = a.inlineScalar() + bSign * b.inlineScalar();
                    return (c == 0.0f) ? autoSize() : Value(c, a.inlineUnit());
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
            const auto *cd = complexPtr();
            if (idx >= cd->args.size())
                return 0.0f;
            const auto &a = cd->args[idx];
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
            const auto *cd = complexPtr();
            const auto &args = cd->args;
            switch (cd->op)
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
        Value(float pixels) noexcept : bits_(packInline(pixels, Unit::Pixel)) {}
        Value(float amount, Unit u) noexcept : bits_(packInline(amount, u)) {}

        Value(const Value &o) noexcept : bits_(o.bits_)
        {
            if (isComplex())
                complexPtr()->refCount.fetch_add(1u, std::memory_order_relaxed);
        }

        Value(Value &&o) noexcept : bits_(o.bits_)
        {
            o.bits_ = kAutoBits;
        }

        Value &operator=(const Value &o) noexcept
        {
            if (this == &o)
                return *this;
            const uint64_t old = bits_;
            bits_ = o.bits_;
            if (isComplex())
                complexPtr()->refCount.fetch_add(1u, std::memory_order_relaxed);
            releaseBits(old);
            return *this;
        }

        Value &operator=(Value &&o) noexcept
        {
            if (this == &o)
                return *this;
            releaseBits(bits_);
            bits_ = o.bits_;
            o.bits_ = kAutoBits;
            return *this;
        }

        ~Value() noexcept { releaseBits(bits_); }

        static Value autoSize() noexcept { return {}; }
        static Value number(float n) noexcept { return Value(n, Unit::Number); }
        static Value px(float p) noexcept { return Value(p, Unit::Pixel); }
        static Value percent(float p) noexcept { return Value(p, Unit::Percent); }
        static Value vw(float p) noexcept { return Value(p, Unit::VW); }
        static Value vh(float p) noexcept { return Value(p, Unit::VH); }
        static Value pw(float p) noexcept { return Value(p, Unit::PW); }
        static Value ph(float p) noexcept { return Value(p, Unit::PH); }

        static Value makeOp(ValueOp op, std::vector<Value> args)
        {
            if (op == ValueOp::None)
                return autoSize();
            auto *cd = new ComplexData();
            cd->op = op;
            cd->args = std::move(args);
            Value v;
            v.bits_ = packComplex(cd);
            return v;
        }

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
            v.bits_ = packComplex(cd);
            return v;
        }

        bool isAuto() const noexcept { return bits_ == kAutoBits; }
        bool isComplex() const noexcept { return (bits_ & 1ULL) == 0ULL; }
        bool isSimple() const noexcept { return (bits_ & 1ULL) != 0ULL && bits_ != kAutoBits; }
        bool isNumber() const noexcept { return isSimple() && inlineUnit() == Unit::Number; }
        float asNumber() const noexcept { return isNumber() ? inlineScalar() : 0.0f; }

        float scalar() const noexcept { return isSimple() ? inlineScalar() : 0.0f; }
        Unit unit() const noexcept { return isComplex() ? Unit::Auto : inlineUnit(); }
        ValueOp getOp() const noexcept { return isComplex() ? complexPtr()->op : ValueOp::None; }
        const std::vector<Value> *astArgs() const noexcept
        {
            return (isComplex() && complexPtr()->op != ValueOp::None) ? &complexPtr()->args : nullptr;
        }

        size_t termCount() const noexcept
        {
            if (isComplex())
            {
                const auto *cd = complexPtr();
                return (cd->op == ValueOp::None) ? cd->terms.size() : 0u;
            }
            return (bits_ == kAutoBits) ? 0u : 1u;
        }

        Term termAt(size_t idx) const noexcept
        {
            if (isComplex())
                return complexPtr()->terms[idx];
            return Term{inlineScalar(), inlineUnit()};
        }

        float resolveH(float parentW, float parentH, Vec2 viewport, float autoValue = 0.0f) const
        {
            if (bits_ == kAutoBits)
                return autoValue;
            if (bits_ & 1ULL)
                return resolveSingle(inlineScalar(), inlineUnit(), parentW, parentW, parentH, viewport);
            const auto *cd = complexPtr();
            if (cd->op != ValueOp::None)
                return resolveAST(parentW, parentH, viewport, autoValue, 0);
            if (cd->terms.empty())
                return autoValue;
            float result = 0.0f;
            for (const auto &t : cd->terms)
                result += resolveSingle(t.coeff, t.unit, parentW, parentW, parentH, viewport);
            return result;
        }

        float resolveV(float parentW, float parentH, Vec2 viewport, float autoValue = 0.0f) const
        {
            if (bits_ == kAutoBits)
                return autoValue;
            if (bits_ & 1ULL)
                return resolveSingle(inlineScalar(), inlineUnit(), parentH, parentW, parentH, viewport);
            const auto *cd = complexPtr();
            if (cd->op != ValueOp::None)
                return resolveAST(parentW, parentH, viewport, autoValue, 1);
            if (cd->terms.empty())
                return autoValue;
            float result = 0.0f;
            for (const auto &t : cd->terms)
                result += resolveSingle(t.coeff, t.unit, parentH, parentW, parentH, viewport);
            return result;
        }

        float resolveSelfH(float selfW, float selfH, Vec2 viewport) const
        {
            if (bits_ == kAutoBits)
                return 0.0f;
            if (bits_ & 1ULL)
                return resolveSingle(inlineScalar(), inlineUnit(), selfW, selfW, selfH, viewport);
            const auto *cd = complexPtr();
            if (cd->op != ValueOp::None)
                return resolveAST(selfW, selfH, viewport, 0.0f, 2);
            float result = 0.0f;
            for (const auto &t : cd->terms)
                result += resolveSingle(t.coeff, t.unit, selfW, selfW, selfH, viewport);
            return result;
        }

        float resolveSelfV(float selfW, float selfH, Vec2 viewport) const
        {
            if (bits_ == kAutoBits)
                return 0.0f;
            if (bits_ & 1ULL)
                return resolveSingle(inlineScalar(), inlineUnit(), selfH, selfW, selfH, viewport);
            const auto *cd = complexPtr();
            if (cd->op != ValueOp::None)
                return resolveAST(selfW, selfH, viewport, 0.0f, 3);
            float result = 0.0f;
            for (const auto &t : cd->terms)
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
            if (!isComplex())
                return isAuto() ? autoSize() : Value(-inlineScalar(), inlineUnit());
            const auto *src = complexPtr();
            auto *cd = new ComplexData();
            cd->op = ValueOp::None;
            cd->terms.reserve(src->terms.size());
            for (const auto &t : src->terms)
                cd->terms.push_back({-t.coeff, t.unit});
            Value v;
            v.bits_ = packComplex(cd);
            return v;
        }

        Value operator*(float k) const
        {
            if (getOp() != ValueOp::None)
                return makeOp(ValueOp::Mul, {*this, Value::number(k)});
            if (!isComplex())
                return isAuto() ? autoSize() : Value(inlineScalar() * k, inlineUnit());
            const auto *src = complexPtr();
            auto *cd = new ComplexData();
            cd->op = ValueOp::None;
            cd->terms.reserve(src->terms.size());
            for (const auto &t : src->terms)
                cd->terms.push_back({t.coeff * k, t.unit});
            Value v;
            v.bits_ = packComplex(cd);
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
                return o * inlineScalar();
            if (o.isNumber())
                return *this * o.inlineScalar();
            return *this;
        }

        Value divWith(const Value &o) const
        {
            if (getOp() != ValueOp::None || o.getOp() != ValueOp::None)
                return makeOp(ValueOp::Div, {*this, o});
            if (o.isNumber() && o.inlineScalar() != 0.0f)
                return *this * (1.0f / o.inlineScalar());
            return *this;
        }

        bool operator==(const Value &o) const noexcept
        {
            if (!isComplex() && !o.isComplex())
            {
                if (inlineUnit() != o.inlineUnit())
                    return false;
                return bits_ == kAutoBits || inlineScalar() == o.inlineScalar();
            }
            if (bits_ == o.bits_)
                return true;
            if (getOp() != o.getOp())
                return false;
            if (getOp() != ValueOp::None)
            {
                const auto &a = complexPtr()->args;
                const auto &b = o.complexPtr()->args;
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

        void normalize()
        {
            if (getOp() != ValueOp::None)
                return;
            if (!isComplex())
            {
                if (isSimple() && inlineScalar() == 0.0f)
                    bits_ = kAutoBits;
                return;
            }
            *this = combineLinear(*this, autoSize(), 1.0f);
        }
    };

    static_assert(sizeof(Value) == 8, "Value must remain 8 bytes");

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