#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "StyleParser.hpp"
#include "Diagnostics.hpp"
#include "ZMarkup.hpp"

using namespace ZenitUI;
using namespace ZenitUI::ZMarkup;
using namespace ZenitUI::Test;


TEST(Diagnostics, valid_style_no_diagnostics) {
    CollectingDiagnosticSink sink;
    Theme t;
    loadStyleString("Button { color: #fff; padding: 4px; }", t, "<string>", &sink, false);
    CHECK(sink.diagnostics().empty());
    CHECK(!sink.hasErrors());
}

TEST(Diagnostics, unknown_property_emits_warning) {
    CollectingDiagnosticSink sink;
    Theme t;
    loadStyleString("Button { colr: #fff; }", t, "test.zstyle", &sink, false);
    CHECK(sink.diagnostics().size() == 1);
    
    const auto& d = sink.diagnostics().front();
    CHECK(d.code == DiagnosticCode::UnknownProperty);
    CHECK(d.severity == DiagnosticSeverity::Warning);
    CHECK(d.hint.find("color") != std::string::npos);
    CHECK(!sink.hasErrors());
}

TEST(Diagnostics, unknown_property_strict_emits_error) {
    CollectingDiagnosticSink sink;
    Theme t;
    loadStyleString("Button { colr: #fff; }", t, "test.zstyle", &sink, true);
    CHECK(sink.diagnostics().size() == 1);
    CHECK(sink.diagnostics().front().severity == DiagnosticSeverity::Error);
    CHECK(sink.hasErrors());
}

TEST(Diagnostics, unknown_pseudo_class) {
    CollectingDiagnosticSink sink;
    Theme t;
    loadStyleString("Button:hovver { color: red; }", t, "test.zstyle", &sink, false);
    CHECK(sink.diagnostics().size() == 1);
    CHECK(sink.diagnostics().front().code == DiagnosticCode::UnknownPseudo);
}

TEST(Diagnostics, duplicate_keyframes) {
    CollectingDiagnosticSink sink;
    Theme t;
    loadStyleString(R"(
        @keyframes pulse { 0% { opacity: 0; } 100% { opacity: 1; } }
        @keyframes pulse { 0% { scale: 1; } 100% { scale: 2; } }
    )", t, "test.zstyle", &sink, false);
    
    CHECK(sink.diagnostics().size() == 1);
    CHECK(sink.diagnostics().front().code == DiagnosticCode::DuplicateRule);
}


TEST(Diagnostics, edit_distance_basics) {
    CHECK(editDistance("color", "color") == 0);
    CHECK(editDistance("colr", "color") == 1);
    CHECK(editDistance("colour", "color") == 1);
    CHECK(editDistance("red", "blue") == 4);
}

TEST(Diagnostics, unknown_pseudo_suggests_similar) {
    CollectingDiagnosticSink sink;
    Theme t;
    loadStyleString("Button:hovver { color: red; }", t, "test.zstyle", &sink, false);
    CHECK(sink.diagnostics().size() == 1);
    CHECK(sink.diagnostics()[0].code == DiagnosticCode::UnknownPseudo);
    CHECK(sink.diagnostics()[0].hint.find(":hover") != std::string::npos);
}

TEST(Diagnostics, unknown_part_emits_diagnostic_with_hint) {
    CollectingDiagnosticSink sink;
    Theme t;
    loadStyleString("Slider::knoob { background: red; }", t, "test.zstyle", &sink, false);
    CHECK(sink.diagnostics().size() == 1);
    CHECK(sink.diagnostics()[0].code == DiagnosticCode::UnknownPart);
    CHECK(sink.diagnostics()[0].hint.find("knob") != std::string::npos);
}

TEST(Diagnostics, unbalanced_brace_emits_error) {
    CollectingDiagnosticSink sink;
    Theme t;
    loadStyleString("Button { color: red;", t, "test.zstyle", &sink, false);
    CHECK(sink.hasErrors());
    CHECK(sink.diagnostics().back().code == DiagnosticCode::UnbalancedBrace);
}

