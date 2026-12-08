#include "components/VirtualView.hpp"

#include <algorithm>
#include <cmath>

namespace ZenitUI::UI
{
    VirtualView::VirtualView(ItemFactory factory, int itemCount)
        : TLayout<VirtualView, ScrollView>(LayoutType::Vertical),
          itemFactory(std::move(factory)),
          itemCount(std::max(0, itemCount))
    {
    }

    std::shared_ptr<VirtualView> VirtualView::create(ItemFactory factory, int count)
    {
        return TLayout<VirtualView, ScrollView>::create(std::move(factory), count);
    }

    std::shared_ptr<VirtualView> VirtualView::create(
        std::function<std::shared_ptr<Layout>()> factory,
        int count)
    {
        return create([factory = std::move(factory)](int)
                      { return factory(); },
                      count);
    }

    void VirtualView::onBuild()
    {
        setStyleTag("VirtualView");
        setInteractive(true);
        setBlocksRaycast(true);
        TLayout<VirtualView, ScrollView>::onBuild();
        getInlineDefaults().overflowX = Overflow::Auto;
        getInlineDefaults().overflowY = Overflow::Auto;
    }

    void VirtualView::removeAllChildren()
    {
        materialized.clear();
        TLayout<VirtualView, ScrollView>::removeAllChildren();
    }

    void VirtualView::setItemCount(int count)
    {
        count = std::max(0, count);
        if (count == itemCount)
            return;
        itemCount = count;
        cumulativeHeights.clear();
        lastMeasuredWidth = -1.0f;
        internal_.subtreeDirty = 1;
        internal_.pendingTransition = 1;
    }

    void VirtualView::setUniformHeight(float px)
    {
        px = std::max(0.0f, px);
        if (px == uniformHeight)
            return;
        uniformHeight = px;
        cumulativeHeights.clear();
        lastMeasuredWidth = -1.0f;
        internal_.subtreeDirty = 1;
        internal_.pendingTransition = 1;
    }

    void VirtualView::rebuildCumulative(float availW)
    {
        cumulativeHeights.assign((size_t)itemCount + 1, 0.0f);

        if (uniformHeight > 0.0f)
        {
            for (int i = 0; i <= itemCount; ++i)
                cumulativeHeights[i] = (float)i * uniformHeight;
            lastMeasuredWidth = availW;
            return;
        }

        float acc = 0.0f;
        for (int i = 0; i < itemCount; ++i)
        {
            std::shared_ptr<Layout> node;
            if (itemFactory)
                node = itemFactory(i);
            if (node)
            {
                if (auto *ctx = context())
                    node->attachContext(ctx);
                Vec2 sz = node->measure(availW, 1e9f);
                acc += std::max(1.0f, sz.y);
                node->detachContext();
            }
            else
            {
                acc += 1.0f;
            }
            cumulativeHeights[i + 1] = acc;
        }
        lastMeasuredWidth = availW;
    }

    int VirtualView::itemAtY(float y) const
    {
        if (itemCount <= 0)
            return -1;
        if (cumulativeHeights.size() != (size_t)itemCount + 1)
            return -1;
        auto it = std::upper_bound(cumulativeHeights.begin(),
                                   cumulativeHeights.end(), y);
        int idx = (int)(it - cumulativeHeights.begin()) - 1;
        return std::clamp(idx, 0, itemCount - 1);
    }

    int VirtualView::getFirstVisibleItem() const
    {
        return itemAtY(getScrollY());
    }

    int VirtualView::getLastVisibleItem() const
    {
        if (itemCount <= 0)
            return -1;
        float bottom = getScrollY() + std::max(0.0f, getRect().height - 0.001f);
        return itemAtY(bottom);
    }

    void VirtualView::scrollToItem(int index)
    {
        if (itemCount <= 0)
            return;
        if (index < 0)
            index = 0;
        if (index >= itemCount)
            index = itemCount - 1;
        if (cumulativeHeights.size() != (size_t)itemCount + 1)
            return;
        scrollToY(cumulativeHeights[index]);
    }

    bool VirtualView::hasMaterialized(int index) const
    {
        for (const auto &e : materialized)
            if (e.index == index)
                return true;
        return false;
    }

