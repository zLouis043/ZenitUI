// @doc   Complete plug-and-play Task Manager built with ZenitUI::App (zero backend boilerplate, embedded default font, themes, ::part styling, prefabs with named slots, search, keyed lists, and optional live Inspector).
// @group grp_app grp_zmarkup

/**
 * \file main.cpp
 * \brief Example 18 — Plug-and-play Task Manager built with `ZenitUI::App`.
 *
 * \par What this example demonstrates
 * The finished application built step-by-step in \ref page_getting_started:
 * zero manual `IBackend` / `UIContext` / Emscripten loop wiring, embedded
 * default font, Dark/Light CSS variables, `::part` pseudo-element styling,
 * composable `SectionCard` prefabs with named `<Slot>` zones & fallbacks,
 * reactive state via `Bindable<T>` + `If` / keyed `Each`, `@media` queries,
 * and one-line runtime `Inspector` integration.
 */

#include "ZenitApp.hpp"

#include <algorithm>
#include <cctype>
#include <memory>
#include <string>
#include <vector>

using namespace ZenitUI;

static constexpr const char *kStyle = R"zs(
    :root {
        --bg: #0D1117;
        --surface: #161B26;
        --surface-2: #111520;
        --border: #263044;
        --border-hover: #3B4B6B;
        --text: #F1F5F9;
        --muted: #94A3B8;
        --accent: #3B82F6;
        --accent-hover: #60A5FA;
        --accent-soft: #1E3A5F;
        --danger-bg: #451A1A;
        --danger-border: #7F1D1D;
        --danger-text: #FCA5A5;

        font-size: 14px;
        color: var(--text);
    }

    .page.light {
        --bg: #F1F5F9;
        --surface: #FFFFFF;
        --surface-2: #F8FAFC;
        --border: #CBD5E1;
        --border-hover: #94A3B8;
        --text: #0F172A;
        --muted: #475569;
        --accent: #2563EB;
        --accent-hover: #1D4ED8;
        --accent-soft: #DBEAFE;
        --danger-bg: #FEE2E2;
        --danger-border: #FCA5A5;
        --danger-text: #B91C1C;
    }

    .page {
        width: 100%;
        height: 100%;
        background: var(--bg);
        padding: 28px 20px;
        overflow-x: hidden;
        overflow-y: auto;
        transition-time: 0.16;
    }

    .shell {
        width: 100%;
        max-width: 720px;
        margin: auto;
        gap: 16px;
    }

    .header {
        width: 100%;
        justify: space-between;
        align-items: center;
        wrap: true;
        gap: 12px;
    }

    .title {
        font-size: 26px;
        color: var(--text);
    }

    .muted {
        font-size: 13px;
        color: var(--muted);
    }

    .section-card {
        width: 100%;
        background: var(--surface);
        border-width: 1px;
        border-color: var(--border);
        radius: 12px;
        overflow: hidden;
    }

    .section-header {
        width: 100%;
        padding: 12px 18px;
        background: var(--surface-2);
        border-bottom: 1px;
        border-color: var(--border);
        align-items: center;
    }

    .section-title {
        font-size: 15px;
        color: var(--text);
    }

    .section-body {
        width: 100%;
        padding: 18px;
        gap: 14px;
    }

    .section-footer {
        width: 100%;
        padding: 11px 18px;
        background: var(--surface-2);
        border-top: 1px;
        border-color: var(--border);
        align-items: center;
    }

    .badge {
        padding: 4px 10px;
        radius: 999px;
        background: var(--accent-soft);
        border-width: 1px;
        border-color: var(--border);
        color: var(--accent);
        font-size: 12px;
    }

    TextInput.input {
        flex: 1;
        min-width: 180px;
        background: var(--surface-2);
        border-width: 1px;
        border-color: var(--border);
        radius: 8px;
        padding: 10px 12px;
        color: var(--text);
    }
    TextInput.input:focus { border-color: var(--accent); }
    TextInput.input::placeholder { color: var(--muted); }
    TextInput.input::cursor { background: var(--accent); }
    TextInput.input::selection { background: var(--accent-soft); }

    Checkbox::box {
        background: var(--surface);
        border-width: 1px;
        border-color: var(--border-hover);
        radius: 5px;
        transition-time: 0.12;
    }
    Checkbox:checked::box {
        background: var(--accent);
        border-color: var(--accent);
    }
    Checkbox::mark {
        color: #FFFFFF;
    }

    Button.btn-primary {
        padding: 10px 18px;
        radius: 8px;
        background: var(--accent);
        color: #FFFFFF;
        cursor: pointer;
        transition-time: 0.12;
        ease: ease-out-quad;
    }
    Button.btn-primary:hover { background: var(--accent-hover); }
    Button.btn-primary:pressed { scale: 0.98; }

    Button.btn-ghost {
        padding: 7px 13px;
        radius: 8px;
        background: var(--surface-2);
        border-width: 1px;
        border-color: var(--border);
        color: var(--muted);
        cursor: pointer;
        transition-time: 0.12;
    }
    Button.btn-ghost:hover {
        border-color: var(--border-hover);
        color: var(--text);
    }
    Button.btn-ghost.active {
        background: var(--accent-soft);
        border-color: var(--accent);
        color: var(--accent);
    }

    Button.btn-danger {
        padding: 7px 13px;
        radius: 8px;
        background: var(--danger-bg);
        border-width: 1px;
        border-color: var(--danger-border);
        color: var(--danger-text);
        cursor: pointer;
        transition-time: 0.12;
    }
    Button.btn-danger:hover {
        background: #DC2626;
        border-color: #DC2626;
        color: #FFFFFF;
    }

    .task-row {
        width: 100%;
        padding: 11px 14px;
        radius: 9px;
        background: var(--surface-2);
        border-width: 1px;
        border-color: var(--border);
        gap: 12px;
        align-items: center;
        transition-time: 0.12;
    }
    .task-row:hover { border-color: var(--border-hover); }
    .task-row.done { opacity: 0.62; }

    .task-title {
        flex: 1;
        min-width: 0px;
        color: var(--text);
    }
    .task-row.done .task-title { color: var(--muted); }

    Button.tag-btn {
        padding: 4px 10px;
        radius: 999px;
        font-size: 12px;
        background: var(--surface);
        border-width: 1px;
        border-color: var(--border);
        color: var(--muted);
        cursor: pointer;
    }
    Button.tag-btn.prio-med { border-color: #D97706; color: #F59E0B; }
    Button.tag-btn.prio-high { border-color: #DC2626; color: #F87171; }

    Button.del-btn {
        padding: 5px 10px;
        radius: 6px;
        background: var(--surface);
        border-width: 1px;
        border-color: var(--border);
        color: var(--muted);
        font-size: 12px;
        cursor: pointer;
    }
    Button.del-btn:hover {
        background: #DC2626;
        border-color: #DC2626;
        color: #FFFFFF;
    }

    .empty-box {
        width: 100%;
        padding: 28px 16px;
        radius: 10px;
        background: var(--surface-2);
        border-width: 1px;
        border-color: var(--border);
        align-items: center;
        gap: 6px;
    }

    @media (max-width: 560px) {
        .page { padding: 16px 12px; }
        .section-body { padding: 14px; }
        .title { font-size: 21px; }
    }
)zs";

static constexpr const char *kSectionCardPrefab = R"zm(
    VStack.section-card {
        HStack.section-header {
            Slot name="header" {
                Text.section-title "Section"
            }
        }
        VStack.section-body {
            Slot {
                Text.muted "No content provided."
            }
        }
        HStack.section-footer {
            Slot name="footer" {
                Text.muted wrap="true" "Tip: Click any priority tag to cycle Low / Med / High."
            }
        }
    }
)zm";

