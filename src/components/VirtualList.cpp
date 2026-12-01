#include "components/VirtualList.hpp"
#include "ZMarkup.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace ZenitUI::UI
{
    VirtualList::VirtualList(std::string prefabName, int itemCount, float rowHeight)
        : TLayout<VirtualList, ScrollView>(LayoutType::Vertical),
          prefabName_(std::move(prefabName)),
          itemCount_(std::max(0, itemCount)),
          rowHeight_(std::max(1.0f, rowHeight))
    {
    }

    VirtualList::~VirtualList() = default;

    std::shared_ptr<VirtualList> VirtualList::create(
        std::string prefabName,
        int itemCount,
        float rowHeight)
    {
        return TLayout<VirtualList, ScrollView>::create(
            std::move(prefabName), itemCount, rowHeight);
    }

    void VirtualList::onBuild()
    {
        setStyleTag("VirtualList");
        setInteractive(true);
        setBlocksRaycast(true);
        TLayout<VirtualList, ScrollView>::onBuild();
        getInlineDefaults().overflowX = Overflow::Hidden;
        getInlineDefaults().overflowY = Overflow::Auto;
    }

    void VirtualList::setItemCount(int count)
    {
        count = std::max(0, count);
        if (count == itemCount_)
            return;
        itemCount_ = count;
        internal_.subtreeDirty = 1;
        internal_.pendingTransition = 1;
        markLayoutDirtyUpward();
    }

    void VirtualList::setRowHeight(float px)
    {
        px = std::max(1.0f, px);
        if (std::abs(px - rowHeight_) <= 1e-4f)
            return;
        rowHeight_ = px;
        needsRebindAll_ = true;
        internal_.subtreeDirty = 1;
        internal_.pendingTransition = 1;
        markLayoutDirtyUpward();
    }

    void VirtualList::setPrefab(std::string prefabName)
    {
        if (prefabName == prefabName_)
            return;
        clearAllSlots();
        prefabName_ = std::move(prefabName);
        internal_.subtreeDirty = 1;
        internal_.pendingTransition = 1;
        markLayoutDirtyUpward();
    }

    void VirtualList::setBufferRows(int rows)
    {
        rows = std::max(0, rows);
        if (rows == bufferRows_)
            return;
        bufferRows_ = rows;
        internal_.subtreeDirty = 1;
    }

    void VirtualList::refresh()
    {
        needsRebindAll_ = true;
        internal_.subtreeDirty = 1;
        invalidateLayerCache();
    }

    void VirtualList::scrollToRow(int index)
    {
        if (itemCount_ <= 0 || rowHeight_ <= 0.0f)
            return;
        index = std::clamp(index, 0, itemCount_ - 1);
        scrollToY(static_cast<float>(index) * rowHeight_);
    }

    int VirtualList::getFirstVisibleRow() const
    {
        if (itemCount_ <= 0 || rowHeight_ <= 0.0f || rect.height <= 0.0f)
            return -1;
        const int idx = static_cast<int>(
            std::floor(static_cast<double>(getScrollY()) / static_cast<double>(rowHeight_)));
        return std::clamp(idx, 0, itemCount_ - 1);
    }

    int VirtualList::getLastVisibleRow() const
    {
        if (itemCount_ <= 0 || rowHeight_ <= 0.0f || rect.height <= 0.0f)
            return -1;
        const double bottom = static_cast<double>(getScrollY()) +
                              std::max(0.0, static_cast<double>(rect.height) - 1e-4);
        const int idx = static_cast<int>(
            std::floor(bottom / static_cast<double>(rowHeight_)));
        return std::clamp(idx, 0, itemCount_ - 1);
    }

    void VirtualList::removeAllChildren()
    {
        active_.clear();
        freePool_.clear();
        needsRebindAll_ = false;
        TLayout<VirtualList, ScrollView>::removeAllChildren();
    }

    void VirtualList::clearAllSlots()
    {
        active_.clear();
        freePool_.clear();
        needsRebindAll_ = false;
        TLayout<VirtualList, ScrollView>::removeAllChildren();
    }

    const ZMarkup::Registry *VirtualList::resolveRegistry() const
    {
        if (explicitRegistry_)
            return explicitRegistry_;
        if (auto *ctx = context())
        {
            if (const auto *ctxReg = ctx->markupRegistryPtr())
            {
                if (ctxReg->hasPrefab(prefabName_))
                    return ctxReg;
            }
        }
        return &ZMarkup::getGlobalRegistry();
    }

    void VirtualList::bindSlot(RowSlot &slot, int index)
    {
        slot.index = index;
        auto &node = slot.node;

        {
            auto &ib = node->getInlineBase();
            ib.position = Position::Absolute;
            ib.left = Px(0.0f);
            ib.width = Percent(100.0f);
            ib.top = Px(static_cast<float>(index) * rowHeight_);
            ib.height = Px(rowHeight_);
        }
        node->setEnabled(true);
        node->setVisible(true);

        if (onBindRow)
            onBindRow(index, node.get());
        if (onBindRowNode)
        {
            ZMarkup::UINode ui(node, slot.buildCtx);
            onBindRowNode(index, ui);
        }

        node->snapStyleImmediate();
        node->measure(rect.width, rowHeight_);
    }

    bool VirtualList::updatePool()
    {
        if (itemCount_ <= 0 || rowHeight_ <= 0.0f || rect.height <= 0.0f)
        {
            if (active_.empty())
            {
                needsRebindAll_ = false;
                return false;
            }
            for (auto &slot : active_)
            {
                slot.node->resetInteractionState();
                removeChild(slot.node.get());
                slot.index = -1;
                freePool_.push_back(std::move(slot));
            }
            active_.clear();
            needsRebindAll_ = false;
            return true;
        }

        const int first = getFirstVisibleRow();
        const int last = getLastVisibleRow();
        if (first < 0 || last < 0)
            return false;

        const int start = std::max(0, first - bufferRows_);
        const int end = std::min(itemCount_ - 1, last + bufferRows_);
        const size_t windowLen = static_cast<size_t>(end - start + 1);

        std::vector<RowSlot> kept;
        kept.reserve(windowLen);
        std::deque<RowSlot> recyclable;
        std::vector<uint8_t> present(windowLen, 0u);

        for (auto &slot : active_)
        {
            if (slot.index >= start && slot.index <= end)
            {
                present[static_cast<size_t>(slot.index - start)] = 1u;
                kept.push_back(std::move(slot));
            }
            else
            {
                recyclable.push_back(std::move(slot));
            }
        }
        active_.clear();

        bool changed = false;

        if (needsRebindAll_)
        {
            needsRebindAll_ = false;
            for (auto &slot : kept)
            {
                bindSlot(slot, slot.index);
                changed = true;
            }
        }

        const ZMarkup::Registry *reg = nullptr;

        for (int i = start; i <= end; ++i)
        {
            if (present[static_cast<size_t>(i - start)])
                continue;

            RowSlot slot;
            if (!recyclable.empty())
            {
                // Recycle an outgoing active row in-place (FIFO) without detaching from children.
                slot = std::move(recyclable.front());
                recyclable.pop_front();
                slot.node->resetInteractionState();
            }
            else if (!freePool_.empty())
            {
                // Pull a previously parked row from the FIFO pool and re-attach it.
                slot = std::move(freePool_.front());
                freePool_.pop_front();
                addChild(slot.node);
            }
            else
            {
                if (!reg)
                    reg = resolveRegistry();
                if (!reg || prefabName_.empty())
                    break;

                ZMarkup::UINode ui = reg->instantiate(prefabName_);
                auto node = ui.root();
                if (!node)
                    break;

                slot.node = std::move(node);
                slot.buildCtx = ui.context();
                addChild(slot.node);

                if (onRowCreated)
                    onRowCreated(slot.node.get());
                if (onRowNodeCreated)
                {
                    ZMarkup::UINode createdUi(slot.node, slot.buildCtx);
                    onRowNodeCreated(createdUi);
                }
            }

            bindSlot(slot, i);
            kept.push_back(std::move(slot));
            changed = true;
        }

        // Park any excess outgoing rows in the FIFO free pool.
        while (!recyclable.empty())
        {
            RowSlot slot = std::move(recyclable.front());
            recyclable.pop_front();
            slot.node->resetInteractionState();
            removeChild(slot.node.get());
            slot.index = -1;
            freePool_.push_back(std::move(slot));
            changed = true;
        }

        active_ = std::move(kept);
        return changed;
    }

    void VirtualList::arrange(Rect space)
    {
        const bool rectChanged = (space.x != rect.x || space.y != rect.y ||
                                  space.width != rect.width || space.height != rect.height);
        const bool widthChanged = (std::abs(space.width - rect.width) > 0.5f);
        rect = space;

        const Vec2 vp = viewportSize();
        const float bwt = style_.currentStyle.borderWidth.top.resolveV(rect.width, rect.height, vp);
        const float bwb = style_.currentStyle.borderWidth.bottom.resolveV(rect.width, rect.height, vp);
        const float pt = style_.currentStyle.padding.top.resolveV(rect.width, rect.height, vp) + bwt;
        const float pb = style_.currentStyle.padding.bottom.resolveV(rect.width, rect.height, vp) + bwb;
        const float innerH = std::max(0.0f, rect.height - pt - pb);
        const float totalH = static_cast<float>(itemCount_) * rowHeight_;
        const float maxScrollY = std::max(0.0f, totalH - innerH);
        if (scroll_.state.offset.y > maxScrollY)
            scroll_.state.offset.y = maxScrollY;

        if (widthChanged)
        {
            for (auto &slot : active_)
            {
                if (slot.node)
                    slot.node->measure(rect.width, rowHeight_);
            }
        }

        if (updatePool() || rectChanged)
            internal_.subtreeDirty = 1;

        TLayout<VirtualList, ScrollView>::arrange(space);
    }

    Vec2 VirtualList::computeIntrinsicSize(float availW, float /*availH*/)
    {
        return {availW, static_cast<float>(itemCount_) * rowHeight_};
    }
} // namespace ZenitUI::UI