#include "components/Table.hpp"

#include <algorithm>
#include <cmath>

namespace ZenitUI::UI
{
    namespace
    {
        Justify alignToJustify(Align a) noexcept
        {
            switch (a)
            {
            case Align::Center:
                return Justify::Center;
            case Align::End:
                return Justify::End;
            default:
                return Justify::Start;
            }
        }
    } // namespace

    Table::Table(float rowHeight, float headerHeight)
        : TLayout<Table>(LayoutType::Vertical),
          rowHeight_(std::max(12.0f, rowHeight)),
          headerHeight_(std::max(16.0f, headerHeight))
    {
        setInteractive(true);
        setFocusable(true);
        setBlocksRaycast(true);
        setStyleTag("Table");
        auto &defs = getInlineDefaults();
        defs.background = Color{18, 20, 26, 255};
        defs.borderWidth = Spacing(Px(1.0f));
        defs.borderColor = Color{45, 50, 64, 255};
        defs.radius = Px(6.0f);
    }

    void Table::onBuild()
    {
        headerViewport_ = std::make_shared<Layout>(LayoutType::Stack);
        headerViewport_->setInteractive(false);
        headerViewport_->setBlocksRaycast(true);
        headerViewport_->setStyleTag("TableHeader");
        headerViewport_->addClass("table-header");
        {
            auto &defs = headerViewport_->getInlineDefaults();
            defs.width = Percent(100.0f);
            defs.height = Px(headerHeight_);
            defs.shrink = 0.0f;
            defs.overflowX = Overflow::Hidden;
            defs.overflowY = Overflow::Hidden;
            defs.background = Color{24, 28, 38, 255};
            defs.borderWidth = Spacing(Px(0.0f), Px(0.0f), Px(1.0f), Px(0.0f));
            defs.borderColor = Color{45, 50, 64, 255};
        }

        headerRow_ = std::make_shared<Layout>(LayoutType::Horizontal);
        headerRow_->setInteractive(false);
        headerRow_->addClass("table-header-row");
        {
            auto &ib = headerRow_->getInlineBase();
            ib.position = Position::Absolute;
            ib.top = Px(0.0f);
            ib.left = Px(0.0f);
            ib.height = Percent(100.0f);
            ib.width = Px(0.0f);
        }
        headerViewport_->addChild(headerRow_);

        std::weak_ptr<Table> weakSelf = self();
        body_ = VirtualView::create(
            [weakSelf](int row) -> std::shared_ptr<Layout>
            {
                auto self = weakSelf.lock();
                return self ? self->buildRow(row) : nullptr;
            },
            0);
        body_->addClass("table-body");
        body_->setUniformHeight(rowHeight_);
        {
            auto &defs = body_->getInlineDefaults();
            defs.width = Percent(100.0f);
            defs.grow = 1.0f;
            defs.shrink = 1.0f;
            defs.minHeight = Px(0.0f);
            defs.overflowX = Overflow::Auto;
            defs.overflowY = Overflow::Auto;
        }

        columnsStaging_ = std::make_shared<Layout>(LayoutType::Stack);
        columnsStaging_->setVisible(false);
        columnsStaging_->setInteractive(false);

        addChild(headerViewport_);
        addChild(body_);
        addChild(columnsStaging_);
    }

    bool Table::parseAlign(std::string_view s, Align &out) noexcept
    {
        if (s == "start" || s == "left")
        {
            out = Align::Start;
            return true;
        }
        if (s == "center")
        {
            out = Align::Center;
            return true;
        }
        if (s == "end" || s == "right")
        {
            out = Align::End;
            return true;
        }
        return false;
    }

    int Table::addColumn(TableColumnSpec spec)
    {
        spec.minWidth = std::max(16.0f, spec.minWidth);
        spec.width = std::max(spec.minWidth, spec.width);
        columns_.push_back(std::move(spec));
        headerDirty_ = true;
        bodyDirty_ = true;
        markLayoutDirtyUpward();
        return static_cast<int>(columns_.size()) - 1;
    }

