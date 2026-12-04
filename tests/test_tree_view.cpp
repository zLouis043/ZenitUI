#include "TestFramework.hpp"
#include "ZenitUI.hpp"

using namespace ZenitUI;

TEST(TreeView, hierarchy_expand_collapse_and_selection)
{
    UIContext ctx;
    ctx.viewport = {320.0f, 400.0f};

    auto tree = UI::TreeView::create(20.0f);
    tree->setSize(Px(320.0f), Px(400.0f));

    auto assets = tree->addItem("Assets", "assets", /*expanded=*/false);
    auto maps = assets->addItem("Maps", "assets/maps", /*expanded=*/false);
    auto tavern = maps->addItem("Tavern.png", "assets/maps/tavern");
    auto scripts = tree->addItem("Scripts", "scripts");

    std::string lastSelectedVal;
    std::string lastToggledVal;
    bool lastToggleState = false;
    tree->onSelectionChanged = [&](std::shared_ptr<UI::TreeItem> it)
    {
        lastSelectedVal = it ? it->getValue() : "";
    };
    tree->onItemToggled = [&](std::shared_ptr<UI::TreeItem> it, bool exp)
    {
        lastToggledVal = it ? it->getValue() : "";
        lastToggleState = exp;
    };

    ctx.mount(tree);
    ctx.runFrame(0.016f);

    // Initially only root items are visible
    CHECK(tree->visibleItems().size() == 2);
    CHECK(!assets->childrenHost()->isVisible());
    CHECK(assets->toggleButton()->text() == ">");
    CHECK(scripts->toggleButton()->text() == "");

    // Expand assets via toggle button click
    assets->toggleButton()->onClick();
    ctx.runFrame(0.016f);

    CHECK(assets->isExpanded());
    CHECK(lastToggledVal == "assets");
    CHECK(lastToggleState == true);
    CHECK(assets->toggleButton()->text() == "v");
    CHECK(tree->visibleItems().size() == 3); // Assets, Maps, Scripts

    // Expand all -> 4 visible items, deeper levels have larger left padding
    tree->expandAll();
    ctx.runFrame(0.016f);
    CHECK(tree->visibleItems().size() == 4);
    CHECK(tavern->depth() == 2);
    CHECK(tavern->labelNode()->getRect().x > maps->labelNode()->getRect().x);
    CHECK(maps->labelNode()->getRect().x > assets->labelNode()->getRect().x);

    // Search by value & selection
    CHECK(tree->findItemByValue("assets/maps/tavern").get() == tavern.get());
    tree->selectItem(tavern, /*notify=*/true);
    CHECK(tree->getSelectedItem().get() == tavern.get());
    CHECK(tavern->isSelected());
    CHECK(tavern->row()->getChecked());
    CHECK(lastSelectedVal == "assets/maps/tavern");

    // Collapse all -> back to 2 visible root items
    tree->collapseAll();
    ctx.runFrame(0.016f);
    CHECK(tree->visibleItems().size() == 2);
}

TEST(TreeView, keyboard_navigation_and_activation)
{
    UIContext ctx;
    ctx.viewport = {320.0f, 400.0f};

    auto tree = UI::TreeView::create();
    tree->setSize(Px(320.0f), Px(400.0f));

    auto folder = tree->addItem("Folder", "folder", false);
    auto childA = folder->addItem("ChildA", "a");
    auto childB = folder->addItem("ChildB", "b");
    auto other = tree->addItem("Other", "other");

    std::string activatedVal;
    tree->onItemActivated = [&](std::shared_ptr<UI::TreeItem> it)
    {
        activatedVal = it ? it->getValue() : "";
    };

    ctx.mount(tree);
    ctx.runFrame(0.016f);

    ctx.requestFocus(tree);

    // Down selects first item ("Folder")
    ctx.inputEvents.keys.push_back(Key::Down);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    CHECK(tree->getSelectedItem().get() == folder.get());

    // Right expands "Folder"
    ctx.inputEvents.keys.push_back(Key::Right);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    CHECK(folder->isExpanded());
    CHECK(tree->getSelectedItem().get() == folder.get());

    // Right again moves into first child ("ChildA")
    ctx.inputEvents.keys.push_back(Key::Right);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    CHECK(tree->getSelectedItem().get() == childA.get());

    // Down moves to "ChildB"
    ctx.inputEvents.keys.push_back(Key::Down);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    CHECK(tree->getSelectedItem().get() == childB.get());

    // Enter activates "ChildB"
    ctx.inputEvents.keys.push_back(Key::Enter);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    CHECK(activatedVal == "b");

    // Left from leaf jumps to parent ("Folder")
    ctx.inputEvents.keys.push_back(Key::Left);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    CHECK(tree->getSelectedItem().get() == folder.get());

    // Left on expanded branch collapses it
    ctx.inputEvents.keys.push_back(Key::Left);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    CHECK(!folder->isExpanded());

    // End jumps to "Other"
    ctx.inputEvents.keys.push_back(Key::End);
    ctx.runFrame(0.016f);
    ctx.inputEvents.keys.clear();
    CHECK(tree->getSelectedItem().get() == other.get());
}

