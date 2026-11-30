#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "ZMarkup.hpp"
#include "Theme.hpp"

using namespace ZenitUI;
using namespace ZenitUI::Test;


TEST(Selectors_compound, tag_and_class_on_same_node) {
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        Button.btn-primary { color: #ff0000; }
    )", env.ctx.theme);

    auto btn = UI::Button::create(nullptr);
    btn->cls("btn-primary");

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->addChild(btn);

    env.frame(root);

    CHECK((btn->getStyle().color == Color{0xff, 0x00, 0x00, 0xff}));
}

TEST(Selectors_compound, tag_matches_but_class_missing) {
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        Button.btn-primary { color: #ff0000; }
    )", env.ctx.theme);

    auto btn = UI::Button::create(nullptr);

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->addChild(btn);

    env.frame(root);

    CHECK(btn->getStyle().color == Colors::White);
}

TEST(Selectors_compound, class_matches_but_tag_missing) {
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        Button.btn-primary { color: #ff0000; }
    )", env.ctx.theme);

    auto panel = UI::Panel::create();
    panel->cls("btn-primary");

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->addChild(panel);

    env.frame(root);

    CHECK(panel->getStyle().color == Colors::White);
}

TEST(Selectors_compound, two_classes_on_same_node) {
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        .card.elevated { color: #00ff00; }
    )", env.ctx.theme);

    auto node = std::make_shared<Layout>(LayoutType::Stack);
    node->cls("card");
    node->cls("elevated");

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->addChild(node);

    env.frame(root);

    CHECK((node->getStyle().color == Color{0x00, 0xff, 0x00, 0xff}));
}

TEST(Selectors_compound, two_classes_only_one_present) {
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        .card.elevated { color: #00ff00; }
    )", env.ctx.theme);

    auto node = std::make_shared<Layout>(LayoutType::Stack);
    node->cls("card");

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->addChild(node);

    env.frame(root);

    CHECK(node->getStyle().color == Colors::White);
}

TEST(Selectors_compound, id_and_tag) {
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        Button#save { color: #0000ff; }
    )", env.ctx.theme);

    auto btn = UI::Button::create(nullptr);
    btn->id("save");

    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Percent(100), Percent(100));
    root->addChild(btn);

    env.frame(root);

    CHECK((btn->getStyle().color == Color{0x00, 0x00, 0xff, 0xff}));
}

TEST(Selectors_specificity, multiple_pseudo_classes_stack_specificity)
{
    SimpleSelector s1;
    s1.kind = SimpleSelector::Kind::Class;
    s1.name = "btn";
    s1.requireHover = true;

    SimpleSelector s2 = s1;
    s2.requireFocus = true;

    CHECK(computeSpecificity({s1}) < computeSpecificity({s2}));
}

TEST(Selectors_child, direct_child_matches_only_immediate_children)
{
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        .box > .item { color: #ff0000; }
    )", env.ctx.theme);

    auto root = std::make_shared<Layout>(LayoutType::Vertical);
    root->size(Percent(100), Percent(100));

    auto box = std::make_shared<Layout>(LayoutType::Vertical);
    box->cls("box");

    auto direct = std::make_shared<Layout>(LayoutType::Stack);
    direct->cls("item");

    auto wrapper = std::make_shared<Layout>(LayoutType::Stack);
    auto nested = std::make_shared<Layout>(LayoutType::Stack);
    nested->cls("item");
    wrapper->addChild(nested);

    box->addChild(direct);
    box->addChild(wrapper);
    root->addChild(box);

    env.frame(root);

    CHECK((direct->getStyle().color == Color{0xff, 0x00, 0x00, 0xff}));
    CHECK(nested->getStyle().color == Colors::White);
}

TEST(Selectors_child, no_spaces_and_mixed_descendant_backtracking)
{
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        .outer>.mid .leaf { color: #00ff00; }
    )", env.ctx.theme);

    auto root = std::make_shared<Layout>(LayoutType::Vertical);
    root->size(Percent(100), Percent(100));

    // .outer > .mid > .mid > .leaf: inner .mid is NOT a direct child of .outer,
    // so matching must backtrack to the outer .mid!
    auto outer = std::make_shared<Layout>(LayoutType::Vertical);
    outer->cls("outer");
    auto mid1 = std::make_shared<Layout>(LayoutType::Vertical);
    mid1->cls("mid");
    auto mid2 = std::make_shared<Layout>(LayoutType::Vertical);
    mid2->cls("mid");
    auto leaf = std::make_shared<Layout>(LayoutType::Stack);
    leaf->cls("leaf");

    mid2->addChild(leaf);
    mid1->addChild(mid2);
    outer->addChild(mid1);
    root->addChild(outer);

    env.frame(root);
    CHECK((leaf->getStyle().color == Color{0x00, 0xff, 0x00, 0xff}));
}

TEST(Selectors_sibling, adjacent_sibling_matches_only_next_sibling)
{
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        .a + .b { color: #0000ff; }
    )", env.ctx.theme);

    auto root = std::make_shared<Layout>(LayoutType::Vertical);
    root->size(Percent(100), Percent(100));

    auto a = std::make_shared<Layout>(LayoutType::Stack);
    a->cls("a");
    auto b1 = std::make_shared<Layout>(LayoutType::Stack);
    b1->cls("b");
    auto b2 = std::make_shared<Layout>(LayoutType::Stack);
    b2->cls("b");

    root->addChild(a);
    root->addChild(b1);
    root->addChild(b2);

    env.frame(root);

    CHECK((b1->getStyle().color == Color{0x00, 0x00, 0xff, 0xff}));
    CHECK(b2->getStyle().color == Colors::White);
}