    int Table::addColumn(std::string title,
                         float width,
                         bool sortable,
                         bool resizable,
                         Align align,
                         float minWidth,
                         std::string id)
    {
        TableColumnSpec spec;
        spec.title = std::move(title);
        spec.id = std::move(id);
        spec.width = width;
        spec.minWidth = minWidth;
        spec.align = align;
        spec.sortable = sortable;
        spec.resizable = resizable;
        return addColumn(std::move(spec));
    }

    void Table::setColumns(std::vector<TableColumnSpec> cols)
    {
        columns_.clear();
        columns_.reserve(cols.size());
        for (auto &c : cols)
        {
            c.minWidth = std::max(16.0f, c.minWidth);
            c.width = std::max(c.minWidth, c.width);
            columns_.push_back(std::move(c));
        }
        if (sortColumn_ >= static_cast<int>(columns_.size()))
        {
            sortColumn_ = -1;
            sortDirection_ = SortDirection::None;
        }
        headerDirty_ = true;
        bodyDirty_ = true;
        markLayoutDirtyUpward();
    }

    void Table::clearColumns()
    {
        columns_.clear();
        sortColumn_ = -1;
        sortDirection_ = SortDirection::None;
        headerDirty_ = true;
        bodyDirty_ = true;
        markLayoutDirtyUpward();
    }

    void Table::setColumnWidth(int col, float width, bool notify)
    {
        ingestDeclarativeColumns();
        if (col < 0 || col >= static_cast<int>(columns_.size()))
            return;
        auto &c = columns_[static_cast<size_t>(col)];
        const float clamped = std::max(c.minWidth, width);
        if (std::abs(clamped - c.width) < 1e-3f)
            return;

        c.width = clamped;
        if (!headerDirty_)
            updateHeaderGeometry();
        bodyDirty_ = true;
        markLayoutDirtyUpward();
        invalidateLayerCache();

        if (notify && onColumnResized)
            onColumnResized(col, clamped);
    }

    float Table::getColumnWidth(int col) const
    {
        if (col < 0 || col >= static_cast<int>(columns_.size()))
            return 0.0f;
        return columns_[static_cast<size_t>(col)].width;
    }

    float Table::totalColumnsWidth() const noexcept
    {
        float sum = 0.0f;
        for (const auto &c : columns_)
            sum += c.width;
        return sum;
    }

    void Table::setRowCount(int count)
    {
        count = std::max(0, count);
        rowCount_ = count;
        if (selectedRow_ >= rowCount_)
            selectedRow_ = -1;
        bodyDirty_ = true;
        markLayoutDirtyUpward();
    }

    void Table::setRows(std::vector<std::vector<std::string>> rows)
    {
        inlineRows_ = std::move(rows);
        setRowCount(static_cast<int>(inlineRows_.size()));
    }

    void Table::addRow(std::vector<std::string> row)
    {
        inlineRows_.push_back(std::move(row));
        setRowCount(static_cast<int>(inlineRows_.size()));
    }

    void Table::clearRows()
    {
        inlineRows_.clear();
        setRowCount(0);
    }

    void Table::setCellTextProvider(CellTextProvider provider)
    {
        textProvider_ = std::move(provider);
        refreshRows();
    }

    void Table::setCellFactory(CellFactory factory)
    {
        cellFactory_ = std::move(factory);
        refreshRows();
    }

    void Table::refreshRows()
    {
        bodyDirty_ = true;
        markLayoutDirtyUpward();
    }

    void Table::setRowHeight(float px)
    {
        px = std::max(12.0f, px);
        if (std::abs(px - rowHeight_) < 1e-4f)
            return;
        rowHeight_ = px;
        if (body_)
            body_->setUniformHeight(rowHeight_);
        bodyDirty_ = true;
        markLayoutDirtyUpward();
    }

    void Table::setHeaderHeight(float px)
    {
        px = std::max(16.0f, px);
        if (std::abs(px - headerHeight_) < 1e-4f)
            return;
        headerHeight_ = px;
        if (headerViewport_)
            headerViewport_->getInlineDefaults().height = Px(headerHeight_);
        markLayoutDirtyUpward();
    }

