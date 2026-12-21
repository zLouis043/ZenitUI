#include "StyleSpecs.hpp"
#include "StyleAttr.hpp"
#include "Easing.hpp"
#include "Logger.hpp"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <deque>
#include <sstream>
#include <string>
#include <unordered_map>

namespace ZenitUI
{
    namespace
    {
        std::string_view intern(std::string s)
        {
            static std::deque<std::string> pool;
            pool.push_back(std::move(s));
            return pool.back();
        }

        std::string_view trimView(std::string_view s)
        {
            size_t a = 0, b = s.size();
            while (a < b && std::isspace(static_cast<unsigned char>(s[a])))
                ++a;
            while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1])))
                --b;
            return s.substr(a, b - a);
        }

        std::vector<std::string_view> splitByChar(std::string_view s, char sep)
        {
            std::vector<std::string_view> out;
            size_t start = 0;
            for (size_t i = 0; i < s.size(); ++i)
            {
                if (s[i] == sep)
                {
                    out.push_back(s.substr(start, i - start));
                    start = i + 1;
                }
            }
            out.push_back(s.substr(start));
            return out;
        }

        std::vector<std::string_view> splitSpaces(std::string_view s)
        {
            std::vector<std::string_view> out;
            size_t start = 0;
            for (size_t i = 0; i < s.size(); ++i)
            {
                if (std::isspace(static_cast<unsigned char>(s[i])))
                {
                    if (i > start)
                        out.push_back(s.substr(start, i - start));
                    start = i + 1;
                }
            }
            if (start < s.size())
                out.push_back(s.substr(start));
            return out;
        }

        bool parseStrictFloat(std::string_view s, float &out)
        {
            s = trimView(s);
            if (s.empty())
                return false;
            auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), out);
            return ec == std::errc() && ptr == s.data() + s.size();
        }

        bool parseStrictInt(std::string_view s, int &out)
        {
            s = trimView(s);
            if (s.empty())
                return false;
            auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), out);
            return ec == std::errc() && ptr == s.data() + s.size();
        }

        bool parseStrictDurationSec(std::string_view s, float &out, bool allowBareNumber)
        {
            s = trimView(s);
            if (s.empty())
                return false;
            if (s.size() >= 2 && s.substr(s.size() - 2) == "ms")
            {
                float v = 0.0f;
                if (!parseStrictFloat(s.substr(0, s.size() - 2), v))
                    return false;
                out = v / 1000.0f;
                return true;
            }
            if (s.back() == 's')
                return parseStrictFloat(s.substr(0, s.size() - 1), out);
            if (allowBareNumber)
                return parseStrictFloat(s, out);
            return false;
        }

        void reportMissingPrelude(const ParseCtx &ctx, std::string_view key, std::string_view req)
        {
            std::string msg = "'" + std::string(key) + "' used without a preceding '" +
                              std::string(req) + ":' block. Ignored.";
            if (ctx.sink)
                ctx.sink->report(makeDiagnostic(DiagnosticCode::UnexpectedToken, DiagnosticSeverity::Warning, ctx.span, std::move(msg)));
            else
                logWarn("StyleParser", ctx.span.file, ctx.span.line, ctx.span.column, msg);
        }

        // ---- Keyword tables (single source of truth for parsing + syntax) ----

        template <typename Enum>
        struct KeywordEntry
        {
            std::string_view key;
            Enum value;
        };

        template <typename Enum, std::size_t N>
        std::string_view keywordSyntax(const KeywordEntry<Enum> (&entries)[N])
        {
            std::string out;
            for (std::size_t i = 0; i < N; ++i)
            {
                if (i)
                    out += " | ";
                out += entries[i].key;
            }
            return intern(std::move(out));
        }

        template <typename Enum, std::size_t N>
        bool parseKeyword(const KeywordEntry<Enum> (&entries)[N], std::string_view raw, Enum &out)
        {
            std::string_view v = trimView(raw);
            for (const auto &e : entries)
            {
                if (v == e.key)
                {
                    out = e.value;
                    return true;
                }
            }
            return false;
        }

        template <typename Enum, std::size_t N>
        ParseResult applyKeyword(const KeywordEntry<Enum> (&entries)[N], Opt<Enum> &dst, std::string_view raw)
        {
            Enum val{};
            if (!parseKeyword(entries, raw, val))
                return ParseResult::Invalid;
            dst = val;
            return ParseResult::Ok;
        }

        constexpr KeywordEntry<Align> kAlign[] = {
            {"auto", Align::Auto},
            {"start", Align::Start},
            {"center", Align::Center},
            {"end", Align::End},
            {"stretch", Align::Stretch},
        };

        constexpr KeywordEntry<Justify> kJustify[] = {
            {"start", Justify::Start},
            {"center", Justify::Center},
            {"end", Justify::End},
            {"space-between", Justify::SpaceBetween},
        };

        constexpr KeywordEntry<Direction> kDirection[] = {
            {"auto", Direction::Auto},
            {"row", Direction::Row},
            {"column", Direction::Column},
        };

        constexpr KeywordEntry<Position> kPosition[] = {
            {"static", Position::Static},
            {"relative", Position::Relative},
            {"absolute", Position::Absolute},
        };

        constexpr KeywordEntry<Overflow> kOverflow[] = {
            {"visible", Overflow::Visible},
            {"hidden", Overflow::Hidden},
            {"scroll", Overflow::Scroll},
            {"auto", Overflow::Auto},
        };

        constexpr KeywordEntry<WhiteSpace> kWhiteSpace[] = {
            {"normal", WhiteSpace::Normal},
            {"nowrap", WhiteSpace::Nowrap},
        };

        constexpr KeywordEntry<TextOverflow> kTextOverflow[] = {
            {"visible", TextOverflow::Visible},
            {"ellipsis", TextOverflow::Ellipsis},
        };

        constexpr KeywordEntry<TextDirection> kTextDirection[] = {
            {"auto", TextDirection::Auto},
            {"ltr", TextDirection::LTR},
            {"rtl", TextDirection::RTL},
        };

        constexpr KeywordEntry<CursorShape> kCursor[] = {
            {"auto", CursorShape::Auto},
            {"default", CursorShape::Default},
            {"pointer", CursorShape::Pointer},
            {"text", CursorShape::Text},
            {"move", CursorShape::Move},
            {"grab", CursorShape::Grab},
            {"grabbing", CursorShape::Grabbing},
            {"ew-resize", CursorShape::ResizeEW},
            {"col-resize", CursorShape::ResizeEW},
            {"ns-resize", CursorShape::ResizeNS},
            {"row-resize", CursorShape::ResizeNS},
            {"nesw-resize", CursorShape::ResizeNESW},
            {"nwse-resize", CursorShape::ResizeNWSE},
            {"not-allowed", CursorShape::NotAllowed},
            {"crosshair", CursorShape::Crosshair},
            {"wait", CursorShape::Wait},
            {"progress", CursorShape::Wait},
        };

        constexpr KeywordEntry<bool> kWrap[] = {
            {"true", true},
            {"false", false},
            {"1", true},
            {"0", false},
            {"wrap", true},
            {"nowrap", false},
        };

        constexpr KeywordEntry<bool> kAnimDirection[] = {
            {"normal", false},
            {"alternate", true},
        };

        constexpr KeywordEntry<bool> kAnimFillMode[] = {
            {"none", false},
            {"forwards", true},
            {"both", true},
        };

        // ---- Generic composable parsers ----

        template <Opt<Value> Style::*Member>
        ParseResult applyValueProp(Style &st, std::string_view raw, const ParseCtx &)
        {
            if (auto v = parseValueToken(trimView(raw)))
            {
                st.*Member = *v;
                return ParseResult::Ok;
            }
            return ParseResult::Invalid;
        }

        template <Opt<Color> Style::*Member>
        ParseResult applyColorProp(Style &st, std::string_view raw, const ParseCtx &)
        {
            if (auto v = parseColorToken(trimView(raw)))
            {
                st.*Member = *v;
                return ParseResult::Ok;
            }
            return ParseResult::Invalid;
        }

        template <Opt<Spacing> Style::*Member>
        ParseResult applySpacingProp(Style &st, std::string_view raw, const ParseCtx &)
        {
            if (auto v = parseSpacingToken(trimView(raw)))
            {
                st.*Member = *v;
                return ParseResult::Ok;
            }
            return ParseResult::Invalid;
        }

        template <Opt<float> Style::*Member>
        ParseResult applyFloatProp(Style &st, std::string_view raw, const ParseCtx &)
        {
            float v = 0.0f;
            if (!parseStrictFloat(raw, v))
                return ParseResult::Invalid;
            st.*Member = v;
            return ParseResult::Ok;
        }

        template <Value Spacing::*Side>
        ParseResult applyBorderSideProp(Style &st, std::string_view raw, const ParseCtx &)
        {
            if (auto v = parseValueToken(trimView(raw)))
            {
                Spacing bws = st.borderWidth.get_or(Spacing());
                bws.*Side = *v;
                st.borderWidth = bws;
                return ParseResult::Ok;
            }
            return ParseResult::Invalid;
        }

        ParseResult applyCornerRadiusProp(Style &st, std::string_view raw, const ParseCtx &)
        {
            if (auto r = parseCornerRadiusToken(trimView(raw)))
            {
                st.radius = *r;
                return ParseResult::Ok;
            }
            return ParseResult::Invalid;
        }

        template <Value CornerRadius::*Corner>
        ParseResult applyCornerRadiusSideProp(Style &st, std::string_view raw, const ParseCtx &)
        {
            if (auto v = parseValueToken(trimView(raw)))
            {
                CornerRadius cr = st.radius.get_or(CornerRadius());
                cr.*Corner = *v;
                st.radius = cr;
                return ParseResult::Ok;
            }
            return ParseResult::Invalid;
        }

        // ---- Dedicated parsers for shorthands and composite values ----

        ParseResult applyFlex(Style &st, std::string_view raw, const ParseCtx &)
        {
            auto v = parseValueToken(trimView(raw));
            if (!v)
                return ParseResult::Invalid;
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
            return ParseResult::Ok;
        }

        ParseResult applyOverflowBoth(Style &st, std::string_view raw, const ParseCtx &)
        {
            Overflow o{};
            if (!parseKeyword(kOverflow, raw, o))
                return ParseResult::Invalid;
            st.overflowX = o;
            st.overflowY = o;
            return ParseResult::Ok;
        }

        ParseResult applyZIndex(Style &st, std::string_view raw, const ParseCtx &)
        {
            std::string_view v = trimView(raw);
            if (v == "auto")
            {
                st.zIndex = ZIndex::Auto();
                return ParseResult::Ok;
            }
            int zi = 0;
            if (!parseStrictInt(v, zi))
                return ParseResult::Invalid;
            st.zIndex = ZIndex(zi);
            return ParseResult::Ok;
        }

        ParseResult applyBackgroundTexture(Style &st, std::string_view raw, const ParseCtx &)
        {
            auto toks = splitSpaces(trimView(raw));
            if (toks.empty() || (toks.size() != 1 && toks.size() != 5))
                return ParseResult::Invalid;
            TextureRef ref;
            ref.name = std::string(toks[0]);
            if (toks.size() == 5)
            {
                int l = 0, t = 0, r = 0, b = 0;
                if (!parseStrictInt(toks[1], l) ||
                    !parseStrictInt(toks[2], t) ||
                    !parseStrictInt(toks[3], r) ||
                    !parseStrictInt(toks[4], b))
                    return ParseResult::Invalid;
                ref.left = static_cast<int16_t>(l);
                ref.top = static_cast<int16_t>(t);
                ref.right = static_cast<int16_t>(r);
                ref.bottom = static_cast<int16_t>(b);
            }
            st.backgroundTexture = std::move(ref);
            return ParseResult::Ok;
        }

        ParseResult applyFont(Style &st, std::string_view raw, const ParseCtx &)
        {
            FontStack fs = detail::parseFontStack(trimView(raw));
            if (fs.empty())
                return ParseResult::Invalid;
            st.font = std::move(fs);
            return ParseResult::Ok;
        }

        ParseResult applyEffect(Style &st, std::string_view raw, const ParseCtx &)
        {
            std::string_view v = trimView(raw);
            if (v.empty())
                return ParseResult::Invalid;
            st.effect = std::string(v);
            return ParseResult::Ok;
        }

        ParseResult applyRotation(Style &st, std::string_view raw, const ParseCtx &)
        {
            std::string_view v = trimView(raw);
            if (v.size() >= 3 && v.substr(v.size() - 3) == "deg")
                v = trimView(v.substr(0, v.size() - 3));
            float deg = 0.0f;
            if (!parseStrictFloat(v, deg))
                return ParseResult::Invalid;
            st.rotation = deg;
            return ParseResult::Ok;
        }

        ParseResult applyBoxShadow(Style &st, std::string_view raw, const ParseCtx &)
        {
            auto tokens = splitSpaces(trimView(raw));
            if (tokens.size() < 3 || tokens.size() > 4)
                return ParseResult::Invalid;
            auto x = parseValueToken(tokens[0]);
            auto y = parseValueToken(tokens[1]);
            auto b = parseValueToken(tokens[2]);
            if (!x || !y || !b)
                return ParseResult::Invalid;
            BoxShadow s;
            s.enabled = true;
            s.x = *x;
            s.y = *y;
            s.blur = *b;
            if (tokens.size() == 4)
            {
                auto c = parseColorToken(tokens[3]);
                if (!c)
                    return ParseResult::Invalid;
                s.color = *c;
            }
            else
            {
                s.color = Color{0, 0, 0, 128};
            }
            st.boxShadow = s;
            return ParseResult::Ok;
        }

        ParseResult applyFilter(Style &st, std::string_view raw, const ParseCtx &)
        {
            std::string_view cur = trimView(raw);
            if (cur.empty())
                return ParseResult::Invalid;
            std::vector<FilterRef> refs;
            size_t pos = 0;
            while (pos < cur.size())
            {
                size_t comma = pos;
                int depth = 0;
                while (comma < cur.size())
                {
                    char c = cur[comma];
                    if (c == '(')
                        ++depth;
                    else if (c == ')')
                        --depth;
                    else if (c == ',' && depth == 0)
                        break;
                    ++comma;
                }
                if (depth != 0)
                    return ParseResult::Invalid;
                std::string_view part = trimView(cur.substr(pos, comma - pos));
                pos = (comma < cur.size()) ? comma + 1 : cur.size();
                if (part.empty())
                    continue;

                FilterRef ref;
                size_t lparen = part.find('(');
                if (lparen == std::string_view::npos)
                {
                    ref.name = std::string(part);
                }
                else
                {
                    size_t rparen = part.rfind(')');
                    if (rparen == std::string_view::npos || rparen < lparen)
                        return ParseResult::Invalid;
                    ref.name = std::string(trimView(part.substr(0, lparen)));
                    std::string_view args = part.substr(lparen + 1, rparen - lparen - 1);
                    std::string curArg;
                    int argDepth = 0;
                    for (char c : args)
                    {
                        if (c == '(')
                            ++argDepth;
                        else if (c == ')')
                            --argDepth;
                        if (c == ',' && argDepth == 0)
                        {
                            ref.args.push_back(std::string(trimView(curArg)));
                            curArg.clear();
                        }
                        else
                        {
                            curArg.push_back(c);
                        }
                    }
                    if (!curArg.empty())
                        ref.args.push_back(std::string(trimView(curArg)));
                }
                if (ref.name.empty())
                    return ParseResult::Invalid;
                refs.push_back(std::move(ref));
            }
            if (refs.empty())
                return ParseResult::Invalid;
            st.filters = std::move(refs);
            return ParseResult::Ok;
        }

        ParseResult applyTransitionTime(Style &st, std::string_view raw, const ParseCtx &)
        {
            float sec = 0.0f;
            if (!parseStrictDurationSec(raw, sec, /*allowBareNumber=*/true))
                return ParseResult::Invalid;
            st.transitionTime = sec;
            return ParseResult::Ok;
        }

        ParseResult applyEase(Style &st, std::string_view raw, const ParseCtx &)
        {
            TransitionFunction tf;
            if (!parseEasing(trimView(raw), tf))
                return ParseResult::Invalid;
            st.ease = tf;
            return ParseResult::Ok;
        }

        ParseResult applyTransition(Style &st, std::string_view raw, const ParseCtx &)
        {
            std::vector<TransitionSpec> specs;
            for (auto part : splitByChar(trimView(raw), ','))
            {
                auto tokens = splitSpaces(trimView(part));
                if (tokens.empty())
                    continue;
                TransitionSpec spec;
                spec.prop = kebabToCamel(tokens[0]);
                for (size_t i = 1; i < tokens.size(); ++i)
                {
                    const auto &t = tokens[i];
                    TransitionFunction tf;
                    if (parseEasing(t, tf))
                    {
                        spec.ease = tf;
                        continue;
                    }
                    float d = 0.0f;
                    if (parseStrictDurationSec(t, d, /*allowBareNumber=*/false))
                    {
                        spec.duration = d;
                        continue;
                    }
                    return ParseResult::Invalid;
                }
                specs.push_back(std::move(spec));
            }
            if (specs.empty())
                return ParseResult::Invalid;
            st.transitions = std::move(specs);
            return ParseResult::Ok;
        }

        ParseResult applyTransitionDelay(Style &st, std::string_view raw, const ParseCtx &ctx)
        {
            if (!st.transitions.is_set)
            {
                reportMissingPrelude(ctx, "transition-delay", "transition");
                return ParseResult::Reported;
            }
            float d = 0.0f;
            if (!parseStrictDurationSec(raw, d, /*allowBareNumber=*/true))
                return ParseResult::Invalid;
            for (auto &s : st.transitions.value)
                s.delay = d;
            return ParseResult::Ok;
        }

        ParseResult applyTransitionDuration(Style &st, std::string_view raw, const ParseCtx &ctx)
        {
            if (!st.transitions.is_set)
            {
                reportMissingPrelude(ctx, "transition-duration", "transition");
                return ParseResult::Reported;
            }
            float d = 0.0f;
            if (!parseStrictDurationSec(raw, d, /*allowBareNumber=*/true))
                return ParseResult::Invalid;
            for (auto &s : st.transitions.value)
                s.duration = d;
            return ParseResult::Ok;
        }

        ParseResult applyTransitionTimingFunction(Style &st, std::string_view raw, const ParseCtx &ctx)
        {
            if (!st.transitions.is_set)
            {
                reportMissingPrelude(ctx, "transition-timing-function", "transition");
                return ParseResult::Reported;
            }
            TransitionFunction tf;
            if (!parseEasing(trimView(raw), tf))
                return ParseResult::Invalid;
            for (auto &s : st.transitions.value)
                s.ease = tf;
            return ParseResult::Ok;
        }

        ParseResult applyAnimation(Style &st, std::string_view raw, const ParseCtx &)
        {
            std::vector<AnimationRef> anims;
            for (auto part : splitByChar(trimView(raw), ','))
            {
                auto tokens = splitSpaces(trimView(part));
                if (tokens.empty())
                    continue;
                AnimationRef a;
                a.name = std::string(tokens[0]);
                bool durSet = false;
                bool delaySet = false;
                for (size_t i = 1; i < tokens.size(); ++i)
                {
                    const auto &t = tokens[i];
                    if (t == "infinite")
                    {
                        a.iterations = -1;
                        continue;
                    }
                    if (t == "alternate")
                    {
                        a.alternate = true;
                        continue;
                    }
                    if (t == "forwards" || t == "both")
                    {
                        a.fillForwards = true;
                        continue;
                    }
                    if (t == "none" || t == "running" || t == "normal")
                        continue;
                    TransitionFunction tf;
                    if (parseEasing(t, tf))
                    {
                        a.ease = tf;
                        continue;
                    }
                    float d = 0.0f;
                    if (parseStrictDurationSec(t, d, /*allowBareNumber=*/false))
                    {
                        if (!durSet)
                        {
                            a.duration = d;
                            durSet = true;
                        }
                        else if (!delaySet)
                        {
                            a.delay = d;
                            delaySet = true;
                        }
                        continue;
                    }
                    int n = 0;
                    if (parseStrictInt(t, n))
                    {
                        a.iterations = n;
                        continue;
                    }
                    return ParseResult::Invalid;
                }
                anims.push_back(std::move(a));
            }
            if (anims.empty())
                return ParseResult::Invalid;
            st.animations = std::move(anims);
            return ParseResult::Ok;
        }

        ParseResult applyAnimationDelay(Style &st, std::string_view raw, const ParseCtx &ctx)
        {
            if (!st.animations.is_set)
            {
                reportMissingPrelude(ctx, "animation-delay", "animation");
                return ParseResult::Reported;
            }
            float d = 0.0f;
            if (!parseStrictDurationSec(raw, d, /*allowBareNumber=*/true))
                return ParseResult::Invalid;
            for (auto &a : st.animations.value)
                a.delay = d;
            return ParseResult::Ok;
        }

        ParseResult applyAnimationDuration(Style &st, std::string_view raw, const ParseCtx &ctx)
        {
            if (!st.animations.is_set)
            {
                reportMissingPrelude(ctx, "animation-duration", "animation");
                return ParseResult::Reported;
            }
            float d = 0.0f;
            if (!parseStrictDurationSec(raw, d, /*allowBareNumber=*/true))
                return ParseResult::Invalid;
            for (auto &a : st.animations.value)
                a.duration = d;
            return ParseResult::Ok;
        }

        ParseResult applyAnimationTimingFunction(Style &st, std::string_view raw, const ParseCtx &ctx)
        {
            if (!st.animations.is_set)
            {
                reportMissingPrelude(ctx, "animation-timing-function", "animation");
                return ParseResult::Reported;
            }
            TransitionFunction tf;
            if (!parseEasing(trimView(raw), tf))
                return ParseResult::Invalid;
            for (auto &a : st.animations.value)
                a.ease = tf;
            return ParseResult::Ok;
        }

        ParseResult applyAnimationIterationCount(Style &st, std::string_view raw, const ParseCtx &ctx)
        {
            if (!st.animations.is_set)
            {
                reportMissingPrelude(ctx, "animation-iteration-count", "animation");
                return ParseResult::Reported;
            }
            std::string_view v = trimView(raw);
            int n = 1;
            if (v == "infinite")
                n = -1;
            else if (!parseStrictInt(v, n))
                return ParseResult::Invalid;
            for (auto &a : st.animations.value)
                a.iterations = n;
            return ParseResult::Ok;
        }

        ParseResult applyAnimationDirection(Style &st, std::string_view raw, const ParseCtx &ctx)
        {
            if (!st.animations.is_set)
            {
                reportMissingPrelude(ctx, "animation-direction", "animation");
                return ParseResult::Reported;
            }
            bool alt = false;
            if (!parseKeyword(kAnimDirection, raw, alt))
                return ParseResult::Invalid;
            for (auto &a : st.animations.value)
                a.alternate = alt;
            return ParseResult::Ok;
        }

        ParseResult applyAnimationFillMode(Style &st, std::string_view raw, const ParseCtx &ctx)
        {
            if (!st.animations.is_set)
            {
                reportMissingPrelude(ctx, "animation-fill-mode", "animation");
                return ParseResult::Reported;
            }
            bool fwd = false;
            if (!parseKeyword(kAnimFillMode, raw, fwd))
                return ParseResult::Invalid;
            for (auto &a : st.animations.value)
                a.fillForwards = fwd;
            return ParseResult::Ok;
        }

        bool parseSingleGridTrack(std::string_view tok, GridTrack &out)
        {
            tok = trimView(tok);
            if (tok.empty())
                return false;
            if (tok == "auto")
            {
                out = GridTrack::Auto();
                return true;
            }
            if (tok.size() > 2 && tok.substr(tok.size() - 2) == "fr")
            {
                float f = 0.0f;
                if (!parseStrictFloat(tok.substr(0, tok.size() - 2), f) || f < 0.0f)
                    return false;
                out = GridTrack::Fr(f);
                return true;
            }
            if (auto v = parseValueToken(tok))
            {
                out = v->isAuto() ? GridTrack::Auto() : GridTrack::Fixed(*v);
                return true;
            }
            return false;
        }

        bool splitTopLevelTokens(std::string_view s, std::vector<std::string_view> &out)
        {
            out.clear();
            int depth = 0;
            size_t start = std::string_view::npos;
            for (size_t i = 0; i < s.size(); ++i)
            {
                char c = s[i];
                if (c == '(')
                {
                    if (start == std::string_view::npos)
                        start = i;
                    ++depth;
                }
                else if (c == ')')
                {
                    --depth;
                    if (depth < 0)
                        return false;
                }
                else if (depth == 0 && std::isspace(static_cast<unsigned char>(c)))
                {
                    if (start != std::string_view::npos)
                    {
                        out.push_back(s.substr(start, i - start));
                        start = std::string_view::npos;
                    }
                }
                else if (start == std::string_view::npos)
                {
                    start = i;
                }
            }
            if (depth != 0)
                return false;
            if (start != std::string_view::npos)
                out.push_back(s.substr(start));
            return true;
        }

        bool parseGridTrackList(std::string_view raw, std::vector<GridTrack> &out, bool allowRepeat = true)
        {
            raw = trimView(raw);
            if (raw.empty())
                return false;
            if (raw == "none")
            {
                out.clear();
                return true;
            }

            std::vector<std::string_view> toks;
            if (!splitTopLevelTokens(raw, toks) || toks.empty())
                return false;

            std::vector<GridTrack> parsed;
            for (std::string_view tok : toks)
            {
                if (tok.size() >= 8 && tok.rfind("repeat(", 0) == 0 && tok.back() == ')')
                {
                    if (!allowRepeat)
                        return false;
                    std::string_view inside = tok.substr(7, tok.size() - 8);
                    size_t comma = std::string_view::npos;
                    int depth = 0;
                    for (size_t i = 0; i < inside.size(); ++i)
                    {
                        if (inside[i] == '(')
                            ++depth;
                        else if (inside[i] == ')')
                            --depth;
                        else if (inside[i] == ',' && depth == 0)
                        {
                            comma = i;
                            break;
                        }
                    }
                    if (comma == std::string_view::npos)
                        return false;

                    int count = 0;
                    if (!parseStrictInt(inside.substr(0, comma), count) || count < 1 || count > 256)
                        return false;

                    std::vector<GridTrack> inner;
                    if (!parseGridTrackList(inside.substr(comma + 1), inner, /*allowRepeat=*/false) || inner.empty())
                        return false;
                    if (parsed.size() + inner.size() * static_cast<size_t>(count) > 256)
                        return false;

                    for (int rep = 0; rep < count; ++rep)
                        parsed.insert(parsed.end(), inner.begin(), inner.end());
                    continue;
                }

                GridTrack tr;
                if (!parseSingleGridTrack(tok, tr))
                    return false;
                parsed.push_back(std::move(tr));
            }

            if (parsed.empty())
                return false;
            out = std::move(parsed);
            return true;
        }

        template <Opt<SharedVector<GridTrack>> Style::*Member>
        ParseResult applyGridTemplate(Style &st, std::string_view raw, const ParseCtx &)
        {
            std::vector<GridTrack> tracks;
            if (!parseGridTrackList(raw, tracks))
                return ParseResult::Invalid;
            st.*Member = std::move(tracks);
            return ParseResult::Ok;
        }

        bool parseGridPlacement(std::string_view raw, GridPlacement &out)
        {
            raw = trimView(raw);
            if (raw.empty())
                return false;

            const size_t slash = raw.find('/');
            if (slash == std::string_view::npos)
            {
                if (raw == "auto")
                {
                    out = GridPlacement::Auto(1);
                    return true;
                }
                auto toks = splitSpaces(raw);
                if (toks.size() == 1)
                {
                    int line = 0;
                    if (!parseStrictInt(toks[0], line) || line < 1)
                        return false;
                    out = GridPlacement::Line(line, 1);
                    return true;
                }
                if (toks.size() == 2 && toks[0] == "span")
                {
                    int sp = 0;
                    if (!parseStrictInt(toks[1], sp) || sp < 1)
                        return false;
                    out = GridPlacement::Auto(sp);
                    return true;
                }
                return false;
            }

            // Disallow more than one '/'
            if (raw.find('/', slash + 1) != std::string_view::npos)
                return false;

            std::string_view lhs = trimView(raw.substr(0, slash));
            std::string_view rhs = trimView(raw.substr(slash + 1));
            if (lhs.empty() || rhs.empty())
                return false;

            int start = 0;
            if (lhs != "auto")
            {
                if (!parseStrictInt(lhs, start) || start < 1)
                    return false;
            }

            int span = 1;
            if (rhs != "auto")
            {
                auto rtoks = splitSpaces(rhs);
                if (rtoks.size() == 2 && rtoks[0] == "span")
                {
                    if (!parseStrictInt(rtoks[1], span) || span < 1)
                        return false;
                }
                else if (rtoks.size() == 1)
                {
                    int endLine = 0;
                    if (!parseStrictInt(rtoks[0], endLine) || start < 1 || endLine <= start)
                        return false;
                    span = endLine - start;
                }
                else
                {
                    return false;
                }
            }

            out = (start <= 0) ? GridPlacement::Auto(span)
                               : GridPlacement::Line(start, span);
            return true;
        }

        template <Opt<GridPlacement> Style::*Member>
        ParseResult applyGridPlacement(Style &st, std::string_view raw, const ParseCtx &)
        {
            GridPlacement gp;
            if (!parseGridPlacement(raw, gp))
                return ParseResult::Invalid;
            st.*Member = gp;
            return ParseResult::Ok;
        }

        // ---- Builder helpers ----

        PropSpec P(std::string_view name, std::string_view group, std::string_view syntax,
                   std::string_view example, std::string_view description, StyleApplyFn fn)
        {
            return PropSpec{name, group, syntax, example, {intern(kebabToCamel(name))}, description, fn, {}, {}};
        }

        PropSpec S(std::string_view name, std::string_view group, std::string_view syntax,
                   std::string_view example, std::vector<std::string_view> sets,
                   std::string_view description, StyleApplyFn fn, std::string_view prelude = {})
        {
            return PropSpec{name, group, syntax, example, std::move(sets), description, fn, prelude, {}};
        }

        constexpr std::string_view VAL = "<value>";
        constexpr std::string_view COL = "<color>";
        constexpr std::string_view SPACING = "<value>{1,4}";
    } // namespace

    const std::vector<PropSpec> &stylePropSpecs()
    {
        static const std::vector<PropSpec> table = []
        {
            std::vector<PropSpec> t;
            t.reserve(80);

            // ---- Sizing ----
            t.push_back(P("width", "Sizing", VAL, "200px", "Preferred width. `auto` sizes to content.", &applyValueProp<&Style::width>));
            t.push_back(P("height", "Sizing", VAL, "50%", "Preferred height. `auto` sizes to content.", &applyValueProp<&Style::height>));
            t.push_back(P("min-width", "Sizing", VAL, "120px", "Lower bound for the width.", &applyValueProp<&Style::minWidth>));
            t.push_back(P("max-width", "Sizing", VAL, "640px", "Upper bound for the width.", &applyValueProp<&Style::maxWidth>));
            t.push_back(P("min-height", "Sizing", VAL, "32px", "Lower bound for the height.", &applyValueProp<&Style::minHeight>));
            t.push_back(P("max-height", "Sizing", VAL, "480px", "Upper bound for the height.", &applyValueProp<&Style::maxHeight>));

            // ---- Flex ----
            t.push_back(P("grow", "Flex", "<number>", "1", "Share of the free main-axis space this child receives.", &applyFloatProp<&Style::grow>));
            t.push_back(P("shrink", "Flex", "<number>", "0", "How much this child shrinks when the container overflows.", &applyFloatProp<&Style::shrink>));
            t.push_back(P("flex-basis", "Flex", VAL, "100px", "Initial main-axis size before growing or shrinking.", &applyValueProp<&Style::flexBasis>));
            t.push_back(S("flex", "Flex", "<number> | <value>", "1", {"grow", "shrink", "flexBasis"},
                          "Shorthand. A bare number means `grow: N; shrink: 1; flex-basis: 0px`; a length sets `flex-basis` with `grow: 1`.",
                          &applyFlex));
            t.push_back(P("gap", "Flex", VAL, "8px", "Space between children of a stack.", &applyValueProp<&Style::gap>));
            t.push_back(P("direction", "Flex", keywordSyntax(kDirection), "row",
                          "Main axis of a container. `auto` keeps the layout type's own axis.",
                          [](Style &st, std::string_view v, const ParseCtx &)
                          { return applyKeyword(kDirection, st.direction, v); }));
            t.push_back(S("flex-direction", "Flex", keywordSyntax(kDirection), "column", {"direction"},
                          "Alias of `direction`.",
                          [](Style &st, std::string_view v, const ParseCtx &)
                          { return applyKeyword(kDirection, st.direction, v); }));
            t.push_back(P("wrap", "Flex", keywordSyntax(kWrap), "true",
                          "Wraps children onto new lines in horizontal containers.",
                          [](Style &st, std::string_view v, const ParseCtx &)
                          { return applyKeyword(kWrap, st.wrap, v); }));
            t.push_back(P("justify", "Flex", keywordSyntax(kJustify), "space-between",
                          "Distribution along the main axis.",
                          [](Style &st, std::string_view v, const ParseCtx &)
                          { return applyKeyword(kJustify, st.justify, v); }));
            t.push_back(P("align-items", "Flex", keywordSyntax(kAlign), "center",
                          "Default cross-axis alignment of the children.",
                          [](Style &st, std::string_view v, const ParseCtx &)
                          { return applyKeyword(kAlign, st.alignItems, v); }));
            t.push_back(P("align-h", "Flex", keywordSyntax(kAlign), "center",
                          "Horizontal self-alignment inside the parent.",
                          [](Style &st, std::string_view v, const ParseCtx &)
                          { return applyKeyword(kAlign, st.alignH, v); }));
            t.push_back(P("align-v", "Flex", keywordSyntax(kAlign), "end",
                          "Vertical self-alignment inside the parent.",
                          [](Style &st, std::string_view v, const ParseCtx &)
                          { return applyKeyword(kAlign, st.alignV, v); }));
            t.push_back(P("vertical-align", "Flex", keywordSyntax(kAlign), "center",
                          "Vertical alignment of content inside the node.",
                          [](Style &st, std::string_view v, const ParseCtx &)
                          { return applyKeyword(kAlign, st.verticalAlign, v); }));

            // ---- Grid ----
            t.push_back(P("column-gap", "Grid", VAL, "12px",
                          "Horizontal gap between columns/items (`auto` falls back to `gap`).",
                          &applyValueProp<&Style::columnGap>));
            t.push_back(P("row-gap", "Grid", VAL, "8px",
                          "Vertical gap between rows/lines (`auto` falls back to `gap`).",
                          &applyValueProp<&Style::rowGap>));
            t.push_back(P("grid-template-columns", "Grid", "none | (<value> | <num>fr | auto | repeat(<n>, ...))+",
                          "repeat(3, 1fr)",
                          "Column track sizes of a 2D grid (`px`, `%`, `fr`, `auto`, `repeat()`).",
                          &applyGridTemplate<&Style::gridTemplateColumns>));
            t.push_back(P("grid-template-rows", "Grid", "none | (<value> | <num>fr | auto | repeat(<n>, ...))+",
                          "auto 1fr",
                          "Row track sizes of a 2D grid (`px`, `%`, `fr`, `auto`, `repeat()`).",
                          &applyGridTemplate<&Style::gridTemplateRows>));
            t.push_back(P("grid-column", "Grid", "auto | <line> | span <n> | <start> / <end|span n>",
                          "1 / 3",
                          "Horizontal placement and column span of a grid item (1-based lines).",
                          &applyGridPlacement<&Style::gridColumn>));
            t.push_back(P("grid-row", "Grid", "auto | <line> | span <n> | <start> / <end|span n>",
                          "span 2",
                          "Vertical placement and row span of a grid item (1-based lines).",
                          &applyGridPlacement<&Style::gridRow>));

            // ---- Spacing ----
            t.push_back(P("margin", "Spacing", SPACING, "4px 8px", "Outer spacing. 1 to 4 values in CSS order (top right bottom left).", &applySpacingProp<&Style::margin>));
            t.push_back(P("padding", "Spacing", SPACING, "12px 24px", "Inner spacing. 1 to 4 values in CSS order.", &applySpacingProp<&Style::padding>));

            // ---- Positioning ----
            t.push_back(P("position", "Positioning", keywordSyntax(kPosition), "absolute",
                          "Positioning scheme.",
                          [](Style &st, std::string_view v, const ParseCtx &)
                          { return applyKeyword(kPosition, st.position, v); }));
            t.push_back(P("top", "Positioning", VAL, "10px", "Offset from the top edge (positioned nodes).", &applyValueProp<&Style::top>));
            t.push_back(P("left", "Positioning", VAL, "10px", "Offset from the left edge (positioned nodes).", &applyValueProp<&Style::left>));
            t.push_back(P("right", "Positioning", VAL, "10px", "Offset from the right edge (positioned nodes).", &applyValueProp<&Style::right>));
            t.push_back(P("bottom", "Positioning", VAL, "10px", "Offset from the bottom edge (positioned nodes).", &applyValueProp<&Style::bottom>));
            t.push_back(P("z-index", "Positioning", "auto | <integer>", "5", "Stacking order among siblings.", &applyZIndex));
            t.push_back(S("overflow", "Positioning", keywordSyntax(kOverflow), "hidden", {"overflowX", "overflowY"},
                          "Shorthand for `overflow-x` and `overflow-y`.", &applyOverflowBoth));
            t.push_back(P("overflow-x", "Positioning", keywordSyntax(kOverflow), "scroll",
                          "Horizontal overflow behaviour.",
                          [](Style &st, std::string_view v, const ParseCtx &)
                          { return applyKeyword(kOverflow, st.overflowX, v); }));
            t.push_back(P("overflow-y", "Positioning", keywordSyntax(kOverflow), "auto",
                          "Vertical overflow behaviour.",
                          [](Style &st, std::string_view v, const ParseCtx &)
                          { return applyKeyword(kOverflow, st.overflowY, v); }));

            // ---- Color & background ----
            t.push_back(P("background", "Color", COL, "#0079F1", "Background fill color.", &applyColorProp<&Style::background>));
            t.push_back(P("color", "Color", COL, "#E6E6E6", "Foreground (text) color. Inherited.", &applyColorProp<&Style::color>));
            t.push_back(P("tint", "Color", COL, "#FFFFFF80", "Multiplier applied to textures and images.", &applyColorProp<&Style::tint>));
            t.push_back(P("background-texture", "Color", "<name> [<left> <top> <right> <bottom>]", "panel 8 8 8 8",
                          "Texture by registered name; four integers enable nine-slice scaling.", &applyBackgroundTexture));

            // ---- Border ----
            t.push_back(P("border-color", "Border", COL, "#333333", "Border color.", &applyColorProp<&Style::borderColor>));
            t.push_back(P("border-width", "Border", SPACING, "1px", "Border thickness, 1 to 4 values in CSS order.", &applySpacingProp<&Style::borderWidth>));
            t.push_back(S("border-top-width", "Border", VAL, "2px", {"borderWidth"}, "Top border thickness.", &applyBorderSideProp<&Spacing::top>));
            t.push_back(S("border-top", "Border", VAL, "2px", {"borderWidth"}, "Alias of `border-top-width` (width only).", &applyBorderSideProp<&Spacing::top>));
            t.push_back(S("border-right-width", "Border", VAL, "2px", {"borderWidth"}, "Right border thickness.", &applyBorderSideProp<&Spacing::right>));
            t.push_back(S("border-right", "Border", VAL, "2px", {"borderWidth"}, "Alias of `border-right-width`.", &applyBorderSideProp<&Spacing::right>));
            t.push_back(S("border-bottom-width", "Border", VAL, "2px", {"borderWidth"}, "Bottom border thickness.", &applyBorderSideProp<&Spacing::bottom>));
            t.push_back(S("border-bottom", "Border", VAL, "2px", {"borderWidth"}, "Alias of `border-bottom-width`.", &applyBorderSideProp<&Spacing::bottom>));
            t.push_back(S("border-left-width", "Border", VAL, "3px", {"borderWidth"}, "Left border thickness.", &applyBorderSideProp<&Spacing::left>));
            t.push_back(S("border-left", "Border", VAL, "3px", {"borderWidth"}, "Alias of `border-left-width`.", &applyBorderSideProp<&Spacing::left>));
            t.push_back(P("radius", "Border", SPACING, "8px 8px 0px 0px", "Corner radius, 1 to 4 values in CSS order (top-left, top-right, bottom-right, bottom-left).", &applyCornerRadiusProp));
            t.push_back(S("border-radius", "Border", SPACING, "8px 8px 0px 0px", {"radius"}, "Alias of `radius`.", &applyCornerRadiusProp));
            t.push_back(S("border-top-left-radius", "Border", VAL, "8px", {"radius"}, "Top-left corner radius.", &applyCornerRadiusSideProp<&CornerRadius::topLeft>));
            t.push_back(S("border-top-right-radius", "Border", VAL, "8px", {"radius"}, "Top-right corner radius.", &applyCornerRadiusSideProp<&CornerRadius::topRight>));
            t.push_back(S("border-bottom-right-radius", "Border", VAL, "8px", {"radius"}, "Bottom-right corner radius.", &applyCornerRadiusSideProp<&CornerRadius::bottomRight>));
            t.push_back(S("border-bottom-left-radius", "Border", VAL, "8px", {"radius"}, "Bottom-left corner radius.", &applyCornerRadiusSideProp<&CornerRadius::bottomLeft>));

            // ---- Text ----
            t.push_back(P("font", "Text", "<family>[-<variant>] [, <fallback>...]", "inter-bold",
                          "Font stack by registered font name. Inherited.", &applyFont));
            t.push_back(P("font-size", "Text", VAL, "18px", "Font size. Inherited.", &applyValueProp<&Style::fontSize>));
            t.push_back(P("letter-spacing", "Text", VAL, "1px", "Extra space between glyphs. Inherited.", &applyValueProp<&Style::letterSpacing>));
            t.push_back(P("text-align", "Text", keywordSyntax(kAlign), "center",
                          "Horizontal alignment of text lines. Inherited.",
                          [](Style &st, std::string_view v, const ParseCtx &)
                          { return applyKeyword(kAlign, st.textAlign, v); }));
            t.push_back(P("white-space", "Text", keywordSyntax(kWhiteSpace), "nowrap",
                          "Whether text wraps.",
                          [](Style &st, std::string_view v, const ParseCtx &)
                          { return applyKeyword(kWhiteSpace, st.whiteSpace, v); }));
            t.push_back(P("text-overflow", "Text", keywordSyntax(kTextOverflow), "ellipsis",
                          "How clipped single-line text ends.",
                          [](Style &st, std::string_view v, const ParseCtx &)
                          { return applyKeyword(kTextOverflow, st.textOverflow, v); }));
            t.push_back(P("dir", "Text", keywordSyntax(kTextDirection), "rtl",
                          "Base text/layout direction (`rtl` mirrors horizontal layout). Inherited.",
                          [](Style &st, std::string_view v, const ParseCtx &)
                          { return applyKeyword(kTextDirection, st.dir, v); }));

            // ---- Interaction ----
            t.push_back(P("cursor", "Interaction", keywordSyntax(kCursor), "pointer",
                          "Native OS cursor shown while hovering. Inherited.",
                          [](Style &st, std::string_view v, const ParseCtx &)
                          { return applyKeyword(kCursor, st.cursor, v); }));

            // ---- Visual ----
            t.push_back(P("opacity", "Visual", "<number 0..1>", "0.8", "Node opacity.", &applyFloatProp<&Style::opacity>));
            t.push_back(P("scale", "Visual", "<number>", "1.1", "Uniform scale around the node center.", &applyFloatProp<&Style::scale>));
            t.push_back(P("rotation", "Visual", "<degrees>", "45", "Rotation in degrees.", &applyRotation));
            t.push_back(P("translate-x", "Visual", VAL, "10px", "Horizontal translation (does not affect layout).", &applyValueProp<&Style::translateX>));
            t.push_back(P("translate-y", "Visual", VAL, "10px", "Vertical translation (does not affect layout).", &applyValueProp<&Style::translateY>));
            t.push_back(P("box-shadow", "Visual", "<x> <y> <blur> [<color>]", "4px 4px 8px #00000080",
                          "Drop shadow behind the node.", &applyBoxShadow));
            t.push_back(S("filter", "Visual", "<name>(<args>) [, <name>(<args>)...]", "blur(2px)", {"filters"},
                          "Post-processing filter chain. Built-ins: `blur`, `drop-shadow`; custom filters via `FilterRegistry`.",
                          &applyFilter));
            t.push_back(P("effect", "Visual", "<name>", "sepia", "Name of a custom shader effect registered on the context.", &applyEffect));

            // ---- Motion ----
            t.push_back(P("transition-time", "Motion", "<seconds>", "0.2", "Legacy: duration for every changed property.", &applyTransitionTime));
            t.push_back(P("ease", "Motion", "<easing>", "ease-out", "Legacy: easing used with `transition-time`.", &applyEase));
            t.push_back(S("transition", "Motion", "<property> <time> [<easing>] [, ...]", "opacity 0.2s ease-out", {"transitions"},
                          "Per-property transitions. Duration tokens must end in `s` or `ms`.", &applyTransition));
            t.push_back(S("transition-delay", "Motion", "<time>", "0.1s", {"transitions"},
                          "Delay for every transition. Must follow a `transition:` declaration.", &applyTransitionDelay, "transition: opacity 0.2s"));
            t.push_back(S("transition-duration", "Motion", "<time>", "0.3s", {"transitions"},
                          "Duration for every transition. Must follow a `transition:` declaration.", &applyTransitionDuration, "transition: opacity 0.2s"));
            t.push_back(S("transition-timing-function", "Motion", "<easing>", "ease-in", {"transitions"},
                          "Easing for every transition. Must follow a `transition:` declaration.", &applyTransitionTimingFunction, "transition: opacity 0.2s"));
            t.push_back(S("animation", "Motion", "<name> <time> [<delay>] [<easing>] [infinite|<count>] [alternate] [forwards] [, ...]",
                          "pulse 1s ease-in-out infinite", {"animations"},
                          "Runs a named `@keyframes` animation.", &applyAnimation));
            t.push_back(S("animation-delay", "Motion", "<time>", "0.5s", {"animations"},
                          "Start delay. Must follow an `animation:` declaration.", &applyAnimationDelay, "animation: pulse 1s"));
            t.push_back(S("animation-duration", "Motion", "<time>", "2s", {"animations"},
                          "Duration. Must follow an `animation:` declaration.", &applyAnimationDuration, "animation: pulse 1s"));
            t.push_back(S("animation-timing-function", "Motion", "<easing>", "linear", {"animations"},
                          "Easing. Must follow an `animation:` declaration.", &applyAnimationTimingFunction, "animation: pulse 1s"));
            t.push_back(S("animation-iteration-count", "Motion", "infinite | <integer>", "3", {"animations"},
                          "Repeat count. Must follow an `animation:` declaration.", &applyAnimationIterationCount, "animation: pulse 1s"));
            t.push_back(S("animation-direction", "Motion", keywordSyntax(kAnimDirection), "alternate", {"animations"},
                          "Playback direction. Must follow an `animation:` declaration.", &applyAnimationDirection, "animation: pulse 1s"));
            t.push_back(S("animation-fill-mode", "Motion", keywordSyntax(kAnimFillMode), "forwards", {"animations"},
                          "Fill behaviour after the end. Must follow an `animation:` declaration.", &applyAnimationFillMode, "animation: pulse 1s"));

            return t;
        }();
        return table;
    }

    const PropSpec *findStylePropSpec(std::string_view key)
    {
        static const std::unordered_map<std::string_view, const PropSpec *> index = []
        {
            std::unordered_map<std::string_view, const PropSpec *> m;
            const auto &specs = stylePropSpecs();
            m.reserve(specs.size() * 2);
            for (const auto &s : specs)
                m.emplace(s.name, &s);
            return m;
        }();
        auto it = index.find(key);
        return it == index.end() ? nullptr : it->second;
    }

    std::size_t countUnmigratedStyleSpecs()
    {
        std::size_t n = 0;
        for (const auto &s : stylePropSpecs())
            if (!s.apply)
                ++n;
        return n;
    }

    const std::vector<StyleNameDoc> &styleValueSyntaxDocs()
    {
        static const std::vector<StyleNameDoc> t = {
            {"<value>", "auto | <num>[px|%|vw|vh|pw|ph] | calc(...) | min(...) | max(...) | clamp(...) | round(...) | floor(...) | ceil(...) | mod(...)",
             "Length or math expression resolved against parent/viewport dimensions.", "calc(100% - 20px)"},
            {"<color>", "#RGB | #RGBA | #RRGGBB | #RRGGBBAA | rgb(r,g,b) | rgba(r,g,b,a) | white | black | transparent | blank | red | maroon | green | blue | yellow | gray | darkgray | lightgray",
             "Color literal. Alpha in `rgba()` is in `[0, 1]`; hex digits must be valid `[0-9a-fA-F]`.", "#0079F1"},
            {"<time>", "<number>s | <number>ms",
             "Duration or delay in seconds or milliseconds.", "250ms"},
            {"<easing>", "linear | ease | ease-in | ease-out | ease-in-out | ease-{in,out,in-out}-{quad,cubic} | ease-{in,out}-back | ease-out-elastic | ease-out-bounce",
             "Timing curve for transitions and keyframe animations.", "ease-out-cubic"},
        };
        return t;
    }

    const std::vector<StyleNameDoc> &styleSelectorDocs()
    {
        static const std::vector<StyleNameDoc> t = {
            {"Tag", "Button", "Matches nodes by style tag.", "Button { color: red; }"},
            {"Class", ".primary", "Matches nodes carrying the class.", ".primary { color: red; }"},
            {"ID", "#root", "Matches a node by unique id.", "#root { color: red; }"},
            {"Universal", "*", "Matches any node.", "* { color: red; }"},
            {"Compound", "Button.primary#save:hover", "Combines tag, classes, id, and pseudo-classes on the same node.", "Button.primary#save:hover { color: red; }"},
            {"Descendant", "A B", "Matches `B` anywhere inside `A`.", ".card .title { color: red; }"},
            {"Child", "A > B", "Matches `B` whose direct parent is `A`.", ".card > .title { color: red; }"},
            {"Adjacent sibling", "A + B", "Matches `B` immediately following sibling `A`.", "Text + Button { color: red; }"},
            {"General sibling", "A ~ B", "Matches any `B` following sibling `A`.", "Text ~ Button { color: red; }"},
            {"Selector list", "A, B", "Applies the same block to multiple selectors.", "Button, Toggle { color: red; }"},
            {"Part", "Widget::part", "Targets a named internal sub-part of a widget.", "Slider::knob { background: white; }"},
        };
        return t;
    }

    const std::vector<StyleNameDoc> &styleConstructDocs()
    {
        static const std::vector<StyleNameDoc> t = {
            {":root", ":root { --token: value; <declarations> }", "Global inherited style and custom-property definitions.", ":root { --accent: #8b5cf6; }"},
            {"--custom", "--name: <any value>", "Custom property (design token), defined on `:root` or on any rule.", ":root { --gap: 8px; }"},
            {"var()", "var(--name)", "Substitutes a custom property after the cascade (not validated at parse time).", "Button { background: var(--accent); }"},
            {"@keyframes", "@keyframes <name> { from {...} 50% {...} to {...} }", "Defines a named keyframe animation.", "@keyframes fade { from { opacity: 0; } to { opacity: 1; } }"},
            {"@media", "@media (<feature>) [and (<feature>)] { <rules> }", "Conditional rules driven by viewport features.", "@media (max-width: 800px) { .card { width: 100%; } }"},
            {"::part", "<Widget>::<part> { ... }", "Styles an inner part of a widget (e.g. `Slider::knob`).", "Slider::track { background: gray; }"},
        };
        return t;
    }

    const std::vector<PseudoClassSpec> &stylePseudoClassSpecs()
    {
        static const std::vector<PseudoClassSpec> t = {
            {"hover", ":hover", "The pointer is over the node.", "Button:hover { opacity: 0.9; }", false,
             &SimpleSelector::requireHover, &SimpleSelector::NegatedItem::requireHover},
            {"pressed", ":pressed", "The node is held down by the pointer.", "Button:pressed { scale: 0.98; }", false,
             &SimpleSelector::requirePressed, &SimpleSelector::NegatedItem::requirePressed},
            {"focus", ":focus", "The node has keyboard focus.", "TextInput:focus { border-color: #8b5cf6; }", false,
             &SimpleSelector::requireFocus, &SimpleSelector::NegatedItem::requireFocus},
            {"disabled", ":disabled", "The node is disabled.", "Button:disabled { opacity: 0.5; }", false,
             &SimpleSelector::requireDisabled, &SimpleSelector::NegatedItem::requireDisabled},
            {"checked", ":checked", "Checkbox/Toggle/item in the checked state.", "Checkbox:checked { background: green; }", false,
             &SimpleSelector::requireChecked, &SimpleSelector::NegatedItem::requireChecked},
            {"not", ":not(<selector>[, <selector>...])", "Negation; accepts a compound selector list. Nested `:not()` is not supported.",
             "Button:not(.ghost) { background: blue; }", true, nullptr, nullptr},
        };
        return t;
    }

    const PseudoClassSpec *findPseudoClassSpec(std::string_view name)
    {
        for (const auto &s : stylePseudoClassSpecs())
            if (s.name == name)
                return &s;
        return nullptr;
    }

    const std::vector<StyleNameDoc> &stylePseudoClassDocs()
    {
        static const std::vector<StyleNameDoc> t = []
        {
            std::vector<StyleNameDoc> out;
            out.reserve(stylePseudoClassSpecs().size());
            for (const auto &s : stylePseudoClassSpecs())
                out.push_back({s.name, s.syntax, s.description, s.example});
            return out;
        }();
        return t;
    }

    const std::vector<MediaFeatureSpec> &styleMediaFeatureSpecs()
    {
        static const std::vector<MediaFeatureSpec> t = {
            {"min-width", "(min-width: <px>)", "Viewport width is at least N logical pixels.",
             "@media (min-width: 800px) { .card { width: 50%; } }", MediaFeatureId::MinWidth},
            {"max-width", "(max-width: <px>)", "Viewport width is at most N logical pixels.",
             "@media (max-width: 600px) { .card { width: 100%; } }", MediaFeatureId::MaxWidth},
            {"min-height", "(min-height: <px>)", "Viewport height is at least N logical pixels.",
             "@media (min-height: 500px) { .card { height: 50%; } }", MediaFeatureId::MinHeight},
            {"max-height", "(max-height: <px>)", "Viewport height is at most N logical pixels.",
             "@media (max-height: 400px) { .card { height: 100%; } }", MediaFeatureId::MaxHeight},
            {"orientation", "(orientation: landscape | portrait)", "Viewport orientation.",
             "@media (orientation: portrait) { .row { direction: column; } }", MediaFeatureId::Orientation},
            {"min-aspect-ratio", "(min-aspect-ratio: <w>/<h>)", "Width/height ratio is at least `w/h`.",
             "@media (min-aspect-ratio: 16/9) { .card { width: 50%; } }", MediaFeatureId::MinAspectRatio},
            {"max-aspect-ratio", "(max-aspect-ratio: <w>/<h>)", "Width/height ratio is at most `w/h`.",
             "@media (max-aspect-ratio: 4/3) { .card { width: 100%; } }", MediaFeatureId::MaxAspectRatio},
        };
        return t;
    }

    const MediaFeatureSpec *findMediaFeatureSpec(std::string_view name)
    {
        for (const auto &s : styleMediaFeatureSpecs())
            if (s.name == name)
                return &s;
        return nullptr;
    }

    const std::vector<StyleNameDoc> &styleMediaFeatureDocs()
    {
        static const std::vector<StyleNameDoc> t = []
        {
            std::vector<StyleNameDoc> out;
            out.reserve(styleMediaFeatureSpecs().size());
            for (const auto &s : styleMediaFeatureSpecs())
                out.push_back({s.name, s.syntax, s.description, s.example});
            return out;
        }();
        return t;
    }
} // namespace ZenitUI