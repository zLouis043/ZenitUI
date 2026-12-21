// zenit_docgen: generates Doxygen reference pages for ZStyle and ZMarkup directly from
// the executable metadata tables compiled into libZenitUI.
//
// Usage:
//   zenit_docgen <output-dir>   write generated_zstyle.dox and generated_zmarkup.dox
//   zenit_docgen --skeleton     print PropSpec stubs for undocumented X-macro properties
//   zenit_docgen --audit        list PropSpec entries whose apply function is still nullptr

#include "ZenitUI.hpp"
#include "StyleSpecs.hpp"
#include "ZMarkup.hpp"
#include "ZMarkupDocs.hpp"

#include <cctype>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <vector>

using namespace ZenitUI;

namespace
{
    std::string sanitizeAnchor(std::string_view s)
    {
        std::string out;
        out.reserve(s.size());
        for (char c : s)
            out.push_back(std::isalnum(static_cast<unsigned char>(c)) ? c : '_');
        return out;
    }

    // Plain text inside a Doxygen Markdown table cell ('|' splits columns).
    std::string cell(std::string_view s)
    {
        std::string out;
        out.reserve(s.size());
        for (char c : s)
        {
            if (c == '|')
                out += "\\|";
            else
                out.push_back(c);
        }
        return out;
    }

    // Code literal inside a Doxygen 1.9.x Markdown table cell.
    // Uses <tt> with Doxygen escapes so '|', '::', '@', '<', '>' render cleanly without raw backslashes or entities.
    std::string code(std::string_view s)
    {
        std::string out = "<tt>";
        out.reserve(s.size() + 16);
        for (size_t i = 0; i < s.size(); ++i)
        {
            char c = s[i];
            if (c == '<')
                out += "&lt;";
            else if (c == '>')
                out += "&gt;";
            else if (c == '&')
                out += "&amp;";
            else if (c == '|')
                out += "\\|";
            else if (c == '@')
                out += "\\@";
            else if (c == '#')
                out += "\\#";
            else if (c == ':' && i + 1 < s.size() && s[i + 1] == ':')
            {
                out += "\\::";
                ++i;
            }
            else
            {
                out.push_back(c);
            }
        }
        out += "</tt>";
        return out;
    }

    std::string stripFloatSuffix(std::string_view s)
    {
        if (!s.empty() && (s.back() == 'f' || s.back() == 'F'))
            s.remove_suffix(1);
        auto dot = s.find('.');
        if (dot != std::string_view::npos)
        {
            while (!s.empty() && s.back() == '0')
                s.remove_suffix(1);
            if (!s.empty() && s.back() == '.')
                s.remove_suffix(1);
        }
        return std::string(s);
    }

    // Turns C++ default expressions from BUBBLE_STYLE_PROPS into user-facing ZStyle defaults.
    std::string formatDefaultExpr(std::string_view expr)
    {
        if (expr == "Value::autoSize()" || expr == "ZIndex::Auto()" || expr == "GridPlacement{}")
            return "auto";
        if (expr == "Spacing()" || expr == "CornerRadius()")
            return "0px";
        if (expr == "Colors::Blank")
            return "transparent";
        if (expr == "Colors::White")
            return "white";
        if (expr == "Colors::Black")
            return "black";
        if (expr == "FontStack{}")
            return "default";
        if (expr == "TextureRef{}" || expr == "BoxShadow{}" || expr == "\"\"" || expr == "{}" ||
            expr == "SharedVector<GridTrack>{}" || expr == "SharedVector<FilterRef>{}")
            return "none";

        if (expr.starts_with("Value(") && expr.ends_with(")"))
        {
            std::string_view inner = expr.substr(6, expr.size() - 7);
            return stripFloatSuffix(inner) + "px";
        }
        if (expr.starts_with("Px(") && expr.ends_with(")"))
        {
            std::string_view inner = expr.substr(3, expr.size() - 4);
            return stripFloatSuffix(inner) + "px";
        }

        if (auto sep = expr.rfind("::"); sep != std::string_view::npos)
        {
            std::string_view enumerator = expr.substr(sep + 2);
            if (enumerator == "LTR")
                return "ltr";
            if (enumerator == "RTL")
                return "rtl";
            std::string kebab = camelToKebab(enumerator);
            if (!kebab.empty() && kebab.front() == '-')
                kebab.erase(kebab.begin());
            return kebab;
        }

        if (!expr.empty() && (std::isdigit(static_cast<unsigned char>(expr.front())) || expr.front() == '-'))
            return stripFloatSuffix(expr);

        return std::string(expr);
    }