TEST(TreeView, zmarkup_nested_items_and_initial_selection)
{
    UIContext ctx;
    ctx.viewport = {320.0f, 400.0f};

    CollectingDiagnosticSink sink;
    auto ui = ZMarkup::build(
        "TreeView@tree indent=\"24\" {\n"
        "  TreeItem@root label=\"Campaign\" value=\"root\" expanded=\"true\" {\n"
        "    TreeItem@npc value=\"npcs\" \"NPCs\"\n"
        "    TreeItem@loc label=\"Locations\" value=\"locs\" selected=\"true\"\n"
        "  }\n"
        "}",
        &sink);
    CHECK(sink.diagnostics().empty());

    auto tree = ui.ref<UI::TreeView>("tree");
    auto root = ui.ref<UI::TreeItem>("root");
    auto npc = ui.ref<UI::TreeItem>("npc");
    auto loc = ui.ref<UI::TreeItem>("loc");
    CHECK(tree != nullptr && root != nullptr && npc != nullptr && loc != nullptr);
    CHECK_NEAR(tree->getIndent(), 24.0f, 1e-4f);
    CHECK(npc->getLabel() == "NPCs");

    ctx.mount(ui.root());
    ctx.runFrame(0.016f);

    CHECK(tree->visibleItems().size() == 3);
    CHECK(tree->getSelectedItem().get() == loc.get());
    CHECK(loc->isSelected());
    CHECK(loc->depth() == 1);
}

TEST(TreeView, force_expandable_lazy_loading_and_each_combo)
{
    UIContext ctx;
    ctx.viewport = {320.0f, 400.0f};

    ZMarkup::Registry reg = ZMarkup::Registry::withBuiltins();
    reg.registerPrefab("LeafItem", "TreeItem@item");

    CollectingDiagnosticSink sink;
    auto ui = reg.build(
        "TreeView@tree {\n"
        "  TreeItem@lazy label=\"RemoteFolder\" value=\"remote\" expandable=\"true\" {\n"
        "    Each@kids prefab=\"LeafItem\"\n"
        "  }\n"
        "}",
        &sink);
    CHECK(sink.diagnostics().empty());

    auto tree = ui.ref<UI::TreeView>("tree");
    auto lazy = ui.ref<UI::TreeItem>("lazy");
    CHECK(tree != nullptr && lazy != nullptr);
    CHECK(lazy->isForceExpandable());

    ctx.mount(ui.root());
    ctx.runFrame(0.016f);

    // Shows '>' arrow despite having 0 UI children yet
    CHECK(lazy->toggleButton()->text() == ">");
    CHECK(tree->visibleItems().size() == 1);

    // Lazy-load via Each when toggled open
    bool loaded = false;
    tree->onItemToggled = [&](std::shared_ptr<UI::TreeItem> item, bool exp)
    {
        if (exp && item.get() == lazy.get() && !loaded)
        {
            loaded = true;
            std::vector<std::string> files = {"Alpha", "Beta"};
            ui.syncEachKeyed(
                "kids", files,
                [](const std::string &s) { return s; },
                [](ZMarkup::UINode &rowUi, const std::string &s)
                {
                    if (auto ti = rowUi.ref<UI::TreeItem>("item"))
                    {
                        ti->setLabel(s);
                        ti->setValue(s);
                    }
                },
                [](ZMarkup::UINode &, const std::string &) {});
        }
    };

    lazy->toggleButton()->onClick();
    ctx.runFrame(0.016f);

    CHECK(loaded);
    CHECK(lazy->isExpanded());
    CHECK(lazy->toggleButton()->text() == "v");
    CHECK(lazy->childrenHost()->isVisible());
    CHECK(tree->visibleItems().size() == 3);
    CHECK(tree->findItemByValue("Beta") != nullptr);
}

