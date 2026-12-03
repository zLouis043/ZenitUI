#include "ZMarkup.hpp"
#include "ZMarkupDocs.hpp"
#include "StyleSpecs.hpp"

#include <cctype>
#include <charconv>
#include <functional>

namespace ZenitUI::ZMarkup
{
    namespace
    {
        std::string_view trimView(std::string_view s)
        {
            size_t a = 0, b = s.size();
            while (a < b && std::isspace(static_cast<unsigned char>(s[a])))
                ++a;
            while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1])))
                --b;
            return s.substr(a, b - a);
        }

        bool parseStrictInt(std::string_view s, int &out)
        {
            s = trimView(s);
            if (s.empty())
                return false;
            auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), out);
            return ec == std::errc() && ptr == s.data() + s.size();
        }

        bool parseStrictFloat(std::string_view s, float &out)
        {
            s = trimView(s);
            if (s.empty())
                return false;
            auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), out);
            return ec == std::errc() && ptr == s.data() + s.size();
        }

        bool parseStrictBool(std::string_view s, bool &out)
        {
            s = trimView(s);
            if (s == "true" || s == "1" || s == "yes")
            {
                out = true;
                return true;
            }
            if (s == "false" || s == "0" || s == "no")
            {
                out = false;
                return true;
            }
            return false;
        }

        std::vector<std::string> parseCommaList(std::string_view raw)
        {
            std::vector<std::string> opts;
            size_t start = 0;
            for (size_t i = 0; i <= raw.size(); ++i)
            {
                if (i == raw.size() || raw[i] == ',')
                {
                    std::string_view item = trimView(raw.substr(start, i - start));
                    if (!item.empty())
                        opts.emplace_back(item);
                    start = i + 1;
                }
            }
            return opts;
        }

        bool validateAttrValue(AttrType type, std::string_view raw)
        {
            switch (type)
            {
            case AttrType::String:
            case AttrType::List:
                return true;
            case AttrType::Int:
            {
                int v = 0;
                return parseStrictInt(raw, v);
            }
            case AttrType::Float:
            {
                float v = 0.0f;
                return parseStrictFloat(raw, v);
            }
            case AttrType::Bool:
            {
                bool v = false;
                return parseStrictBool(raw, v);
            }
            }
            return false;
        }

        const AttrDoc *findAttr(const std::vector<AttrDoc> &v, std::string_view n)
        {
            for (const auto &a : v)
                if (a.name == n)
                    return &a;
            return nullptr;
        }

        std::string hintFor(std::string_view unknown, const std::vector<std::string_view> &cands)
        {
            auto sugg = suggestSimilar(unknown, cands);
            if (sugg.empty())
                return {};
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
        }
    } // namespace

    const char *toString(AttrType t) noexcept
    {
        switch (t)
        {
        case AttrType::String: return "string";
        case AttrType::Float:  return "number";
        case AttrType::Int:    return "integer";
        case AttrType::Bool:   return "boolean";
        case AttrType::List:   return "list";
        }
        return "?";
    }

    // ---- Attrs ----

    Attrs Attrs::fromElement(const TagDoc &doc, const Element &el)
    {
        Attrs a;
        a.tagName_ = doc.name;
        a.text_ = el.text;
        a.values_.reserve(doc.attrs.size());

        for (const auto &ad : doc.attrs)
        {
            Entry entry{ad.defaultTyped, false};
            if (el.has(ad.name))
            {
                entry.explicitPresent = true;
                const std::string raw = el.attr(ad.name, "");
                switch (ad.type)
                {
                case AttrType::String:
                    entry.value = raw;
                    break;
                case AttrType::Float:
                {
                    float v = 0.0f;
                    if (parseStrictFloat(raw, v))
                        entry.value = v;
                    break;
                }
                case AttrType::Int:
                {
                    int v = 0;
                    if (parseStrictInt(raw, v))
                        entry.value = v;
                    break;
                }
                case AttrType::Bool:
                {
                    bool v = false;
                    if (parseStrictBool(raw, v))
                        entry.value = v;
                    break;
                }
                case AttrType::List:
                    entry.value = parseCommaList(raw);
                    break;
                }
            }
            a.values_.emplace(ad.name, std::move(entry));
        }

        return a;
    }

    bool Attrs::has(std::string_view name) const
    {
        auto it = values_.find(std::string(name));
        if (it == values_.end())
            throw std::logic_error("ZMarkup::Attrs::has: undeclared attribute '" + std::string(name) +
                                   "' on tag '" + tagName_ + "'");
        return it->second.explicitPresent;
    }

    // ---- TagBuilder ----

    TagBuilder::TagBuilder(Registry &reg, std::string_view name)
        : reg_(reg)
    {
        doc_.name = std::string(name);
    }

    TagBuilder &TagBuilder::widget(std::string_view doxygenSymbol)
    {
        doc_.widget = std::string(doxygenSymbol);
        return *this;
    }

    TagBuilder &TagBuilder::describe(std::string_view desc)
    {
        doc_.description = std::string(desc);
        return *this;
    }

    TagBuilder &TagBuilder::textContent(std::string_view meaning)
    {
        doc_.text = std::string(meaning);
        return *this;
    }

    TagBuilder &TagBuilder::part(std::string_view partName)
    {
        doc_.parts.emplace_back(partName);
        return *this;
    }

    void TagBuilder::create(std::function<std::shared_ptr<Layout>(const Attrs &)> fn)
    {
        auto sharedDoc = std::make_shared<TagDoc>(doc_);
        Registry::Factory wrapped = [sharedDoc, fn = std::move(fn)](const Element &el) -> std::shared_ptr<Layout>
        {
            Attrs parsed = Attrs::fromElement(*sharedDoc, el);
            return fn(parsed);
        };
        reg_.reg(std::move(doc_), std::move(wrapped));
    }

    // ---- Shared ZMarkup documentation tables ----

    const std::vector<AttrDoc> &universalAttrDocs()
    {
        static const std::vector<AttrDoc> t = {
            {"passthrough", AttrType::Bool, "false", AttrValue(false), "true",
             "The node does not capture pointer input (events fall through)."},
            {"draggable", AttrType::Bool, "false", AttrValue(false), "true",
             "The node can start a drag & drop operation."},
            {"droppable", AttrType::Bool, "false", AttrValue(false), "true",
             "The node can receive drops."},
            {"slot", AttrType::String, "\"\"", AttrValue(std::string{}), "header",
             "Routes this child into the named `Slot` of the enclosing prefab."},
        };
        return t;
    }

    const std::vector<TagDoc> &structuralTagDocs()
    {
        static const std::vector<TagDoc> t = {
            {"Slot", "", "Placeholder inside a prefab replaced by the caller's children. Content between braces is the fallback.", "",
             {{"name", AttrType::String, "\"\"", AttrValue(std::string{}), "header",
               "Slot name; omit for the anonymous default slot."}},
             {}},
            {"If", "", "Conditional block toggled from C++ with `setCondition` / `bindCondition`. Requires an `@ref`.", "",
             {{"initial", AttrType::Bool, "false", AttrValue(false), "true",
               "Initial visibility state."}},
             {}},
            {"Each", "", "Repeater driven from C++ with `syncEach` / `bindEach` / `bindEachKeyed`. Requires an `@ref`.", "",
             {{"prefab", AttrType::String, "\"\"", AttrValue(std::string{}), "TaskRow",
               "Registered prefab instantiated for each item."}},
             {}},
        };
        return t;
    }

    const std::vector<MarkupSyntaxDoc> &markupSyntaxDocs()
    {
        static const std::vector<MarkupSyntaxDoc> t = {
            {"ID", "Tag#my_id", "Assigns a unique `#id` searchable via `UINode::find(\"my_id\")` and `#my_id` in ZStyle.",
             "VStack#root {}"},
            {"Class", "Tag.cls1.cls2", "Attaches one or more style classes matched by `.cls1` in ZStyle.",
             "Button.btn-primary.large \"Save\""},
            {"Ref", "Tag@my_ref", "Binds a local `@ref` handle accessible via `UINode::ref<T>(\"my_ref\")`.",
             "Text@status \"Ready\""},
            {"Quoted text", "Tag \"Hello\"", "Provides the element's text content (e.g. Button label, Text string, initial input value).",
             "Button \"Click me\""},
            {"Attributes", "key=\"value\" | flag", "Sets widget attributes or inline ZStyle properties. Bare flags default to `\"true\"`.",
             "Text wrap=\"true\" width=\"100%\" \"Hello\""},
            {"Children block", "Tag { Child1 Child2 }", "Nests child elements inside the container's content target.",
             "VStack { Text \"A\" Button \"B\" }"},
            {"Prefabs & Slots", "MyCard { Text slot=\"header\" \"Title\" }", "Reusable markup templates registered with `registerPrefab` / `registerPrefabFile`.",
             "VStack { Slot name=\"header\" { Text \"Fallback\" } }"},
        };
        return t;
    }

    // ---- Static validation ----

    std::vector<ZStyleDiagnostic> Registry::validate(const Element &root) const
    {
        std::vector<ZStyleDiagnostic> out;

        std::vector<std::string> tagStorage;
        tagStorage.reserve(factories.size() + prefabs.size() + structuralTagDocs().size());
        for (const auto &kv : factories)
            tagStorage.push_back(kv.first);
        for (const auto &kv : prefabs)
            tagStorage.push_back(kv.first);
        for (const auto &d : structuralTagDocs())
            tagStorage.push_back(d.name);
        std::vector<std::string_view> tagNames(tagStorage.begin(), tagStorage.end());

        auto label = [](const Element &e)
        {
            return e.tag + (e.ref.empty() ? "" : "@" + e.ref);
        };

        auto checkAttrs = [&](const Element &el, const std::vector<AttrDoc> &own)
        {
            std::vector<std::string_view> allowed;
            allowed.reserve(own.size() + universalAttrDocs().size() + stylePropSpecs().size());
            for (const auto &a : own)
                allowed.push_back(a.name);
            for (const auto &a : universalAttrDocs())
                allowed.push_back(a.name);
            for (const auto &p : stylePropSpecs())
                allowed.push_back(p.name);

            Style scratchStyle;

            for (size_t i = 0; i < el.attrs.size(); ++i)
            {
                const auto &[k, v] = el.attrs[i];
                const SourceSpan attrSpan = (i < el.attrSpans.size()) ? el.attrSpans[i] : el.span;

                const AttrDoc *ad = findAttr(own, k);
                if (!ad)
                    ad = findAttr(universalAttrDocs(), k);

                if (ad)
                {
                    if (!validateAttrValue(ad->type, v))
                    {
                        out.push_back(makeDiagnostic(
                            DiagnosticCode::InvalidValue,
                            DiagnosticSeverity::Warning,
                            attrSpan,
                            label(el) + ": attribute '" + k + "' expects a " +
                                toString(ad->type) + ", got '" + v + "'"));
                    }
                    continue;
                }

                if (const PropSpec *spec = findStylePropSpec(k))
                {
                    if (v.find("var(") == std::string::npos && spec->apply)
                    {
                        CollectingDiagnosticSink localSink;
                        ParseCtx ctx{attrSpan, &localSink, false};
                        const ParseResult res = spec->apply(scratchStyle, v, ctx);
                        if (res == ParseResult::Invalid)
                        {
                            out.push_back(makeDiagnostic(
                                DiagnosticCode::InvalidValue,
                                DiagnosticSeverity::Warning,
                                attrSpan,
                                label(el) + ": invalid value '" + v + "' for style attribute '" + k + "'"));
                        }
                        else if (res == ParseResult::Reported)
                        {
                            for (const auto &d : localSink.diagnostics())
                                out.push_back(d);
                        }
                    }
                    continue;
                }

                out.push_back(makeDiagnostic(
                    DiagnosticCode::UnknownAttribute,
                    DiagnosticSeverity::Warning,
                    attrSpan,
                    label(el) + ": unknown attribute '" + k + "'",
                    hintFor(k, allowed)));
            }
        };

        std::function<void(const Element &)> walk = [&](const Element &el)
        {
            for (const auto &err : el.parseErrors)
                out.push_back(err);

            if (el.tag.empty())
                return;
                
            const TagDoc *structural = nullptr;
            for (const auto &d : structuralTagDocs())
            {
                if (d.name == el.tag)
                {
                    structural = &d;
                    break;
                }
            }

            if (structural)
            {
                checkAttrs(el, structural->attrs);
            }
            else if (prefabs.count(el.tag))
            {
                // Prefab attributes are forwarded to the prefab root; validate children only.
            }
            else if (factories.count(el.tag))
            {
                if (const TagDoc *doc = findTagDoc(el.tag))
                    checkAttrs(el, doc->attrs);
            }
            else
            {
                out.push_back(makeDiagnostic(
                    DiagnosticCode::UnknownTag,
                    DiagnosticSeverity::Error,
                    el.span,
                    "unknown tag '" + el.tag + "'",
                    hintFor(el.tag, tagNames)));
            }

            for (const auto &c : el.children)
                walk(c);
        };

        walk(root);
        return out;
    }
} // namespace ZenitUI::ZMarkup