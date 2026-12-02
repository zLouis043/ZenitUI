#include "StyleParser.hpp"
#include "StyleAttr.hpp"
#include "Easing.hpp"
#include "Logger.hpp"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <cstdlib>
#include <fstream>
#include <set>
#include <sstream>

namespace ZenitUI::ZMarkup
{

    std::string_view trim(std::string_view s)
    {
        size_t a = 0, b = s.size();
        while (a < b && std::isspace((unsigned char)s[a]))
            a++;
        while (b > a && std::isspace((unsigned char)s[b - 1]))
            b--;
        return s.substr(a, b - a);
    }

    std::string stripComments(std::string_view src)
    {
        if (src.find("//") == std::string_view::npos &&
            src.find("/*") == std::string_view::npos)
        {
            return std::string(src);
        }
        std::string out;
        out.reserve(src.size());
        size_t i = 0;
        bool inBlock = false, inLine = false, inStr = false;
        while (i < src.size())
        {
            char c = src[i], n = (i + 1 < src.size()) ? src[i + 1] : '\0';
            if (inLine)
            {
                if (c == '\n')
                {
                    inLine = false;
                    out.push_back('\n');
                }
                i++;
                continue;
            }
            if (inBlock)
            {
                if (c == '*' && n == '/')
                {
                    inBlock = false;
                    i += 2;
                    continue;
                }
                i++;
                continue;
            }
            if (inStr)
            {
                out.push_back(c);
                if (c == '\\' && i + 1 < src.size())
                {
                    out.push_back(src[i + 1]);
                    i += 2;
                    continue;
                }
                if (c == '"')
                    inStr = false;
                i++;
                continue;
            }
            if (c == '/' && n == '/')
            {
                inLine = true;
                i += 2;
                continue;
            }
            if (c == '/' && n == '*')
            {
                inBlock = true;
                i += 2;
                continue;
            }
            if (c == '"')
                inStr = true;
            out.push_back(c);
            i++;
        }
        return out;
    }

    std::vector<std::string_view> splitBy(std::string_view s, char sep)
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

    std::vector<std::string_view> splitWs(std::string_view s)
    {
        std::vector<std::string_view> out;
        size_t start = 0;
        for (size_t i = 0; i < s.size(); ++i)
        {
            if (std::isspace((unsigned char)s[i]))
            {
                if (i > start)
                {
                    out.push_back(s.substr(start, i - start));
                }
                start = i + 1;
            }
        }
        if (start < s.size())
        {
            out.push_back(s.substr(start));
        }
        return out;
    }

    float parseDurationSec(std::string_view s)
    {
        auto parseFloat = [](std::string_view sv) -> float
        {
            float value = 0.0f;
            if (std::from_chars(sv.data(), sv.data() + sv.size(), value).ec == std::errc())
                return value;
            std::string tmp(sv);
            return std::strtof(tmp.c_str(), nullptr);
        };
        if (s.size() >= 2 && s.substr(s.size() - 2) == "ms")
            return parseFloat(s.substr(0, s.size() - 2)) / 1000.0f;
        if (!s.empty() && s.back() == 's')
            return parseFloat(s.substr(0, s.size() - 1));
        return parseFloat(s);
    }