    void Table::setSort(int col, SortDirection dir, bool notify)
    {
        ingestDeclarativeColumns();
        if (dir == SortDirection::None || col < 0 || col >= static_cast<int>(columns_.size()))
        {
            col = -1;
            dir = SortDirection::None;
        }
        if (sortColumn_ == col && sortDirection_ == dir)
            return;

        sortColumn_ = col;
        sortDirection_ = dir;
        if (!headerDirty_)
            updateHeaderLabels();
        invalidateLayerCache();

        if (notify && onSortChanged)
            onSortChanged(sortColumn_, sortDirection_);
    }

    void Table::selectRow(int row, bool notify)
    {
        if (row < 0 || row >= rowCount_)
            row = -1;
        if (selectedRow_ == row)
            return;

        selectedRow_ = row;
        applySelectionVisuals();
        invalidateLayerCache();

        if (notify && onSelectionChanged)
            onSelectionChanged(selectedRow_);
    }

    void Table::scrollToRow(int row)
    {
        if (!body_ || rowCount_ <= 0)
            return;
        const int clamped = std::clamp(row, 0, rowCount_ - 1);
        body_->scrollToItem(clamped);
    }

    std::shared_ptr<Button> Table::headerButton(int col)
    {
        ingestDeclarativeColumns();
        if (headerDirty_)
            rebuildHeader();
        if (col < 0 || col >= static_cast<int>(headerNodes_.size()))
            return nullptr;
        return headerNodes_[static_cast<size_t>(col)].button;
    }

    std::shared_ptr<Layout> Table::resizeHandle(int col)
    {
        ingestDeclarativeColumns();
        if (headerDirty_)
            rebuildHeader();
        if (col < 0 || col >= static_cast<int>(headerNodes_.size()))
            return nullptr;
        return headerNodes_[static_cast<size_t>(col)].handle;
    }

    void Table::ingestDeclarativeColumns()
    {
        if (!columnsStaging_ || columnsStaging_->children.empty())
            return;

        auto staged = columnsStaging_->children;
        columnsStaging_->removeAllChildren();
        bool addedAny = false;
        for (const auto &c : staged)
        {
            if (auto colNode = std::dynamic_pointer_cast<TableColumn>(c))
            {
                auto spec = colNode->spec();
                spec.minWidth = std::max(16.0f, spec.minWidth);
                spec.width = std::max(spec.minWidth, spec.width);
                columns_.push_back(std::move(spec));
                addedAny = true;
            }
        }
        if (addedAny)
        {
            headerDirty_ = true;
            bodyDirty_ = true;
        }
    }