    std::string cssNameFor(const std::string &camel)
    {
        if (camel == "filters")
            return "filter";
        return camelToKebab(camel);
    }

    int runSkeleton()
    {
        std::set<std::string> covered;
        for (const auto &d : stylePropSpecs())
            for (auto s : d.sets)
                covered.insert(std::string(s));

        int missing = 0;
        for (const auto &p : propTable())
        {
            if (covered.count(p.name))
                continue;
            std::cout << "t.push_back(P(\"" << cssNameFor(p.name)
                      << "\", \"TODO-group\", \"TODO-syntax\", \"TODO-example\", "
                      << "\"TODO-description\", &applyTODO)); // "
                      << p.type << ", default " << p.defaultExpr << "\n";
            ++missing;
        }
        if (missing == 0)
            std::cout << "// Every BUBBLE_STYLE_PROPS property has a PropSpec.\n";
        return 0;
    }

    int runAudit()
    {
        int unmigrated = 0;
        for (const auto &d : stylePropSpecs())
        {
            if (!d.apply)
            {
                std::cout << "unmigrated: " << d.name << "\n";
                ++unmigrated;
            }
        }
        if (unmigrated == 0)
            std::cout << "0 unmigrated PropSpec entries (all " << stylePropSpecs().size() << " keys are table-driven).\n";
        return unmigrated == 0 ? 0 : 1;
    }

    bool writeStyleDoc(const std::filesystem::path &path)
    {
        std::ofstream os(path);
        if (!os)
        {
            std::cerr << "zenit_docgen: failed to open " << path << "\n";
            return false;
        }

        os << "/* GENERATED by zenit_docgen from StyleSpecs.cpp and Style.hpp. DO NOT EDIT. */\n"
              "/**\n"
              " * \\page page_zstyle_reference ZStyle Reference\n"
              " *\n"
              " * This page is generated automatically from the executable metadata tables in ZenitUI.\n"
              " *\n";

        auto emitNameTable = [&](const char *title, const char *anchor, const std::vector<StyleNameDoc> &rows)
        {
            os << " * \\section " << anchor << " " << title << "\n *\n"
               << " * | Name | Syntax | Description |\n"
               << " * |---|---|---|\n";
            for (const auto &d : rows)
            {
                os << " * | " << code(d.name)
                   << " | " << code(d.syntax)
                   << " | " << cell(d.description) << " |\n";
            }
            os << " *\n";
        };

        emitNameTable("Value Types", "zstyle_values", styleValueSyntaxDocs());
        emitNameTable("Selectors", "zstyle_selectors", styleSelectorDocs());

        std::map<std::string, const PropDesc *> byField;
        for (const auto &p : propTable())
            byField[p.name] = &p;

        std::vector<std::string> groups;
        std::map<std::string, std::vector<const PropSpec *>> byGroup;
        for (const auto &d : stylePropSpecs())
        {
            std::string g(d.group);
            if (!byGroup.count(g))
                groups.push_back(g);
            byGroup[g].push_back(&d);
        }

        os << " * \\section zstyle_props Properties\n *\n";
        for (const auto &g : groups)
        {
            os << " * \\subsection zstyle_g_" << sanitizeAnchor(g) << " " << g << "\n *\n"
               << " * | Property | Value | Default | Inherited | Description |\n"
               << " * |---|---|---|---|---|\n";
            for (const auto *d : byGroup[g])
            {
                std::string def = "-";
                std::string inh;
                if (!d->defaultText.empty())
                {
                    def = code(d->defaultText);
                }
                else if (d->sets.size() == 1)
                {
                    auto it = byField.find(std::string(d->sets[0]));
                    if (it != byField.end())
                    {
                        def = code(formatDefaultExpr(it->second->defaultExpr));
                        inh = isInheritedProp(it->second->name) ? "yes" : "";
                    }
                }

                std::string desc(d->description);
                if (!d->prelude.empty())
                {
                    std::string_view req = d->prelude.substr(0, d->prelude.find(':'));
                    desc += " (requires an earlier `" + std::string(req) + ":`)";
                }

                os << " * | " << code(d->name)
                   << " | " << code(d->syntax)
                   << " | " << def
                   << " | " << inh
                   << " | " << cell(d->description) << " |\n";
            }
            os << " *\n";
        }

        emitNameTable("Top-Level Constructs", "zstyle_constructs", styleConstructDocs());
        emitNameTable("Pseudo-Classes", "zstyle_pseudo", stylePseudoClassDocs());
        emitNameTable("Media Features", "zstyle_media", styleMediaFeatureDocs());

        os << " */\n";
        return true;
    }