    bool VirtualView::addMaterialized(int index)
    {
        if (hasMaterialized(index))
            return false;
        if (!itemFactory)
            return false;
        if (cumulativeHeights.size() != (size_t)itemCount + 1)
            return false;

        auto node = itemFactory(index);
        if (!node)
            return false;

        float top = cumulativeHeights[index];
        float bot = cumulativeHeights[index + 1];
        float rowH = std::max(1.0f, bot - top);

        {
            auto &ib = node->getInlineBase();
            ib.position = Position::Absolute;
            ib.left = Px(0.0f);
            ib.width = Percent(100.0f);
            ib.top = Px(top);
            ib.height = Px(rowH);
        }
        node->setEnabled(true);

        addChild(node);

        if (onItemCreated)
            onItemCreated(node.get(), index);

        float naturalW = 0.0f;
        const auto &st = getStyle();
        const bool allowHScroll = (st.overflowX == Overflow::Auto || st.overflowX == Overflow::Scroll);
        if (allowHScroll)
        {
            auto &ib = node->getInlineBase();
            ib.width = Auto();
            naturalW = node->measure(1e9f, rowH).x;
        }

        float appliedW = -1.0f;
        if (allowHScroll)
        {
            appliedW = std::max(rect.width, naturalW);
            for (const auto &e : materialized)
                appliedW = std::max(appliedW, e.naturalWidth);
            node->getInlineBase().width = Px(appliedW);
            node->snapStyleImmediate();
            node->measure(appliedW, rowH);
        }
        else
        {
            node->getInlineBase().width = Percent(100.0f);
            node->snapStyleImmediate();
            node->measure(rect.width, rowH);
        }

        materialized.push_back({node, index, naturalW, appliedW});
        return true;
    }

    bool VirtualView::updateMaterialization()
    {
        if (itemCount <= 0)
        {
            if (materialized.empty())
                return false;
            for (auto &e : materialized)
                e.node->removeFromParent();
            materialized.clear();
            return true;
        }

        if (cumulativeHeights.size() != (size_t)itemCount + 1)
            return false;

        int first = getFirstVisibleItem();
        int last = getLastVisibleItem();
        if (first < 0 || last < 0)
            return false;

        int start = std::max(0, first - 2);
        int end = std::min(itemCount - 1, last + 2);

        bool changed = false;
        for (auto it = materialized.begin(); it != materialized.end();)
        {
            if (it->index < start || it->index > end)
            {
                it->node->removeFromParent();
                it = materialized.erase(it);
                changed = true;
            }
            else
            {
                ++it;
            }
        }

        for (int i = start; i <= end; ++i)
            if (addMaterialized(i))
                changed = true;

        return changed;
    }

    Vec2 VirtualView::measure(float parent_w, float parent_h)
    {
        lastParentW_ = parent_w;
        lastParentH_ = parent_h;
        return TLayout<VirtualView, ScrollView>::measure(parent_w, parent_h);
    }

    void VirtualView::arrange(Rect space)
    {
        const bool rectChanged = (space.x != rect.x || space.y != rect.y ||
                                  space.width != rect.width || space.height != rect.height);
        const bool widthChanged = (std::abs(space.width - rect.width) > 0.5f);
        rect = space;

        if (updateMaterialization() || widthChanged)
        {
            internal_.subtreeDirty = 1;
            const float pw = space.width > 0.0f ? space.width : lastParentW_;
            const float ph = space.height > 0.0f ? space.height : lastParentH_;
            TLayout<VirtualView, ScrollView>::measure(pw, ph);
        }
        else if (rectChanged)
        {
            internal_.subtreeDirty = 1;
        }

        TLayout<VirtualView, ScrollView>::arrange(space);
    }

    Vec2 VirtualView::computeIntrinsicSize(float availW, float /*availH*/)
    {
        if (cumulativeHeights.size() != (size_t)itemCount + 1 ||
            (uniformHeight == 0.0f && lastMeasuredWidth != availW))
        {
            rebuildCumulative(availW);
        }

        float maxW = (availW < 1e8f) ? availW : 0.0f;
        const auto &st = getStyle();
        const bool allowHScroll = (st.overflowX == Overflow::Auto || st.overflowX == Overflow::Scroll);
        if (allowHScroll)
        {
            for (const auto &e : materialized)
                maxW = std::max(maxW, e.naturalWidth);

            for (auto &e : materialized)
            {
                if (!e.node || std::abs(e.appliedWidth - maxW) <= 0.01f)
                    continue;
                e.appliedWidth = maxW;
                e.node->getInlineBase().width = Px(maxW);
                e.node->snapStyleImmediate();
            }
        }

        float totalH = cumulativeHeights.empty() ? 0.0f : cumulativeHeights.back();
        return {maxW, totalH};
    }
} // namespace ZenitUI::UI