TEST(Selectors_sibling, dynamic_class_and_checked_state_invalidate_next_sibling)
{
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        Checkbox:checked + Text { color: #00ff00; }
        .lead.active + .follow { background: #ff0000; }
    )", env.ctx.theme);

    auto root = std::make_shared<Layout>(LayoutType::Vertical);
    root->size(Percent(100), Percent(100));

    auto cb = UI::Checkbox::create(false);
    auto lbl = UI::Label("Agreed");
    auto lead = std::make_shared<Layout>(LayoutType::Stack);
    lead->cls("lead");
    auto follow = std::make_shared<Layout>(LayoutType::Stack);
    follow->cls("follow");

    root->addChild(cb);
    root->addChild(lbl);
    root->addChild(lead);
    root->addChild(follow);

    env.frame(root);
    CHECK(lbl->getStyle().color == Colors::White);
    CHECK(follow->getStyle().background == Colors::Blank);

    cb->setChecked(true);
    lead->addClass("active");
    env.frame(root);

    CHECK((lbl->getStyle().color == Color{0x00, 0xff, 0x00, 0xff}));
    CHECK((follow->getStyle().background == Color{0xff, 0x00, 0x00, 0xff}));
}

TEST(Selectors_sibling, general_sibling_matches_all_following_siblings)
{
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        .hdr ~ .row { color: #ffaa00; }
    )", env.ctx.theme);

    auto root = std::make_shared<Layout>(LayoutType::Vertical);
    root->size(Percent(100), Percent(100));

    auto before = std::make_shared<Layout>(LayoutType::Stack);
    before->cls("row");
    auto hdr = std::make_shared<Layout>(LayoutType::Stack);
    hdr->cls("hdr");
    auto r1 = std::make_shared<Layout>(LayoutType::Stack);
    r1->cls("row");
    auto mid = std::make_shared<Layout>(LayoutType::Stack);
    auto r2 = std::make_shared<Layout>(LayoutType::Stack);
    r2->cls("row");

    root->addChild(before);
    root->addChild(hdr);
    root->addChild(r1);
    root->addChild(mid);
    root->addChild(r2);

    env.frame(root);

    CHECK(before->getStyle().color == Colors::White);
    CHECK((r1->getStyle().color == Color{0xff, 0xaa, 0x00, 0xff}));
    CHECK((r2->getStyle().color == Color{0xff, 0xaa, 0x00, 0xff}));
}

TEST(Selectors_not, class_pseudo_and_selector_list)
{
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        Button:not(.ghost, .danger) { background: #112233; }
        Button:not(:disabled) { color: #00ff00; }
    )", env.ctx.theme);

    auto root = std::make_shared<Layout>(LayoutType::Vertical);
    root->size(Percent(100), Percent(100));

    auto normal = UI::Btn("Normal");
    auto ghost = UI::Btn("Ghost");
    ghost->cls("ghost");
    auto disabled = UI::Btn("Off");
    disabled->setEnabled(false);

    root->addChild(normal);
    root->addChild(ghost);
    root->addChild(disabled);

    env.frame(root);

    CHECK((normal->getStyle().background == Color{0x11, 0x22, 0x33, 0xff}));
    CHECK((normal->getStyle().color == Color{0x00, 0xff, 0x00, 0xff}));

    CHECK(!(ghost->getStyle().background == Color{0x11, 0x22, 0x33, 0xff}));
    CHECK((ghost->getStyle().color == Color{0x00, 0xff, 0x00, 0xff}));

    CHECK((disabled->getStyle().background == Color{0x11, 0x22, 0x33, 0xff}));
    CHECK(disabled->getStyle().color == Colors::White);
}

TEST(Selectors_not, universal_and_specificity_of_not)
{
    Env env;
    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        .box > * { color: #444444; }
        .box > :not(.muted) { color: #ff0000; }
    )", env.ctx.theme);

    auto root = std::make_shared<Layout>(LayoutType::Vertical);
    root->size(Percent(100), Percent(100));

    auto box = std::make_shared<Layout>(LayoutType::Vertical);
    box->cls("box");
    auto a = std::make_shared<Layout>(LayoutType::Stack);
    auto b = std::make_shared<Layout>(LayoutType::Stack);
    b->cls("muted");

    box->addChild(a);
    box->addChild(b);
    root->addChild(box);

    env.frame(root);

    // :not(.muted) has specificity (0,2,0) > .box > * (0,1,0)
    CHECK((a->getStyle().color == Color{0xff, 0x00, 0x00, 0xff}));
    CHECK((b->getStyle().color == Color{0x44, 0x44, 0x44, 0xff}));
}

TEST(Selectors_diagnostics, malformed_combinator_and_empty_not_report_diagnostic)
{
    Theme theme;
    CollectingDiagnosticSink sink;
    bool ok = ZMarkup::loadStyleString(R"(
        > Button { color: red; }
        Button:not() { color: blue; }
        Button:not(.a > .b) { color: green; }
    )", theme, "bad.zstyle", &sink, /*strict=*/true);

    CHECK(!ok);
    CHECK(sink.diagnostics().size() >= 3);
}