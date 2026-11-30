#pragma once

/**
 * \file StyleAttr.hpp
 * \brief Parse a single CSS-like declaration (`key: value`) into a `Style`.
 *
 * Two entry points:
 *  - `applyStyleAttr(st, key, value)`: the low-level dispatch, handles both
 *    attribute-style markup (`width="50"`) and CSS declarations (`width: 50px`).
 *  - `resolveUnresolvedProps(unresolved, customProps)`: late-binding of
 *    `var(--name)` references, called from `StyleResolver::resolveFor` after
 *    the cascade has resolved which custom properties are in scope.
 *
 * The `detail` namespace contains the `calc()`-style expression parser and a
 * few small string helpers that are not part of the public API but are used
 * by `applyStyleAttr`.
 */

#include "Common.hpp"
#include "Logger.hpp"
#include "CoreTypes.hpp"
#include "Easing.hpp"
#include "Unit.hpp"
#include "Style.hpp"

#include <charconv>
#include <cctype>
#include <optional>
#include <sstream>

namespace ZenitUI
{

    /** \addtogroup grp_zstyle
     *  @{
     */

    /** \brief Internal helpers; not part of the public API. */
    namespace detail
    {
        /** \brief Parse a float from a `string_view`. Returns `false` on failure. */
        inline bool parseFloatSV(std::string_view s, float &out)
        {
            if (s.empty())
                return false;
            auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), out);
            return ec == std::errc();
        }

        /** \brief One token in a `calc()`-style expression. */
        struct CalcToken
        {
            enum class Kind
            {
                Number,
                Ident,
                Percent,
                Plus,
                Minus,
                Star,
                Slash,
                LParen,
                RParen,
                Comma,
                End
            };
            Kind kind{Kind::End};
            float num{0.0f};
            std::string ident;
        };

        /**
         * \brief Split a `calc()`-style expression into tokens.
         */
        inline std::vector<CalcToken> tokenizeCalc(std::string_view s)
        {
            std::vector<CalcToken> out;
            size_t i = 0;
            while (i < s.size())
            {
                char c = s[i];
                if (std::isspace((unsigned char)c))
                {
                    ++i;
                    continue;
                }
                if (c == '+')
                {
                    out.push_back({CalcToken::Kind::Plus});
                    ++i;
                    continue;
                }
                if (c == '-')
                {
                    out.push_back({CalcToken::Kind::Minus});
                    ++i;
                    continue;
                }
                if (c == '*')
                {
                    out.push_back({CalcToken::Kind::Star});
                    ++i;
                    continue;
                }
                if (c == '/')
                {
                    out.push_back({CalcToken::Kind::Slash});
                    ++i;
                    continue;
                }
                if (c == '(')
                {
                    out.push_back({CalcToken::Kind::LParen});
                    ++i;
                    continue;
                }
                if (c == ')')
                {
                    out.push_back({CalcToken::Kind::RParen});
                    ++i;
                    continue;
                }
                if (c == '%')
                {
                    out.push_back({CalcToken::Kind::Percent});
                    ++i;
                    continue;
                }
                if (c == ',')
                {
                    out.push_back({CalcToken::Kind::Comma});
                    ++i;
                    continue;
                }

                if (std::isdigit((unsigned char)c) || c == '.')
                {
                    size_t start = i;
                    while (i < s.size() && (std::isdigit((unsigned char)s[i]) || s[i] == '.'))
                        ++i;
                    float v = 0.0f;
                    (void)parseFloatSV(s.substr(start, i - start), v);
                    CalcToken t;
                    t.kind = CalcToken::Kind::Number;
                    t.num = v;
                    out.push_back(t);
                    continue;
                }
                if (std::isalpha((unsigned char)c) || c == '_')
                {
                    size_t start = i;
                    while (i < s.size() && (std::isalnum((unsigned char)s[i]) || s[i] == '_'))
                        ++i;
                    CalcToken t;
                    t.kind = CalcToken::Kind::Ident;
                    t.ident = std::string(s.substr(start, i - start));
                    out.push_back(t);
                    continue;
                }
                ++i;
            }
            out.push_back({CalcToken::Kind::End});
            return out;
        }

        /** \brief Parse a float into an `Opt<float>`. Sets `is_set` on success. */
        inline bool parseOptFloatSV(std::string_view s, Opt<float> &out)
        {
            if (s.empty())
                return false;
            float v = 0.0f;
            auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), v);
            if (ec != std::errc())
                return false;
            out = v;
            return true;
        }

        /**
         * \class CalcParser
         * \brief Recursive-descent parser for `calc()`, `min()`, `max()`,
         *        `clamp()`, `round()`, `floor()`, `ceil()`, `mod()`.
         *
         * Produces a `Value` AST. The parser does not resolve units — that
         * happens later in `Value::resolveH/resolveV`.
         */
        class CalcParser
        {
        public:
            explicit CalcParser(const std::vector<CalcToken> &toks) : toks(toks) {}

            bool parse(Value &out)
            {
                out = parseExpr();
                return !errored && pos < toks.size() && toks[pos].kind == CalcToken::Kind::End;
            }

        private:
            const std::vector<CalcToken> &toks;
            size_t pos{0};
            bool errored{false};

            const CalcToken &peek() const { return toks[pos]; }
            void advance()
            {
                if (pos + 1 < toks.size())
                    ++pos;
            }
            void error() { errored = true; }

            Value parseExpr()
            {
                Value left = parseTerm();
                while (!errored && (peek().kind == CalcToken::Kind::Plus ||
                                    peek().kind == CalcToken::Kind::Minus))
                {
                    auto op = peek().kind;
                    advance();
                    Value right = parseTerm();
                    left = (op == CalcToken::Kind::Plus) ? (left + right) : (left - right);
                }
                return left;
            }

            Value parseTerm()
            {
                Value left = parseFactor();
                while (!errored && (peek().kind == CalcToken::Kind::Star ||
                                    peek().kind == CalcToken::Kind::Slash))
                {
                    auto op = peek().kind;
                    advance();
                    Value right = parseFactor();
                    left = (op == CalcToken::Kind::Star) ? left.mulWith(right)
                                                         : left.divWith(right);
                }
                return left;
            }

            Value parseFactor()
            {
                if (errored)
                    return Value::px(0.0f);
                if (peek().kind == CalcToken::Kind::Minus)
                {
                    advance();
                    return -parseFactor();
                }
                if (peek().kind == CalcToken::Kind::Plus)
                {
                    advance();
                    return parseFactor();
                }
                if (peek().kind == CalcToken::Kind::LParen)
                {
                    advance();
                    Value v = parseExpr();
                    if (peek().kind != CalcToken::Kind::RParen)
                    {
                        error();
                        return v;
                    }
                    advance();
                    return v;
                }
                if (peek().kind == CalcToken::Kind::Ident)
                {
                    std::string func = peek().ident;
                    advance();
                    if (peek().kind == CalcToken::Kind::LParen)
                    {
                        advance();
                        std::vector<Value> fargs;
                        if (peek().kind != CalcToken::Kind::RParen)
                        {
                            fargs.push_back(parseExpr());
                            while (!errored && peek().kind == CalcToken::Kind::Comma)
                            {
                                advance();
                                fargs.push_back(parseExpr());
                            }
                        }
                        if (peek().kind != CalcToken::Kind::RParen)
                        {
                            error();
                            return Value::px(0.0f);
                        }
                        advance();

                        Value r;
                        r.args = std::make_shared<std::vector<Value>>(std::move(fargs));
                        if (func == "calc")
                        {
                            if (r.args->size() == 1)
                                return r.args->at(0);
                            else
                            {
                                error();
                                return Value::px(0.0f);
                            }
                        }
                        else if (func == "min")
                            r.op = ValueOp::Min;
                        else if (func == "max")
                            r.op = ValueOp::Max;
                        else if (func == "clamp")
                            r.op = ValueOp::Clamp;
                        else if (func == "round")
                            r.op = ValueOp::Round;
                        else if (func == "floor")
                            r.op = ValueOp::Floor;
                        else if (func == "ceil")
                            r.op = ValueOp::Ceil;
                        else if (func == "mod")
                            r.op = ValueOp::Mod;
                        else
                        {
                            error();
                            return Value::px(0.0f);
                        }
                        return r;
                    }
                    error();
                    return Value::px(0.0f);
                }
                if (peek().kind == CalcToken::Kind::Number)
                {
                    float num = peek().num;
                    advance();
                    if (peek().kind == CalcToken::Kind::Percent)
                    {
                        advance();
                        return Value::percent(num);
                    }
                    if (peek().kind == CalcToken::Kind::Ident)
                    {
                        const std::string &u = peek().ident;
                        advance();
                        if (u == "px")
                            return Value::px(num);
                        if (u == "vw")
                            return Value::vw(num);
                        if (u == "vh")
                            return Value::vh(num);
                        if (u == "pw")
                            return Value::pw(num);
                        if (u == "ph")
                            return Value::ph(num);
                        return Value::px(num);
                    }
                    return Value::number(num);
                }
                error();
                return Value::px(0.0f);
            }
        };

        /**
         * \brief Split a font family list respecting quoted names.
         */
        inline FontStack parseFontStack(std::string_view raw)
        {
            FontStack out;
            size_t i = 0;
            while (i < raw.size())
            {
                while (i < raw.size() &&
                       (std::isspace((unsigned char)raw[i]) || raw[i] == ','))
                    ++i;
                if (i >= raw.size())
                    break;

                char quote = 0;
                if (raw[i] == '"' || raw[i] == '\'')
                {
                    quote = raw[i];
                    ++i;
                }

                size_t start = i;
                if (quote)
                {
                    while (i < raw.size() && raw[i] != quote)
                        ++i;
                    out.push_back(std::string(raw.substr(start, i - start)));
                    if (i < raw.size())
                        ++i;
                }
                else
                {
                    while (i < raw.size() &&
                           raw[i] != ',' &&
                           !std::isspace((unsigned char)raw[i]))
                        ++i;
                    out.push_back(std::string(raw.substr(start, i - start)));
                }
            }
            return out;
        }

    } // namespace detail

    /**
     * \brief Parse a single `Value` token.
     * \return `nullopt` on parse failure or unknown unit.
     */
    inline std::optional<Value> parseValueToken(std::string_view s)
    {
        if (s.empty())
            return std::nullopt;
        if (s == "auto")
            return Value::autoSize();

        if (s.starts_with("calc(") || s.starts_with("min(") || s.starts_with("max(") ||
            s.starts_with("clamp(") || s.starts_with("round(") || s.starts_with("floor(") ||
            s.starts_with("ceil(") || s.starts_with("mod("))
        {

            auto toks = detail::tokenizeCalc(s);
            detail::CalcParser p(toks);
            Value out;
            if (!p.parse(out))
            {
                logWarn("StyleParser", "", 0, 0, "invalid math expression '" + std::string(s) + "'");
                return std::nullopt;
            }
            return out;
        }

        size_t n = 0;
        while (n < s.size() && (std::isdigit((unsigned char)s[n]) ||
                                s[n] == '.' || s[n] == '-' || s[n] == '+'))
            ++n;

        float amount = 0.0f;
        if (!detail::parseFloatSV(s.substr(0, n), amount))
            return std::nullopt;

        std::string_view unit = s.substr(n);
        if (unit.empty() || unit == "px")
            return Px(amount);
        if (unit == "%")
            return Percent(amount);
        if (unit == "vw")
            return VW(amount);
        if (unit == "vh")
            return VH(amount);
        if (unit == "pw")
            return PW(amount);
        if (unit == "ph")
            return PH(amount);
        return std::nullopt;
    }

    /**
     * \brief Parse a color token.
     * \return `nullopt` on parse failure.
     */
    inline std::optional<Color> parseColorToken(std::string_view s)
    {
        if (s == "white")
            return Colors::White;
        if (s == "black")
            return Colors::Black;
        if (s == "transparent")
            return Colors::Blank;
        if (s == "blank")
            return Colors::Blank;
        if (s == "red")
            return Colors::Red;
        if (s == "maroon")
            return Colors::Maroon;
        if (s == "green")
            return Colors::Green;
        if (s == "blue")
            return Colors::Blue;
        if (s == "yellow")
            return Colors::Yellow;
        if (s == "gray")
            return Colors::Gray;
        if (s == "darkgray")
            return Colors::DarkGray;
        if (s == "lightgray")
            return Colors::LightGray;
        if (s.size() > 4 && s[0] == 'r' && s[1] == 'g' && s[2] == 'b')
        {
            bool hasAlpha = (s[3] == 'a');
            size_t paren = s.find('(');
            if (paren != std::string_view::npos && s.back() == ')')
            {
                std::string_view inner = s.substr(paren + 1, s.size() - paren - 2);
                std::vector<float> parts;
                std::string cur;
                for (char c : inner)
                {
                    if (c == ',')
                    {
                        try
                        {
                            parts.push_back(std::stof(cur));
                        }
                        catch (...)
                        {
                            return std::nullopt;
                        }
                        cur.clear();
                    }
                    else if (!std::isspace((unsigned char)c))
                    {
                        cur.push_back(c);
                    }
                }
                if (!cur.empty())
                {
                    try
                    {
                        parts.push_back(std::stof(cur));
                    }
                    catch (...)
                    {
                        return std::nullopt;
                    }
                }

                const size_t expected = hasAlpha ? 4 : 3;
                if (parts.size() != expected)
                    return std::nullopt;

                auto clamp255 = [](float v) -> uint8_t
                {
                    return (uint8_t)std::clamp((int)std::lround(v), 0, 255);
                };

                uint8_t r = clamp255(parts[0]);
                uint8_t g = clamp255(parts[1]);
                uint8_t b = clamp255(parts[2]);
                uint8_t a = hasAlpha
                                ? clamp255(parts[3] * 255.0f)
                                : (uint8_t)255;

                return Color{r, g, b, a};
            }
        }
        if (!s.empty() && s[0] == '#')
        {
            std::string h(s.substr(1));
            auto hex = [](char c) -> int
            {
                if (c >= '0' && c <= '9')
                    return c - '0';
                if (c >= 'a' && c <= 'f')
                    return c - 'a' + 10;
                if (c >= 'A' && c <= 'F')
                    return c - 'A' + 10;
                return 0;
            };
            if (h.size() == 3)
                return Color{(uint8_t)(hex(h[0]) * 17), (uint8_t)(hex(h[1]) * 17), (uint8_t)(hex(h[2]) * 17), 255};
            if (h.size() == 4)
                return Color{(uint8_t)(hex(h[0]) * 17), (uint8_t)(hex(h[1]) * 17), (uint8_t)(hex(h[2]) * 17), (uint8_t)(hex(h[3]) * 17)};
            if (h.size() == 6)
                return Color{(uint8_t)(hex(h[0]) * 16 + hex(h[1])), (uint8_t)(hex(h[2]) * 16 + hex(h[3])), (uint8_t)(hex(h[4]) * 16 + hex(h[5])), 255};
            if (h.size() == 8)
                return Color{(uint8_t)(hex(h[0]) * 16 + hex(h[1])), (uint8_t)(hex(h[2]) * 16 + hex(h[3])), (uint8_t)(hex(h[4]) * 16 + hex(h[5])), (uint8_t)(hex(h[6]) * 16 + hex(h[7]))};
        }
        return std::nullopt;
    }

    /**
     * \brief Parse a 1-4 value shorthand.
     * \return `nullopt` if any value fails to parse.
     */
    inline std::optional<Spacing> parseSpacingToken(std::string_view s)
    {
        std::vector<Value> vals;
        size_t i = 0;
        while (i < s.size())
        {
            while (i < s.size() && std::isspace((unsigned char)s[i]))
                ++i;
            size_t start = i;
            int depth = 0;
            while (i < s.size())
            {
                char c = s[i];
                if (c == '(')
                    ++depth;
                else if (c == ')' && depth > 0)
                    --depth;
                else if (depth == 0 && std::isspace((unsigned char)c))
                    break;
                ++i;
            }
            if (start == i)
                break;
            auto v = parseValueToken(s.substr(start, i - start));
            if (!v)
                return std::nullopt;
            vals.push_back(*v);
        }
        if (vals.size() == 1)
            return Spacing(vals[0]);
        if (vals.size() == 2)
            return Spacing(vals[0], vals[1]);
        if (vals.size() == 3)
            return Spacing(vals[0], vals[1], vals[2]);
        if (vals.size() == 4)
            return Spacing(vals[0], vals[1], vals[2], vals[3]);
        return std::nullopt;
    }

    inline std::optional<Align> parseAlignToken(std::string_view s)
    {
        if (s == "auto")
            return Align::Auto;
        if (s == "start")
            return Align::Start;
        if (s == "center")
            return Align::Center;
        if (s == "end")
            return Align::End;
        if (s == "stretch")
            return Align::Stretch;
        return std::nullopt;
    }

    inline std::optional<Direction> parseDirectionToken(std::string_view s)
    {
        if (s == "row")
            return Direction::Row;
        if (s == "column")
            return Direction::Column;
        if (s == "auto")
            return Direction::Auto;
        return std::nullopt;
    }

    inline std::optional<TextDirection> parseTextDirectionToken(std::string_view s)
    {
        if (s == "auto")
            return TextDirection::Auto;
        if (s == "ltr")
            return TextDirection::LTR;
        if (s == "rtl")
            return TextDirection::RTL;
        return std::nullopt;
    }

    inline std::optional<Justify> parseJustifyToken(std::string_view s)
    {
        if (s == "start")
            return Justify::Start;
        if (s == "center")
            return Justify::Center;
        if (s == "end")
            return Justify::End;
        if (s == "space-between")
            return Justify::SpaceBetween;
        return std::nullopt;
    }

    inline std::optional<WhiteSpace> parseWhiteSpaceToken(std::string_view s)
    {
        if (s == "normal")
            return WhiteSpace::Normal;
        if (s == "nowrap")
            return WhiteSpace::Nowrap;
        return std::nullopt;
    }

    inline std::optional<TextOverflow> parseTextOverflowToken(std::string_view s)
    {
        if (s == "visible")
            return TextOverflow::Visible;
        if (s == "ellipsis")
            return TextOverflow::Ellipsis;
        return std::nullopt;
    }

    inline std::optional<CursorShape> parseCursorToken(std::string_view s)
    {
        if (s == "auto")
            return CursorShape::Auto;
        if (s == "default")
            return CursorShape::Default;
        if (s == "pointer")
            return CursorShape::Pointer;
        if (s == "text")
            return CursorShape::Text;
        if (s == "move")
            return CursorShape::Move;
        if (s == "grab")
            return CursorShape::Grab;
        if (s == "grabbing")
            return CursorShape::Grabbing;
        if (s == "ew-resize" || s == "col-resize")
            return CursorShape::ResizeEW;
        if (s == "ns-resize" || s == "row-resize")
            return CursorShape::ResizeNS;
        if (s == "nesw-resize")
            return CursorShape::ResizeNESW;
        if (s == "nwse-resize")
            return CursorShape::ResizeNWSE;
        if (s == "not-allowed")
            return CursorShape::NotAllowed;
        if (s == "crosshair")
            return CursorShape::Crosshair;
        if (s == "wait" || s == "progress")
            return CursorShape::Wait;
        return std::nullopt;
    }

    /**
     * \brief Apply a single `key: value` declaration to \p st.
     *
     * \return `true` if the key was recognized, even if the value failed to
     *         parse. Returns `false` for unknown keys.
     */
    inline bool applyStyleAttr(Style &st, std::string_view key, std::string_view val)
    {
        if (key == "width")
        {
            if (auto v = parseValueToken(val))
                st.width = *v;
            return true;
        }
        else if (key == "height")
        {
            if (auto v = parseValueToken(val))
                st.height = *v;
            return true;
        }
        else if (key == "min-width")
        {
            if (auto v = parseValueToken(val))
                st.minWidth = *v;
            return true;
        }
        else if (key == "max-width")
        {
            if (auto v = parseValueToken(val))
                st.maxWidth = *v;
            return true;
        }
        else if (key == "min-height")
        {
            if (auto v = parseValueToken(val))
                st.minHeight = *v;
            return true;
        }
        else if (key == "max-height")
        {
            if (auto v = parseValueToken(val))
                st.maxHeight = *v;
            return true;
        }
        else if (key == "gap")
        {
            if (auto v = parseValueToken(val))
                st.gap = *v;
            return true;
        }
        else if (key == "grow")
        {
            (void)detail::parseOptFloatSV(val, st.grow);
            return true;
        }
        else if (key == "shrink")
        {
            (void)detail::parseOptFloatSV(val, st.shrink);
            return true;
        }
        else if (key == "flex")
        {
            if (auto v = parseValueToken(val))
            {
                if (v->isNumber())
                {
                    st.grow = v->asNumber();
                    st.shrink = 1.0f;
                    st.flexBasis = Value::px(0.0f);
                }
                else
                {
                    st.flexBasis = *v;
                    st.grow = 1.0f;
                    st.shrink = 1.0f;
                }
            }
            return true;
        }
        else if (key == "flex-basis")
        {
            if (auto v = parseValueToken(val))
                st.flexBasis = *v;
            return true;
        }
        else if (key == "padding")
        {
            if (auto v = parseSpacingToken(val))
                st.padding = *v;
            return true;
        }
        else if (key == "margin")
        {
            if (auto v = parseSpacingToken(val))
                st.margin = *v;
            return true;
        }
        else if (key == "background")
        {
            if (auto v = parseColorToken(val))
                st.background = *v;
            return true;
        }
        else if (key == "color")
        {
            if (auto v = parseColorToken(val))
                st.color = *v;
            return true;
        }
        else if (key == "tint")
        {
            if (auto v = parseColorToken(val))
                st.tint = *v;
            return true;
        }
        else if (key == "border-color")
        {
            if (auto v = parseColorToken(val))
                st.borderColor = *v;
            return true;
        }
        else if (key == "border-width")
        {
            if (auto v = parseSpacingToken(val))
                st.borderWidth = *v;
            return true;
        }
        else if (key == "border-top-width" || key == "border-top")
        {
            if (auto v = parseValueToken(val))
            {
                Spacing bws = st.borderWidth.get_or(Spacing());
                bws.top = *v;
                st.borderWidth = bws;
            }
            return true;
        }
        else if (key == "border-right-width" || key == "border-right")
        {
            if (auto v = parseValueToken(val))
            {
                Spacing bws = st.borderWidth.get_or(Spacing());
                bws.right = *v;
                st.borderWidth = bws;
            }
            return true;
        }
        else if (key == "border-bottom-width" || key == "border-bottom")
        {
            if (auto v = parseValueToken(val))
            {
                Spacing bws = st.borderWidth.get_or(Spacing());
                bws.bottom = *v;
                st.borderWidth = bws;
            }
            return true;
        }
        else if (key == "border-left-width" || key == "border-left")
        {
            if (auto v = parseValueToken(val))
            {
                Spacing bws = st.borderWidth.get_or(Spacing());
                bws.left = *v;
                st.borderWidth = bws;
            }
            return true;
        }
        else if (key == "radius")
        {
            if (auto v = parseValueToken(val))
                st.radius = *v;
            return true;
        }
        else if (key == "opacity")
        {
            (void)detail::parseOptFloatSV(val, st.opacity);
            return true;
        }
        else if (key == "scale")
        {
            (void)detail::parseOptFloatSV(val, st.scale);
            return true;
        }
        else if (key == "rotation")
        {
            (void)detail::parseOptFloatSV(val, st.rotation);
            return true;
        }
        else if (key == "translate-x")
        {
            if (auto v = parseValueToken(val))
                st.translateX = *v;
            return true;
        }
        else if (key == "translate-y")
        {
            if (auto v = parseValueToken(val))
                st.translateY = *v;
            return true;
        }
        else if (key == "top")
        {
            if (auto v = parseValueToken(val))
                st.top = *v;
            return true;
        }
        else if (key == "left")
        {
            if (auto v = parseValueToken(val))
                st.left = *v;
            return true;
        }
        else if (key == "right")
        {
            if (auto v = parseValueToken(val))
                st.right = *v;
            return true;
        }
        else if (key == "bottom")
        {
            if (auto v = parseValueToken(val))
                st.bottom = *v;
            return true;
        }
        else if (key == "font-size")
        {
            if (auto v = parseValueToken(val))
                st.fontSize = *v;
            return true;
        }
        else if (key == "letter-spacing")
        {
            if (auto v = parseValueToken(val))
                st.letterSpacing = *v;
            return true;
        }
        else if (key == "items-h")
        {
            if (auto v = parseAlignToken(val))
            {
                st.itemsH = *v;
                static int warned = 0;
                if (warned++ < 5)
                    logWarn("Style", "", 0, 0,
                            "items-h is deprecated, use align-items instead");
            }
            return true;
        }
        else if (key == "items-v")
        {
            if (auto v = parseAlignToken(val))
            {
                st.itemsV = *v;
                static int warned = 0;
                if (warned++ < 5)
                    logWarn("Style", "", 0, 0,
                            "items-v is deprecated, use align-items instead");
            }
            return true;
        }
        else if (key == "align-h")
        {
            if (auto v = parseAlignToken(val))
                st.alignH = *v;
            return true;
        }
        else if (key == "align-v")
        {
            if (auto v = parseAlignToken(val))
                st.alignV = *v;
            return true;
        }
        else if (key == "justify")
        {
            if (auto v = parseJustifyToken(val))
                st.justify = *v;
            return true;
        }
        else if (key == "text-align")
        {
            if (auto v = parseAlignToken(val))
                st.textAlign = *v;
            return true;
        }
        else if (key == "white-space")
        {
            if (auto v = parseWhiteSpaceToken(val))
                st.whiteSpace = *v;
            return true;
        }
        else if (key == "text-overflow")
        {
            if (auto v = parseTextOverflowToken(val))
                st.textOverflow = *v;
            return true;
        }
        else if (key == "align-items")
        {
            if (auto v = parseAlignToken(val))
                st.alignItems = *v;
            return true;
        }
        else if (key == "vertical-align")
        {
            if (auto v = parseAlignToken(val))
                st.verticalAlign = *v;
            return true;
        }
        else if (key == "transition-time")
        {
            (void)detail::parseOptFloatSV(val, st.transitionTime);
            return true;
        }
        else if (key == "ease")
        {
            TransitionFunction tf;
            if (parseEasing(val, tf))
                st.ease = tf;
            return true;
        }
        else if (key == "position")
        {
            if (val == "absolute")
                st.position = Position::Absolute;
            else if (val == "relative")
                st.position = Position::Relative;
            else
                st.position = Position::Static;
            return true;
        }
        else if (key == "z-index")
        {
            if (val == "auto")
            {
                st.zIndex = ZIndex::Auto();
            }
            else
            {
                int zi = 0;
                auto [ptr, ec] = std::from_chars(val.data(), val.data() + val.size(), zi);
                if (ec == std::errc())
                    st.zIndex = ZIndex(zi);
            }
            return true;
        }
        else if (key == "direction" || key == "flex-direction")
        {
            if (auto v = parseDirectionToken(val))
                st.direction = *v;
            return true;
        }
        else if (key == "wrap")
        {
            st.wrap = (val == "true" || val == "1" || val == "wrap");
            return true;
        }
        else if (key == "checked" || key == "value" ||
                 key == "options" || key == "passthrough" ||
                 key == "placeholder" || key == "placeholder-wrap" ||
                 key == "rows" || key == "selected" ||
                 key == "prefab" || key == "items" || key == "row-height" ||
                 key == "draggable" || key == "droppable")
        {
            return true;
        }
        else if (key == "font")
        {
            st.font = detail::parseFontStack(val);
            return true;
        }
        else if (key == "background-texture")
        {
            std::istringstream iss{std::string(val)};
            std::string name;
            if (!(iss >> name))
                return true;
            TextureRef ref;
            ref.name = name;
            int l, t, r, b;
            if (iss >> l >> t >> r >> b)
            {
                ref.left = l;
                ref.top = t;
                ref.right = r;
                ref.bottom = b;
            }
            st.backgroundTexture = ref;
            return true;
        }
        else if (key == "effect")
        {
            st.effect = std::string(val);
            return true;
        }
        else if (key == "cursor")
        {
            if (auto v = parseCursorToken(val))
                st.cursor = *v;
            return true;
        }
        else if (key == "dir")
        {
            if (auto v = parseTextDirectionToken(val))
                st.dir = *v;
            return true;
        }
        return false;
    }

    /**
     * \brief Recursively substitute `var(--name)` references in \p v.
     */
    inline std::string substituteVarRefs(
        std::string v,
        const std::unordered_map<std::string, std::string> &customProps)
    {
        auto trimLocal = [](std::string s)
        {
            size_t a = 0, b = s.size();
            while (a < b && std::isspace((unsigned char)s[a]))
                a++;
            while (b > a && std::isspace((unsigned char)s[b - 1]))
                b--;
            return s.substr(a, b - a);
        };

        bool changed = true;
        int safety = 0;
        while (changed && safety++ < 10)
        {
            changed = false;
            size_t pos = 0;
            while ((pos = v.find("var(", pos)) != std::string::npos)
            {
                size_t close = v.find(')', pos);
                if (close == std::string::npos)
                    break;
                std::string name = trimLocal(v.substr(pos + 4, close - pos - 4));
                auto it = customProps.find(name);
                if (it == customProps.end())
                {
                    pos = close + 1;
                    continue;
                }
                v.replace(pos, close - pos + 1, it->second);
                changed = true;
            }
        }
        return v;
    }

    /**
     * \brief Resolve every pending `var(...)` declaration in \p unresolved.
     */
    inline Style resolveUnresolvedProps(
        const std::unordered_map<std::string, std::string> &unresolved,
        const std::unordered_map<std::string, std::string> &customProps)
    {
        Style out;
        for (auto &[k, raw] : unresolved)
        {
            std::string resolved = substituteVarRefs(raw, customProps);
            applyStyleAttr(out, k, resolved);
        }
        return out;
    }
    /** @} */
} // namespace ZenitUI