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

    void VirtualView::addMaterialized(int index)
    {
        if (hasMaterialized(index))
            return;
        if (!itemFactory)
            return;
        if (cumulativeHeights.size() != (size_t)itemCount + 1)
            return;

        auto node = itemFactory(index);
        if (!node)
            return;

        float top = cumulativeHeights[index];
        float bot = cumulativeHeights[index + 1];

        auto &ib = node->getInlineBase();
        ib.position = Position::Absolute;
        ib.left = Px(0.0f);
        ib.width = Percent(100.0f);
        ib.top = Px(top);
        ib.height = Px(std::max(1.0f, bot - top));
        node->setEnabled(true);

        addChild(node);
        node->measure(rect.width, std::max(1.0f, bot - top));
        materialized.push_back({node, index});

        if (onItemCreated)
            onItemCreated(node.get(), index);
    }

    void VirtualView::updateMaterialization()
    {
        if (itemCount <= 0)
        {
            for (auto &e : materialized)
                e.node->removeFromParent();
            materialized.clear();
            return;
        }

        if (cumulativeHeights.size() != (size_t)itemCount + 1)
            return;

        int first = getFirstVisibleItem();
        int last = getLastVisibleItem();
        if (first < 0 || last < 0)
            return;

        int start = std::max(0, first - 2);
        int end = std::min(itemCount - 1, last + 2);

        for (auto it = materialized.begin(); it != materialized.end();)
        {
            if (it->index < start || it->index > end)
            {
                it->node->removeFromParent();
                it = materialized.erase(it);
            }
            else
            {
                ++it;
            }
        }

        for (int i = start; i <= end; ++i)
            addMaterialized(i);
    }

    Vec2 VirtualView::computeIntrinsicSize(float availW, float /*availH*/)
    {
        if (cumulativeHeights.size() != (size_t)itemCount + 1 ||
            (uniformHeight == 0.0f && lastMeasuredWidth != availW))
        {
            rebuildCumulative(availW);
        }

        float maxW = availW;
        const auto &st = getStyle();
        if (st.overflowX == Overflow::Auto || st.overflowX == Overflow::Scroll)
        {
            for (const auto &e : materialized)
            {
                if (!e.node)
                    continue;
                auto &ib = e.node->getInlineBase();
                auto prevW = ib.width;
                ib.width = Auto();
                Vec2 sz = e.node->measure(1e9f, 1e9f);
                ib.width = prevW;
                maxW = std::max(maxW, sz.x);
            }
        }

        float totalH = cumulativeHeights.empty() ? 0.0f : cumulativeHeights.back();
        return {maxW, totalH};
    }

    void VirtualView::arrange(Rect space)
    {
        rect = space;

        updateMaterialization();

        internal_.subtreeDirty = 1;
        TLayout<VirtualView, ScrollView>::arrange(space);
    }
} // namespace ZenitUI::UI