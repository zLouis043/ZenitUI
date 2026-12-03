#include "TestFramework.hpp"
#include "ZenitUI.hpp"
#include "ZMarkupDocs.hpp"
#include "StyleSpecs.hpp"

#include <algorithm>
#include <stdexcept>
#include <string>

using namespace ZenitUI;

namespace
{
    void failf(const std::string &msg)
    {
        ::Test::checkCount()++;
        ::Test::fail(__FILE__, __LINE__, msg);
    }

    std::string markupFor(const ZMarkup::TagDoc &t)
    {
        std::string s = t.name;
        for (const auto &a : t.attrs)
            s += " " + a.name + "=\"" + a.example + "\"";
        if (!t.text.empty() && t.attrs.empty())
            s += " \"Sample\"";
        return s;
    }

    bool hasCode(const std::vector<ZStyleDiagnostic> &v, DiagnosticCode c)
    {
        return std::any_of(v.begin(), v.end(), [&](const auto &d) { return d.code == c; });
    }
} // namespace

TEST(ZMarkupDocs, every_builtin_tag_has_valid_metadata_and_builds)
{
    auto reg = ZMarkup::Registry::withBuiltins();
    CHECK(reg.tagDocs().size() == 27);

    for (const auto &t : reg.tagDocs())
    {
        ::Test::checkCount()++;
        if (t.name.empty() || t.description.empty())
            failf("TagDoc '" + t.name + "' is missing name or description");

        const std::string src = markupFor(t);
        auto diags = reg.validate(ZMarkup::parse(src));
        ::Test::checkCount()++;
        if (!diags.empty())
            failf("'" + src + "' produced diagnostic: " + diags.front().message);

        ::Test::checkCount()++;
        if (!reg.hasTag(t.name))
            failf("'" + t.name + "' documented but not registered");

        CollectingDiagnosticSink sink;
        auto ui = reg.build(src, &sink);
        ::Test::checkCount()++;
        if (!ui.root() || !sink.diagnostics().empty())
            failf("'" + src + "' failed to build cleanly");
    }
}

TEST(ZMarkupDocs, attrs_enforces_declared_names_and_types)
{
    auto reg = ZMarkup::Registry::withBuiltins();
    const auto *sliderDoc = reg.findTagDoc("Slider");
    CHECK(sliderDoc != nullptr);

    auto el = ZMarkup::parse("Slider value=\"0.25\"");
    auto attrs = ZMarkup::Attrs::fromElement(*sliderDoc, el);

    CHECK(attrs.has("value"));
    CHECK_NEAR(attrs.get<float>("value"), 0.25f, 1e-5f);

    bool threwUndeclared = false;
    try
    {
        (void)attrs.get<float>("val");
    }
    catch (const std::logic_error &)
    {
        threwUndeclared = true;
    }
    CHECK(threwUndeclared);

    bool threwWrongType = false;
    try
    {
        (void)attrs.get<int>("value");
    }
    catch (const std::logic_error &)
    {
        threwWrongType = true;
    }
    CHECK(threwWrongType);
}

TEST(ZMarkupDocs, placeholder_wrap_bool_parsing_is_uniform)
{
    auto reg = ZMarkup::Registry::withBuiltins();
    CollectingDiagnosticSink sink;
    auto ui = reg.build(
        "VStack {\n"
        "  TextInput@ti placeholder-wrap=\"yes\"\n"
        "  TextArea@ta placeholder-wrap=\"yes\"\n"
        "}",
        &sink);
    CHECK(sink.diagnostics().empty());
    CHECK(ui.ref<UI::TextInput>("ti") != nullptr);
    CHECK(ui.ref<UI::TextArea>("ta") != nullptr);

    const auto *tiDoc = reg.findTagDoc("TextInput");
    const auto *taDoc = reg.findTagDoc("TextArea");
    CHECK(tiDoc != nullptr && taDoc != nullptr);
    CHECK(ZMarkup::Attrs::fromElement(*tiDoc, ZMarkup::parse("TextInput placeholder-wrap=\"yes\""))
              .get<bool>("placeholder-wrap") == true);
    CHECK(ZMarkup::Attrs::fromElement(*taDoc, ZMarkup::parse("TextArea placeholder-wrap=\"yes\""))
              .get<bool>("placeholder-wrap") == true);
}

