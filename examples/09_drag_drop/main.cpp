/**
 * \file main.cpp
 * \brief Example 09 — Drag & Drop Kanban Board (`draggable`, `droppable`, `canAcceptDrop`, custom ghost).
 *
 * \par What this example demonstrates
 * Full end-to-end Drag & Drop between multiple drop zones using ZenitUI's
 * built-in drag state machine: threshold promotion, typed `DragPayload`,
 * drop-target validation (`canAcceptDrop`), hover feedback (`onDragEnter` /
 * `onDragLeave`), unclipped custom drag ghosts (`onGhostFactory`), and
 * `Escape` cancellation.
 *
 * \par How it works
 * 1. Three columns (`Backlog`, `In Progress`, `Done`) are marked
 *    `droppable="true"` in ZMarkup and wire `canAcceptDrop`, `onDragEnter`,
 *    `onDragLeave`, and `onDrop` via `Layout::drag()`.
 * 2. Each `KanbanCard` prefab is marked `draggable="true"` with `cursor: grab`.
 *    Moving the pointer past `ctx.dragThreshold` starts the drag, switches the
 *    OS cursor to `CursorShape::Grabbing`, populates `DragPayload` (`typeTag`
 *    + `std::any` card ID), and spawns a styled floating ghost through
 *    `onGhostFactory`.
 * 3. Cards flagged as `blocked` carry `typeTag = "blocked-task"`. The `Done`
 *    column's `canAcceptDrop` rejects `"blocked-task"` payloads, so dragging a
 *    blocked card over `Done` neither highlights the column nor allows a drop.
 * 4. Dropping onto an accepted column moves the task in the model and calls
 *    `syncColumns()` using `UINode::syncEach()` on all three columns.
 *
 * \par Expected behavior
 * Drag any regular task card across `Backlog`, `In Progress`, and `Done` to
 * move it between columns. Try dragging the orange `[BLOCKED]` card over
 * `Done`: the column refuses it (`canAcceptDrop == false`), whereas `In
 * Progress` accepts it. Press `Escape` mid-drag to cancel cleanly and trigger
 * `onDragCancel`. Click `Reset Board` to restore the initial state.
 *
 * \par ZenitUI features used
 * - `draggable="true"` / `droppable="true"` attributes and `Layout::drag()` lazy handlers
 * - `DragPayload` (`typeTag` + `std::any data`)
 * - `onDragStart`, `onDragEnd`, `onDragCancel`, `onGhostFactory`
 * - `canAcceptDrop`, `onDragEnter`, `onDragLeave`, `onDrop`
 * - `Each@ref` + `UINode::syncEach()` and `WeakUINode`
 */

#include "ExampleHost.hpp"

#include <any>
#include <memory>
#include <string>
#include <vector>

using namespace ZenitUI;

static constexpr const char *kStyle = R"zs(
    :root {
        font: inter;
        font-size: 14px;
        letter-spacing: 0px;
        color: #E5E7EB;
    }

    .page {
        width: 100%;
        height: 100%;
        background: #0D1017;
        padding: 22px;
        overflow-x: hidden;
        overflow-y: auto;
    }

    .shell {
        width: 100%;
        max-width: 1040px;
        margin: auto;
        gap: 16px;
    }

    .title {
        font: inter-bold;
        font-size: 24px;
        color: #F8FAFC;
    }

    .muted {
        font-size: 13px;
        color: #94A3B8;
    }

    .status-bar {
        width: 100%;
        padding: 10px 14px;
        radius: 8px;
        background: #141926;
        border-left: 3px;
        border-color: #38BDF8;
        color: #CBD5E1;
        font-size: 13px;
    }

    Button.btn-ghost {
        padding: 8px 14px;
        radius: 8px;
        background: #1F2638;
        border-width: 1px;
        border-color: #334155;
        color: #E2E8F0;
        cursor: pointer;
        transition-time: 0.12;
    }
    Button.btn-ghost:hover {
        background: #2A344D;
        border-color: #38BDF8;
    }

    .board {
        width: 100%;
        gap: 14px;
        wrap: true;
        align-items: start;
    }

    .column {
        flex: 1;
        min-width: 260px;
        min-height: 360px;
        background: #141824;
        border-width: 2px;
        border-color: #252D40;
        radius: 12px;
        padding: 14px;
        gap: 10px;
        transition-time: 0.12;
    }

    .column.drop-over {
        border-color: #38BDF8;
        background: #162235;
    }

    .col-title {
        font: inter-semibold;
        font-size: 15px;
        color: #F1F5F9;
    }

    .count-pill {
        padding: 2px 9px;
        radius: 999px;
        background: #1E293B;
        color: #7DD3FC;
        font-size: 12px;
    }

    .card {
        width: 100%;
        padding: 12px 14px;
        radius: 9px;
        background: #1B2132;
        border-width: 1px;
        border-color: #2E3750;
        gap: 6px;
        cursor: grab;
        transition-time: 0.12;
    }
    .card:hover {
        border-color: #38BDF8;
        background: #20283D;
    }
    .card.dragging {
        opacity: 0.35;
    }
    .card.blocked {
        border-left: 3px;
        border-color: #F59E0B;
        background: #211C14;
    }

    .card-title {
        font: inter-semibold;
        font-size: 14px;
        color: #F8FAFC;
    }

    .tag {
        padding: 2px 8px;
        radius: 999px;
        font-size: 11px;
        background: #1E3A5F;
        color: #7DD3FC;
    }
    .tag.blocked-tag {
        background: #451A03;
        color: #FBBF24;
    }

    .empty-drop {
        width: 100%;
        padding: 24px 12px;
        radius: 8px;
        background: #10141E;
        border-width: 1px;
        border-color: #232A3C;
        align-items: center;
    }

    .drag-ghost {
        width: 240px;
        padding: 12px 14px;
        radius: 10px;
        background: #1E3A8A;
        border-width: 2px;
        border-color: #60A5FA;
        opacity: 0.92;
        gap: 4px;
    }
)zs";