TEST(FlatTreeModel, projection_expand_collapse_and_keyboard_navigation)
{
    struct AssetNode
    {
        int id;
        std::string name;
        std::vector<AssetNode> children;
    };

    std::vector<AssetNode> roots = {
        {1, "Campaign", {
            {2, "NPCs", {
                {3, "Innkeeper", {}},
                {4, "Blacksmith", {}}
            }},
            {5, "Maps", {
                {6, "Tavern", {}}
            }}
        }},
        {7, "Notes", {}}
    };

    UI::FlatTreeModel<AssetNode, int> model(
        [](const AssetNode &n) { return n.id; },
        [](const AssetNode &n) -> const auto & { return n.children; });

    int changeCount = 0;
    int activatedId = -1;
    model.onChanged = [&]() { ++changeCount; };
    model.onItemActivated = [&](const auto &row) { activatedId = row.key; };

    model.setRoots(roots);
    CHECK(model.count() == 2); // Campaign, Notes
    CHECK(model.at(0).hasChildren);
    CHECK(!model.at(0).expanded);
    CHECK(!model.at(1).hasChildren);

    // Keyboard: Down -> selects Campaign (id=1)
    CHECK(model.handleKey(Key::Down));
    CHECK(model.isSelected(1));

    // Right -> expands Campaign -> Campaign, NPCs, Maps, Notes
    CHECK(model.handleKey(Key::Right));
    CHECK(model.count() == 4);
    CHECK(model.at(1).key == 2 && model.at(1).depth == 1 && model.at(1).parentRowIndex == 0);

    // Right again -> moves selection into first child (NPCs, id=2)
    CHECK(model.handleKey(Key::Right));
    CHECK(model.isSelected(2));

    // Right -> expands NPCs -> Innkeeper, Blacksmith appear at depth 2
    CHECK(model.handleKey(Key::Right));
    CHECK(model.count() == 6);
    CHECK(model.at(2).key == 3 && model.at(2).depth == 2 && model.at(2).parentRowIndex == 1);

    // Down -> selects Innkeeper (id=3), Enter activates it
    CHECK(model.handleKey(Key::Down));
    CHECK(model.isSelected(3));
    CHECK(model.handleKey(Key::Enter));
    CHECK(activatedId == 3);

    // Left on leaf -> jumps to parent (NPCs, id=2)
    CHECK(model.handleKey(Key::Left));
    CHECK(model.isSelected(2));

    // Left on expanded branch -> collapses NPCs
    CHECK(model.handleKey(Key::Left));
    CHECK(!model.isExpanded(2));
    CHECK(model.count() == 4);

    // expandAll / collapseAll
    model.expandAll();
    CHECK(model.count() == 7);
    model.collapseAll();
    CHECK(model.count() == 2);
    CHECK(changeCount > 0);
}

TEST(FlatTreeModel, supports_unique_ptr_tree_and_preserves_state_on_refresh)
{
    struct PtrNode
    {
        std::string id;
        std::vector<std::unique_ptr<PtrNode>> kids;
    };

    auto root = std::make_unique<PtrNode>(PtrNode{"root", {}});
    root->kids.push_back(std::make_unique<PtrNode>(PtrNode{"a", {}}));
    root->kids.push_back(std::make_unique<PtrNode>(PtrNode{"b", {}}));
    std::vector<std::unique_ptr<PtrNode>> roots;
    roots.push_back(std::move(root));

    UI::FlatTreeModel<PtrNode, std::string> model(
        [](const PtrNode &n) { return n.id; },
        [](const PtrNode &n) -> const auto & { return n.kids; });

    model.setRoots(roots);
    model.setExpanded("root", true);
    model.select("b");
    CHECK(model.count() == 3);
    CHECK(model.selectedRowIndex() == 2);

    // Mutate underlying tree and rebuild: expanded + selection survive
    roots[0]->kids.push_back(std::make_unique<PtrNode>(PtrNode{"c", {}}));
    model.rebuild();
    CHECK(model.count() == 4);
    CHECK(model.isExpanded("root"));
    CHECK(model.isSelected("b"));
}