TEST(ZMarkupDocs, validate_reports_typos_and_invalid_values)
{
    auto reg = ZMarkup::Registry::withBuiltins();

    auto d1 = reg.validate(ZMarkup::parse("VStack { Buton \"x\" }"));
    CHECK(hasCode(d1, DiagnosticCode::UnknownTag));
    CHECK(d1.front().hint.find("Button") != std::string::npos);

    auto d2 = reg.validate(ZMarkup::parse("TextInput placeholdr=\"x\""));
    CHECK(hasCode(d2, DiagnosticCode::UnknownAttribute));
    CHECK(d2.front().hint.find("placeholder") != std::string::npos);

    auto d3 = reg.validate(ZMarkup::parse("Text widht=\"100%\" \"x\""));
    CHECK(hasCode(d3, DiagnosticCode::UnknownAttribute));
    CHECK(d3.front().hint.find("width") != std::string::npos);

    CHECK(hasCode(reg.validate(ZMarkup::parse("Text wrap=\"ture\" \"x\"")), DiagnosticCode::InvalidValue));
    CHECK(hasCode(reg.validate(ZMarkup::parse("TextArea rows=\"3.5\"")), DiagnosticCode::InvalidValue));
    CHECK(hasCode(reg.validate(ZMarkup::parse("Slider value=\"abc\"")), DiagnosticCode::InvalidValue));
    CHECK(hasCode(reg.validate(ZMarkup::parse("VStack justify=\"midle\" {}")), DiagnosticCode::InvalidValue));

    // ZStyle properties remain valid attributes on every tag.
    CHECK(reg.validate(ZMarkup::parse("Slider width=\"100%\" justify=\"end\" value=\"0.3\"")).empty());

    // Custom tags registered via legacy reg() are not falsely rejected.
    reg.reg("MyBadge", [](const ZMarkup::Element &) { return std::make_shared<Layout>(LayoutType::Stack); });
    CHECK(reg.validate(ZMarkup::parse("MyBadge anything=\"goes\"")).empty());
}

TEST(ZMarkupDocs, syntax_examples_parse_and_build)
{
    auto reg = ZMarkup::Registry::withBuiltins();
    for (const auto &s : ZMarkup::markupSyntaxDocs())
    {
        if (s.example.empty())
            continue;
        auto el = ZMarkup::parse(s.example);
        ::Test::checkCount()++;
        if (el.tag.empty())
            failf("syntax example for '" + std::string(s.name) + "' failed to parse");
    }
}

TEST(ZMarkupDocs, validate_reports_accurate_source_spans)
{
    auto reg = ZMarkup::Registry::withBuiltins();
    const char *src =
        "VStack {\n"
        "  Buton \"x\"\n"
        "  TextInput placeholdr=\"y\"\n"
        "  Slider value=\"abc\"\n"
        "}\n";

    auto diags = reg.validate(ZMarkup::parse(src, "ui.zm"));
    CHECK(diags.size() == 3);

    CHECK(diags[0].code == DiagnosticCode::UnknownTag);
    CHECK(diags[0].span.file == "ui.zm");
    CHECK(diags[0].span.line == 2);
    CHECK(diags[0].span.column == 3);
    CHECK(diags[0].span.length == 5);

    CHECK(diags[1].code == DiagnosticCode::UnknownAttribute);
    CHECK(diags[1].span.file == "ui.zm");
    CHECK(diags[1].span.line == 3);
    CHECK(diags[1].span.column == 13);
    CHECK(diags[1].span.length == 10);

    CHECK(diags[2].code == DiagnosticCode::InvalidValue);
    CHECK(diags[2].span.file == "ui.zm");
    CHECK(diags[2].span.line == 4);
    CHECK(diags[2].span.column == 10);
    CHECK(diags[2].span.length == 5);
}

TEST(ZMarkupDocs, block_comments_and_syntax_errors)
{
    auto reg = ZMarkup::Registry::withBuiltins();

    // Multi-line and inline block comments are skipped cleanly without breaking spans.
    const char *withComments =
        "/* header\n"
        "   comment */\n"
        "VStack /* inline */ {\n"
        "  Button \"Ok\"\n"
        "}\n";
    auto cleanDiags = reg.validate(ZMarkup::parse(withComments, "c.zm"));
    CHECK(cleanDiags.empty());

    // Missing closing brace
    auto dBrace = reg.validate(ZMarkup::parse("VStack {\n  Button \"Ok\"\n", "b.zm"));
    CHECK(hasCode(dBrace, DiagnosticCode::UnbalancedBrace));
    CHECK(dBrace.front().span.line == 1);

    // Extra closing brace
    auto dExtra = reg.validate(ZMarkup::parse("VStack {\n  Button \"Ok\"\n}\n}", "e.zm"));
    CHECK(hasCode(dExtra, DiagnosticCode::UnbalancedBrace));
    CHECK(dExtra.front().span.line == 4);

    // Unterminated string
    auto dStr = reg.validate(ZMarkup::parse("Button \"Hello", "s.zm"));
    CHECK(hasCode(dStr, DiagnosticCode::UnterminatedString));
    CHECK(dStr.front().span.line == 1);
    CHECK(dStr.front().span.column == 8);
}