    namespace
    {
        bool parseStrictFloat(std::string_view s, float &out)
        {
            s = trim(s);
            if (s.empty())
                return false;
            auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), out);
            return ec == std::errc() && ptr == s.data() + s.size();
        }

        bool parseMediaPx(std::string_view s, float &out)
        {
            s = trim(s);
            if (s.size() >= 2 && s.substr(s.size() - 2) == "px")
                s = trim(s.substr(0, s.size() - 2));
            return parseStrictFloat(s, out);
        }

        bool tryParseAspectRatio(std::string_view s, float &out)
        {
            s = trim(s);
            size_t slash = s.find('/');
            if (slash == std::string_view::npos)
                return parseStrictFloat(s, out) && out > 0.0f;
            float num = 0.0f;
            float den = 0.0f;
            if (!parseStrictFloat(s.substr(0, slash), num) ||
                !parseStrictFloat(s.substr(slash + 1), den) ||
                den <= 0.0f)
                return false;
            out = num / den;
            return true;
        }
    } // namespace

    void applyStyleDeclaration(Style &st,
                               std::string_view keyRaw,
                               std::string_view valRaw,
                               const SourceSpan &loc,
                               DiagnosticSink *sink,
                               bool strict)
    {
        std::string_view k = trim(keyRaw);
        std::string_view v = trim(valRaw);

        if (k.rfind("--", 0) == 0)
        {
            st.customProps[std::string(k)] = std::string(v);
            return;
        }

        if (v.find("var(") != std::string_view::npos)
        {
            st.unresolvedProps[std::string(k)] = std::string(v);
            clearStyleProp(st, std::string(k));
            return;
        }

        if (!st.unresolvedProps.empty())
            st.unresolvedProps.erase(std::string(k));

        if (k == "wrap")
        {
            st.wrap = (v == "true" || v == "1" || v == "wrap");
            return;
        }

        if (k == "transition")
        {
            std::vector<TransitionSpec> specs;
            for (auto &part : splitBy(v, ','))
            {
                auto tokens = splitWs(part);
                if (tokens.empty())
                    continue;
                TransitionSpec spec;
                std::string normProp;
                normProp.reserve(tokens[0].size());
                bool upperNext = false;
                for (char c : tokens[0])
                {
                    if (c == '-')
                        upperNext = true;
                    else
                    {
                        normProp.push_back(upperNext
                                               ? static_cast<char>(std::toupper(static_cast<unsigned char>(c)))
                                               : c);
                        upperNext = false;
                    }
                }
                spec.prop = std::move(normProp);
                for (size_t i = 1; i < tokens.size(); ++i)
                {
                    const auto &t = tokens[i];
                    TransitionFunction tf;
                    if (parseEasing(t, tf))
                    {
                        spec.ease = tf;
                        continue;
                    }
                    if (!t.empty() && (t.back() == 's'))
                    {
                        try
                        {
                            spec.duration = parseDurationSec(t);
                        }
                        catch (...)
                        {
                        }
                    }
                }
                specs.push_back(std::move(spec));
            }
            st.transitions = specs;
            return;
        }
        if (k == "transition-delay")
        {
            if (!st.transitions.is_set)
            {
                if (sink)
                {
                    sink->report(makeDiagnostic(DiagnosticCode::UnexpectedToken, DiagnosticSeverity::Warning, loc, "'transition-delay' used without a preceding 'transition:' block. Ignored."));
                }
                else
                {
                    logWarn("StyleParser", loc.file, loc.line, loc.column,
                            "'transition-delay' used without a 'transition:' block previously. Ignored.");
                }
                return;
            }
            float d = 0.0f;
            try
            {
                d = parseDurationSec(v);
            }
            catch (...)
            {
                return;
            }
            for (auto &s : st.transitions.value)
                s.delay = d;
            return;
        }
        if (k == "transition-duration")
        {
            if (!st.transitions.is_set)
            {
                if (sink)
                {
                    sink->report(makeDiagnostic(DiagnosticCode::UnexpectedToken, DiagnosticSeverity::Warning, loc, "'transition-duration' used without a preceding 'transition:' block. Ignored."));
                }
                else
                {
                    logWarn("StyleParser", loc.file, loc.line, loc.column,
                            "'transition-duration' used without a 'transition:' block previously. Ignored.");
                }
                return;
            }
            float d = 0.0f;
            try
            {
                d = parseDurationSec(v);
            }
            catch (...)
            {
                return;
            }
            for (auto &s : st.transitions.value)
                s.duration = d;
            return;
        }
        if (k == "transition-timing-function")
        {
            if (!st.transitions.is_set)
            {
                if (sink)
                {
                    sink->report(makeDiagnostic(DiagnosticCode::UnexpectedToken, DiagnosticSeverity::Warning, loc, "'transition-timing-function' used without a preceding 'transition:' block. Ignored."));
                }
                else
                {
                    logWarn("StyleParser", loc.file, loc.line, loc.column,
                            "'transition-timing-function'used without a 'transition:' block previously. Ignored.");
                }
                return;
            }
            TransitionFunction tf;
            if (parseEasing(v, tf))
                for (auto &s : st.transitions.value)
                    s.ease = tf;
            return;
        }

        if (k == "animation")
        {
            std::vector<AnimationRef> anims;
            for (auto &part : splitBy(v, ','))
            {
                auto tokens = splitWs(part);
                if (tokens.empty())
                    continue;
                AnimationRef a;
                a.name = tokens[0];
                bool durSet = false, delaySet = false;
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
                    if (t == "forwards")
                    {
                        a.fillForwards = true;
                        continue;
                    }
                    if (t == "none" || t == "running")
                        continue;
                    TransitionFunction tf;
                    if (parseEasing(t, tf))
                    {
                        a.ease = tf;
                        continue;
                    }
                    if (!t.empty() && (t.back() == 's'))
                    {
                        try
                        {
                            float d = parseDurationSec(t);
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
                        }
                        catch (...)
                        {
                        }
                        continue;
                    }
                    int n = 0;
                    if (std::from_chars(t.data(), t.data() + t.size(), n).ec == std::errc())
                    {
                        a.iterations = n;
                        continue;
                    }
                }
                anims.push_back(std::move(a));
            }
            st.animations = anims;
            return;
        }
        if (k == "animation-delay")
        {
            if (!st.animations.is_set)
            {
                if (sink)
                {
                    sink->report(makeDiagnostic(DiagnosticCode::UnexpectedToken, DiagnosticSeverity::Warning, loc, "'animation-delay' used without a preceding 'animation:' block. Ignored."));
                }
                else
                {
                    logWarn("StyleParser", loc.file, loc.line, loc.column,
                            "'animation-delay' used without a 'animation:' previously. Ignored.");
                }
                return;
            }
            float d = 0.0f;
            try
            {
                d = parseDurationSec(v);
            }
            catch (...)
            {
                return;
            }
            for (auto &a : st.animations.value)
                a.delay = d;
            return;
        }
        if (k == "animation-duration")
        {
            if (!st.animations.is_set)
            {
                if (sink)
                {
                    sink->report(makeDiagnostic(DiagnosticCode::UnexpectedToken, DiagnosticSeverity::Warning, loc, "'animation-duration' used without a preceding 'animation:' block. Ignored."));
                }
                else
                {
                    logWarn("StyleParser", loc.file, loc.line, loc.column,
                            "'animation-duration' used without a 'animation:' block previously. Ignored.");
                }
                return;
            }
            float d = 0.0f;
            try
            {
                d = parseDurationSec(v);
            }
            catch (...)
            {
                return;
            }
            for (auto &a : st.animations.value)
                a.duration = d;
            return;
        }
        if (k == "animation-timing-function")
        {
            if (!st.animations.is_set)
            {
                if (sink)
                {
                    sink->report(makeDiagnostic(DiagnosticCode::UnexpectedToken, DiagnosticSeverity::Warning, loc, "'animation-timing-function' used without a preceding 'animation:' block. Ignored."));
                }
                else
                {
                    logWarn("StyleParser", loc.file, loc.line, loc.column,
                            "'animation-timing-function' used without a 'animation:' block previously. Ignored.");
                }
                return;
            }
            TransitionFunction tf;
            if (parseEasing(v, tf))
                for (auto &a : st.animations.value)
                    a.ease = tf;
            return;
        }
        if (k == "animation-iteration-count")
        {
            if (!st.animations.is_set)
            {
                if (sink)
                {
                    sink->report(makeDiagnostic(DiagnosticCode::UnexpectedToken, DiagnosticSeverity::Warning, loc, "'animation-iteration-count' used without a preceding 'animation:' block. Ignored."));
                }
                else
                {
                    logWarn("StyleParser", loc.file, loc.line, loc.column,
                            "'animation-iteration-count' used without a 'animation:' block previously. Ignored.");
                }
                return;
            }
            int n = 1;
            if (v == "infinite")
            {
                n = -1;
            }
            else if (std::from_chars(v.data(), v.data() + v.size(), n).ec != std::errc())
            {
                return;
            }
            for (auto &a : st.animations.value)
                a.iterations = n;
            return;
        }
        if (k == "animation-direction")
        {
            if (!st.animations.is_set)
            {
                if (sink)
                {
                    sink->report(makeDiagnostic(DiagnosticCode::UnexpectedToken, DiagnosticSeverity::Warning, loc, "'animation-direction' used without a preceding 'animation:' block. Ignored."));
                }
                else
                {
                    logWarn("StyleParser", loc.file, loc.line, loc.column,
                            "'animation-direction' used without a 'animation:' block previously. Ignored.");
                }
                return;
            }
            bool alt = (v == "alternate");
            for (auto &a : st.animations.value)
                a.alternate = alt;
            return;
        }
        if (k == "animation-fill-mode")
        {
            if (!st.animations.is_set)
            {
                if (sink)
                {
                    sink->report(makeDiagnostic(DiagnosticCode::UnexpectedToken, DiagnosticSeverity::Warning, loc, "'animation-fill-mode' used without a preceding 'animation:' block. Ignored."));
                }
                else
                {
                    logWarn("StyleParser", loc.file, loc.line, loc.column,
                            "'animation-fill-mode' used without a 'animation:' block previously. Ignored.");
                }
                return;
            }
            bool fwd = (v == "forwards" || v == "both");
            for (auto &a : st.animations.value)
                a.fillForwards = fwd;
            return;
        }

        if (k == "filter")
        {
            std::vector<FilterRef> refs;
            std::string cur(v);
            size_t pos = 0;
            while (pos < cur.size())
            {
                size_t comma = pos;
                int depth = 0;
                while (comma < cur.size())
                {
                    char c = cur[comma];
                    if (c == '(')
                        depth++;
                    else if (c == ')')
                        depth--;
                    else if (c == ',' && depth == 0)
                        break;
                    comma++;
                }
                std::string part = std::string(trim(std::string_view(cur).substr(pos, comma - pos)));
                pos = (comma < cur.size()) ? comma + 1 : cur.size();
                if (part.empty())
                    continue;

                FilterRef ref;
                size_t lparen = part.find('(');
                if (lparen == std::string::npos)
                {
                    ref.name = std::string(trim(part));
                }
                else
                {
                    size_t rparen = part.find(')', lparen);
                    ref.name = std::string(trim(std::string_view(part).substr(0, lparen)));
                    std::string args = (rparen == std::string::npos)
                                           ? part.substr(lparen + 1)
                                           : part.substr(lparen + 1, rparen - lparen - 1);

                    std::string curArg;
                    int argDepth = 0;
                    for (char c : args)
                    {
                        if (c == '(')
                            argDepth++;
                        else if (c == ')')
                            argDepth--;
                        if (c == ',' && argDepth == 0)
                        {
                            ref.args.push_back(std::string(trim(curArg)));
                            curArg.clear();
                        }
                        else
                        {
                            curArg.push_back(c);
                        }
                    }
                    if (!curArg.empty())
                        ref.args.push_back(std::string(trim(curArg)));
                }
                refs.push_back(std::move(ref));
            }
            st.filters = refs;
            return;
        }

        if (k == "box-shadow")
        {
            auto tokens = splitWs(v);
            if (tokens.size() >= 3)
            {
                BoxShadow s;
                s.enabled = true;
                if (auto x = parseValueToken(tokens[0]))
                    s.x = *x;
                if (auto y = parseValueToken(tokens[1]))
                    s.y = *y;
                if (auto b = parseValueToken(tokens[2]))
                    s.blur = *b;
                if (tokens.size() >= 4)
                {
                    if (auto c = parseColorToken(tokens[3]))
                        s.color = *c;
                    else
                        s.color = Color{0, 0, 0, 128};
                }
                else
                {
                    s.color = Color{0, 0, 0, 128};
                }
                st.boxShadow = s;
            }
            return;
        }

        auto parseOverflowValue = [](std::string_view val, Overflow &out) -> bool
        {
            if (val == "visible")
            {
                out = Overflow::Visible;
                return true;
            }
            if (val == "hidden")
            {
                out = Overflow::Hidden;
                return true;
            }
            if (val == "scroll")
            {
                out = Overflow::Scroll;
                return true;
            }
            if (val == "auto")
            {
                out = Overflow::Auto;
                return true;
            }
            return false;
        };

        if (k == "overflow")
        {
            Overflow o;
            if (parseOverflowValue(v, o))
            {
                st.overflowX = o;
                st.overflowY = o;
            }
            else
            {
                if (sink)
                {
                    sink->report(makeDiagnostic(DiagnosticCode::InvalidValue, DiagnosticSeverity::Warning, loc, "overflow value not recognized: '" + std::string(v) + "'"));
                }
                else
                {
                    logWarn("StyleParser", loc.file, loc.line, loc.column,
                            "overflow value not recognized: '" + std::string(v) + "'. Ignored.");
                }
            }
            return;
        }
        if (k == "overflow-x")
        {
            Overflow o;
            if (parseOverflowValue(v, o))
                st.overflowX = o;
            else
            {
                if (sink)
                {
                    sink->report(makeDiagnostic(DiagnosticCode::InvalidValue, DiagnosticSeverity::Warning, loc, "overflow-x value not recognized: '" + std::string(v) + "'"));
                }
                else
                {
                    logWarn("StyleParser", loc.file, loc.line, loc.column,
                            "overflow-x value not recognized: '" + std::string(v) + "'. Ignored.");
                }
            }
            return;
        }
        if (k == "overflow-y")
        {
            Overflow o;
            if (parseOverflowValue(v, o))
                st.overflowY = o;
            else
            {
                if (sink)
                {
                    sink->report(makeDiagnostic(DiagnosticCode::InvalidValue, DiagnosticSeverity::Warning, loc, "overflow-y value not recognized: '" + std::string(v) + "'"));
                }
                else
                {
                    logWarn("StyleParser", loc.file, loc.line, loc.column,
                            "overflow-y value not recognized: '" + std::string(v) + "'. Ignored.");
                }
            }
            return;
        }
        if (k == "cursor")
        {
            if (auto shape = parseCursorToken(v))
            {
                st.cursor = *shape;
            }
            else if (sink)
            {
                sink->report(makeDiagnostic(
                    DiagnosticCode::InvalidValue,
                    DiagnosticSeverity::Warning,
                    loc,
                    "cursor value not recognized: '" + std::string(v) + "'"));
            }
            else
            {
                logWarn("StyleParser", loc.file, loc.line, loc.column,
                        "cursor value not recognized: '" + std::string(v) + "'. Ignored.");
            }
            return;
        }

        if (!applyStyleAttr(st, k, v))
        {
            if (sink)
            {
                DiagnosticSeverity sev = strict ? DiagnosticSeverity::Error : DiagnosticSeverity::Warning;
                auto d = makeDiagnostic(
                    DiagnosticCode::UnknownProperty,
                    sev,
                    loc,
                    "unknown property '" + std::string(k) + "'",
                    [&]
                    {
                        auto sugg = suggestSimilar(k, getKnownStyleProperties());
                        if (sugg.empty())
                            return std::string{};
                        if (sugg.size() == 1)
                            return "did you mean '" + sugg[0] + "'?";
                        std::string s = "did you mean one of: ";
                        for (std::size_t i = 0; i < sugg.size(); ++i)
                        {
                            if (i)
                                s += ", ";
                            s += "'" + sugg[i] + "'";
                        }
                        return s + "?";
                    }());
                sink->report(std::move(d));
            }
            else
            {
                logWarn("StyleParser", loc.file, loc.line, loc.column,
                        "unknown property '" + std::string(k) + "'. Ignored.");
            }
        }
    }

    // ---- StyleParser ----

    StyleParser::StyleParser(std::string_view srcIn, std::string fileNameIn)
        : src(stripComments(srcIn)), fileName(std::move(fileNameIn)) {}

    StyleParser::StyleParser(std::string_view srcIn, std::string fileNameIn, DiagnosticSink &sink)
        : src(stripComments(srcIn)), fileName(std::move(fileNameIn)), sink_(&sink) {}

    StyleSheet StyleParser::parse()
    {
        while (!atEnd())
        {
            skipWs();
            if (atEnd())
                break;

            if (matchStr(":root"))
                parseRoot();
            else if (matchStr("@keyframes"))
                parseKeyframes();
            else if (matchStr("@media"))
                parseMedia();
            else
                parseRule();
        }
        return sheet;
    }

    SourceSpan StyleParser::spanFrom(int l, int c, std::uint32_t length) const
    {
        return SourceSpan{fileName, static_cast<std::uint32_t>(l),
                          static_cast<std::uint32_t>(c), length};
    }

    DiagnosticSeverity StyleParser::propSeverity() const noexcept
    {
        return strict_ ? DiagnosticSeverity::Error : DiagnosticSeverity::Warning;
    }

    char StyleParser::get()
    {
        if (atEnd())
            return '\0';
        char c = src[p++];
        if (c == '\n')
        {
            line++;
            col = 1;
        }
        else
        {
            col++;
        }
        return c;
    }

    bool StyleParser::match(char c)
    {
        if (peek() == c)
        {
            (void)get();
            return true;
        }
        return false;
    }

    bool StyleParser::matchStr(std::string_view s)
    {
        if (src.compare(p, s.size(), s) == 0)
        {
            for (size_t i = 0; i < s.size(); ++i)
                (void)get();
            return true;
        }
        return false;
    }

    void StyleParser::skipWs()
    {
        while (!atEnd())
        {
            char c = peek();
            if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
            {
                (void)get();
                continue;
            }
            break;
        }
    }

    std::string StyleParser::readIdent()
    {
        std::string out;
        while (!atEnd() && (std::isalnum((unsigned char)peek()) || peek() == '_' || peek() == '-'))
            out.push_back(get());
        return out;
    }

    void StyleParser::parseRoot()
    {
        skipWs();
        if (!match('{'))
            return;
        while (!atEnd() && peek() != '}')
        {
            skipWs();
            if (peek() == '}')
                break;

            int declLine = line, declCol = col;
            std::string prop, val;
            while (!atEnd() && peek() != ':' && peek() != ';' && peek() != '}')
                prop.push_back(get());
            if (!match(':'))
            {
                while (!atEnd() && peek() != ';' && peek() != '}')
                    (void)get();
                match(';');
                continue;
            }
            while (!atEnd() && peek() != ';' && peek() != '}')
                val.push_back(get());
            match(';');

            std::string propTrim = std::string(trim(prop));
            std::string valTrim = std::string(trim(val));

            if (propTrim.rfind("--", 0) == 0)
            {
                sheet.vars[propTrim] = valTrim;
            }

            Declaration d;
            d.prop = propTrim;
            d.value = valTrim;
            d.loc = spanFrom(declLine, declCol, static_cast<std::uint32_t>(prop.size()));
            sheet.rootDecls.push_back(std::move(d));
        }
        match('}');
    }

    void StyleParser::parseKeyframes()
    {
        skipWs();
        std::string kfName = readIdent();
        int kfLine = line, kfCol = col;
        skipWs();
        if (!match('{'))
            return;

        StyleSheet::KfRule kf;
        kf.name = kfName;
        kf.loc = spanFrom(kfLine, kfCol);

        while (!atEnd() && peek() != '}')
        {
            skipWs();
            if (peek() == '}')
                break;

            int frameLine = line, frameCol = col;
            std::string ts;
            while (!atEnd() && peek() != '{')
                ts.push_back(get());
            ts = std::string(trim(ts));
            skipWs();
            if (!match('{'))
                break;

            StyleSheet::KfFrame frame;
            frame.ts = ts;
            frame.loc = spanFrom(frameLine, frameCol);

            while (!atEnd() && peek() != '}')
            {
                skipWs();
                if (peek() == '}')
                    break;

                int declLine = line, declCol = col;
                std::string prop, val;
                while (!atEnd() && peek() != ':' && peek() != ';' && peek() != '}')
                    prop.push_back(get());
                if (!match(':'))
                {
                    while (!atEnd() && peek() != ';' && peek() != '}')
                        (void)get();
                    match(';');
                    continue;
                }
                while (!atEnd() && peek() != ';' && peek() != '}')
                    val.push_back(get());
                match(';');

                Declaration d;
                d.prop = std::string(trim(prop));
                d.value = std::string(trim(val));
                d.loc = spanFrom(declLine, declCol, static_cast<std::uint32_t>(prop.size()));
                frame.decls.push_back(std::move(d));
            }
            match('}');
            kf.frames.push_back(std::move(frame));
        }
        match('}');
        sheet.keyframes.push_back(std::move(kf));
    }

    void StyleParser::parseMedia()
    {
        skipWs();

        std::string cond;
        while (!atEnd() && peek() != '{')
            cond.push_back(get());
        cond = std::string(trim(cond));
        if (!match('{'))
            return;

        MediaQuery query = parseMediaQuery(cond);

        while (!atEnd() && peek() != '}')
        {
            skipWs();
            if (peek() == '}')
                break;
            parseRuleWithMedia(query);
        }
        match('}');
    }

    MediaQuery StyleParser::parseMediaQuery(const std::string &s)
    {
        MediaQuery q;
        std::vector<std::string> parts;
        std::string cur;
        size_t depth = 0;
        for (size_t i = 0; i < s.size(); ++i)
        {
            char c = s[i];
            if (c == '(')
            {
                depth++;
                cur.push_back(c);
            }
            else if (c == ')')
            {
                depth--;
                cur.push_back(c);
            }
            else if (depth == 0 && i + 5 <= s.size() &&
                     s.compare(i, 5, " and ") == 0)
            {
                parts.push_back(std::string(trim(cur)));
                cur.clear();
                i += 4;
            }
            else
                cur.push_back(c);
        }
        if (!cur.empty())
            parts.push_back(std::string(trim(cur)));

        for (auto &part : parts)
        {
            std::string inner = part;
            if (inner.size() >= 2 && inner.front() == '(' && inner.back() == ')')
                inner = inner.substr(1, inner.size() - 2);

            size_t colon = inner.find(':');
            std::string_view keySrc = (colon == std::string::npos)
                                          ? std::string_view(inner)
                                          : std::string_view(inner).substr(0, colon);
            std::string key(trim(keySrc));
            std::string val;
            if (colon != std::string::npos)
            {
                val = std::string(trim(std::string_view(inner).substr(colon + 1)));
            }

            auto reportMediaInvalid = [&]()
            {
                std::string msg = "invalid @media value for '" + key + "': '" + val + "'";
                if (sink_)
                    sink_->report(makeDiagnostic(DiagnosticCode::InvalidValue, propSeverity(), spanFrom(line, col), std::move(msg)));
                else
                    logWarn("StyleParser", fileName, line, col, msg);
            };

            MediaCondition c;
            if (key == "min-width")
            {
                c.kind = MediaCondition::Kind::MinWidth;
                if (!parseMediaPx(val, c.value))
                {
                    reportMediaInvalid();
                    continue;
                }
            }
            else if (key == "max-width")
            {
                c.kind = MediaCondition::Kind::MaxWidth;
                if (!parseMediaPx(val, c.value))
                {
                    reportMediaInvalid();
                    continue;
                }
            }
            else if (key == "min-height")
            {
                c.kind = MediaCondition::Kind::MinHeight;
                if (!parseMediaPx(val, c.value))
                {
                    reportMediaInvalid();
                    continue;
                }
            }
            else if (key == "max-height")
            {
                c.kind = MediaCondition::Kind::MaxHeight;
                if (!parseMediaPx(val, c.value))
                {
                    reportMediaInvalid();
                    continue;
                }
            }
            else if (key == "orientation")
            {
                if (val == "landscape")
                    c.kind = MediaCondition::Kind::OrientationLandscape;
                else if (val == "portrait")
                    c.kind = MediaCondition::Kind::OrientationPortrait;
                else
                {
                    reportMediaInvalid();
                    continue;
                }
            }
            else if (key == "min-aspect-ratio")
            {
                c.kind = MediaCondition::Kind::MinAspectRatio;
                if (!tryParseAspectRatio(val, c.value))
                {
                    reportMediaInvalid();
                    continue;
                }
            }
            else if (key == "max-aspect-ratio")
            {
                c.kind = MediaCondition::Kind::MaxAspectRatio;
                if (!tryParseAspectRatio(val, c.value))
                {
                    reportMediaInvalid();
                    continue;
                }
            }
            else
                continue;

            q.conditions.push_back(c);
        }
        return q;
    }

    float StyleParser::parseAspectRatio(const std::string &s)
    {
        float out = 1.0f;
        return tryParseAspectRatio(s, out) ? out : 1.0f;
    }

    void StyleParser::parseRuleWithMedia(const MediaQuery &media)
    {
        parseRule(&media);
    }

    void StyleParser::parseRule(const MediaQuery *media)
    {
        int ruleLine = line, ruleCol = col;
        std::string selector;
        while (!atEnd() && peek() != '{')
            selector.push_back(get());
        selector = std::string(trim(selector));
        skipWs();
        if (!match('{'))
            return;

        std::vector<Declaration> decls;
        while (!atEnd() && peek() != '}')
        {
            skipWs();
            if (peek() == '}')
                break;

            int declLine = line, declCol = col;
            std::string prop, val;
            while (!atEnd() && peek() != ':' && peek() != ';' && peek() != '}')
                prop.push_back(get());
            if (!match(':'))
            {
                while (!atEnd() && peek() != ';' && peek() != '}')
                    (void)get();
                match(';');
                continue;
            }
            while (!atEnd() && peek() != ';' && peek() != '}')
                val.push_back(get());
            match(';');

            Declaration d;
            d.prop = std::string(trim(prop));
            d.value = std::string(trim(val));
            d.loc = spanFrom(declLine, declCol, static_cast<std::uint32_t>(prop.size()));
            decls.push_back(std::move(d));
        }
        match('}');

        std::vector<std::string> selectors;
        {
            std::string cur;
            int parenDepth = 0;
            for (char c : selector)
            {
                if (c == '(')
                    ++parenDepth;
                else if (c == ')' && parenDepth > 0)
                    --parenDepth;

                if (c == ',' && parenDepth == 0)
                {
                    selectors.push_back(std::string(trim(cur)));
                    cur.clear();
                }
                else
                {
                    cur.push_back(c);
                }
            }
            selectors.push_back(std::string(trim(cur)));
        }

        auto reportSelectorDiag = [&](DiagnosticCode code, const std::string &msg, uint32_t len = 0)
        {
            if (sink_)
                sink_->report(makeDiagnostic(code, propSeverity(), spanFrom(ruleLine, ruleCol, len), msg));
            else
                logWarn("StyleParser", fileName, ruleLine, ruleCol, msg);
        };

        auto parseBaseComponents = [](std::string_view base,
                                      SimpleSelector::Kind &outKind,
                                      std::string &outName,
                                      std::vector<std::pair<SimpleSelector::Kind, std::string>> &outExtras)
        {
            std::vector<std::pair<SimpleSelector::Kind, std::string>> components;
            size_t i = 0;
            if (i < base.size() && base[i] == '*')
            {
                components.push_back({SimpleSelector::Kind::Any, ""});
                ++i;
            }
            else if (i < base.size() && base[i] != '.' && base[i] != '#')
            {
                size_t start = i;
                while (i < base.size() && base[i] != '.' && base[i] != '#')
                    ++i;
                components.push_back({SimpleSelector::Kind::Tag,
                                      std::string(base.substr(start, i - start))});
            }
            while (i < base.size())
            {
                char marker = base[i];
                if (marker != '.' && marker != '#')
                {
                    ++i;
                    continue;
                }
                ++i;
                size_t start = i;
                while (i < base.size() && base[i] != '.' && base[i] != '#')
                    ++i;
                std::string name(base.substr(start, i - start));
                if (marker == '.')
                    components.push_back({SimpleSelector::Kind::Class, std::move(name)});
                else
                    components.push_back({SimpleSelector::Kind::Id, std::move(name)});
            }

            if (components.empty())
            {
                outKind = SimpleSelector::Kind::Any;
                outName.clear();
                return;
            }
            outKind = components[0].first;
            outName = std::move(components[0].second);
            for (size_t ci = 1; ci < components.size(); ++ci)
                outExtras.push_back(std::move(components[ci]));
        };

        auto parsePseudoList = [&](std::string_view tok,
                                   size_t startPos,
                                   bool allowNot,
                                   bool &reqHover,
                                   bool &reqPressed,
                                   bool &reqFocus,
                                   bool &reqDisabled,
                                   bool &reqChecked,
                                   std::vector<SimpleSelector::Negation> *outNegations)
        {
            auto parseNegatedItem = [&](std::string_view rawArg, SimpleSelector::NegatedItem &item) -> bool
            {
                std::string_view arg = trim(rawArg);
                if (arg.empty())
                    return false;
                for (char ch : arg)
                {
                    if (std::isspace((unsigned char)ch) || ch == '>' || ch == '+' || ch == '~')
                    {
                        reportSelectorDiag(
                            DiagnosticCode::UnexpectedToken,
                            "combinators are not supported inside :not('" + std::string(arg) + "')");
                        return false;
                    }
                }
                size_t colon = arg.find(':');
                std::string_view basePart = (colon == std::string_view::npos) ? arg : arg.substr(0, colon);
                parseBaseComponents(basePart, item.kind, item.name, item.extras);

                if (colon != std::string_view::npos)
                {
                    size_t p2 = colon;
                    while (p2 < arg.size() && arg[p2] == ':')
                    {
                        ++p2;
                        size_t nameStart = p2;
                        while (p2 < arg.size() && arg[p2] != ':' && arg[p2] != '(')
                            ++p2;
                        std::string_view pName = arg.substr(nameStart, p2 - nameStart);
                        if (p2 < arg.size() && arg[p2] == '(')
                        {
                            reportSelectorDiag(
                                DiagnosticCode::UnexpectedToken,
                                "nested functional pseudo-class ':" + std::string(pName) + "(...)' is not supported inside :not()");
                            return false;
                        }
                        if (pName == "hover")
                            item.requireHover = true;
                        else if (pName == "pressed")
                            item.requirePressed = true;
                        else if (pName == "focus")
                            item.requireFocus = true;
                        else if (pName == "disabled")
                            item.requireDisabled = true;
                        else if (pName == "checked")
                            item.requireChecked = true;
                        else if (!pName.empty())
                        {
                            reportSelectorDiag(
                                DiagnosticCode::UnknownPseudo,
                                "unknown pseudo-class ':" + std::string(pName) + "'",
                                static_cast<uint32_t>(pName.size()));
                        }
                    }
                }
                return true;
            };

            size_t pos = startPos;
            while (pos < tok.size() && tok[pos] == ':')
            {
                ++pos;
                size_t nameStart = pos;
                while (pos < tok.size() && tok[pos] != ':' && tok[pos] != '(')
                    ++pos;
                std::string_view pName = tok.substr(nameStart, pos - nameStart);

                if (pName == "not" && pos < tok.size() && tok[pos] == '(')
                {
                    size_t openPos = pos;
                    int depth = 0;
                    size_t closePos = std::string_view::npos;
                    for (size_t j = openPos; j < tok.size(); ++j)
                    {
                        if (tok[j] == '(')
                            ++depth;
                        else if (tok[j] == ')')
                        {
                            --depth;
                            if (depth == 0)
                            {
                                closePos = j;
                                break;
                            }
                        }
                    }

                    if (closePos == std::string_view::npos)
                    {
                        reportSelectorDiag(DiagnosticCode::UnexpectedToken, "unterminated :not(...) selector");
                        break;
                    }

                    std::string_view inside = tok.substr(openPos + 1, closePos - openPos - 1);
                    pos = closePos + 1;

                    if (!allowNot || !outNegations)
                    {
                        reportSelectorDiag(DiagnosticCode::UnexpectedToken, "nested :not() is not supported");
                        continue;
                    }

                    SimpleSelector::Negation neg;
                    size_t partStart = 0;
                    int innerDepth = 0;
                    for (size_t j = 0; j <= inside.size(); ++j)
                    {
                        if (j < inside.size())
                        {
                            if (inside[j] == '(')
                                ++innerDepth;
                            else if (inside[j] == ')' && innerDepth > 0)
                                --innerDepth;
                        }
                        if (j == inside.size() || (inside[j] == ',' && innerDepth == 0))
                        {
                            std::string_view piece = inside.substr(partStart, j - partStart);
                            SimpleSelector::NegatedItem item;
                            if (parseNegatedItem(piece, item))
                                neg.items.push_back(std::move(item));
                            partStart = j + 1;
                        }
                    }

                    if (neg.items.empty())
                        reportSelectorDiag(DiagnosticCode::UnexpectedToken, "empty :not() argument");
                    else
                        outNegations->push_back(std::move(neg));
                    continue;
                }

                if (pName == "hover")
                    reqHover = true;
                else if (pName == "pressed")
                    reqPressed = true;
                else if (pName == "focus")
                    reqFocus = true;
                else if (pName == "disabled")
                    reqDisabled = true;
                else if (pName == "checked")
                    reqChecked = true;
                else if (!pName.empty())
                {
                    reportSelectorDiag(
                        DiagnosticCode::UnknownPseudo,
                        "unknown pseudo-class ':" + std::string(pName) + "'",
                        static_cast<uint32_t>(pName.size()));
                }
            }
        };

        for (auto &rawSel : selectors)
        {
            std::string sel = std::string(trim(rawSel));
            if (sel.empty())
                continue;

            StyleSheet::Rule rule;
            rule.loc = spanFrom(ruleLine, ruleCol);
            if (media)
                rule.media = *media;

            std::string chainPart = sel;
            size_t dcolon = sel.rfind("::");
            if (dcolon != std::string::npos)
            {
                chainPart = sel.substr(0, dcolon);
                rule.part = std::string(trim(std::string_view(sel).substr(dcolon + 2)));
            }

            struct ChainToken
            {
                SelectorCombinator comb{SelectorCombinator::Descendant};
                std::string text;
            };
            std::vector<ChainToken> tokens;
            bool malformed = false;
            {
                size_t i = 0;
                const size_t n = chainPart.size();
                auto skipSp = [&]()
                {
                    while (i < n && std::isspace((unsigned char)chainPart[i]))
                        ++i;
                };

                skipSp();
                SelectorCombinator pendingComb = SelectorCombinator::Descendant;
                bool expectingOperand = false;

                while (i < n)
                {
                    char c = chainPart[i];
                    if (c == '>' || c == '+' || c == '~')
                    {
                        if (tokens.empty() || expectingOperand)
                        {
                            reportSelectorDiag(
                                DiagnosticCode::UnexpectedToken,
                                std::string("unexpected combinator '") + c + "' in selector '" + sel + "'");
                            malformed = true;
                            break;
                        }
                        if (c == '>')
                            pendingComb = SelectorCombinator::Child;
                        else if (c == '+')
                            pendingComb = SelectorCombinator::AdjacentSibling;
                        else
                            pendingComb = SelectorCombinator::GeneralSibling;
                        expectingOperand = true;
                        ++i;
                        skipSp();
                        continue;
                    }

                    size_t start = i;
                    int parenDepth = 0;
                    while (i < n)
                    {
                        char ch = chainPart[i];
                        if (ch == '(')
                            ++parenDepth;
                        else if (ch == ')' && parenDepth > 0)
                            --parenDepth;
                        else if (parenDepth == 0 &&
                                 (std::isspace((unsigned char)ch) || ch == '>' || ch == '+' || ch == '~'))
                            break;
                        ++i;
                    }

                    std::string tok = chainPart.substr(start, i - start);
                    if (!tok.empty())
                    {
                        tokens.push_back({tokens.empty() ? SelectorCombinator::Descendant : pendingComb,
                                          std::move(tok)});
                        pendingComb = SelectorCombinator::Descendant;
                        expectingOperand = false;
                    }
                    skipSp();
                }

                if (!malformed && expectingOperand)
                {
                    reportSelectorDiag(
                        DiagnosticCode::UnexpectedToken,
                        "trailing combinator in selector '" + sel + "'");
                    malformed = true;
                }
            }

            if (malformed || tokens.empty())
                continue;

            for (auto &ct : tokens)
            {
                SimpleSelector ss;
                ss.combinator = ct.comb;

                std::string_view sv(ct.text);
                size_t colon = sv.find(':');
                std::string_view base = (colon == std::string_view::npos) ? sv : sv.substr(0, colon);

                parseBaseComponents(base, ss.kind, ss.name, ss.extras);

                if (colon != std::string_view::npos)
                {
                    parsePseudoList(sv, colon, /*allowNot=*/true,
                                    ss.requireHover, ss.requirePressed, ss.requireFocus,
                                    ss.requireDisabled, ss.requireChecked, &ss.negations);
                }

                rule.chain.push_back(std::move(ss));
            }

            rule.decls = decls;
            sheet.rules.push_back(std::move(rule));
        }
    }

    // ---- Keyframes & stylesheet application ----

    void normalizeKeyframes(KeyframeAnimation &anim, const SourceSpan &loc)
    {
        if (anim.keyframes.size() < 2)
            return;

        std::set<std::string> allProps;
        for (const auto &k : anim.keyframes)
            forEachSetStyleProp(k.delta, [&](const char *n)
                                { allProps.insert(n); });

        if (allProps.empty())
            return;

        for (size_t i = 0; i < anim.keyframes.size(); ++i)
        {
            for (const auto &prop : allProps)
            {
                if (!hasStyleProp(anim.keyframes[i].delta, prop))
                {
                    bool filled = false;
                    if (i > 0)
                        filled = copyStyleProp(anim.keyframes[i].delta, anim.keyframes[i - 1].delta, prop);
                    if (!filled && i + 1 < anim.keyframes.size())
                        filled = copyStyleProp(anim.keyframes[i].delta, anim.keyframes[i + 1].delta, prop);

                    logWarn("StyleParser", loc.file, loc.line, loc.column,
                            "@keyframes " + anim.name + ": keyframe t=" + std::to_string(anim.keyframes[i].t) +
                                " do not declare '" + prop + "'. Auto-fill from keyframe " +
                                (i > 0 ? "prior" : "next") + ".");
                }
            }
        }
    }

    void applyStyleSheet(const StyleSheet &sheet, Theme &theme, DiagnosticSink *sink, bool strict)
    {
        for (auto &d : sheet.rootDecls)
        {
            applyStyleDeclaration(theme.root, d.prop, d.value, d.loc, sink, strict);
        }

        for (auto &r : sheet.rules)
        {
            ThemeRule tr;
            tr.chain = r.chain;
            tr.part = r.part;
            tr.media = r.media;

            for (auto &d : r.decls)
            {
                applyStyleDeclaration(tr.style, d.prop, d.value, d.loc, sink, strict);
            }

            theme.addRule(std::move(tr));
        }

        std::set<std::string> seenKf;
        for (auto &kf : sheet.keyframes)
        {
            if (seenKf.count(kf.name))
            {
                if (sink)
                {
                    DiagnosticSeverity sev = strict ? DiagnosticSeverity::Error : DiagnosticSeverity::Warning;
                    sink->report(makeDiagnostic(DiagnosticCode::DuplicateRule, sev, kf.loc, "duplicate @keyframes '" + kf.name + "'"));
                }
            }
            seenKf.insert(kf.name);

            KeyframeAnimation anim;
            anim.name = kf.name;
            for (auto &frame : kf.frames)
            {
                float t = 0.0f;
                if (frame.ts == "from")
                    t = 0.0f;
                else if (frame.ts == "to")
                    t = 1.0f;
                else if (!frame.ts.empty() && frame.ts.back() == '%')
                {
                    float pct = 0.0f;
                    if (parseStrictFloat(std::string_view(frame.ts).substr(0, frame.ts.size() - 1), pct))
                        t = pct / 100.0f;
                    else if (sink)
                        sink->report(makeDiagnostic(DiagnosticCode::InvalidValue,
                                                    strict ? DiagnosticSeverity::Error : DiagnosticSeverity::Warning,
                                                    frame.loc,
                                                    "invalid keyframe timestamp '" + frame.ts + "'"));
                }

                Keyframe k;
                k.t = t;
                for (auto &d : frame.decls)
                {
                    applyStyleDeclaration(k.delta, d.prop, d.value, d.loc, sink, strict);
                }
                anim.keyframes.push_back(std::move(k));
            }
            std::sort(anim.keyframes.begin(), anim.keyframes.end(), [](const Keyframe &a, const Keyframe &b)
                      { return a.t < b.t; });

            normalizeKeyframes(anim, kf.loc);
            theme.addKeyframes(anim);
        }
    }

    bool loadStyleString(std::string_view src,
                         Theme &theme,
                         const std::string &fileName,
                         DiagnosticSink *sink,
                         bool strict)
    {
        NullDiagnosticSink nullSink;
        DiagnosticSink &actualSink = sink ? *sink : nullSink;

        StyleParser parser(src, fileName, actualSink);
        parser.setStrict(strict);
        applyStyleSheet(parser.parse(), theme, &actualSink, strict);
        return !actualSink.hasErrors();
    }

    bool loadStyleFile(const std::filesystem::path &path,
                       Theme &theme,
                       DiagnosticSink *sink,
                       bool strict)
    {
        std::ifstream f(path, std::ios::binary);
        if (!f)
        {
            logError("StyleParser", path.string(), 0, 0, "cannot open file");
            return false;
        }
        std::stringstream ss;
        ss << f.rdbuf();
        return loadStyleString(ss.str(), theme, path.string(), sink, strict);
    }

} // namespace ZenitUI::ZMarkup