#pragma once

/**
 * \file Table.hpp
 * \brief Virtualized data table (`Table`) and declarative column descriptor (`TableColumn`).
 */

#include "Common.hpp"
#include "Layout.hpp"
#include "Layouts.hpp"
#include "Button.hpp"
#include "Text.hpp"
#include "VirtualView.hpp"

#include <functional>
#include <string>
#include <string_view>
#include <vector>

namespace ZenitUI::UI
{
    /** \addtogroup grp_widgets
     *  @{
     */

    /** \brief Active sort order of a `Table` column. */
    enum class SortDirection
    {
        None,
        Ascending,
        Descending
    };

    /** \brief Configuration of a single column inside a `Table`. */
    struct TableColumnSpec
    {
        std::string title;
        std::string id;
        float width{140.0f};
        float minWidth{48.0f};
        Align align{Align::Start};
        bool sortable{false};
        bool resizable{true};
    };

    /**
     * \class TableColumn
     * \brief Declarative ZMarkup child used inside `Table { TableColumn ... }` to define columns.
     */
    class TableColumn : public TLayout<TableColumn>
    {
    public:
        explicit TableColumn(TableColumnSpec spec = {})
            : TLayout<TableColumn>(LayoutType::Stack), spec_(std::move(spec))
        {
            setVisible(false);
            setInteractive(false);
            setStyleTag("TableColumn");
        }

        const TableColumnSpec &spec() const noexcept { return spec_; }
        TableColumnSpec &spec() noexcept { return spec_; }

    private:
        TableColumnSpec spec_;
    };

    /**
     * \class Table
     * \brief Virtualized data table with sticky header, resizable columns,
     *        clickable column sorting, row selection, and keyboard navigation.
     *
     * Style tag: `"Table"`. Child sub-nodes:
     *  - `TableHeader` (`.table-header`): clipped sticky header bar synced with horizontal scroll.
     *  - `TableHeaderCell` (`.table-header-cell`): per-column header cell containing sort button and resize handle.
     *  - `TableRow` (`.table-row`, `.alt`, `:checked` when selected): virtualized body row.
     *  - `TableCell` (`.table-cell`): cell wrapper sized to its column width.
     */
    class Table : public TLayout<Table>
    {
    public:
        using CellTextProvider = std::function<std::string(int row, int col)>;
        using CellFactory = std::function<std::shared_ptr<Layout>(int row, int col)>;

        explicit Table(float rowHeight = 32.0f, float headerHeight = 34.0f);

        // ---- Columns ----

        int addColumn(TableColumnSpec spec);
        int addColumn(std::string title,
                      float width = 140.0f,
                      bool sortable = false,
                      bool resizable = true,
                      Align align = Align::Start,
                      float minWidth = 48.0f,
                      std::string id = "");
        void setColumns(std::vector<TableColumnSpec> cols);
        void clearColumns();

        int columnCount() const noexcept { return static_cast<int>(columns_.size()); }
        const std::vector<TableColumnSpec> &columns() const noexcept { return columns_; }

        void setColumnWidth(int col, float width, bool notify = false);
        float getColumnWidth(int col) const;
        float totalColumnsWidth() const noexcept;

        // ---- Rows & data providers ----

        /** \brief Set row count when driving the table via `setCellTextProvider` / `setCellFactory`. */
        void setRowCount(int count);
        int getRowCount() const noexcept { return rowCount_; }

        /** \brief Convenience in-memory row storage (used when no custom provider/factory is set). */
        void setRows(std::vector<std::vector<std::string>> rows);
        void addRow(std::vector<std::string> row);
        void clearRows();

        void setCellTextProvider(CellTextProvider provider);
        void setCellFactory(CellFactory factory);

        /** \brief Force visible virtualized rows to be rebuilt on the next frame. */
        void refreshRows();

        void setRowHeight(float px);
        float getRowHeight() const noexcept { return rowHeight_; }

        void setHeaderHeight(float px);
        float getHeaderHeight() const noexcept { return headerHeight_; }

        // ---- Sorting ----

        void setSort(int col, SortDirection dir, bool notify = false);
        void clearSort(bool notify = false) { setSort(-1, SortDirection::None, notify); }
        int getSortColumn() const noexcept { return sortColumn_; }
        SortDirection getSortDirection() const noexcept { return sortDirection_; }

        // ---- Selection & scrolling ----

        void selectRow(int row, bool notify = false);
        void clearSelection(bool notify = false) { selectRow(-1, notify); }
        int getSelectedRow() const noexcept { return selectedRow_; }

        void scrollToRow(int row);

        // ---- Sub-node accessors ----

        std::shared_ptr<Layout> headerBar() const { return headerViewport_; }
        std::shared_ptr<Layout> headerRow() const { return headerRow_; }
        std::shared_ptr<Button> headerButton(int col);
        std::shared_ptr<Layout> resizeHandle(int col);
        std::shared_ptr<VirtualView> body() const { return body_; }

        // ---- Callbacks ----

        std::function<void(int row)> onSelectionChanged;
        std::function<void(int row)> onRowActivated;
        std::function<void(int col, SortDirection dir)> onSortChanged;
        std::function<void(int col, float width)> onColumnResized;

        /** \brief Parse `"start"`, `"center"`, or `"end"`. */
        static bool parseAlign(std::string_view s, Align &out) noexcept;

        Layout *contentTarget() override { return columnsStaging_ ? columnsStaging_.get() : this; }
        Vec2 measure(float parent_w, float parent_h) override;

    protected:
        void onBuild() override;
        void onUpdate(float dt) override;

    private:
        struct HeaderColNodes
        {
            std::shared_ptr<Layout> cell;
            std::shared_ptr<Button> button;
            std::shared_ptr<Layout> handle;
        };

        void ingestDeclarativeColumns();
        void rebuildHeader();
        void updateHeaderLabels();
        void updateHeaderGeometry();
        void syncHeaderScroll();
        void flushBodyIfDirty();
        void applySelectionVisuals();
        void handleHeaderClick(int col);
        void handleRowClick(int row);
        void setDraggingCursor(bool active);
        std::shared_ptr<Layout> buildRow(int row);
        std::string resolveCellText(int row, int col) const;

        std::shared_ptr<Layout> headerViewport_;
        std::shared_ptr<Layout> headerRow_;
        std::shared_ptr<VirtualView> body_;
        std::shared_ptr<Layout> columnsStaging_;

        std::vector<TableColumnSpec> columns_;
        std::vector<HeaderColNodes> headerNodes_;
        std::vector<std::vector<std::string>> inlineRows_;
        std::vector<std::pair<int, std::weak_ptr<Layout>>> materializedRows_;

        CellTextProvider textProvider_;
        CellFactory cellFactory_;

        float rowHeight_{32.0f};
        float headerHeight_{34.0f};
        int rowCount_{0};
        int selectedRow_{-1};
        int sortColumn_{-1};
        SortDirection sortDirection_{SortDirection::None};

        bool headerDirty_{true};
        bool bodyDirty_{false};
        float lastHeaderScrollX_{0.0f};

        int resizingCol_{-1};
        float resizeStartX_{0.0f};
        float resizeStartWidth_{0.0f};

        int lastClickedRow_{-1};
        double lastClickTime_{-10.0};
    };

    /** @} */
} // namespace ZenitUI::UI