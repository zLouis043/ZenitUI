#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "ZenitUIComponents.hpp"
#include "ZMarkup.hpp"

using namespace ZenitUI;
using namespace ZenitUI::Test;
using namespace ZenitUI::UI;


struct DropdownScene
{
    std::shared_ptr<Layout>   root;
    std::shared_ptr<Dropdown> dd;
};

static DropdownScene makeDropdown(Env& env,
                                    std::vector<std::string> options = {"A", "B", "C"},
                                    int initial = 0)
{
    DropdownScene s;

    env.ctx.theme.clear();
    ZMarkup::loadStyleString(R"(
        Dropdown { width: 200px; height: 40px; }
        .dropdown-trigger { min-height: 30px; }
    )", env.ctx.theme);

    s.dd = Dropdown::create(std::move(options), initial);

    s.root = std::make_shared<Layout>(LayoutType::Stack);
    s.root->size(Percent(100), Percent(100));
    s.root->addChild(s.dd);

    env.frame(s.root);
    env.frame(s.root);

    return s;
}


TEST(Dropdown_basic, initial_selection)
{
    Env env;
    auto s = makeDropdown(env, {"Alpha", "Beta", "Gamma"}, 1);
    CHECK(s.dd->getSelected() == 1);
}

TEST(Dropdown_basic, setSelected_updates_index)
{
    Env env;
    auto s = makeDropdown(env, {"Alpha", "Beta", "Gamma"}, 0);

    s.dd->setSelected(2);
    CHECK(s.dd->getSelected() == 2);
}

TEST(Dropdown_basic, setSelected_out_of_range_is_ignored)
{
    Env env;
    auto s = makeDropdown(env, {"A", "B"}, 0);

    s.dd->setSelected(-1);
    CHECK(s.dd->getSelected() == 0);

    s.dd->setSelected(10);
    CHECK(s.dd->getSelected() == 0);
}

TEST(Dropdown_basic, setSelected_fires_onChange)
{
    Env env;
    auto s = makeDropdown(env, {"A", "B", "C"}, 0);

    int calls = 0;
    int lastIdx = -1;
    std::string lastName;
    s.dd->onChange = [&](int idx, const std::string& name) {
        calls++;
        lastIdx = idx;
        lastName = name;
    };

    s.dd->setSelected(2);

    CHECK(calls == 1);
    CHECK(lastIdx == 2);
    CHECK(lastName == "C");
}

TEST(Dropdown_basic, setSelected_same_value_fires_onChange)
{
    Env env;
    auto s = makeDropdown(env, {"A", "B"}, 1);

    int calls = 0;
    s.dd->onChange = [&](int, const std::string&) { calls++; };

    s.dd->setSelected(1);
    CHECK(calls == 1);
}


TEST(Dropdown_open, initial_state_closed)
{
    Env env;
    auto s = makeDropdown(env);
    CHECK(!s.dd->getOpen());
}

TEST(Dropdown_open, setOpen_true)
{
    Env env;
    auto s = makeDropdown(env);

    s.dd->setOpen(true);
    CHECK(s.dd->getOpen());

    env.frame(s.root);
    env.frame(s.root);
}

TEST(Dropdown_open, toggle_via_setOpen)
{
    Env env;
    auto s = makeDropdown(env);

    s.dd->setOpen(true);
    CHECK(s.dd->getOpen());

    s.dd->setOpen(false);
    CHECK(!s.dd->getOpen());
}


TEST(Dropdown_click, clicking_trigger_opens)
{
    Env env;
    auto s = makeDropdown(env);

    auto trigger = s.dd->children[0];
    Rect r = trigger->getRect();

    env.click(s.root, { r.x + r.width * 0.5f, r.center().y });
    env.frame(s.root);

    CHECK(s.dd->getOpen());
}

TEST(Dropdown_click, clicking_trigger_again_closes)
{
    Env env;
    auto s = makeDropdown(env);

    auto trigger = s.dd->children[0];
    Rect r = trigger->getRect();

    env.click(s.root, { r.x + r.width * 0.5f, r.center().y });
    env.frame(s.root);
    CHECK(s.dd->getOpen());

    env.click(s.root, { r.x + r.width * 0.5f, r.center().y });
    env.frame(s.root);
    CHECK(!s.dd->getOpen());
}


TEST(Dropdown_click, outside_click_closes)
{
    Env env;
    auto s = makeDropdown(env);

    s.dd->setOpen(true);
    env.frame(s.root);
    env.frame(s.root);

    CHECK(s.dd->getOpen());

    env.click(s.root, {700.0f, 500.0f});
    env.frame(s.root);

    CHECK(!s.dd->getOpen());
}


TEST(Dropdown_disabled, disabling_closes)
{
    Env env;
    auto s = makeDropdown(env);

    s.dd->setOpen(true);
    env.frame(s.root);
    CHECK(s.dd->getOpen());

    s.dd->setEnabled(false);
    env.frame(s.root);

    CHECK(!s.dd->getOpen());
}


TEST(Dropdown_list, has_one_item_per_option)
{
    Env env;
    auto s = makeDropdown(env, {"A", "B", "C", "D"}, 0);

    CHECK(s.dd->children.size() >= 2);
    auto listContainer = s.dd->children[1];
    CHECK((int)listContainer->children.size() == 4);
}

TEST(Dropdown_list, list_container_is_portal)
{
    Env env;
    auto s = makeDropdown(env);

    CHECK(s.dd->children.size() >= 2);
    auto listContainer = s.dd->children[1];
    CHECK(listContainer->isPortal());
}