    void Table::rebuildHeader()
    {
        headerDirty_ = false;
        if (!headerRow_)
            return;

        headerRow_->removeAllChildren();
        headerNodes_.clear();
        headerNodes_.reserve(columns_.size());

        std::weak_ptr<Table> weakSelf = self();

        for (size_t i = 0; i < columns_.size(); ++i)
        {
            const auto &col = columns_[i];
            const int colIdx = static_cast<int>(i);

            auto cell = std::make_shared<Layout>(LayoutType::Horizontal);
            cell->setInteractive(false);
            cell->setStyleTag("TableHeaderCell");
            cell->addClass("table-header-cell");
            {
                auto &defs = cell->getInlineDefaults();
                defs.height = Percent(100.0f);
                defs.shrink = 0.0f;
                defs.alignItems = Align::Center;
                defs.borderWidth = Spacing(Px(0.0f), Px(1.0f), Px(0.0f), Px(0.0f));
                defs.borderColor = Color{40, 45, 58, 255};
            }
            cell->getInlineBase().width = Px(col.width);

            auto btn = Button::create([weakSelf, colIdx]()
                                      {
                                          if (auto self = weakSelf.lock())
                                              self->handleHeaderClick(colIdx); });
            btn->addClass("table-header-btn");
            btn->setFocusable(false);
            btn->setInteractive(col.sortable);
            {
                auto &bdefs = btn->getInlineDefaults();
                bdefs.grow = 1.0f;
                bdefs.shrink = 1.0f;
                bdefs.minWidth = Px(0.0f);
                bdefs.height = Percent(100.0f);
                bdefs.padding = Spacing(Px(0.0f), Px(8.0f));
                bdefs.justify = alignToJustify(col.align);
                bdefs.alignItems = Align::Center;
                bdefs.background = Colors::Blank;
                bdefs.borderWidth = Spacing(Px(0.0f));
                bdefs.overflowX = Overflow::Hidden;
                bdefs.overflowY = Overflow::Hidden;
                bdefs.cursor = col.sortable ? CursorShape::Pointer : CursorShape::Default;
            }
            btn->setText(col.title);
            cell->addChild(btn);

            std::shared_ptr<Layout> handle;
            if (col.resizable)
            {
                handle = std::make_shared<Layout>(LayoutType::Stack);
                handle->setInteractive(true);
                handle->setBlocksRaycast(true);
                handle->setFocusable(false);
                handle->addClass("table-resize-handle");
                {
                    auto &hdefs = handle->getInlineDefaults();
                    hdefs.width = Px(6.0f);
                    hdefs.height = Percent(100.0f);
                    hdefs.shrink = 0.0f;
                    hdefs.cursor = CursorShape::ResizeEW;
                    hdefs.background = Colors::Blank;
                }
                cell->addChild(handle);
            }

            headerRow_->addChild(cell);
            headerNodes_.push_back({std::move(cell), std::move(btn), std::move(handle)});
        }

        updateHeaderLabels();
        updateHeaderGeometry();
    }

    void Table::updateHeaderLabels()
    {
        for (size_t i = 0; i < columns_.size() && i < headerNodes_.size(); ++i)
        {
            std::string lbl = columns_[i].title;
            if (static_cast<int>(i) == sortColumn_)
            {
                if (sortDirection_ == SortDirection::Ascending)
                    lbl += " ^";
                else if (sortDirection_ == SortDirection::Descending)
                    lbl += " v";
            }
            if (headerNodes_[i].button)
                headerNodes_[i].button->setText(lbl);
        }
    }

    void Table::updateHeaderGeometry()
    {
        for (size_t i = 0; i < columns_.size() && i < headerNodes_.size(); ++i)
        {
            if (headerNodes_[i].cell)
                headerNodes_[i].cell->getInlineBase().width = Px(columns_[i].width);
        }
        if (headerRow_)
            headerRow_->getInlineBase().width = Px(totalColumnsWidth());
    }

    void Table::syncHeaderScroll()
    {
        if (!headerRow_ || !body_)
            return;
        const float sx = body_->getScrollX();
        if (std::abs(sx - lastHeaderScrollX_) > 0.01f)
        {
            lastHeaderScrollX_ = sx;
            headerRow_->getInlineBase().left = Px(-sx);
            headerRow_->snapStyleImmediate();
            markLayoutDirtyUpward();
        }
    }

    void Table::flushBodyIfDirty()
    {
        if (!bodyDirty_ || !body_)
            return;
        bodyDirty_ = false;

        materializedRows_.clear();
        body_->removeAllChildren();
        if (body_->getItemCount() == rowCount_)
            body_->setItemCount(0);
        body_->setItemCount(rowCount_);
    }

    void Table::applySelectionVisuals()
    {
        for (auto it = materializedRows_.begin(); it != materializedRows_.end();)
        {
            auto rowNode = it->second.lock();
            if (!rowNode || rowNode->getParent().get() != body_.get())
            {
                it = materializedRows_.erase(it);
                continue;
            }
            const bool sel = (it->first == selectedRow_);
            rowNode->setChecked(sel);
            const Color bg = sel
                                 ? Color{46, 82, 146, 255}
                                 : ((it->first % 2 == 1) ? Color{22, 25, 34, 255} : Colors::Blank);
            rowNode->getInlineDefaults().background = bg;
            ++it;
        }
    }