TEST(ImageContainer, object_fit_and_source_rect_math)
{
    const Rect src{0.0f, 0.0f, 200.0f, 100.0f}; // 2:1
    const Rect dst{10.0f, 20.0f, 100.0f, 100.0f}; // 1:1

    // Fill: stretches full source to full destination
    {
        auto [s, d] = UI::ImageContainer::computeFitRects(src, dst, UI::ObjectFit::Fill);
        CHECK_NEAR(s.width, 200.0f, 1e-4f);
        CHECK_NEAR(d.x, 10.0f, 1e-4f);
        CHECK_NEAR(d.width, 100.0f, 1e-4f);
        CHECK_NEAR(d.height, 100.0f, 1e-4f);
    }

    // Contain: 100x50 centered vertically inside 100x100
    {
        auto [s, d] = UI::ImageContainer::computeFitRects(src, dst, UI::ObjectFit::Contain);
        CHECK_NEAR(s.width, 200.0f, 1e-4f);
        CHECK_NEAR(d.x, 10.0f, 1e-4f);
        CHECK_NEAR(d.y, 45.0f, 1e-4f);
        CHECK_NEAR(d.width, 100.0f, 1e-4f);
        CHECK_NEAR(d.height, 50.0f, 1e-4f);
    }

    // Cover: crops center 100x100 from 200x100 source
    {
        auto [s, d] = UI::ImageContainer::computeFitRects(src, dst, UI::ObjectFit::Cover);
        CHECK_NEAR(s.x, 50.0f, 1e-4f);
        CHECK_NEAR(s.y, 0.0f, 1e-4f);
        CHECK_NEAR(s.width, 100.0f, 1e-4f);
        CHECK_NEAR(s.height, 100.0f, 1e-4f);
        CHECK_NEAR(d.width, 100.0f, 1e-4f);
        CHECK_NEAR(d.height, 100.0f, 1e-4f);
    }

    // None (smaller source): centered unscaled
    {
        const Rect smallSrc{16.0f, 16.0f, 40.0f, 20.0f};
        auto [s, d] = UI::ImageContainer::computeFitRects(smallSrc, dst, UI::ObjectFit::None);
        CHECK_NEAR(s.x, 16.0f, 1e-4f);
        CHECK_NEAR(s.width, 40.0f, 1e-4f);
        CHECK_NEAR(d.x, 40.0f, 1e-4f);
        CHECK_NEAR(d.y, 60.0f, 1e-4f);
        CHECK_NEAR(d.width, 40.0f, 1e-4f);
        CHECK_NEAR(d.height, 20.0f, 1e-4f);
    }

    // ScaleDown: unscaled when smaller, Contain when larger
    {
        const Rect smallSrc{0.0f, 0.0f, 40.0f, 20.0f};
        auto [sSmall, dSmall] = UI::ImageContainer::computeFitRects(smallSrc, dst, UI::ObjectFit::ScaleDown);
        CHECK_NEAR(dSmall.width, 40.0f, 1e-4f);
        CHECK_NEAR(dSmall.height, 20.0f, 1e-4f);

        auto [sLarge, dLarge] = UI::ImageContainer::computeFitRects(src, dst, UI::ObjectFit::ScaleDown);
        CHECK_NEAR(dLarge.width, 100.0f, 1e-4f);
        CHECK_NEAR(dLarge.height, 50.0f, 1e-4f);
    }

    // ZMarkup fit attribute + sourceRect API
    auto ui = ZMarkup::build("ImageContainer@img fit=\"cover\"");
    auto img = ui.ref<UI::ImageContainer>("img");
    CHECK(img != nullptr);
    CHECK(img->getObjectFit() == UI::ObjectFit::Cover);
    img->setSourceRect({8.0f, 8.0f, 32.0f, 32.0f});
    CHECK(img->getSourceRect().has_value());
    CHECK_NEAR(img->getSourceRect()->width, 32.0f, 1e-4f);
    img->clearSourceRect();
    CHECK(!img->getSourceRect().has_value());
}