static constexpr const char *kTaskItemPrefab = R"zm(
    HStack.task-row {
        Checkbox@done checked="false"
        VStack flex="1" min-width="0px" gap="2px" {
            Text.task-title@title wrap="true" ""
            Text.muted@meta wrap="true" ""
        }
        Button.tag-btn@prio "Low"
        Button.del-btn@del "x"
    }
)zm";

static constexpr const char *kMarkup = R"zm(
    ScrollView.page@page {
        VStack.shell {
            HStack.header {
                VStack gap="3px" {
                    Text.title "ZenitTasks"
                    Text.muted@subtitle "Plug-and-play ZenitUI::App demo"
                }
                HStack gap="8px" align-items="center" wrap="true" {
                    Button.btn-ghost@themeBtn "Light Theme"
                    If@hasInspector {
                        Button.btn-ghost@inspBtn "Inspector"
                    }
                }
            }

            SectionCard {
                HStack slot="header" width="100%" justify="space-between" align-items="center" wrap="true" gap="8px" {
                    Text.section-title "Workspace"
                    Text.badge@backendBadge ""
                }

                HStack width="100%" gap="10px" wrap="true" align-items="center" {
                    TextInput.input@newTask placeholder="What needs to be done? (Press Enter)"
                    Button.btn-primary@addBtn "+ Add"
                }

                HStack width="100%" gap="10px" wrap="true" align-items="center" justify="space-between" {
                    HStack gap="8px" wrap="true" align-items="center" {
                        Button.btn-ghost.active@fAll "All"
                        Button.btn-ghost@fActive "Active"
                        Button.btn-ghost@fDone "Done"
                    }
                    TextInput.input@search placeholder="Filter tasks..."
                }

                HStack slot="footer" width="100%" gap="10px" wrap="true" align-items="center" justify="space-between" {
                    Text.badge@progressBadge "0 / 0 completed (0%)"
                    If@hasDone {
                        Button.btn-danger@clearDone "Clear Done"
                    }
                }
            }

            SectionCard {
                HStack slot="header" width="100%" justify="space-between" align-items="center" wrap="true" gap="8px" {
                    Text.section-title "Tasks"
                    Text.muted "Slot fallback active in footer"
                }

                VStack width="100%" gap="8px" {
                    Each@tasks prefab="TaskItem" {
                        VStack.empty-box {
                            Text "No matching tasks"
                            Text.muted wrap="true" "Add a task above or clear your active filter."
                        }
                    }
                }
            }
        }
    }
)zm";