    void Table::handleHeaderClick(int col)
    {
        if (col < 0 || col >= static_cast<int>(columns_.size()))
            return;
        if (!columns_[static_cast<size_t>(col)].sortable)
            return;

        if (sortColumn_ != col)
            setSort(col, SortDirection::Ascending, /*notify=*/true);
        else if (sortDirection_ == SortDirection::Ascending)
            setSort(col, SortDirection::Descending, /*notify=*/true);
        else
            setSort(-1, SortDirection::None, /*notify=*/true);
    }

    void Table::handleRowClick(int row)
    {
        if (row < 0 || row >= rowCount_)
            return;

        if (auto *ctx = context())
            ctx->requestFocus(self());

        selectRow(row, /*notify=*/true);

        if (auto *ctx = context())
        {
            const double now = ctx->platform ? ctx->platform->time() : ctx->time;
            const bool isDoubleClick = (lastClickedRow_ == row) && (now - lastClickTime_ < 0.4);
            lastClickedRow_ = row;
            lastClickTime_ = now;
            if (isDoubleClick && onRowActivated)
                onRowActivated(row);
        }
    }

    void Table::setDraggingCursor(bool active)
    {
        auto &defs = getInlineDefaults();
        if (active)
        {
            defs.cursor = CursorShape::ResizeEW;
            style_.currentStyle.cursor = CursorShape::ResizeEW;
        }
        else
        {
            defs.cursor.reset();
            style_.currentStyle.cursor = ComputedStyle{}.cursor;
        }
        style_.invalidateCache();
        internal_.pendingTransition = 1;
    }

    std::string Table::resolveCellText(int row, int col) const
    {
        if (textProvider_)
            return textProvider_(row, col);
        if (row >= 0 && row < static_cast<int>(inlineRows_.size()))
        {
            const auto &r = inlineRows_[static_cast<size_t>(row)];
            if (col >= 0 && col < static_cast<int>(r.size()))
                return r[static_cast<size_t>(col)];
        }
        return {};
    }

    std::shared_ptr<Layout> Table::buildRow(int row)
    {
        auto rowNode = std::make_shared<Layout>(LayoutType::Horizontal);
        rowNode->setInteractive(true);
        rowNode->setBlocksRaycast(true);
        rowNode->setStyleTag("TableRow");
        rowNode->addClass("table-row");
        if (row % 2 == 1)
            rowNode->addClass("alt");

        const bool isSelected = (row == selectedRow_);
        rowNode->setChecked(isSelected);
        {
            auto &rdefs = rowNode->getInlineDefaults();
            rdefs.height = Px(rowHeight_);
            rdefs.alignItems = Align::Center;
            rdefs.borderWidth = Spacing(Px(0.0f), Px(0.0f), Px(1.0f), Px(0.0f));
            rdefs.borderColor = Color{30, 34, 46, 255};
            rdefs.background = isSelected
                                   ? Color{46, 82, 146, 255}
                                   : ((row % 2 == 1) ? Color{22, 25, 34, 255} : Colors::Blank);
            rdefs.cursor = CursorShape::Pointer;
        }

        for (size_t c = 0; c < columns_.size(); ++c)
        {
            const auto &col = columns_[c];
            auto cell = std::make_shared<Layout>(LayoutType::Horizontal);
            cell->setInteractive(false);
            cell->setStyleTag("TableCell");
            cell->addClass("table-cell");
            {
                auto &cdefs = cell->getInlineDefaults();
                cdefs.width = Px(col.width);
                cdefs.height = Percent(100.0f);
                cdefs.shrink = 0.0f;
                cdefs.padding = Spacing(Px(0.0f), Px(8.0f));
                cdefs.justify = alignToJustify(col.align);
                cdefs.alignItems = Align::Center;
                cdefs.overflowX = Overflow::Hidden;
                cdefs.overflowY = Overflow::Hidden;
            }

            std::shared_ptr<Layout> content;
            if (cellFactory_)
                content = cellFactory_(row, static_cast<int>(c));

            if (!content)
            {
                auto txt = Text::create(resolveCellText(row, static_cast<int>(c)));
                txt->setInteractive(false);
                txt->getInlineDefaults().textAlign = col.align;
                txt->getInlineDefaults().whiteSpace = WhiteSpace::Nowrap;
                txt->getInlineDefaults().textOverflow = TextOverflow::Ellipsis;
                content = std::move(txt);
            }

            cell->addChild(std::move(content));
            rowNode->addChild(std::move(cell));
        }

        std::weak_ptr<Table> weakSelf = self();
        rowNode->onClick = [weakSelf, row]()
        {
            if (auto self = weakSelf.lock())
                self->handleRowClick(row);
        };

        materializedRows_.push_back({row, rowNode});
        return rowNode;
    }