static constexpr const char *kCardPrefab = R"zm(
    VStack.card draggable="true" {
        HStack width="100%" justify="space-between" align-items="center" gap="8px" {
            Text.tag@tag "Task"
            Text.muted@key ""
        }
        Text.card-title@title wrap="true" ""
        Text.muted@desc wrap="true" ""
    }
)zm";

static constexpr const char *kGhostPrefab = R"zm(
    VStack.drag-ghost {
        Text.card-title@title wrap="true" ""
        Text.muted@hint "Drop on a highlighted column (Esc to cancel)"
    }
)zm";

static constexpr const char *kMarkup = R"zm(
    ScrollView.page {
        VStack.shell {
            HStack width="100%" justify="space-between" align-items="center" wrap="true" gap="12px" {
                VStack gap="4px" {
                    Text.title wrap="true" "Drag & Drop Kanban Board"
                    Text.muted wrap="true" "Drag cards across columns. Blocked cards are rejected by Done via canAcceptDrop(); press Escape to cancel."
                }
                Button.btn-ghost@resetBtn "Reset Board"
            }

            Text.status-bar@status wrap="true" "Ready — grab any card and drag it to another column."

            HStack.board {
                VStack.column@col0 droppable="true" {
                    HStack width="100%" justify="space-between" align-items="center" {
                        Text.col-title "Backlog"
                        Text.count-pill@cnt0 "0"
                    }
                    Each@list0 prefab="KanbanCard" {
                        VStack.empty-drop { Text.muted "Drop tasks here" }
                    }
                }

                VStack.column@col1 droppable="true" {
                    HStack width="100%" justify="space-between" align-items="center" {
                        Text.col-title "In Progress"
                        Text.count-pill@cnt1 "0"
                    }
                    Each@list1 prefab="KanbanCard" {
                        VStack.empty-drop { Text.muted "Drop tasks here" }
                    }
                }

                VStack.column@col2 droppable="true" {
                    HStack width="100%" justify="space-between" align-items="center" {
                        Text.col-title "Done (Rejects Blocked)"
                        Text.count-pill@cnt2 "0"
                    }
                    Each@list2 prefab="KanbanCard" {
                        VStack.empty-drop { Text.muted "Drop ready tasks here" }
                    }
                }
            }
        }
    }
)zm";

namespace
{
    struct CardItem
    {
        int id{0};
        int column{0}; // 0=Backlog, 1=In Progress, 2=Done
        bool blocked{false};
        std::string title;
        std::string desc;
    };

    struct BoardState
    {
        std::vector<CardItem> cards;
    };

    const char *columnName(int col)
    {
        switch (col)
        {
        case 0:
            return "Backlog";
        case 1:
            return "In Progress";
        default:
            return "Done";
        }
    }

    std::vector<CardItem> initialCards()
    {
        return {
            {101, 0, false, "Implement SheenBidi RTL", "Wire inherited dir: property and layout mirroring."},
            {102, 0, true,  "BLOCKED: Vulkan Swapchain", "Cannot move to Done while blocked (canAcceptDrop test)."},
            {103, 1, false, "Split Backend Modules", "Separate Platform, Renderer, AssetProvider, and Backend."},
            {104, 1, false, "VirtualList Recycling", "Recycle fixed-height rows in FIFO order at 60 FPS."},
            {105, 2, false, "Release 1.0.0 Checklist", "Verify CI across GCC, Clang, Apple Clang, MinGW, MSVC."},
        };
    }
} // namespace

