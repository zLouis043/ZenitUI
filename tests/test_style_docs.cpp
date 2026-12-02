#include "TestFramework.hpp"
#include "StyleSpecs.hpp"
#include "StyleParser.hpp"
#include "Diagnostics.hpp"
#include "Theme.hpp"

#include <set>
#include <string>

using namespace ZenitUI;
using namespace ZenitUI::ZMarkup;

namespace
{
    bool isSet(const Style &st, std::string_view field)
    {
        if (field == "transitions")
            return st.transitions.is_set;
        if (field == "animations")
            return st.animations.is_set;
        return hasStyleProp(st, field);
    }

    void failf(const std::string &msg)
    {
        ::Test::checkCount()++;
        ::Test::fail(__FILE__, __LINE__, msg);
    }

    void applyDecl(Style &st, std::string_view decl, CollectingDiagnosticSink &sink)
    {
        auto colon = decl.find(':');
        applyStyleDeclaration(st, decl.substr(0, colon), decl.substr(colon + 1), SourceSpan{}, &sink, /*strict=*/true);
    }
} // namespace

TEST(StyleDocs, every_xmacro_property_is_covered)
{
    std::set<std::string> covered;
    for (const auto &d : stylePropSpecs())
        for (auto s : d.sets)
            covered.insert(std::string(s));

    for (const auto &p : propTable())
    {
        ::Test::checkCount()++;
        if (!covered.count(p.name))
            failf(std::string("property '") + p.name + "' has no PropSpec (run `zenit_docgen --skeleton`)");
    }
}

TEST(StyleDocs, every_spec_has_valid_metadata_and_unique_keys)
{
    CHECK(countUnmigratedStyleSpecs() == 0);

    std::set<std::string> seen;
    for (const auto &d : stylePropSpecs())
    {
        ::Test::checkCount()++;
        if (!seen.insert(std::string(d.name)).second)
            failf("duplicate PropSpec key '" + std::string(d.name) + "'");

        ::Test::checkCount()++;
        if (d.name.empty() || d.group.empty() || d.syntax.empty() || d.example.empty() || d.description.empty())
            failf("incomplete metadata in PropSpec '" + std::string(d.name) + "'");

        ::Test::checkCount()++;
        if (!d.apply)
            failf("PropSpec '" + std::string(d.name) + "' has null apply function");
    }
}

TEST(StyleDocs, every_example_succeeds_and_sets_declared_fields)
{
    for (const auto &d : stylePropSpecs())
    {
        Style st;
        CollectingDiagnosticSink sink;
        if (!d.prelude.empty())
            applyDecl(st, d.prelude, sink);

        sink.clear();
        applyStyleDeclaration(st, d.name, d.example, SourceSpan{}, &sink, /*strict=*/true);

        ::Test::checkCount()++;
        if (!sink.diagnostics().empty())
            failf("'" + std::string(d.name) + ": " + std::string(d.example) +
                  "' produced diagnostic: " + sink.diagnostics().front().message);

        for (auto f : d.sets)
        {
            ::Test::checkCount()++;
            if (!isSet(st, f))
                failf("'" + std::string(d.name) + ": " + std::string(d.example) +
                      "' did not set '" + std::string(f) + "'");
        }
    }
}

TEST(StyleDocs, sets_reference_real_fields)
{
    std::set<std::string> fields = {"transitions", "animations"};
    for (const auto &p : propTable())
        fields.insert(p.name);

    for (const auto &d : stylePropSpecs())
    {
        for (auto f : d.sets)
        {
            ::Test::checkCount()++;
            if (!fields.count(std::string(f)))
                failf("'" + std::string(d.name) + "' lists unknown field '" + std::string(f) + "'");
        }
    }
}

TEST(StyleDocs, invalid_values_emit_invalid_value_diagnostic)
{
    const std::pair<const char *, const char *> cases[] = {
        {"position", "absolutee"},
        {"justify", "midle"},
        {"width", "12qq"},
        {"wrap", "ture"},
        {"z-index", "abc"},
        {"tint", "notacolor"},
        {"background", "#zzzzzz"},
        {"overflow", "bogus"},
        {"cursor", "bogus"},
        {"box-shadow", "2px 2px"},
    };

    for (auto [k, v] : cases)
    {
        Style st;
        CollectingDiagnosticSink sink;
        applyStyleDeclaration(st, k, v, SourceSpan{}, &sink, /*strict=*/false);

        ::Test::checkCount()++;
        if (sink.diagnostics().size() != 1 || sink.diagnostics()[0].code != DiagnosticCode::InvalidValue)
            failf("expected 1 InvalidValue for '" + std::string(k) + ": " + std::string(v) + "'");
    }
}

TEST(StyleDocs, suggestions_derived_from_specs)
{
    CHECK(getKnownStyleProperties().size() == stylePropSpecs().size());

    {
        CollectingDiagnosticSink sink;
        Theme t;
        loadStyleString("Button { curser: pointer; }", t, "t.zstyle", &sink, false);
        CHECK(sink.diagnostics().size() == 1);
        CHECK(sink.diagnostics()[0].code == DiagnosticCode::UnknownProperty);
        CHECK(sink.diagnostics()[0].hint.find("cursor") != std::string::npos);
    }
    {
        CollectingDiagnosticSink sink;
        Theme t;
        loadStyleString("Button { drr: rtl; }", t, "t.zstyle", &sink, false);
        CHECK(sink.diagnostics().size() == 1);
        CHECK(sink.diagnostics()[0].code == DiagnosticCode::UnknownProperty);
        CHECK(sink.diagnostics()[0].hint.find("dir") != std::string::npos);
    }
}

TEST(StyleDocs, shared_syntax_and_selector_examples_parse_cleanly)
{
    auto checkSnippets = [](const std::vector<StyleNameDoc> &docs)
    {
        for (const auto &d : docs)
        {
            if (d.example.empty())
                continue;
            CollectingDiagnosticSink sink;
            Theme t;
            loadStyleString(d.example, t, "doc.zstyle", &sink, /*strict=*/true);
            ::Test::checkCount()++;
            if (!sink.diagnostics().empty())
                failf("doc example for '" + std::string(d.name) + "' failed: " +
                      sink.diagnostics().front().message);
        }
    };

    checkSnippets(styleSelectorDocs());
    checkSnippets(styleConstructDocs());
    checkSnippets(stylePseudoClassDocs());
    checkSnippets(styleMediaFeatureDocs());
}