    Vec2 Table::measure(float parent_w, float parent_h)
    {
        ingestDeclarativeColumns();
        if (headerDirty_)
            rebuildHeader();
        flushBodyIfDirty();
        syncHeaderScroll();
        return Layout::measure(parent_w, parent_h);
    }

    void Table::onUpdate(float /*dt*/)
    {
        ingestDeclarativeColumns();
        if (headerDirty_)
            rebuildHeader();
        flushBodyIfDirty();
        syncHeaderScroll();

        auto *ctx = context();
        if (!ctx)
            return;

        // 1. Column resize drag handling
        const auto &leftBtn = ctx->pointer[MouseButton::Left];
        if (resizingCol_ >= 0)
        {
            if (!leftBtn.down || resizingCol_ >= static_cast<int>(columns_.size()))
            {
                resizingCol_ = -1;
                if (ctx->pointerCapture.lock().get() == this)
                    ctx->pointerCapture.reset();
                setDraggingCursor(false);
            }
            else
            {
                const float delta = ctx->pointer.pos.x - resizeStartX_;
                setColumnWidth(resizingCol_, resizeStartWidth_ + delta, /*notify=*/true);
            }
        }
        else if (leftBtn.pressed && ctx->hoverTarget)
        {
            for (size_t i = 0; i < headerNodes_.size(); ++i)
            {
                if (headerNodes_[i].handle && ctx->hoverTarget == headerNodes_[i].handle.get())
                {
                    resizingCol_ = static_cast<int>(i);
                    resizeStartX_ = ctx->pointer.pos.x;
                    resizeStartWidth_ = columns_[i].width;
                    ctx->pointerCapture = self();
                    setDraggingCursor(true);
                    break;
                }
            }
        }

        // 2. Keyboard navigation when Table holds focus
        if (rowCount_ <= 0 || ctx->inputEvents.keys.empty() || !ctx->hasFocus(this))
            return;

        auto ensureRowVisible = [&](int target)
        {
            if (!body_)
                return;
            const int first = body_->getFirstVisibleItem();
            const int last = body_->getLastVisibleItem();
            if (first < 0 || last < 0 || target < first || target > last)
                body_->scrollToItem(target);
        };

        for (int k : ctx->inputEvents.keys)
        {
            if (k == Key::Down)
            {
                const int next = (selectedRow_ < 0) ? 0 : std::min(rowCount_ - 1, selectedRow_ + 1);
                selectRow(next, /*notify=*/true);
                ensureRowVisible(next);
            }
            else if (k == Key::Up)
            {
                const int prev = (selectedRow_ < 0) ? (rowCount_ - 1) : std::max(0, selectedRow_ - 1);
                selectRow(prev, /*notify=*/true);
                ensureRowVisible(prev);
            }
            else if (k == Key::Home)
            {
                selectRow(0, /*notify=*/true);
                ensureRowVisible(0);
            }
            else if (k == Key::End)
            {
                selectRow(rowCount_ - 1, /*notify=*/true);
                ensureRowVisible(rowCount_ - 1);
            }
            else if (k == Key::Enter && selectedRow_ >= 0)
            {
                if (onRowActivated)
                    onRowActivated(selectedRow_);
            }
        }
    }
} // namespace ZenitUI::UI