int main()
{
    WindowConfig cfg;
    cfg.title = "ZenitUI 09 — Drag & Drop Kanban";
    cfg.width = 1040;
    cfg.height = 660;
    cfg.minWidth = 460;
    cfg.minHeight = 460;

    return ZenitExample::runApp(cfg, [](UIContext &ctx, IBackend &) -> std::shared_ptr<Layout> {
        ZenitExample::loadDefaultFonts(ctx);
        ZMarkup::loadStyleString(kStyle, ctx.theme);
        ZMarkup::registerPrefab(ctx, "KanbanCard", kCardPrefab);
        ZMarkup::registerPrefab(ctx, "DragGhost", kGhostPrefab);

        auto ui = ZMarkup::build(kMarkup, ctx);
        auto state = std::make_shared<BoardState>();
        state->cards = initialCards();
        ui.root()->retainObject(state);

        ZMarkup::WeakUINode uiWeak = ui.weak();

        auto setStatus = [uiWeak](const std::string &msg) {
            if (auto locked = uiWeak.lock())
                locked->setTextRef("status", msg);
        };

        auto syncBoard = [&ctx, state, uiWeak, setStatus]() {
            auto locked = uiWeak.lock();
            if (!locked)
                return;

            const char *listRefs[3] = {"list0", "list1", "list2"};
            const char *cntRefs[3] = {"cnt0", "cnt1", "cnt2"};

            for (int col = 0; col < 3; ++col)
            {
                std::vector<CardItem> colCards;
                for (const auto &c : state->cards)
                    if (c.column == col)
                        colCards.push_back(c);

                locked->setTextRef(cntRefs[col], std::to_string(colCards.size()));
                locked->syncEach(listRefs[col], colCards, [&ctx, setStatus](ZMarkup::UINode &cardUi, const CardItem &item) {
                    cardUi.setTextRef("key", "ZUI-" + std::to_string(item.id));
                    cardUi.setTextRef("title", item.title);
                    cardUi.setTextRef("desc", item.desc);
                    cardUi.setTextRef("tag", item.blocked ? "BLOCKED" : "Task");
                    cardUi.toggleClassRef("tag", "blocked-tag", item.blocked);

                    auto cardRoot = cardUi.root();
                    if (item.blocked)
                        cardRoot->addClass("blocked");

                    std::weak_ptr<Layout> cardW = cardRoot;
                    auto &dh = cardRoot->drag();
                    dh.onDragStart = [cardW, item, setStatus](DragPayload &payload) {
                        payload.typeTag = item.blocked ? "blocked-task" : "task";
                        payload.data = item.id;
                        if (auto n = cardW.lock())
                            n->addClass("dragging");
                        setStatus("Dragging ZUI-" + std::to_string(item.id) + " (" + payload.typeTag + ")...");
                    };
                    dh.onGhostFactory = [&ctx, title = item.title](const DragPayload &) -> std::shared_ptr<Layout> {
                        auto g = ctx.markupRegistry().instantiate("DragGhost");
                        g.setTextRef("title", title);
                        return g.root();
                    };
                    dh.onDragEnd = [cardW]() {
                        if (auto n = cardW.lock())
                            n->removeClass("dragging");
                    };
                    dh.onDragCancel = [cardW, item, setStatus]() {
                        if (auto n = cardW.lock())
                            n->removeClass("dragging");
                        setStatus("Drag cancelled for ZUI-" + std::to_string(item.id) + ".");
                    };
                });
            }
        };

        const char *colRefs[3] = {"col0", "col1", "col2"};
        for (int col = 0; col < 3; ++col)
        {
            auto colNode = ui.ref(colRefs[col]);
            if (!colNode)
                continue;
            std::weak_ptr<Layout> colW = colNode;
            auto &dh = colNode->drag();

            dh.canAcceptDrop = [col](const DragPayload &payload) -> bool {
                if (col == 2 && payload.typeTag == "blocked-task")
                    return false;
                return payload.typeTag == "task" || payload.typeTag == "blocked-task";
            };
            dh.onDragEnter = [colW]() {
                if (auto n = colW.lock())
                    n->addClass("drop-over");
            };
            dh.onDragLeave = [colW]() {
                if (auto n = colW.lock())
                    n->removeClass("drop-over");
            };
            dh.onDrop = [col, state, syncBoard, setStatus](const DragPayload &payload) {
                const auto *idPtr = std::any_cast<int>(&payload.data);
                if (!idPtr)
                    return;
                for (auto &c : state->cards)
                {
                    if (c.id == *idPtr)
                    {
                        c.column = col;
                        setStatus("Moved ZUI-" + std::to_string(c.id) + " to " + columnName(col) + ".");
                        break;
                    }
                }
                syncBoard();
            };
        }

        ui.onClickRef("resetBtn", [state, syncBoard, setStatus]() {
            state->cards = initialCards();
            syncBoard();
            setStatus("Board restored to initial state.");
        });

        syncBoard();
        return ui.root();
    });
}