TEST(Diagnostics, unterminated_string_emits_error) {
    CollectingDiagnosticSink sink;
    Theme t;
    loadStyleString("Button { font: \"Inter; }", t, "test.zstyle", &sink, false);
    CHECK(sink.hasErrors());
    CHECK(sink.diagnostics().front().code == DiagnosticCode::UnterminatedString);
}

TEST(Diagnostics, custom_registry_validates_custom_widget_parts) {
    ZMarkup::Registry localReg = ZMarkup::Registry::withBuiltins();
    localReg.tag("CustomKnob")
        .describe("Custom widget with parts.")
        .part("ring")
        .part("needle")
        .create([](const ZMarkup::Attrs &) {
            return std::make_shared<Layout>(LayoutType::Stack);
        });

    {
        CollectingDiagnosticSink sink;
        Theme t;
        loadStyleString("CustomKnob::ring { color: red; }", t, "custom.zstyle", &sink, false, &localReg);
        CHECK(sink.diagnostics().empty());
    }
    {
        CollectingDiagnosticSink sink;
        Theme t;
        loadStyleString("CustomKnob::needl { color: red; }", t, "custom.zstyle", &sink, false, &localReg);
        CHECK(sink.diagnostics().size() == 1);
        CHECK(sink.diagnostics()[0].code == DiagnosticCode::UnknownPart);
        CHECK(sink.diagnostics()[0].hint.find("needle") != std::string::npos);
    }
}

TEST(Diagnostics, lint_unresolved_and_unused_variables) {
    CollectingDiagnosticSink parseSink;
    StyleParser parser(R"(
        :root {
            --primary: #4a90e2;
            --unused-token: 12px;
        }
        Button {
            background: var(--primary);
            color: var(--primry);
        }
    )", "theme.zstyle", parseSink);
    StyleSheet sheet = parser.parse();
    CHECK(parseSink.diagnostics().empty());

    CollectingDiagnosticSink lintSink;
    lintStyleSheet(sheet, lintSink);

    bool foundUnresolved = false;
    bool foundUnused = false;
    for (const auto &d : lintSink.diagnostics())
    {
        if (d.code == DiagnosticCode::UnresolvedVariable)
        {
            foundUnresolved = true;
            CHECK(d.hint.find("--primary") != std::string::npos);
        }
        if (d.code == DiagnosticCode::UnusedVariable)
        {
            foundUnused = true;
            CHECK(d.message.find("--unused-token") != std::string::npos);
        }
    }
    CHECK(foundUnresolved);
    CHECK(foundUnused);
}

TEST(Diagnostics, lint_unknown_selector_tag_and_matches_nothing) {
    auto markup = ZMarkup::parse(R"(
        VStack#app {
            Button.primary "Save"
        }
    )", "app.zm");

    CollectingDiagnosticSink parseSink;
    StyleParser parser(R"(
        VStack#app > Button.primary { color: white; }
        Buton { color: red; }
        VStack > Text.ghost { color: gray; }
    )", "app.zstyle", parseSink);
    StyleSheet sheet = parser.parse();

    CollectingDiagnosticSink lintSink;
    StyleLintOptions opts;
    opts.markupRoot = &markup;
    lintStyleSheet(sheet, lintSink, opts);

    int unknownTagCount = 0;
    int matchesNothingCount = 0;
    for (const auto &d : lintSink.diagnostics())
    {
        if (d.code == DiagnosticCode::UnknownSelectorTag)
        {
            ++unknownTagCount;
            CHECK(d.hint.find("Button") != std::string::npos);
        }
        if (d.code == DiagnosticCode::SelectorMatchesNothing)
            ++matchesNothingCount;
    }
    CHECK(unknownTagCount == 1);
    CHECK(matchesNothingCount == 2); // Buton + VStack > Text.ghost
}