    bool writeMarkupDoc(const std::filesystem::path &path)
    {
        std::ofstream os(path);
        if (!os)
        {
            std::cerr << "zenit_docgen: failed to open " << path << "\n";
            return false;
        }

        auto reg = ZMarkup::Registry::withBuiltins();

        os << "/* GENERATED by zenit_docgen from ZMarkupDocs.cpp and zMarkup.cpp. DO NOT EDIT. */\n"
              "/**\n"
              " * \\page page_zmarkup_reference ZMarkup Reference\n"
              " *\n"
              " * This page is generated automatically from the executable tag registry in ZenitUI.\n"
              " *\n"
              " * \\section zm_syntax Basic Syntax\n *\n"
              " * | Construct | Syntax | Description |\n"
              " * |---|---|---|\n";
        for (const auto &s : ZMarkup::markupSyntaxDocs())
        {
            os << " * | " << cell(s.name)
               << " | " << code(s.syntax)
               << " | " << cell(s.description) << " |\n";
        }
        os << " *\n";

        os << " * \\section zm_universal Attributes Valid on Every Tag\n *\n"
              " * Any ZStyle property can be written as an inline attribute (e.g. `width=\"100%\"`); see \\ref page_zstyle_reference.\n"
              " * In addition, every tag accepts:\n *\n"
              " * | Attribute | Type | Default | Description |\n"
              " * |---|---|---|---|\n";
        for (const auto &a : ZMarkup::universalAttrDocs())
        {
            os << " * | " << code(a.name)
               << " | " << ZMarkup::toString(a.type)
               << " | " << code(a.defaultValue)
               << " | " << cell(a.description) << " |\n";
        }
        os << " *\n";

        auto emitTag = [&](const ZMarkup::TagDoc &t)
        {
            os << " * \\subsection zm_tag_" << sanitizeAnchor(t.name) << " " << t.name << "\n *\n"
               << " * " << cell(t.description) << "\n *\n";

            if (!t.widget.empty())
                os << " * C++ class: \\ref " << t.widget << "\n *\n";
            if (!t.text.empty())
                os << " * Text content: " << cell(t.text) << "\n *\n";

            if (!t.attrs.empty())
            {
                os << " * | Attribute | Type | Default | Description |\n"
                   << " * |---|---|---|---|\n";
                for (const auto &a : t.attrs)
                {
                    os << " * | " << code(a.name)
                       << " | " << ZMarkup::toString(a.type)
                       << " | " << code(a.defaultValue)
                       << " | " << cell(a.description) << " |\n";
                }
                os << " *\n";
            }

            if (!t.parts.empty())
            {
                os << " * Style parts:";
                for (const auto &p : t.parts)
                    os << " " << code(t.name + "::" + p);
                os << "\n *\n";
            }

            os << " * \\code{.unparsed}\n * " << t.name;
            for (const auto &a : t.attrs)
                os << " " << a.name << "=\"" << a.example << "\"";
            if (!t.text.empty() && t.attrs.empty())
                os << " \"...\"";
            os << "\n * \\endcode\n *\n";
        };

        os << " * \\section zm_structural Structural Tags\n *\n";
        for (const auto &t : ZMarkup::structuralTagDocs())
            emitTag(t);

        os << " * \\section zm_builtin Built-in Widgets\n *\n";
        for (const auto &t : reg.tagDocs())
            emitTag(t);

        os << " */\n";
        return true;
    }
} // namespace

int main(int argc, char **argv)
{
    if (argc >= 2 && std::string_view(argv[1]) == "--skeleton")
        return runSkeleton();
    if (argc >= 2 && std::string_view(argv[1]) == "--audit")
        return runAudit();

    std::filesystem::path outDir = (argc >= 2) ? argv[1] : ".";
    std::filesystem::create_directories(outDir);

    const auto stylePath = outDir / "generated_zstyle.dox";
    const auto markupPath = outDir / "generated_zmarkup.dox";
    if (!writeStyleDoc(stylePath) || !writeMarkupDoc(markupPath))
        return 1;

    std::cout << "wrote " << stylePath << " and " << markupPath << "\n";
    return 0;
}