namespace
{
    enum class Filter
    {
        All,
        Active,
        Done
    };

    struct Task
    {
        int id{0};
        std::string title;
        int priority{1}; // 0 = Low, 1 = Med, 2 = High
        bool done{false};

        bool operator==(const Task &) const = default;
    };

    struct AppState
    {
        std::vector<Task> all;
        int nextId{1};
        Filter filter{Filter::All};
        std::string query;
        bool lightTheme{false};

        Bindable<std::vector<Task>> visibleTasks;
        Bindable<bool> hasDone{false};
        Bindable<bool> hasInspector{false};
    };

    const char *priorityName(int p)
    {
        switch (p)
        {
        case 2:
            return "High";
        case 1:
            return "Med";
        default:
            return "Low";
        }
    }

    bool containsInsensitive(std::string_view haystack, std::string_view needle)
    {
        if (needle.empty())
            return true;
        auto toLower = [](unsigned char c) { return static_cast<char>(std::tolower(c)); };
        std::string h(haystack.size(), '\0');
        std::string n(needle.size(), '\0');
        std::transform(haystack.begin(), haystack.end(), h.begin(), toLower);
        std::transform(needle.begin(), needle.end(), n.begin(), toLower);
        return h.find(n) != std::string::npos;
    }
} // namespace

