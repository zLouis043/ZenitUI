#include "StyleParser.hpp"
#include "StyleAttr.hpp"
#include "Easing.hpp"
#include "StyleSpecs.hpp"
#include "Logger.hpp"
#include "ZMarkup.hpp"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <cstdlib>
#include <fstream>
#include <set>
#include <sstream>
#include <deque>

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
                if (c == '\n')
                    out.push_back('\n');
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

        std::string formatHint(std::string_view unknown, const std::vector<std::string_view> &cands, std::string_view prefix = "")
        {
            auto sugg = suggestSimilar(unknown, cands);
            if (sugg.empty())
                return {};
            if (sugg.size() == 1)
                return "did you mean '" + std::string(prefix) + sugg[0] + "'?";
            std::string s = "did you mean one of: ";
            for (std::size_t i = 0; i < sugg.size(); ++i)
            {
                if (i)
                    s += ", ";
                s += "'" + std::string(prefix) + sugg[i] + "'";
            }
            return s + "?";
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

        const DiagnosticSeverity sev =
            strict ? DiagnosticSeverity::Error : DiagnosticSeverity::Warning;

        if (const PropSpec *spec = findStylePropSpec(k))
        {
            if (spec->apply)
            {
                ParseCtx ctx{loc, sink, strict};
                const ParseResult res = spec->apply(st, v, ctx);
                if (res == ParseResult::Invalid)
                {
                    std::string msg = "invalid value '" + std::string(v) +
                                      "' for property '" + std::string(k) + "'";
                    if (sink)
                        sink->report(makeDiagnostic(DiagnosticCode::InvalidValue, sev, loc, std::move(msg)));
                    else
                        logWarn("StyleParser", loc.file, loc.line, loc.column, msg);
                }
                return;
            }
        }

        if (sink)
        {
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
    // ---- StyleParser ----

    StyleParser::StyleParser(std::string_view srcIn, std::string fileNameIn)
        : src(stripComments(srcIn)), fileName(std::move(fileNameIn)) {}

    StyleParser::StyleParser(std::string_view srcIn, std::string fileNameIn, DiagnosticSink &sink)
        : src(stripComments(srcIn)), fileName(std::move(fileNameIn)), sink_(&sink) {}

    StyleSheet StyleParser::parse()
    {
        // Lexical check: unterminated double-quoted string
        {
            bool inStr = false;
            int curLine = 1, curCol = 1, strLine = 1, strCol = 1;
            for (size_t i = 0; i < src.size(); ++i)
            {
                char c = src[i];
                if (inStr)
                {
                    if (c == '\\' && i + 1 < src.size())
                    {
                        ++i;
                        if (src[i] == '\n')
                        {
                            ++curLine;
                            curCol = 1;
                        }
                        else
                        {
                            ++curCol;
                        }
                        continue;
                    }
                    if (c == '"')
                        inStr = false;
                }
                else if (c == '"')
                {
                    inStr = true;
                    strLine = curLine;
                    strCol = curCol;
                }
                if (c == '\n')
                {
                    ++curLine;
                    curCol = 1;
                }
                else
                {
                    ++curCol;
                }
            }
            if (inStr)
            {
                if (sink_)
                    sink_->report(makeDiagnostic(DiagnosticCode::UnterminatedString, DiagnosticSeverity::Error,
                                                 spanFrom(strLine, strCol, 1), "unterminated string literal"));
                else
                    logWarn("StyleParser", fileName, strLine, strCol, "unterminated string literal");
            }
        }

        while (!atEnd())
        {
            skipWs();
            if (atEnd())
                break;

            if (peek() == '}')
            {
                int l = line, c = col;
                (void)get();
                if (sink_)
                    sink_->report(makeDiagnostic(DiagnosticCode::UnbalancedBrace, DiagnosticSeverity::Error,
                                                 spanFrom(l, c, 1), "unexpected closing '}'"));
                else
                    logWarn("StyleParser", fileName, l, c, "unexpected closing '}'");
                continue;
            }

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
        if (!match('}'))
        {
            if (sink_)
                sink_->report(makeDiagnostic(DiagnosticCode::UnbalancedBrace, DiagnosticSeverity::Error,
                                             spanFrom(line, col, 1), "missing closing '}'"));
            else
                logWarn("StyleParser", fileName, line, col, "missing closing '}'");
        }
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
            if (!match('}'))
            {
                if (sink_)
                    sink_->report(makeDiagnostic(DiagnosticCode::UnbalancedBrace, DiagnosticSeverity::Error,
                                                 spanFrom(line, col, 1), "missing closing '}'"));
                else
                    logWarn("StyleParser", fileName, line, col, "missing closing '}'");
            }
            kf.frames.push_back(std::move(frame));
        }
        if (!match('}'))
        {
            if (sink_)
                sink_->report(makeDiagnostic(DiagnosticCode::UnbalancedBrace, DiagnosticSeverity::Error,
                                             spanFrom(line, col, 1), "missing closing '}'"));
            else
                logWarn("StyleParser", fileName, line, col, "missing closing '}'");
        }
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
        if (!match('}'))
        {
            if (sink_)
                sink_->report(makeDiagnostic(DiagnosticCode::UnbalancedBrace, DiagnosticSeverity::Error,
                                             spanFrom(line, col, 1), "missing closing '}'"));
            else
                logWarn("StyleParser", fileName, line, col, "missing closing '}'");
        }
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

            const MediaFeatureSpec *mSpec = findMediaFeatureSpec(key);
            if (!mSpec)
                continue;

            MediaCondition c;
            switch (mSpec->id)
            {
            case MediaFeatureId::MinWidth:
                c.kind = MediaCondition::Kind::MinWidth;
                if (!parseMediaPx(val, c.value))
                {
                    reportMediaInvalid();
                    continue;
                }
                break;
            case MediaFeatureId::MaxWidth:
                c.kind = MediaCondition::Kind::MaxWidth;
                if (!parseMediaPx(val, c.value))
                {
                    reportMediaInvalid();
                    continue;
                }
                break;
            case MediaFeatureId::MinHeight:
                c.kind = MediaCondition::Kind::MinHeight;
                if (!parseMediaPx(val, c.value))
                {
                    reportMediaInvalid();
                    continue;
                }
                break;
            case MediaFeatureId::MaxHeight:
                c.kind = MediaCondition::Kind::MaxHeight;
                if (!parseMediaPx(val, c.value))
                {
                    reportMediaInvalid();
                    continue;
                }
                break;
            case MediaFeatureId::Orientation:
                if (val == "landscape")
                    c.kind = MediaCondition::Kind::OrientationLandscape;
                else if (val == "portrait")
                    c.kind = MediaCondition::Kind::OrientationPortrait;
                else
                {
                    reportMediaInvalid();
                    continue;
                }
                break;
            case MediaFeatureId::MinAspectRatio:
                c.kind = MediaCondition::Kind::MinAspectRatio;
                if (!tryParseAspectRatio(val, c.value))
                {
                    reportMediaInvalid();
                    continue;
                }
                break;
            case MediaFeatureId::MaxAspectRatio:
                c.kind = MediaCondition::Kind::MaxAspectRatio;
                if (!tryParseAspectRatio(val, c.value))
                {
                    reportMediaInvalid();
                    continue;
                }
                break;
            }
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

        if (!match('}'))
        {
            if (sink_)
                sink_->report(makeDiagnostic(DiagnosticCode::UnbalancedBrace, DiagnosticSeverity::Error,
                                             spanFrom(line, col, 1), "missing closing '}'"));
            else
                logWarn("StyleParser", fileName, line, col, "missing closing '}'");
        }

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

        auto knownPseudoNames = []() -> std::vector<std::string_view>
        {
            std::vector<std::string_view> out;
            out.reserve(stylePseudoClassSpecs().size());
            for (const auto &s : stylePseudoClassSpecs())
                out.push_back(s.name);
            return out;
        };

        auto reportUnknownPseudo = [&](std::string_view pName)
        {
            std::string hint = formatHint(pName, knownPseudoNames(), ":");
            if (sink_)
                sink_->report(makeDiagnostic(DiagnosticCode::UnknownPseudo, propSeverity(),
                                             spanFrom(ruleLine, ruleCol, static_cast<uint32_t>(pName.size())),
                                             "unknown pseudo-class ':" + std::string(pName) + "'", std::move(hint)));
            else
                logWarn("StyleParser", fileName, ruleLine, ruleCol,
                        "unknown pseudo-class ':" + std::string(pName) + "'");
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
                                   SimpleSelector &target)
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
                        if (const PseudoClassSpec *ps = findPseudoClassSpec(pName); ps && ps->negatedFlag)
                            item.*(ps->negatedFlag) = true;
                        else if (!pName.empty())
                            reportUnknownPseudo(pName);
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

                    if (!allowNot)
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
                        target.negations.push_back(std::move(neg));
                    continue;
                }

                if (const PseudoClassSpec *ps = findPseudoClassSpec(pName); ps && ps->selectorFlag)
                    target.*(ps->selectorFlag) = true;
                else if (!pName.empty())
                    reportUnknownPseudo(pName);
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
                    parsePseudoList(sv, colon, /*allowNot=*/true, ss);
                }

                rule.chain.push_back(std::move(ss));
            }

            if (!rule.part.empty() && !rule.chain.empty())
            {
                const auto &target = rule.chain.back();
                if (target.kind == SimpleSelector::Kind::Tag)
                {
                    const Registry &reg = registry_ ? *registry_ : getGlobalRegistry();
                    const TagDoc *doc = reg.findTagDoc(target.name);
                    if (doc && !doc->parts.empty())
                    {
                        bool found = std::find(doc->parts.begin(), doc->parts.end(), rule.part) != doc->parts.end();
                        if (!found)
                        {
                            std::vector<std::string_view> cands;
                            cands.reserve(doc->parts.size());
                            for (const auto &pt : doc->parts)
                                cands.push_back(pt);
                            std::string hint = formatHint(rule.part, cands);
                            std::string msg = "unknown part '::" + rule.part + "' on widget '" + target.name + "'";
                            if (sink_)
                                sink_->report(makeDiagnostic(DiagnosticCode::UnknownPart, propSeverity(),
                                                             spanFrom(ruleLine, ruleCol, static_cast<uint32_t>(rule.part.size())),
                                                             std::move(msg), std::move(hint)));
                            else
                                logWarn("StyleParser", fileName, ruleLine, ruleCol, msg);
                        }
                    }
                }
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

    namespace
    {
        std::vector<std::string> extractVarRefs(std::string_view val)
        {
            std::vector<std::string> refs;
            size_t pos = 0;
            while ((pos = val.find("var(", pos)) != std::string_view::npos)
            {
                size_t close = val.find(')', pos + 4);
                if (close == std::string_view::npos)
                    break;
                std::string_view inner = val.substr(pos + 4, close - (pos + 4));
                if (size_t comma = inner.find(','); comma != std::string_view::npos)
                    inner = inner.substr(0, comma);
                inner = trim(inner);
                if (inner.rfind("--", 0) == 0)
                    refs.emplace_back(inner);
                pos = close + 1;
            }
            return refs;
        }

        struct LintElemNode
        {
            const Element *el{nullptr};
            const LintElemNode *parent{nullptr};
            std::vector<const LintElemNode *> children;
            size_t siblingIndex{0};
        };

        void buildLintTree(const Element &el,
                           const LintElemNode *parent,
                           size_t sibIdx,
                           std::deque<LintElemNode> &pool,
                           std::vector<const LintElemNode *> *parentChildren)
        {
            pool.push_back(LintElemNode{&el, parent, {}, sibIdx});
            LintElemNode *cur = &pool.back();
            if (parentChildren)
                parentChildren->push_back(cur);
            cur->children.reserve(el.children.size());
            for (size_t i = 0; i < el.children.size(); ++i)
                buildLintTree(el.children[i], cur, i, pool, &cur->children);
        }

        bool matchesElementComponent(const Element &el, SimpleSelector::Kind kind, const std::string &name)
        {
            switch (kind)
            {
            case SimpleSelector::Kind::Any:
                return true;
            case SimpleSelector::Kind::Tag:
                if (el.tag == name)
                    return true;
                // Label is an alias for Text in ZMarkup (its runtime style tag is "Text").
                if (el.tag == "Label" && name == "Text")
                    return true;
                return false;
            case SimpleSelector::Kind::Id:
                return el.id == name;
            case SimpleSelector::Kind::Class:
                return std::find(el.classes.begin(), el.classes.end(), name) != el.classes.end();
            }
            return false;
        }

        bool matchesSimpleSelectorStatic(const Element &el, const SimpleSelector &ss)
        {
            if (!matchesElementComponent(el, ss.kind, ss.name))
                return false;
            for (const auto &[k, n] : ss.extras)
            {
                if (!matchesElementComponent(el, k, n))
                    return false;
            }
            for (const auto &neg : ss.negations)
            {
                for (const auto &item : neg.items)
                {
                    if (item.requireHover || item.requirePressed || item.requireFocus ||
                        item.requireDisabled || item.requireChecked)
                        continue;
                    bool itemMatches = matchesElementComponent(el, item.kind, item.name);
                    if (itemMatches)
                    {
                        for (const auto &[k, n] : item.extras)
                        {
                            if (!matchesElementComponent(el, k, n))
                            {
                                itemMatches = false;
                                break;
                            }
                        }
                    }
                    if (itemMatches)
                        return false;
                }
            }
            return true;
        }

        bool matchesChainStatic(const LintElemNode *node, const std::vector<SimpleSelector> &chain, size_t idx)
        {
            if (!node || !matchesSimpleSelectorStatic(*node->el, chain[idx]))
                return false;
            if (idx == 0)
                return true;

            const SelectorCombinator comb = chain[idx].combinator;
            switch (comb)
            {
            case SelectorCombinator::Child:
                return node->parent && matchesChainStatic(node->parent, chain, idx - 1);
            case SelectorCombinator::Descendant:
                for (const LintElemNode *anc = node->parent; anc; anc = anc->parent)
                {
                    if (matchesChainStatic(anc, chain, idx - 1))
                        return true;
                }
                return false;
            case SelectorCombinator::AdjacentSibling:
                if (!node->parent || node->siblingIndex == 0)
                    return false;
                return matchesChainStatic(node->parent->children[node->siblingIndex - 1], chain, idx - 1);
            case SelectorCombinator::GeneralSibling:
                if (!node->parent)
                    return false;
                for (size_t i = node->siblingIndex; i-- > 0;)
                {
                    if (matchesChainStatic(node->parent->children[i], chain, idx - 1))
                        return true;
                }
                return false;
            }
            return false;
        }
    } // namespace

    void lintStyleSheet(const StyleSheet &sheet,
                        DiagnosticSink &sink,
                        const StyleLintOptions &opts)
    {
        const DiagnosticSeverity sev =
            opts.strict ? DiagnosticSeverity::Error : DiagnosticSeverity::Warning;

        // 1. UnresolvedVariable & UnusedVariable
        if (opts.checkVariables)
        {
            std::unordered_map<std::string, SourceSpan> defined;
            std::vector<std::string> definedOrder;
            std::set<std::string> referencedSet;
            std::vector<std::pair<std::string, SourceSpan>> refOccurrences;

            auto scanDecl = [&](const Declaration &d)
            {
                if (d.prop.rfind("--", 0) == 0)
                {
                    if (defined.emplace(d.prop, d.loc).second)
                        definedOrder.push_back(d.prop);
                }
                for (auto &varName : extractVarRefs(d.value))
                {
                    referencedSet.insert(varName);
                    refOccurrences.emplace_back(std::move(varName), d.loc);
                }
            };

            for (const auto &d : sheet.rootDecls)
                scanDecl(d);
            for (const auto &r : sheet.rules)
                for (const auto &d : r.decls)
                    scanDecl(d);
            for (const auto &kf : sheet.keyframes)
                for (const auto &f : kf.frames)
                    for (const auto &d : f.decls)
                        scanDecl(d);

            std::vector<std::string_view> definedNames;
            definedNames.reserve(definedOrder.size());
            for (const auto &n : definedOrder)
                definedNames.push_back(n);

            for (const auto &[varName, loc] : refOccurrences)
            {
                if (!defined.count(varName))
                {
                    sink.report(makeDiagnostic(
                        DiagnosticCode::UnresolvedVariable,
                        sev,
                        loc,
                        "unresolved custom property '" + varName + "'",
                        formatHint(varName, definedNames)));
                }
            }

            for (const auto &varName : definedOrder)
            {
                if (!referencedSet.count(varName))
                {
                    sink.report(makeDiagnostic(
                        DiagnosticCode::UnusedVariable,
                        sev,
                        defined[varName],
                        "unused custom property '" + varName + "'"));
                }
            }
        }

        // 2. UnknownSelectorTag
        if (opts.checkSelectorTags)
        {
            const Registry &reg = opts.registry ? *opts.registry : getGlobalRegistry();
            std::vector<std::string_view> knownTags;
            knownTags.reserve(reg.tagDocs().size() + structuralTagDocs().size());
            for (const auto &td : reg.tagDocs())
                knownTags.push_back(td.name);
            for (const auto &sd : structuralTagDocs())
                knownTags.push_back(sd.name);

            auto isKnownTag = [&](const std::string &tag) -> bool
            {
                if (reg.hasTag(tag) || reg.hasPrefab(tag))
                    return true;
                for (const auto &sd : structuralTagDocs())
                    if (sd.name == tag)
                        return true;
                return false;
            };

            auto checkTag = [&](const std::string &tag, const SourceSpan &loc)
            {
                if (tag.empty() || isKnownTag(tag))
                    return;
                sink.report(makeDiagnostic(
                    DiagnosticCode::UnknownSelectorTag,
                    sev,
                    loc,
                    "unknown selector tag '" + tag + "'",
                    formatHint(tag, knownTags)));
            };

            for (const auto &r : sheet.rules)
            {
                for (const auto &ss : r.chain)
                {
                    if (ss.kind == SimpleSelector::Kind::Tag)
                        checkTag(ss.name, r.loc);
                    for (const auto &neg : ss.negations)
                        for (const auto &item : neg.items)
                            if (item.kind == SimpleSelector::Kind::Tag)
                                checkTag(item.name, r.loc);
                }
            }
        }

        // 3. SelectorMatchesNothing (against optional ZMarkup AST)
        if (opts.checkSelectorMatches && opts.markupRoot && !opts.markupRoot->tag.empty())
        {
            std::deque<LintElemNode> pool;
            buildLintTree(*opts.markupRoot, nullptr, 0, pool, nullptr);

            for (const auto &r : sheet.rules)
            {
                if (r.chain.empty())
                    continue;
                bool matched = false;
                for (const auto &node : pool)
                {
                    if (matchesChainStatic(&node, r.chain, r.chain.size() - 1))
                    {
                        matched = true;
                        break;
                    }
                }
                if (!matched)
                {
                    sink.report(makeDiagnostic(
                        DiagnosticCode::SelectorMatchesNothing,
                        sev,
                        r.loc,
                        "selector matches no element in markup tree"));
                }
            }
        }
    }

    bool loadStyleString(std::string_view src,
                         Theme &theme,
                         const std::string &fileName,
                         DiagnosticSink *sink,
                         bool strict,
                         const Registry *registry)
    {
        NullDiagnosticSink nullSink;
        DiagnosticSink &actualSink = sink ? *sink : nullSink;

        StyleParser parser(src, fileName, actualSink);
        parser.setStrict(strict);
        parser.setRegistry(registry);
        applyStyleSheet(parser.parse(), theme, &actualSink, strict);
        return !actualSink.hasErrors();
    }

    bool loadStyleFile(const std::filesystem::path &path,
                       Theme &theme,
                       DiagnosticSink *sink,
                       bool strict,
                       const Registry *registry)
    {
        std::ifstream f(path, std::ios::binary);
        if (!f)
        {
            logError("StyleParser", path.string(), 0, 0, "cannot open file");
            return false;
        }
        std::stringstream ss;
        ss << f.rdbuf();
        return loadStyleString(ss.str(), theme, path.string(), sink, strict, registry);
    }

} // namespace ZenitUI::ZMarkup