TEST(Dropdown_option, clicking_option_selects)
{
    Env env;
    auto s = makeDropdown(env, {"A", "B", "C"}, 0);

    int lastIdx = -1;
    s.dd->onChange = [&](int idx, const std::string&) { lastIdx = idx; };

    s.dd->setOpen(true);
    env.frame(s.root);
    env.frame(s.root);

    auto listContainer = s.dd->children[1];
    auto option2 = listContainer->children[1];
    Rect optRect = option2->getRect();

    env.click(s.root, { optRect.center().x, optRect.center().y });
    env.frame(s.root);
    env.frame(s.root);

    CHECK(lastIdx == 1);
    CHECK(s.dd->getSelected() == 1);
    CHECK(!s.dd->getOpen());
}

TEST(Dropdown_callbacks, onOpenChanged_fires_on_open_and_close)
{
    Env env;
    auto s = makeDropdown(env);

    std::vector<bool> states;
    s.dd->onOpenChanged = [&](bool v) { states.push_back(v); };

    s.dd->setOpen(true);
    s.dd->setOpen(false);
    s.dd->setOpen(false);

    CHECK(states.size() == 2);
    CHECK(states[0] == true);
    CHECK(states[1] == false);
}

TEST(Dropdown_callbacks, onOpenChanged_fires_on_disable_close)
{
    Env env;
    auto s = makeDropdown(env);

    int calls = 0;
    bool lastValue = true;
    s.dd->onOpenChanged = [&](bool v) { calls++; lastValue = v; };

    s.dd->setOpen(true);
    calls = 0;

    s.dd->setEnabled(false);

    CHECK(calls == 1);
    CHECK(lastValue == false);
}

TEST(Dropdown_keyboard, navigation_and_escape) {
    Env env;
    auto s = makeDropdown(env, {"A", "B", "C"}, 0);
    
    env.ctx.requestFocus(s.dd);
    env.frame(s.root);
    
    env.platform.pressKey(Key::Down);
    env.frame(s.root);
    CHECK(s.dd->getOpen());
    
    env.platform.pressKey(Key::Down);
    env.frame(s.root);
    CHECK(s.dd->getSelected() == 1);
    
    env.platform.pressKey(Key::Escape);
    env.frame(s.root);
    CHECK(!s.dd->getOpen());
    CHECK(s.dd->getSelected() == 1);
}

TEST(Dropdown_styling, items_use_checked_state) {
    Env env;
    auto s = makeDropdown(env, {"A", "B", "C"}, 1);
    s.dd->setOpen(true);
    env.frame(s.root);
    env.frame(s.root);
    
    auto listContainer = s.dd->children[1];
    CHECK(!listContainer->children[0]->isCheckedState());
    CHECK(listContainer->children[1]->isCheckedState());
    CHECK(!listContainer->children[2]->isCheckedState());
}

TEST(Dropdown_edge, empty_options_keyboard_navigation_no_crash)
{
    Env env;
    auto dd = UI::Dropdown::create(std::vector<std::string>{"A"}, 0);
    dd->setOptions({});
    auto root = std::make_shared<Layout>(LayoutType::Stack);
    root->size(Px(400), Px(300));
    root->addChild(dd);
    env.frame(root);

    env.ctx.requestFocus(dd);
    env.platform.pressKey(Key::Enter);
    env.frame(root);
    env.platform.pressKey(Key::Down);
    env.frame(root);
    env.platform.pressKey(Key::Up);
    env.frame(root);
    CHECK(dd->getSelected() == -1);
}

TEST(Dropdown_ellipsis, long_option_truncates_and_shows_tooltip_on_hover)
{
    Env env;
    const std::string longOpt = "Arcanus l'Eterno, Incarnazione del Caos Primordiale";
    auto s = makeDropdown(env, {"Breve", longOpt}, 1);

    env.frame(s.root);
    env.frame(s.root);

    bool triggerEllipsized = false;
    for (const auto &t : env.renderer.drawnTexts)
    {
        if (t.size() >= 3 && t.substr(t.size() - 3) == "...")
        {
            triggerEllipsized = true;
            break;
        }
    }
    CHECK(triggerEllipsized);

    auto trigger = s.dd->children[0];
    const Rect tr = trigger->getRect();
    env.platform.moveMouse({tr.x + tr.width * 0.5f, tr.y + tr.height * 0.5f});
    for (int i = 0; i < 40; ++i)
        env.frame(s.root);

    std::shared_ptr<UI::Tooltip> triggerTip;
    for (const auto &c : trigger->children)
    {
        if (auto lbl = std::dynamic_pointer_cast<UI::Text>(c))
        {
            for (const auto &gc : lbl->children)
                if (auto tip = std::dynamic_pointer_cast<UI::Tooltip>(gc))
                    triggerTip = tip;
        }
    }
    CHECK(triggerTip != nullptr);
    if (triggerTip)
        CHECK(triggerTip->getStyle().opacity > 0.5f);

    s.dd->setOpen(true);
    env.frame(s.root);
    env.frame(s.root);

    auto listContainer = s.dd->children[1];
    auto longItem = listContainer->children[1];
    const Rect ir = longItem->getRect();
    CHECK(ir.width <= tr.width + 1.0f);

    env.platform.moveMouse({ir.x + ir.width * 0.5f, ir.y + ir.height * 0.5f});
    for (int i = 0; i < 40; ++i)
        env.frame(s.root);

    std::shared_ptr<UI::Tooltip> itemTip;
    for (const auto &gc : longItem->children)
        if (auto tip = std::dynamic_pointer_cast<UI::Tooltip>(gc))
            itemTip = tip;

    CHECK(itemTip != nullptr);
    if (itemTip)
        CHECK(itemTip->getStyle().opacity > 0.5f);

    s.dd->setOpen(false);
    for (int i = 0; i < 20; ++i)
        env.frame(s.root);
    if (itemTip)
        CHECK(itemTip->getStyle().opacity < 0.05f);
}