int main()
{
    App app({
        .title = "ZenitTasks — ZenitUI::App",
        .width = 860,
        .height = 680,
        .minWidth = 380,
        .minHeight = 420,
        .enableInspector = true,
        .inspectorOpen = false,
    });
    if (!app.isReady())
        return 1;

    app.loadStyle(kStyle);
    ZMarkup::registerPrefab(app.context(), "SectionCard", kSectionCardPrefab);
    ZMarkup::registerPrefab(app.context(), "TaskItem", kTaskItemPrefab);

    auto ui = app.buildMarkup(kMarkup);
    auto state = std::make_shared<AppState>();
    ui.root()->retainObject(state);
    state->hasInspector.set(app.inspector() != nullptr);

    ui.setTextRef("backendBadge", std::string(app.backendName()));
    ui.bindCondition("hasDone", state->hasDone, true);
    ui.bindCondition("hasInspector", state->hasInspector, true);

    ZMarkup::WeakUINode uiWeak = ui.weak();

    auto syncView = [state, uiWeak]()
    {
        std::vector<Task> visible;
        size_t doneCount = 0;

        for (const auto &t : state->all)
        {
            if (t.done)
                ++doneCount;

            const bool matchesFilter =
                state->filter == Filter::All ||
                (state->filter == Filter::Active && !t.done) ||
                (state->filter == Filter::Done && t.done);

            if (matchesFilter && containsInsensitive(t.title, state->query))
                visible.push_back(t);
        }

        state->hasDone.set(doneCount > 0);
        state->visibleTasks.set(std::move(visible));

        if (auto locked = uiWeak.lock())
        {
            const int pct = state->all.empty()
                                ? 0
                                : static_cast<int>((doneCount * 100) / state->all.size());
            locked->setTextRef("progressBadge",
                               std::to_string(doneCount) + " / " + std::to_string(state->all.size()) +
                                   " completed (" + std::to_string(pct) + "%)");
            locked->toggleClassRef("fAll", "active", state->filter == Filter::All);
            locked->toggleClassRef("fActive", "active", state->filter == Filter::Active);
            locked->toggleClassRef("fDone", "active", state->filter == Filter::Done);
        }
    };

    ui.bindEachKeyed(
        "tasks",
        state->visibleTasks,
        [](const Task &t) { return t.id; },
        [state, syncView](ZMarkup::UINode &row, const Task &t)
        {
            const int id = t.id;

            row.onToggleRef("done", [state, id, syncView](bool checked)
            {
                for (auto &item : state->all)
                    if (item.id == id)
                        item.done = checked;
                syncView();
            });

            row.onClickRef("prio", [state, id, syncView]()
            {
                for (auto &item : state->all)
                    if (item.id == id)
                        item.priority = (item.priority + 1) % 3;
                syncView();
            });

            row.onClickRef("del", [state, id, syncView]()
            {
                auto &v = state->all;
                v.erase(std::remove_if(v.begin(), v.end(),
                                       [id](const Task &x) { return x.id == id; }),
                        v.end());
                syncView();
            });
        },
        [](ZMarkup::UINode &row, const Task &t, size_t)
        {
            row.setTextRef("title", t.title);
            row.setTextRef("meta", t.done ? "Completed" : "Active");
            row.setButtonTextRef("prio", priorityName(t.priority));
            row.toggleClassRef("prio", "prio-med", t.priority == 1);
            row.toggleClassRef("prio", "prio-high", t.priority == 2);
            if (t.done)
                row.root()->addClass("done");
            else
                row.root()->removeClass("done");
            if (auto cb = row.ref<UI::Checkbox>("done"))
                cb->setChecked(t.done);
        },
        false);

    auto addTask = [state, uiWeak, syncView]()
    {
        auto locked = uiWeak.lock();
        if (!locked)
            return;
        auto input = locked->ref<UI::TextInput>("newTask");
        if (!input || input->getText().empty())
            return;

        state->all.push_back({state->nextId++, input->getText(), 1, false});
        input->clear();
        syncView();
    };

    if (auto input = ui.ref<UI::TextInput>("newTask"))
        input->onSubmit = [addTask](const std::string &) { addTask(); };

    if (auto search = ui.ref<UI::TextInput>("search"))
    {
        search->onTextChanged = [state, syncView](const std::string &q)
        {
            state->query = q;
            syncView();
        };
    }

    ui.onClickRef("addBtn", addTask);
    ui.onClickRef("fAll", [state, syncView]() { state->filter = Filter::All; syncView(); });
    ui.onClickRef("fActive", [state, syncView]() { state->filter = Filter::Active; syncView(); });
    ui.onClickRef("fDone", [state, syncView]() { state->filter = Filter::Done; syncView(); });
    ui.onClickRef("clearDone", [state, syncView]()
    {
        auto &v = state->all;
        v.erase(std::remove_if(v.begin(), v.end(), [](const Task &x) { return x.done; }), v.end());
        syncView();
    });

    ui.onClickRef("themeBtn", [state, uiWeak, &app]()
    {
        state->lightTheme = !state->lightTheme;
        app.setClearColor(state->lightTheme ? Color{241, 245, 249, 255} : Color{13, 17, 23, 255});
        if (auto locked = uiWeak.lock())
        {
            locked->toggleClassRef("page", "light", state->lightTheme);
            locked->setButtonTextRef("themeBtn", state->lightTheme ? "Dark Theme" : "Light Theme");
        }
    });

    ui.onClickRef("inspBtn", [&app]() { app.toggleInspector(); });

    state->all = {
        {state->nextId++, "Link ZenitUI::App with zero backend boilerplate", 2, true},
        {state->nextId++, "Inspect SectionCard named slots and fallback footer", 1, false},
        {state->nextId++, "Toggle Dark / Light theme to test CSS variables & ::part", 2, false},
        {state->nextId++, "Click Inspector to live-edit styles and check @media reflow", 0, false},
    };
    syncView();

    return app.run(ui);
}