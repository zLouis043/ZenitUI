#include "Layout.hpp"
#include "Debug.hpp"

namespace ZenitUI
{

	static Rect intersectRect(const Rect &a, const Rect &b)
	{
		float x1 = std::max(a.x, b.x);
		float y1 = std::max(a.y, b.y);
		float x2 = std::min(a.x + a.width, b.x + b.width);
		float y2 = std::min(a.y + a.height, b.y + b.height);
		return {x1, y1, std::max(0.0f, x2 - x1), std::max(0.0f, y2 - y1)};
	}

	// Resolve the effective minimum cross-axis size for a flex item.
	// CSS default: min-height/min-width auto resolves to the content size
	// when overflow is visible, and to 0 otherwise. An explicit value
	// overrides the auto rule.
	inline float resolveFlexMin(const ComputedStyle &cst, bool isVerticalAxis,
								float contentSize, float parentW, float parentH, Vec2 viewport)
	{
		const Value &mv = isVerticalAxis ? cst.minHeight : cst.minWidth;
		const Overflow ov = isVerticalAxis ? cst.overflowY : cst.overflowX;
		if (!mv.isAuto())
			return isVerticalAxis ? mv.resolveV(parentW, parentH, viewport)
								  : mv.resolveH(parentW, parentH, viewport);
		return (ov == Overflow::Visible) ? contentSize : 0.0f;
	}

	struct FlexItem
	{
		float base;
		float minS;
		float maxS;
		float grow;
		float shrink;
	};

	// CSS Flexbox §9.7: iteratively distribute free space, freezing any item
	// that hits its min/max constraint and redistributing the remainder to
	// still-flexible siblings.
	static std::vector<float> resolveFlexSizes(const std::vector<FlexItem> &items,
											   float availMain)
	{
		const size_t n = items.size();
		std::vector<float> sizes(n, 0.0f);
		std::vector<bool> frozen(n, false);

		auto clamp = [](float v, float lo, float hi) -> float
		{
			return (hi < lo) ? hi : std::clamp(v, lo, hi);
		};

		float baseSum = 0.0f;
		for (const auto &it : items)
			baseSum += it.base;

		const bool growing = (availMain >= baseSum);

		for (size_t i = 0; i < n; ++i)
		{
			const float factor = growing ? items[i].grow : items[i].shrink;
			if (factor <= 0.0f)
			{
				sizes[i] = clamp(items[i].base, items[i].minS, items[i].maxS);
				frozen[i] = true;
			}
			else
			{
				sizes[i] = items[i].base;
			}
		}

		for (size_t iter = 0; iter <= n; ++iter)
		{
			float remainingFree = availMain;
			float totalFlex = 0.0f;
			size_t unfrozen = 0;

			for (size_t i = 0; i < n; ++i)
			{
				if (frozen[i])
				{
					remainingFree -= sizes[i];
				}
				else
				{
					remainingFree -= items[i].base;
					totalFlex += growing ? items[i].grow : items[i].shrink;
					++unfrozen;
				}
			}

			if (unfrozen == 0 || totalFlex <= 0.0f)
				break;

			if ((growing && remainingFree <= 0.0f) || (!growing && remainingFree >= 0.0f))
			{
				for (size_t i = 0; i < n; ++i)
					if (!frozen[i])
						sizes[i] = clamp(items[i].base, items[i].minS, items[i].maxS);
				break;
			}

			bool anyClamped = false;
			for (size_t i = 0; i < n; ++i)
			{
				if (frozen[i])
					continue;
				const float factor = growing ? items[i].grow : items[i].shrink;
				const float target = items[i].base + remainingFree * (factor / totalFlex);
				const float clamped = clamp(target, items[i].minS, items[i].maxS);
				sizes[i] = clamped;
				if (std::fabs(clamped - target) > 1e-4f)
				{
					frozen[i] = true;
					anyClamped = true;
				}
			}

			if (!anyClamped)
				break;
		}

		return sizes;
	}

	struct GridPlacedItem
	{
		Layout *node{nullptr};
		size_t col{0};
		size_t row{0};
		size_t colSpan{1};
		size_t rowSpan{1};
	};

	struct GridSolution
	{
		std::vector<GridPlacedItem> items;
		std::vector<float> colWidths;
		std::vector<float> rowHeights;
		float totalW{0.0f};
		float totalH{0.0f};
	};

	static thread_local bool s_gridIntrinsicWPass = false;

	struct ScopedGridIntrinsicW
	{
		bool prev;
		ScopedGridIntrinsicW() : prev(s_gridIntrinsicWPass) { s_gridIntrinsicWPass = true; }
		~ScopedGridIntrinsicW() { s_gridIntrinsicWPass = prev; }
	};

	static bool valueDependsOnParentW(const Value &v, float parentH, Vec2 vp)
	{
		if (v.isAuto())
			return false;
		const float r0 = v.resolveH(0.0f, parentH, vp);
		const float r1 = v.resolveH(1000.0f, parentH, vp);
		return std::fabs(r1 - r0) > 1e-3f;
	}

	static GridSolution solveGridLayout(const std::vector<Layout *> &flowChildren,
										const ComputedStyle &gridStyle,
										float innerW,
										float innerH,
										float gapX,
										float gapY,
										bool definiteW,
										bool definiteH,
										Vec2 vp,
										const std::function<float(float, float, float)> &clampFn)
	{
		GridSolution sol;
		if (flowChildren.empty())
			return sol;

		const auto &colTpl = gridStyle.gridTemplateColumns;
		const auto &rowTpl = gridStyle.gridTemplateRows;

		// 1. Determine column count from template + explicit item placements/spans
		size_t colCount = std::max<size_t>(1, colTpl.size());
		for (Layout *c : flowChildren)
		{
			const auto &gc = c->getStyle().gridColumn;
			const size_t sp = static_cast<size_t>(std::max<int>(1, gc.span));
			if (!gc.isAuto())
				colCount = std::max(colCount, static_cast<size_t>(gc.start - 1) + sp);
			else
				colCount = std::max(colCount, sp);
		}

		// 2. 2D occupancy grid & CSS Grid §8.5 placement
		std::vector<std::vector<bool>> occupied;
		auto ensureRows = [&](size_t rCount)
		{
			if (occupied.size() < rCount)
				occupied.resize(rCount, std::vector<bool>(colCount, false));
		};
		auto fits = [&](size_t r, size_t c, size_t rs, size_t cs) -> bool
		{
			if (c + cs > colCount)
				return false;
			ensureRows(r + rs);
			for (size_t rr = r; rr < r + rs; ++rr)
				for (size_t cc = c; cc < c + cs; ++cc)
					if (occupied[rr][cc])
						return false;
			return true;
		};
		auto occupy = [&](size_t r, size_t c, size_t rs, size_t cs)
		{
			ensureRows(r + rs);
			for (size_t rr = r; rr < r + rs; ++rr)
				for (size_t cc = c; cc < c + cs; ++cc)
					occupied[rr][cc] = true;
		};

		sol.items.resize(flowChildren.size());
		std::vector<bool> placed(flowChildren.size(), false);

		// Pass 1: definite row + definite column
		for (size_t i = 0; i < flowChildren.size(); ++i)
		{
			const auto &cst = flowChildren[i]->getStyle();
			if (!cst.gridRow.isAuto() && !cst.gridColumn.isAuto())
			{
				const size_t r = static_cast<size_t>(cst.gridRow.start - 1);
				const size_t c = static_cast<size_t>(cst.gridColumn.start - 1);
				const size_t rs = static_cast<size_t>(std::max<int>(1, cst.gridRow.span));
				const size_t cs = static_cast<size_t>(std::max<int>(1, cst.gridColumn.span));
				occupy(r, c, rs, cs);
				sol.items[i] = {flowChildren[i], c, r, cs, rs};
				placed[i] = true;
			}
		}

		// Pass 2: definite row + auto column
		for (size_t i = 0; i < flowChildren.size(); ++i)
		{
			if (placed[i])
				continue;
			const auto &cst = flowChildren[i]->getStyle();
			if (!cst.gridRow.isAuto() && cst.gridColumn.isAuto())
			{
				const size_t r = static_cast<size_t>(cst.gridRow.start - 1);
				const size_t rs = static_cast<size_t>(std::max<int>(1, cst.gridRow.span));
				const size_t cs = std::min(colCount, static_cast<size_t>(std::max<int>(1, cst.gridColumn.span)));
				size_t chosenC = 0;
				bool found = false;
				for (size_t c = 0; c + cs <= colCount; ++c)
				{
					if (fits(r, c, rs, cs))
					{
						chosenC = c;
						found = true;
						break;
					}
				}
				if (!found)
				{
					// Extend implicit columns if the explicit row is already full
					chosenC = colCount;
					colCount += cs;
					for (auto &rowVec : occupied)
						rowVec.resize(colCount, false);
				}
				occupy(r, chosenC, rs, cs);
				sol.items[i] = {flowChildren[i], chosenC, r, cs, rs};
				placed[i] = true;
			}
		}

		// Pass 3: remaining items (definite col + auto row, and auto + auto) in DOM order
		size_t curRow = 0;
		size_t curCol = 0;
		for (size_t i = 0; i < flowChildren.size(); ++i)
		{
			if (placed[i])
				continue;
			const auto &cst = flowChildren[i]->getStyle();
			const size_t rs = static_cast<size_t>(std::max<int>(1, cst.gridRow.span));
			const size_t cs = std::min(colCount, static_cast<size_t>(std::max<int>(1, cst.gridColumn.span)));

			if (!cst.gridColumn.isAuto())
			{
				const size_t c = static_cast<size_t>(cst.gridColumn.start - 1);
				size_t r = (c < curCol) ? (curRow + 1) : curRow;
				while (!fits(r, c, rs, cs))
					++r;
				occupy(r, c, rs, cs);
				sol.items[i] = {flowChildren[i], c, r, cs, rs};
				curRow = r;
				curCol = c + cs;
				if (curCol >= colCount)
				{
					++curRow;
					curCol = 0;
				}
			}
			else
			{
				size_t r = curRow;
				size_t c = curCol;
				while (!fits(r, c, rs, cs))
				{
					++c;
					if (c + cs > colCount)
					{
						++r;
						c = 0;
					}
				}
				occupy(r, c, rs, cs);
				sol.items[i] = {flowChildren[i], c, r, cs, rs};
				curRow = r;
				curCol = c + cs;
				if (curCol >= colCount)
				{
					++curRow;
					curCol = 0;
				}
			}
			placed[i] = true;
		}

		const size_t rowCount = std::max(occupied.size(), rowTpl.size());
		if (rowCount == 0)
			return sol;

		// Build effective track lists
		std::vector<GridTrack> colTracks(colCount, colTpl.empty() ? GridTrack::Fr(1.0f) : GridTrack::Auto());
		for (size_t c = 0; c < colTpl.size() && c < colCount; ++c)
			colTracks[c] = colTpl[c];

		std::vector<GridTrack> rowTracks(rowCount, GridTrack::Auto());
		for (size_t r = 0; r < rowTpl.size() && r < rowCount; ++r)
			rowTracks[r] = rowTpl[r];

		// 3. Resolve column widths
		sol.colWidths.assign(colCount, 0.0f);
		bool needsAutoColMeasure = !definiteW;
		float totalColFr = 0.0f;

		for (size_t c = 0; c < colCount; ++c)
		{
			if (colTracks[c].kind == GridTrack::Kind::Fixed)
				sol.colWidths[c] = std::max(0.0f, colTracks[c].size.resolveH(innerW, innerH, vp));
			else if (colTracks[c].kind == GridTrack::Kind::Auto)
				needsAutoColMeasure = true;
			else if (colTracks[c].kind == GridTrack::Kind::Flex)
				totalColFr += colTracks[c].fr;
		}

		if (needsAutoColMeasure)
		{
			size_t autoColCount = 0;
			float fixedColSum = 0.0f;
			for (size_t c = 0; c < colCount; ++c)
			{
				if (colTracks[c].kind == GridTrack::Kind::Fixed)
					fixedColSum += sol.colWidths[c];
				else if (colTracks[c].kind == GridTrack::Kind::Auto ||
						 (!definiteW && colTracks[c].kind == GridTrack::Kind::Flex))
					++autoColCount;
			}

			float baseProbeW = innerW;
			if (definiteW && autoColCount > 0)
			{
				const float gaps = (colCount > 1) ? gapX * static_cast<float>(colCount - 1) : 0.0f;
				const float rem = std::max(0.0f, innerW - fixedColSum - gaps);
				const float shares = static_cast<float>(autoColCount) + totalColFr;
				baseProbeW = (shares > 0.0f) ? (rem / shares) : rem;
			}

			{
				ScopedGridIntrinsicW intrinsicGuard;
				for (const auto &it : sol.items)
				{
					bool touchesIntrinsic = false;
					for (size_t c = it.col; c < it.col + it.colSpan; ++c)
					{
						if (colTracks[c].kind == GridTrack::Kind::Auto ||
							(!definiteW && colTracks[c].kind == GridTrack::Kind::Flex))
						{
							touchesIntrinsic = true;
							break;
						}
					}
					if (!touchesIntrinsic)
						continue;

					const float spanGaps = (it.colSpan > 1) ? gapX * static_cast<float>(it.colSpan - 1) : 0.0f;
					const float itemProbeW = definiteW
												 ? std::min(innerW, baseProbeW * static_cast<float>(it.colSpan) + spanGaps)
												 : innerW;
					it.node->measure(itemProbeW, innerH);
				}
			}

			// Single-column intrinsic items first
			for (const auto &it : sol.items)
			{
				if (it.colSpan != 1)
					continue;
				const auto kind = colTracks[it.col].kind;
				if (kind == GridTrack::Kind::Auto || (!definiteW && kind == GridTrack::Kind::Flex))
				{
					const auto &cst = it.node->getStyle();
					float ml = cst.margin.left.isAuto() ? 0.0f : cst.margin.left.resolveH(innerW, innerH, vp);
					float mr = cst.margin.right.isAuto() ? 0.0f : cst.margin.right.resolveH(innerW, innerH, vp);
					sol.colWidths[it.col] = std::max(sol.colWidths[it.col], it.node->getMeasuredSize().x + ml + mr);
				}
			}

			// Multi-column span deficit distribution across auto/intrinsic columns
			for (const auto &it : sol.items)
			{
				if (it.colSpan <= 1)
					continue;
				const auto &cst = it.node->getStyle();
				float ml = cst.margin.left.isAuto() ? 0.0f : cst.margin.left.resolveH(innerW, innerH, vp);
				float mr = cst.margin.right.isAuto() ? 0.0f : cst.margin.right.resolveH(innerW, innerH, vp);
				float wantW = it.node->getMeasuredSize().x + ml + mr;

				float curW = (it.colSpan > 1) ? gapX * static_cast<float>(it.colSpan - 1) : 0.0f;
				std::vector<size_t> growable;
				for (size_t c = it.col; c < it.col + it.colSpan; ++c)
				{
					curW += sol.colWidths[c];
					if (colTracks[c].kind == GridTrack::Kind::Auto ||
						(!definiteW && colTracks[c].kind == GridTrack::Kind::Flex))
						growable.push_back(c);
				}
				if (wantW > curW && !growable.empty())
				{
					float extra = (wantW - curW) / static_cast<float>(growable.size());
					for (size_t c : growable)
						sol.colWidths[c] += extra;
				}
			}
		}

		const float totalColGaps = (colCount > 1) ? gapX * static_cast<float>(colCount - 1) : 0.0f;
		if (definiteW && totalColFr > 0.0f)
		{
			float usedW = totalColGaps;
			for (size_t c = 0; c < colCount; ++c)
				if (colTracks[c].kind != GridTrack::Kind::Flex)
					usedW += sol.colWidths[c];
			float remW = std::max(0.0f, innerW - usedW);
			for (size_t c = 0; c < colCount; ++c)
				if (colTracks[c].kind == GridTrack::Kind::Flex)
					sol.colWidths[c] = remW * (colTracks[c].fr / totalColFr);
		}

		// 4. Measure each item constrained to its resolved cell width so wrapped text gets exact height
		std::vector<float> itemHeights(sol.items.size(), 0.0f);
		for (size_t i = 0; i < sol.items.size(); ++i)
		{
			const auto &it = sol.items[i];
			const auto &cst = it.node->getStyle();

			float cellW = (it.colSpan > 1) ? gapX * static_cast<float>(it.colSpan - 1) : 0.0f;
			for (size_t c = it.col; c < it.col + it.colSpan; ++c)
				cellW += sol.colWidths[c];

			float ml = cst.margin.left.isAuto() ? 0.0f : cst.margin.left.resolveH(cellW, innerH, vp);
			float mr = cst.margin.right.isAuto() ? 0.0f : cst.margin.right.resolveH(cellW, innerH, vp);
			float mt = cst.margin.top.isAuto() ? 0.0f : cst.margin.top.resolveV(cellW, innerH, vp);
			float mb = cst.margin.bottom.isAuto() ? 0.0f : cst.margin.bottom.resolveV(cellW, innerH, vp);
			float availW = std::max(0.0f, cellW - ml - mr);

			float minW = cst.minWidth.isAuto() ? 0.0f : cst.minWidth.resolveH(cellW, innerH, vp);
			float maxW = cst.maxWidth.isAuto() ? 1e9f : cst.maxWidth.resolveH(cellW, innerH, vp);
			float targetW = cst.width.isAuto()
								? clampFn(availW, minW, std::min(availW, maxW))
								: clampFn(cst.width.resolveH(cellW, innerH, vp), minW, maxW);

			Vec2 sz = it.node->measure(targetW, innerH);
			itemHeights[i] = sz.y + mt + mb;
		}

		// 5. Resolve row heights
		sol.rowHeights.assign(rowCount, 0.0f);
		float totalRowFr = 0.0f;
		for (size_t r = 0; r < rowCount; ++r)
		{
			if (rowTracks[r].kind == GridTrack::Kind::Fixed)
				sol.rowHeights[r] = std::max(0.0f, rowTracks[r].size.resolveV(innerW, innerH, vp));
			else if (rowTracks[r].kind == GridTrack::Kind::Flex)
				totalRowFr += rowTracks[r].fr;
		}

		// Single-row items for Auto rows (and Flex rows when height is auto/unbounded)
		for (size_t i = 0; i < sol.items.size(); ++i)
		{
			const auto &it = sol.items[i];
			if (it.rowSpan != 1)
				continue;
			const auto kind = rowTracks[it.row].kind;
			if (kind == GridTrack::Kind::Auto || (!definiteH && kind == GridTrack::Kind::Flex))
				sol.rowHeights[it.row] = std::max(sol.rowHeights[it.row], itemHeights[i]);
		}

		// Multi-row span deficit distribution
		for (size_t i = 0; i < sol.items.size(); ++i)
		{
			const auto &it = sol.items[i];
			if (it.rowSpan <= 1)
				continue;
			float curH = gapY * static_cast<float>(it.rowSpan - 1);
			std::vector<size_t> growable;
			for (size_t r = it.row; r < it.row + it.rowSpan; ++r)
			{
				curH += sol.rowHeights[r];
				if (rowTracks[r].kind == GridTrack::Kind::Auto ||
					(!definiteH && rowTracks[r].kind == GridTrack::Kind::Flex))
					growable.push_back(r);
			}
			if (itemHeights[i] > curH && !growable.empty())
			{
				float extra = (itemHeights[i] - curH) / static_cast<float>(growable.size());
				for (size_t r : growable)
					sol.rowHeights[r] += extra;
			}
		}

		const float totalRowGaps = (rowCount > 1) ? gapY * static_cast<float>(rowCount - 1) : 0.0f;
		if (definiteH && totalRowFr > 0.0f)
		{
			float usedH = totalRowGaps;
			for (size_t r = 0; r < rowCount; ++r)
				if (rowTracks[r].kind != GridTrack::Kind::Flex)
					usedH += sol.rowHeights[r];
			float remH = std::max(0.0f, innerH - usedH);
			for (size_t r = 0; r < rowCount; ++r)
				if (rowTracks[r].kind == GridTrack::Kind::Flex)
					sol.rowHeights[r] = remH * (rowTracks[r].fr / totalRowFr);
		}

		sol.totalW = totalColGaps;
		for (float w : sol.colWidths)
			sol.totalW += w;
		sol.totalH = totalRowGaps;
		for (float h : sol.rowHeights)
			sol.totalH += h;

		return sol;
	}

	Vec2 Layout::measure(float parent_w, float parent_h)
	{
		if (!config.visible)
		{
			measuredSize = {0.0f, 0.0f};
			lastMeasureW_ = parent_w;
			lastMeasureH_ = parent_h;
			return measuredSize;
		}

		const Vec2 vp = viewportSize();

		const bool forcedW = (forcedMeasureW_ >= 0.0f);
		const bool intrinsicPass = s_gridIntrinsicWPass;
		if (!forcedW && !intrinsicPass && !internal_.subtreeDirty && parent_w == lastMeasureW_ && parent_h == lastMeasureH_)
			return measuredSize;
		lastMeasureW_ = (forcedW || intrinsicPass) ? -1.0f : parent_w;
		lastMeasureH_ = (forcedW || intrinsicPass) ? -1.0f : parent_h;

		if (!internal_.styleInitialized)
		{
			internal_.styleInitialized = 1;
			style_.initImmediate(*this);
			internal_.pendingTransition = 0;
		}

		ComputedStyle calcStyle = internal_.pendingTransition ? style_.resolveFor(*this) : style_.currentStyle;
		float pl = calcStyle.padding.left.resolveH(parent_w, parent_h, vp);
		float pr = calcStyle.padding.right.resolveH(parent_w, parent_h, vp);
		float pt = calcStyle.padding.top.resolveV(parent_w, parent_h, vp);
		float pb = calcStyle.padding.bottom.resolveV(parent_w, parent_h, vp);
		const auto &bws = calcStyle.borderWidth;
		float bwl = bws.left.resolveH(parent_w, parent_h, vp);
		float bwr = bws.right.resolveH(parent_w, parent_h, vp);
		float bwt = bws.top.resolveV(parent_w, parent_h, vp);
		float bwb = bws.bottom.resolveV(parent_w, parent_h, vp);

		const bool effectiveAutoW = calcStyle.width.isAuto() ||
									(intrinsicPass && valueDependsOnParentW(calcStyle.width, parent_h, vp));
		float availW = forcedW
						   ? forcedMeasureW_
						   : (effectiveAutoW ? parent_w : calcStyle.width.resolveH(parent_w, parent_h, vp));
		float availH = calcStyle.height.isAuto() ? parent_h : calcStyle.height.resolveV(parent_w, parent_h, vp);
		if (!forcedW && !calcStyle.maxWidth.isAuto())
			availW = std::min(availW, calcStyle.maxWidth.resolveH(parent_w, parent_h, vp));
		if (!calcStyle.maxHeight.isAuto())
			availH = std::min(availH, calcStyle.maxHeight.resolveV(parent_w, parent_h, vp));
		const LayoutType effType = getEffectiveLayoutType();
		const Vec2 gutter = scroll_.reservedGutter(calcStyle, effType);
		float innerW = std::max(0.0f, availW - pl - pr - bwl - bwr - gutter.x);
		float innerH = std::max(0.0f, availH - pt - pb - bwt - bwb - gutter.y);

		if ((effType == LayoutType::Vertical || effType == LayoutType::Grid) &&
			(calcStyle.overflowY == Overflow::Scroll || calcStyle.overflowY == Overflow::Auto))
			innerH = 1e9f;
		if (effType == LayoutType::Horizontal &&
			(calcStyle.overflowX == Overflow::Scroll || calcStyle.overflowX == Overflow::Auto))
			innerW = 1e9f;

		Vec2 contentSize = computeIntrinsicSize(innerW, innerH);
		float gapX = calcStyle.columnGap.isAuto()
						 ? calcStyle.gap.resolveH(innerW, innerH, vp)
						 : calcStyle.columnGap.resolveH(innerW, innerH, vp);
		float gapY = calcStyle.rowGap.isAuto()
						 ? calcStyle.gap.resolveV(innerW, innerH, vp)
						 : calcStyle.rowGap.resolveV(innerW, innerH, vp);

		if (effType == LayoutType::Grid)
		{
			std::vector<Layout *> flowChildren;
			flowChildren.reserve(children.size());
			for (auto &c : children)
			{
				if (!c->isVisible())
					continue;
				c->initStyleIfNeeded();
				if (c->internal_.pendingTransition)
					c->style_.currentStyle = c->style_.resolveFor(*c);
				if (c->getStyle().position == Position::Absolute || c->isPortal())
				{
					c->measure(innerW, innerH);
					continue;
				}
				flowChildren.push_back(c.get());
			}

			const bool definiteW = (!intrinsicPass && innerW < 1e8f);
			const bool definiteH = (!calcStyle.height.isAuto() && innerH < 1e8f);
			GridSolution sol = solveGridLayout(
				flowChildren, calcStyle, innerW, innerH, gapX, gapY,
				definiteW, definiteH, vp, Layout::clampSafe);
			contentSize.x = std::max(contentSize.x, sol.totalW);
			contentSize.y = std::max(contentSize.y, sol.totalH);
		}
		else if (effType == LayoutType::Horizontal && calcStyle.wrap)
		{
			struct MeasureLine
			{
				std::vector<Layout *> items;
				float curX = 0.0f;
				float maxLineH = 0.0f;
				float totalGrow = 0.0f;
			};
			std::vector<MeasureLine> lines;
			MeasureLine curLine;

			for (auto &c : children)
			{
				if (!c->isVisible())
					continue;
				Vec2 cs = c->measure(innerW, innerH);
				if (c->getStyle().position == Position::Absolute || c->isPortal())
					continue;
				const auto &cst = c->getStyle();
				float ml = cst.margin.left.resolveH(innerW, innerH, vp);
				float mr = cst.margin.right.resolveH(innerW, innerH, vp);
				float mt = cst.margin.top.resolveV(innerW, innerH, vp);
				float mb = cst.margin.bottom.resolveV(innerW, innerH, vp);
				float rawBaseW = cst.flexBasis.isAuto() ? cs.x : cst.flexBasis.resolveH(innerW, innerH, vp);
				float minW = cst.minWidth.isAuto() ? 0.0f : cst.minWidth.resolveH(innerW, innerH, vp);
				float maxW = cst.maxWidth.isAuto() ? 1e9f : cst.maxWidth.resolveH(innerW, innerH, vp);
				float baseW = clampSafe(rawBaseW, minW, maxW);
				float childW = baseW + ml + mr;
				float childH = cs.y + mt + mb;
				float spaceNeeded = childW + (curLine.items.empty() ? 0.0f : gapX);
				if (!curLine.items.empty() && curLine.curX + spaceNeeded > innerW && innerW > 0.0f)
				{
					lines.push_back(std::move(curLine));
					curLine = MeasureLine{};
					spaceNeeded = childW;
				}
				curLine.curX += spaceNeeded;
				curLine.maxLineH = std::max(curLine.maxLineH, childH);
				curLine.totalGrow += cst.grow;
				curLine.items.push_back(c.get());
			}
			if (!curLine.items.empty())
				lines.push_back(std::move(curLine));

			float maxLineW = 0.0f;
			float totalY = 0.0f;
			for (size_t li = 0; li < lines.size(); ++li)
			{
				auto &line = lines[li];
				if (innerW > 0.0f && innerW < 1e8f && line.totalGrow > 0.0f)
				{
					std::vector<FlexItem> lineFlex;
					lineFlex.reserve(line.items.size());
					float lineMarginsX = 0.0f;
					for (auto *c : line.items)
					{
						const auto &cst = c->getStyle();
						float ml = cst.margin.left.resolveH(innerW, innerH, vp);
						float mr = cst.margin.right.resolveH(innerW, innerH, vp);
						float rawBaseW = cst.flexBasis.isAuto() ? c->measuredSize.x : cst.flexBasis.resolveH(innerW, innerH, vp);
						float minW = cst.minWidth.isAuto() ? 0.0f : cst.minWidth.resolveH(innerW, innerH, vp);
						float maxW = cst.maxWidth.isAuto() ? 1e9f : cst.maxWidth.resolveH(innerW, innerH, vp);
						lineFlex.push_back({rawBaseW, minW, maxW, cst.grow, 0.0f});
						lineMarginsX += ml + mr;
					}
					float lineGaps = (line.items.size() > 1) ? gapX * (line.items.size() - 1) : 0.0f;
					float availLineMain = innerW - lineMarginsX - lineGaps;
					std::vector<float> finalWidths = resolveFlexSizes(lineFlex, availLineMain);

					line.maxLineH = 0.0f;
					for (size_t idx = 0; idx < line.items.size(); ++idx)
					{
						Layout *c = line.items[idx];
						const auto &cst = c->getStyle();
						float targetW = finalWidths[idx];
						if (cst.grow > 0.0f && std::fabs(targetW - c->measuredSize.x) > 0.5f)
						{
							float origW = c->measuredSize.x;
							c->measureConstrainedW(targetW, innerW, innerH);
							c->measuredSize.x = origW;
						}
						float mt = cst.margin.top.resolveV(innerW, innerH, vp);
						float mb = cst.margin.bottom.resolveV(innerW, innerH, vp);
						line.maxLineH = std::max(line.maxLineH, c->measuredSize.y + mt + mb);
					}
				}
				maxLineW = std::max(maxLineW, line.curX);
				if (li > 0)
					totalY += gapY;
				totalY += line.maxLineH;
			}
			contentSize.x = maxLineW;
			contentSize.y = totalY;
		}
		else if (getEffectiveLayoutType() == LayoutType::Horizontal)
		{
			float fixedMainSize = 0.0f;
			float maxCrossSize = 0.0f;
			float totalGrow = 0.0f;
			int visibleChildren = 0;

			for (auto &c : children)
			{
				if (!c->isVisible())
					continue;
				c->initStyleIfNeeded();
				if (c->internal_.pendingTransition)
					c->style_.currentStyle = c->style_.resolveFor(*c);

				const auto &cst = c->getStyle();
				if (cst.position == Position::Absolute || c->isPortal())
				{
					c->measure(innerW, innerH);
					continue;
				}
				visibleChildren++;
				if (cst.grow > 0.0f && cst.width.isAuto() && innerW < 1e8f)
				{
					totalGrow += cst.grow;
				}
				else
				{
					Vec2 cs = c->measure(innerW, innerH);
					float ml = cst.margin.left.resolveH(innerW, innerH, vp);
					float mr = cst.margin.right.resolveH(innerW, innerH, vp);
					float mt = cst.margin.top.resolveV(innerW, innerH, vp);
					float mb = cst.margin.bottom.resolveV(innerW, innerH, vp);
					fixedMainSize += cs.x + ml + mr;
					maxCrossSize = std::max(maxCrossSize, cs.y + mt + mb);
				}
			}

			float totalMainSize = fixedMainSize;
			float totalGaps = (visibleChildren > 1) ? gapX * (visibleChildren - 1) : 0.0f;
			float remW = std::max(0.0f, innerW - fixedMainSize - totalGaps);

			if (totalGrow > 0.0f)
			{
				for (auto &c : children)
				{
					if (!c->isVisible())
						continue;
					const auto &cst = c->getStyle();
					if (cst.position == Position::Absolute || c->isPortal())
						continue;
					if (cst.grow > 0.0f && cst.width.isAuto() && innerW < 1e8f)
					{
						float ml = cst.margin.left.resolveH(innerW, innerH, vp);
						float mr = cst.margin.right.resolveH(innerW, innerH, vp);
						float mt = cst.margin.top.resolveV(innerW, innerH, vp);
						float mb = cst.margin.bottom.resolveV(innerW, innerH, vp);
						float shareW = remW * (cst.grow / totalGrow);
						float childAvailW = std::max(0.0f, shareW - ml - mr);
						Vec2 cs = c->measure(childAvailW, innerH);
						totalMainSize += cs.x + ml + mr;
						maxCrossSize = std::max(maxCrossSize, cs.y + mt + mb);
					}
				}
			}

			if (innerW < 1e8f && visibleChildren > 0)
			{
				std::vector<FlexItem> flexItems;
				flexItems.reserve(visibleChildren);
				float totalMarginsX = 0.0f;
				float totalBaseMain = 0.0f;

				for (auto &c : children)
				{
					if (!c->isVisible())
						continue;
					const auto &cst = c->getStyle();
					if (cst.position == Position::Absolute || c->isPortal())
						continue;

					float ml = cst.margin.left.isAuto() ? 0.0f : cst.margin.left.resolveH(innerW, innerH, vp);
					float mr = cst.margin.right.isAuto() ? 0.0f : cst.margin.right.resolveH(innerW, innerH, vp);
					float baseW = cst.flexBasis.isAuto() ? c->measuredSize.x : cst.flexBasis.resolveH(innerW, innerH, vp);
					float minW = resolveFlexMin(cst, false, c->measuredSize.x, innerW, innerH, vp);
					float maxW = cst.maxWidth.isAuto() ? 1e9f : cst.maxWidth.resolveH(innerW, innerH, vp);

					flexItems.push_back({baseW, minW, maxW, cst.grow, cst.shrink});
					totalMarginsX += ml + mr;
					totalBaseMain += baseW + ml + mr;
				}

				if (totalBaseMain + totalGaps > innerW + 0.5f)
				{
					float availMain = innerW - totalMarginsX - totalGaps;
					std::vector<float> shrunkWidths = resolveFlexSizes(flexItems, availMain);

					bool anyResized = false;
					size_t flowIdx = 0;
					for (auto &c : children)
					{
						if (!c->isVisible())
							continue;
						const auto &cst = c->getStyle();
						if (cst.position == Position::Absolute || c->isPortal())
							continue;

						float targetW = shrunkWidths[flowIdx++];
						if (targetW < c->measuredSize.x - 0.5f)
						{
							c->measureConstrainedW(targetW, innerW, innerH);
							anyResized = true;
						}
					}

					if (anyResized)
					{
						totalMainSize = 0.0f;
						maxCrossSize = 0.0f;
						for (auto &c : children)
						{
							if (!c->isVisible())
								continue;
							const auto &cst = c->getStyle();
							if (cst.position == Position::Absolute || c->isPortal())
								continue;

							float ml = cst.margin.left.isAuto() ? 0.0f : cst.margin.left.resolveH(innerW, innerH, vp);
							float mr = cst.margin.right.isAuto() ? 0.0f : cst.margin.right.resolveH(innerW, innerH, vp);
							float mt = cst.margin.top.isAuto() ? 0.0f : cst.margin.top.resolveV(innerW, innerH, vp);
							float mb = cst.margin.bottom.isAuto() ? 0.0f : cst.margin.bottom.resolveV(innerW, innerH, vp);
							totalMainSize += c->measuredSize.x + ml + mr;
							maxCrossSize = std::max(maxCrossSize, c->measuredSize.y + mt + mb);
						}
					}
				}
			}

			totalMainSize += totalGaps;
			contentSize.x = std::max(contentSize.x, totalMainSize);
			contentSize.y = std::max(contentSize.y, maxCrossSize);
		}
		else
		{
			float totalMainSize = 0.0f;
			float maxCrossSize = 0.0f;
			int visibleChildren = 0;
			for (auto &c : children)
			{
				if (!c->isVisible())
					continue;
				Vec2 cs = c->measure(innerW, innerH);
				if (c->getStyle().position == Position::Absolute || c->isPortal())
					continue;
				const auto &cst = c->getStyle();
				float ml = cst.margin.left.resolveH(innerW, innerH, vp);
				float mr = cst.margin.right.resolveH(innerW, innerH, vp);
				float mt = cst.margin.top.resolveV(innerW, innerH, vp);
				float mb = cst.margin.bottom.resolveV(innerW, innerH, vp);
				float childTotalW = cs.x + ml + mr;
				float childTotalH = cs.y + mt + mb;
				if (getEffectiveLayoutType() == LayoutType::Vertical)
				{
					totalMainSize += childTotalH;
					maxCrossSize = std::max(maxCrossSize, childTotalW);
				}
				else if (getEffectiveLayoutType() == LayoutType::Stack)
				{
					contentSize.x = std::max(contentSize.x, childTotalW);
					contentSize.y = std::max(contentSize.y, childTotalH);
				}
				visibleChildren++;
			}
			if (getEffectiveLayoutType() == LayoutType::Vertical)
			{
				if (visibleChildren > 1)
					totalMainSize += gapY * (visibleChildren - 1);
				contentSize.x = std::max(contentSize.x, maxCrossSize);
				contentSize.y = std::max(contentSize.y, totalMainSize);
			}
		}

		scroll_.contentSize = contentSize;
		scroll_.measuredGutter = gutter;

		float finalW = effectiveAutoW
						   ? (forcedW ? std::min(availW, contentSize.x + pl + pr + bwl + bwr + gutter.x)
									  : (contentSize.x + pl + pr + bwl + bwr + gutter.x))
						   : availW;
		float finalH = calcStyle.height.isAuto()
						   ? (contentSize.y + pt + pb + bwt + bwb + gutter.y)
						   : availH;

		float minW = (calcStyle.minWidth.isAuto() ||
					  (intrinsicPass && valueDependsOnParentW(calcStyle.minWidth, parent_h, vp)))
						 ? 0.0f
						 : calcStyle.minWidth.resolveH(parent_w, parent_h, vp);
		float maxW = calcStyle.maxWidth.isAuto() ? 1e9f : calcStyle.maxWidth.resolveH(parent_w, parent_h, vp);
		float minH = calcStyle.minHeight.isAuto() ? 0.0f : calcStyle.minHeight.resolveV(parent_w, parent_h, vp);
		float maxH = calcStyle.maxHeight.isAuto() ? 1e9f : calcStyle.maxHeight.resolveV(parent_w, parent_h, vp);

		float clampedW = forcedW
							 ? clampSafe(finalW, minW, std::min(availW, maxW))
							 : clampSafe(finalW, minW, maxW);
		measuredSize = {clampedW, clampSafe(finalH, minH, maxH)};
		return measuredSize;
	}

	void Layout::arrange(Rect space)
	{
		if (!config.visible)
		{
			rect = {0.0f, 0.0f, 0.0f, 0.0f};
			return;
		}
		const bool rectChanged = (space.x != rect.x || space.y != rect.y ||
								  space.width != rect.width || space.height != rect.height);
		rect = space;

		if (isScrollContainer() && getEffectiveLayoutType() != LayoutType::Stack)
		{
			const bool full = scroll_.needsFullArrange(*this, rectChanged);
			if (full)
			{
				Rect arrangeSpace = scroll_.computeArrangeSpace(*this, space);
				arrangeInto(arrangeSpace);
				scroll_.arrangeInitialized = true;
				scroll_.appliedOffset = {0.0f, 0.0f};
				scroll_.updateMaxScroll(*this, space);
				for (int pass = 0; pass < 2 && scroll_.syncGutter(*this); ++pass)
				{
					arrangeSpace = scroll_.computeArrangeSpace(*this, space);
					arrangeInto(arrangeSpace);
					scroll_.updateMaxScroll(*this, space);
				}
				scroll_.applyOffsetDelta(*this);
			}
			else
			{
				scroll_.updateMaxScroll(*this, space);
				bool gutterChanged = false;
				for (int pass = 0; pass < 2 && scroll_.syncGutter(*this); ++pass)
				{
					gutterChanged = true;
					Rect arrangeSpace = scroll_.computeArrangeSpace(*this, space);
					arrangeInto(arrangeSpace);
					scroll_.appliedOffset = {0.0f, 0.0f};
					scroll_.updateMaxScroll(*this, space);
				}
				scroll_.applyOffsetDelta(*this);

				if (!gutterChanged)
				{

					auto syncNestedScrolls = [](auto &self, Layout &node) -> void
					{
						for (auto &c : node.children)
						{
							if (!c || c->isPortal())
								continue;
							if (c->isScrollContainer() && c->getEffectiveLayoutType() != LayoutType::Stack)
							{
								c->arrange(c->rect);
								continue;
							}
							self(self, *c);
						}
					};
					syncNestedScrolls(syncNestedScrolls, *this);
				}
			}
		}
		else
		{
			arrangeInto(space);
			scroll_.arrangeInitialized = true;
		}

		onLayout();
	}

	void Layout::translateSubtree(float dx, float dy)
	{
		for (auto &c : children)
		{
			if (c->isPortal())
				continue;
			c->rect.x += dx;
			c->rect.y += dy;
			c->translateSubtree(dx, dy);
		}
	}

	void Layout::arrangeInto(Rect space)
	{
		const Vec2 vp = viewportSize();
		float pl = style_.currentStyle.padding.left.resolveH(space.width, space.height, vp);
		float pr = style_.currentStyle.padding.right.resolveH(space.width, space.height, vp);
		float pt = style_.currentStyle.padding.top.resolveV(space.width, space.height, vp);
		float pb = style_.currentStyle.padding.bottom.resolveV(space.width, space.height, vp);
		const auto &bws = style_.currentStyle.borderWidth;
		float bwl = bws.left.resolveH(space.width, space.height, vp);
		float bwr = bws.right.resolveH(space.width, space.height, vp);
		float bwt = bws.top.resolveV(space.width, space.height, vp);
		float bwb = bws.bottom.resolveV(space.width, space.height, vp);

		const LayoutType effType = getEffectiveLayoutType();
		const Vec2 gutter = scroll_.reservedGutter(style_.currentStyle, effType);

		Rect inner = {
			space.x + pl + bwl,
			space.y + pt + bwt,
			std::max(0.0f, space.width - pl - pr - bwl - bwr - gutter.x),
			std::max(0.0f, space.height - pt - pb - bwt - bwb - gutter.y)};

		float gapX = style_.currentStyle.columnGap.isAuto()
						 ? style_.currentStyle.gap.resolveH(inner.width, inner.height, vp)
						 : style_.currentStyle.columnGap.resolveH(inner.width, inner.height, vp);
		float gapY = style_.currentStyle.rowGap.isAuto()
						 ? style_.currentStyle.gap.resolveV(inner.width, inner.height, vp)
						 : style_.currentStyle.rowGap.resolveV(inner.width, inner.height, vp);

		arrangeAbsoluteAndPortals(inner);

		if (effType == LayoutType::Grid)
			arrangeGridFlow(inner, gapX, gapY);
		else if (effType == LayoutType::Vertical)
			arrangeVerticalFlow(inner, gapY);
		else if (effType == LayoutType::Horizontal)
		{
			if (style_.currentStyle.wrap)
				arrangeWrapFlow(inner, gapX, gapY);
			else
				arrangeHorizontalFlow(inner, gapX);
		}
		else if (effType == LayoutType::Stack)
			arrangeStackFlow(inner);
	}

	float Layout::clampSafe(float v, float lo, float hi)
	{
		if (hi < lo)
			return hi;
		return std::clamp(v, lo, hi);
	}

	void Layout::arrangeAbsoluteAndPortals(const Rect &inner)
	{
		for (auto &c : children)
		{
			if (!c->isVisible())
				continue;
			const auto &cst = c->getStyle();
			if (c->isPortal())
			{
				c->arrange({inner.x, inner.y, c->measuredSize.x, c->measuredSize.y});
				continue;
			}
			if (cst.position == Position::Absolute)
				arrangeAbsolute(c.get(), cst, inner);
		}
	}

	void Layout::arrangeAbsolute(Layout *c, const ComputedStyle &cst, const Rect &in)
	{
		const Vec2 vp = viewportSize();
		float ml = cst.margin.left.resolveH(in.width, in.height, vp);
		float mr = cst.margin.right.resolveH(in.width, in.height, vp);
		float mt = cst.margin.top.resolveV(in.width, in.height, vp);
		float mb = cst.margin.bottom.resolveV(in.width, in.height, vp);

		bool hasL = !cst.left.isAuto();
		bool hasR = !cst.right.isAuto();
		bool hasT = !cst.top.isAuto();
		bool hasB = !cst.bottom.isAuto();

		float w = c->measuredSize.x;
		float h = c->measuredSize.y;
		float x, y;

		if (hasL && hasR && cst.width.isAuto())
		{
			float L = cst.left.resolveH(in.width, in.height, vp);
			float R = cst.right.resolveH(in.width, in.height, vp);
			w = std::max(0.0f, in.width - L - R - ml - mr);
			x = in.x + L + ml;
		}
		else if (hasL)
		{
			x = in.x + cst.left.resolveH(in.width, in.height, vp) + ml;
		}
		else if (hasR)
		{
			x = in.x + in.width - w - cst.right.resolveH(in.width, in.height, vp) - mr;
		}
		else
		{
			x = in.x + ml;
		}

		if (hasT && hasB && cst.height.isAuto())
		{
			float T = cst.top.resolveV(in.width, in.height, vp);
			float B = cst.bottom.resolveV(in.width, in.height, vp);
			h = std::max(0.0f, in.height - T - B - mt - mb);
			y = in.y + T + mt;
		}
		else if (hasT)
		{
			y = in.y + cst.top.resolveV(in.width, in.height, vp) + mt;
		}
		else if (hasB)
		{
			y = in.y + in.height - h - cst.bottom.resolveV(in.width, in.height, vp) - mb;
		}
		else
		{
			y = in.y + mt;
		}

		c->arrange({x, y, w, h});
	}

	void Layout::arrangeVerticalFlow(const Rect &inner, float gapY)
	{
		std::vector<FlexItem> flexItems;
		flexItems.reserve(children.size());

		float totalMarginsY = 0.0f;
		float totalGrow = 0.0f;
		int visibleChildren = 0;
		int totalAutoY = 0;

		const bool rtl = (style_.currentStyle.dir == TextDirection::RTL);

		const Vec2 vp = viewportSize();

		for (auto &c : children)
		{
			if (!c->isVisible())
				continue;
			const auto &cst = c->getStyle();
			if (cst.position == Position::Absolute || c->isPortal())
				continue;

			float mt = cst.margin.top.isAuto() ? 0.0f : cst.margin.top.resolveV(inner.width, inner.height, vp);
			float mb = cst.margin.bottom.isAuto() ? 0.0f : cst.margin.bottom.resolveV(inner.width, inner.height, vp);

			if (cst.margin.top.isAuto())
				totalAutoY++;
			if (cst.margin.bottom.isAuto())
				totalAutoY++;

			float baseH = cst.flexBasis.isAuto() ? c->measuredSize.y : cst.flexBasis.resolveV(inner.width, inner.height, vp);
			float minH = resolveFlexMin(cst, true, c->measuredSize.y, inner.width, inner.height, vp);
			float maxH = cst.maxHeight.isAuto() ? 1e9f : cst.maxHeight.resolveV(inner.width, inner.height, vp);

			flexItems.push_back({baseH, minH, maxH, cst.grow, cst.shrink});
			totalMarginsY += mt + mb;
			totalGrow += cst.grow;
			visibleChildren++;
		}

		float totalGaps = (visibleChildren > 1) ? gapY * (visibleChildren - 1) : 0.0f;
		float availMain = inner.height - totalMarginsY - totalGaps;
		std::vector<float> finalHeights = resolveFlexSizes(flexItems, availMain);

		float actualUsedHeight = totalMarginsY + totalGaps;
		for (float h : finalHeights)
			actualUsedHeight += h;

		float freeSpace = inner.height - actualUsedHeight;
		float startY = inner.y;
		float extraGap = 0.0f;
		float autoMarginYSize = 0.0f;

		if (freeSpace > 0.0f && totalGrow <= 0.0f && visibleChildren > 0)
		{
			if (totalAutoY > 0)
			{
				autoMarginYSize = freeSpace / totalAutoY;
			}
			else
			{
				switch (style_.currentStyle.justify)
				{
				case Justify::Center:
					startY += freeSpace * 0.5f;
					break;
				case Justify::End:
					startY += freeSpace;
					break;
				case Justify::SpaceBetween:
					if (visibleChildren > 1)
						extraGap = freeSpace / (visibleChildren - 1);
					break;
				default:
					break;
				}
			}
		}

		float curY = startY;
		size_t flowIdx = 0;
		for (auto &c : children)
		{
			if (!c->isVisible())
				continue;
			const auto &cst = c->getStyle();
			if (cst.position == Position::Absolute || c->isPortal())
				continue;

			float ml = cst.margin.left.isAuto() ? 0.0f : cst.margin.left.resolveH(inner.width, inner.height, vp);
			float mr = cst.margin.right.isAuto() ? 0.0f : cst.margin.right.resolveH(inner.width, inner.height, vp);
			float mt = (cst.margin.top.isAuto() ? autoMarginYSize : cst.margin.top.resolveV(inner.width, inner.height, vp));
			float mb = (cst.margin.bottom.isAuto() ? autoMarginYSize : cst.margin.bottom.resolveV(inner.width, inner.height, vp));

			float ch = finalHeights[flowIdx++];
			float minW = cst.minWidth.isAuto() ? 0.0f : cst.minWidth.resolveH(inner.width, inner.height, vp);
			float maxW = cst.maxWidth.isAuto() ? 1e9f : cst.maxWidth.resolveH(inner.width, inner.height, vp);
			float cw = cst.width.isAuto()
						   ? c->measuredSize.x
						   : clampSafe(cst.width.resolveH(inner.width, inner.height, vp), minW, maxW);

			int autoX = (cst.margin.left.isAuto() ? 1 : 0) + (cst.margin.right.isAuto() ? 1 : 0);
			float freeW = std::max(0.0f, inner.width - cw - ml - mr);
			if (autoX > 0 && freeW > 0.0f)
			{
				if (cst.margin.left.isAuto())
					ml += freeW / autoX;
				if (cst.margin.right.isAuto())
					mr += freeW / autoX;
			}

			float availW = std::max(0.0f, inner.width - ml - mr);
			cw = clampSafe(cw, minW, std::min(availW, maxW));

			float cx = inner.x + ml;
			Align aH = (autoX > 0) ? Align::Start : ((cst.alignH == Align::Auto) ? style_.currentStyle.alignItems : cst.alignH);

			if (aH == Align::Stretch && cst.width.isAuto())
				cw = clampSafe(availW, minW, std::min(availW, maxW));
			else if (aH == Align::Center)
				cx += (availW - cw) * 0.5f;
			else if (autoX == 0 && ((!rtl && aH == Align::End) || (rtl && aH == Align::Start)))
				cx += availW - cw;

			c->arrange({cx, curY + mt, cw, ch});
			curY += mt + ch + mb + gapY + extraGap;
		}
	}

	void Layout::arrangeHorizontalFlow(const Rect &inner, float gapX)
	{
		std::vector<FlexItem> flexItems;
		flexItems.reserve(children.size());

		float totalMarginsX = 0.0f;
		float totalGrow = 0.0f;
		int visibleChildren = 0;
		int totalAutoX = 0;
		const Vec2 vp = viewportSize();

		for (auto &c : children)
		{
			if (!c->isVisible())
				continue;
			const auto &cst = c->getStyle();
			if (cst.position == Position::Absolute || c->isPortal())
				continue;

			float ml = cst.margin.left.isAuto() ? 0.0f : cst.margin.left.resolveH(inner.width, inner.height, vp);
			float mr = cst.margin.right.isAuto() ? 0.0f : cst.margin.right.resolveH(inner.width, inner.height, vp);

			if (cst.margin.left.isAuto())
				totalAutoX++;
			if (cst.margin.right.isAuto())
				totalAutoX++;

			float baseW = cst.flexBasis.isAuto() ? c->measuredSize.x : cst.flexBasis.resolveH(inner.width, inner.height, vp);
			float minW = resolveFlexMin(cst, false, c->measuredSize.x, inner.width, inner.height, vp);
			float maxW = cst.maxWidth.isAuto() ? 1e9f : cst.maxWidth.resolveH(inner.width, inner.height, vp);

			flexItems.push_back({baseW, minW, maxW, cst.grow, cst.shrink});
			totalMarginsX += ml + mr;
			totalGrow += cst.grow;
			visibleChildren++;
		}

		float totalGaps = (visibleChildren > 1) ? gapX * (visibleChildren - 1) : 0.0f;
		float availMain = inner.width - totalMarginsX - totalGaps;
		std::vector<float> finalWidths = resolveFlexSizes(flexItems, availMain);

		float actualUsedWidth = totalMarginsX + totalGaps;
		for (float w : finalWidths)
			actualUsedWidth += w;

		float finalFreeSpace = inner.width - actualUsedWidth;
		const bool rtl = (style_.currentStyle.dir == TextDirection::RTL);
		float startX = rtl ? (inner.x + inner.width) : inner.x;
		float extraGap = 0.0f;
		float autoMarginXSize = 0.0f;

		if (finalFreeSpace > 0.0f && totalGrow <= 0.0f && visibleChildren > 0)
		{
			if (totalAutoX > 0)
			{
				autoMarginXSize = finalFreeSpace / totalAutoX;
			}
			else
			{
				switch (style_.currentStyle.justify)
				{
				case Justify::Center:
					startX += rtl ? (-finalFreeSpace * 0.5f) : (finalFreeSpace * 0.5f);
					break;
				case Justify::End:
					startX += rtl ? (-finalFreeSpace) : finalFreeSpace;
					break;
				case Justify::SpaceBetween:
					if (visibleChildren > 1)
						extraGap = finalFreeSpace / (visibleChildren - 1);
					break;
				default:
					break;
				}
			}
		}

		float curX = startX;
		size_t flowIdx = 0;

		for (auto &c : children)
		{
			const auto &cst = c->getStyle();
			if (!c->isVisible() || cst.position == Position::Absolute || c->isPortal())
				continue;

			float ml = cst.margin.left.isAuto() ? autoMarginXSize : cst.margin.left.resolveH(inner.width, inner.height, vp);
			float mr = cst.margin.right.isAuto() ? autoMarginXSize : cst.margin.right.resolveH(inner.width, inner.height, vp);
			float mt = cst.margin.top.isAuto() ? 0.0f : cst.margin.top.resolveV(inner.width, inner.height, vp);
			float mb = cst.margin.bottom.isAuto() ? 0.0f : cst.margin.bottom.resolveV(inner.width, inner.height, vp);

			float cw = finalWidths[flowIdx++];
			float minH = cst.minHeight.isAuto() ? 0.0f : cst.minHeight.resolveV(inner.width, inner.height, vp);
			float maxH = cst.maxHeight.isAuto() ? 1e9f : cst.maxHeight.resolveV(inner.width, inner.height, vp);
			float ch = cst.height.isAuto()
						   ? c->measuredSize.y
						   : clampSafe(cst.height.resolveV(inner.width, inner.height, vp), minH, maxH);

			int autoY = (cst.margin.top.isAuto() ? 1 : 0) + (cst.margin.bottom.isAuto() ? 1 : 0);
			float freeH = std::max(0.0f, inner.height - ch - mt - mb);
			if (autoY > 0 && freeH > 0.0f)
			{
				if (cst.margin.top.isAuto())
					mt += freeH / autoY;
				if (cst.margin.bottom.isAuto())
					mb += freeH / autoY;
			}

			float availH = std::max(0.0f, inner.height - mt - mb);
			ch = clampSafe(ch, minH, std::min(availH, maxH));

			float cy = inner.y + mt;
			Align aV = (autoY > 0) ? Align::Start : ((cst.alignV == Align::Auto) ? style_.currentStyle.alignItems : cst.alignV);
			if (aV == Align::Stretch && cst.height.isAuto())
				ch = clampSafe(availH, minH, std::min(availH, maxH));
			else if (aV == Align::Center)
				cy += (availH - ch) * 0.5f;
			else if (aV == Align::End)
				cy += availH - ch;

			if (rtl)
			{
				curX -= mr + cw;
				c->arrange({curX, cy, cw, ch});
				curX -= ml + gapX + extraGap;
			}
			else
			{
				c->arrange({curX + ml, cy, cw, ch});
				curX += ml + cw + mr + gapX + extraGap;
			}
		}
	}

	void Layout::arrangeStackFlow(const Rect &inner)
	{
		const bool rtl = (style_.currentStyle.dir == TextDirection::RTL);
		const Vec2 vp = viewportSize();
		for (auto &c : children)
		{
			if (!c->isVisible())
				continue;
			const auto &cst = c->getStyle();
			if (cst.position == Position::Absolute || c->isPortal())
				continue;

			float ml = cst.margin.left.isAuto() ? 0.0f : cst.margin.left.resolveH(inner.width, inner.height, vp);
			float mr = cst.margin.right.isAuto() ? 0.0f : cst.margin.right.resolveH(inner.width, inner.height, vp);
			float mt = cst.margin.top.isAuto() ? 0.0f : cst.margin.top.resolveV(inner.width, inner.height, vp);
			float mb = cst.margin.bottom.isAuto() ? 0.0f : cst.margin.bottom.resolveV(inner.width, inner.height, vp);

			float availW = std::max(0.0f, inner.width - ml - mr);
			float availH = std::max(0.0f, inner.height - mt - mb);

			float minW = cst.minWidth.isAuto() ? 0.0f : cst.minWidth.resolveH(inner.width, inner.height, vp);
			float maxW = cst.maxWidth.isAuto() ? 1e9f : cst.maxWidth.resolveH(inner.width, inner.height, vp);
			float minH = cst.minHeight.isAuto() ? 0.0f : cst.minHeight.resolveV(inner.width, inner.height, vp);
			float maxH = cst.maxHeight.isAuto() ? 1e9f : cst.maxHeight.resolveV(inner.width, inner.height, vp);

			float rawW = cst.width.isAuto()
							 ? c->measuredSize.x
							 : cst.width.resolveH(inner.width, inner.height, vp);
			float rawH = cst.height.isAuto()
							 ? c->measuredSize.y
							 : cst.height.resolveV(inner.width, inner.height, vp);
			float cw = clampSafe(rawW, minW, std::min(availW, maxW));
			float ch = clampSafe(rawH, minH, std::min(availH, maxH));

			int autoX = (cst.margin.left.isAuto() ? 1 : 0) + (cst.margin.right.isAuto() ? 1 : 0);
			int autoY = (cst.margin.top.isAuto() ? 1 : 0) + (cst.margin.bottom.isAuto() ? 1 : 0);

			float freeW = std::max(0.0f, inner.width - cw - ml - mr);
			float freeH = std::max(0.0f, inner.height - ch - mt - mb);

			if (autoX > 0 && freeW > 0.0f)
			{
				if (cst.margin.left.isAuto())
					ml += freeW / autoX;
				if (cst.margin.right.isAuto())
					mr += freeW / autoX;
			}
			if (autoY > 0 && freeH > 0.0f)
			{
				if (cst.margin.top.isAuto())
					mt += freeH / autoY;
				if (cst.margin.bottom.isAuto())
					mb += freeH / autoY;
			}

			float cx = inner.x + ml;
			float cy = inner.y + mt;

			Align aH = (autoX > 0) ? Align::Start : ((cst.alignH == Align::Auto) ? style_.currentStyle.alignItems : cst.alignH);
			Align aV = (autoY > 0) ? Align::Start : ((cst.alignV == Align::Auto) ? style_.currentStyle.alignItems : cst.alignV);

			if (aH == Align::Stretch && cst.width.isAuto())
				cw = clampSafe(availW, minW, std::min(availW, maxW));
			else if (aH == Align::Center)
				cx += (availW - cw) * 0.5f;
			else if (autoX == 0 && ((!rtl && aH == Align::End) || (rtl && aH == Align::Start)))
				cx += availW - cw;

			if (aV == Align::Stretch && cst.height.isAuto())
				ch = clampSafe(availH, minH, std::min(availH, maxH));
			else if (aV == Align::Center)
				cy += (availH - ch) * 0.5f;
			else if (aV == Align::End)
				cy += availH - ch;

			c->arrange({cx, cy, cw, ch});
		}
	}

	void Layout::arrangeGridFlow(const Rect &inner, float gapX, float gapY)
	{
		std::vector<Layout *> flowChildren;
		flowChildren.reserve(children.size());
		for (auto &c : children)
		{
			if (!c->isVisible())
				continue;
			const auto &cst = c->getStyle();
			if (cst.position == Position::Absolute || c->isPortal())
				continue;
			flowChildren.push_back(c.get());
		}
		if (flowChildren.empty())
			return;

		const Vec2 vp = viewportSize();
		const bool definiteW = (inner.width < 1e8f);
		const bool definiteH = (inner.height < 1e8f);

		GridSolution sol = solveGridLayout(
			flowChildren, style_.currentStyle, inner.width, inner.height,
			gapX, gapY, definiteW, definiteH, vp, Layout::clampSafe);

		const size_t colCount = sol.colWidths.size();
		const size_t rowCount = sol.rowHeights.size();
		if (colCount == 0 || rowCount == 0)
			return;

		const bool rtl = (style_.currentStyle.dir == TextDirection::RTL);
		std::vector<float> colX(colCount, inner.x);
		if (rtl)
		{
			float curX = inner.x + inner.width;
			for (size_t c = 0; c < colCount; ++c)
			{
				curX -= sol.colWidths[c];
				colX[c] = curX;
				curX -= gapX;
			}
		}
		else
		{
			float curX = inner.x;
			for (size_t c = 0; c < colCount; ++c)
			{
				colX[c] = curX;
				curX += sol.colWidths[c] + gapX;
			}
		}

		std::vector<float> rowY(rowCount, inner.y);
		{
			float curY = inner.y;
			for (size_t r = 0; r < rowCount; ++r)
			{
				rowY[r] = curY;
				curY += sol.rowHeights[r] + gapY;
			}
		}

		for (const auto &it : sol.items)
		{
			Layout *c = it.node;
			const auto &cst = c->getStyle();

			float cellW = (it.colSpan > 1) ? gapX * static_cast<float>(it.colSpan - 1) : 0.0f;
			for (size_t ci = it.col; ci < it.col + it.colSpan; ++ci)
				cellW += sol.colWidths[ci];

			float cellH = (it.rowSpan > 1) ? gapY * static_cast<float>(it.rowSpan - 1) : 0.0f;
			for (size_t ri = it.row; ri < it.row + it.rowSpan; ++ri)
				cellH += sol.rowHeights[ri];

			const float cellX = rtl ? colX[it.col + it.colSpan - 1] : colX[it.col];
			const float cellY = rowY[it.row];

			float ml = cst.margin.left.isAuto() ? 0.0f : cst.margin.left.resolveH(cellW, cellH, vp);
			float mr = cst.margin.right.isAuto() ? 0.0f : cst.margin.right.resolveH(cellW, cellH, vp);
			float mt = cst.margin.top.isAuto() ? 0.0f : cst.margin.top.resolveV(cellW, cellH, vp);
			float mb = cst.margin.bottom.isAuto() ? 0.0f : cst.margin.bottom.resolveV(cellW, cellH, vp);

			float availW = std::max(0.0f, cellW - ml - mr);
			float availH = std::max(0.0f, cellH - mt - mb);

			float minW = cst.minWidth.isAuto() ? 0.0f : cst.minWidth.resolveH(cellW, cellH, vp);
			float maxW = cst.maxWidth.isAuto() ? 1e9f : cst.maxWidth.resolveH(cellW, cellH, vp);
			float minH = cst.minHeight.isAuto() ? 0.0f : cst.minHeight.resolveV(cellW, cellH, vp);
			float maxH = cst.maxHeight.isAuto() ? 1e9f : cst.maxHeight.resolveV(cellW, cellH, vp);

			float rawW = cst.width.isAuto()
							 ? c->measuredSize.x
							 : cst.width.resolveH(cellW, cellH, vp);
			float rawH = cst.height.isAuto()
							 ? c->measuredSize.y
							 : cst.height.resolveV(cellW, cellH, vp);
			float cw = clampSafe(rawW, minW, std::min(availW, maxW));
			float ch = clampSafe(rawH, minH, std::min(availH, maxH));

			float cx = cellX + ml;
			float cy = cellY + mt;

			Align aH = (cst.alignH == Align::Auto) ? style_.currentStyle.alignItems : cst.alignH;
			Align aV = (cst.alignV == Align::Auto) ? style_.currentStyle.alignItems : cst.alignV;

			if (aH == Align::Stretch && cst.width.isAuto())
				cw = clampSafe(availW, minW, std::min(availW, maxW));
			else if (aH == Align::Center)
				cx += (availW - cw) * 0.5f;
			else if ((!rtl && aH == Align::End) || (rtl && aH == Align::Start))
				cx += availW - cw;

			if (aV == Align::Stretch && cst.height.isAuto())
				ch = clampSafe(availH, minH, std::min(availH, maxH));
			else if (aV == Align::Center)
				cy += (availH - ch) * 0.5f;
			else if (aV == Align::End)
				cy += availH - ch;

			c->arrange({cx, cy, cw, ch});
		}
	}

	Layout *Layout::hitTest(Vec2 p, bool ancestorBlocked, const Rect *clipLocal)
	{
		if (ancestorBlocked || !config.enabled || !config.visible)
			return nullptr;

		if (clipLocal && !clipLocal->contains(p))
			return nullptr;

		if (!hasParent())
		{
			if (auto *ctx = context())
			{
				for (auto it = ctx->activePortals.rbegin();
					 it != ctx->activePortals.rend(); ++it)
				{
					auto sp = it->lock();
					if (!sp)
						continue;
					bool wasPortal = sp->isPortal();
					sp->setPortal(false);
					Layout *hit = sp->hitTest(p, false, nullptr);
					sp->setPortal(wasPortal);
					if (hit)
						return hit;
				}
			}
		}
		if (config.portal)
			return nullptr;

		Transform2D tr = currentTransform(style_.currentStyle);
		Vec2 pChildren = applyInverseTransform(tr, p);

		const bool needsClip =
			style_.currentStyle.overflowX != Overflow::Visible ||
			style_.currentStyle.overflowY != Overflow::Visible;

		Rect newClipStorage;
		const Rect *newClip = clipLocal;
		const Vec2 vp = viewportSize();
		if (needsClip)
		{
			if (clipLocal)
				newClipStorage = intersectRect(*clipLocal, rect);
			else if (vp.x > 0.0f && vp.y > 0.0f)
				newClipStorage = intersectRect(Rect{0, 0, vp.x, vp.y}, rect);
			else
				newClipStorage = rect;
			newClip = &newClipStorage;
		}

		std::vector<Layout *> negZ, normalFlow, posZ;
		for (auto &child : children)
		{
			if (child->isStackingContext())
			{
				if (child->getZIndex() < 0)
					negZ.push_back(child.get());
				else
					posZ.push_back(child.get());
			}
			else
			{
				normalFlow.push_back(child.get());
			}
		}
		auto sortByZ = [](Layout *a, Layout *b)
		{ return a->getZIndex() < b->getZIndex(); };
		std::stable_sort(negZ.begin(), negZ.end(), sortByZ);
		std::stable_sort(posZ.begin(), posZ.end(), sortByZ);

		for (auto it = posZ.rbegin(); it != posZ.rend(); ++it)
			if (Layout *hit = (*it)->hitTest(pChildren, false, newClip))
				return hit;
		for (auto it = normalFlow.rbegin(); it != normalFlow.rend(); ++it)
			if (Layout *hit = (*it)->hitTest(pChildren, false, newClip))
				return hit;
		for (auto it = negZ.rbegin(); it != negZ.rend(); ++it)
			if (Layout *hit = (*it)->hitTest(pChildren, false, newClip))
				return hit;

		if (rect.width > 0 && rect.height > 0 &&
			rect.contains(p) &&
			(config.interactive || config.blocksRaycast))
		{
			return this;
		}
		return nullptr;
	}

	Layout *Layout::hitTestDroppable(Vec2 p,
									 const DragPayload &payload,
									 const Layout *excludeSource,
									 const Layout *excludeGhost,
									 const Rect *clipLocal)
	{
		if (!config.enabled || !config.visible)
			return nullptr;
		if (this == excludeSource || this == excludeGhost)
			return nullptr;
		if (clipLocal && !clipLocal->contains(p))
			return nullptr;

		if (!hasParent())
		{
			if (auto *ctx = context())
			{
				for (auto it = ctx->activePortals.rbegin();
					 it != ctx->activePortals.rend(); ++it)
				{
					auto sp = it->lock();
					if (!sp || sp.get() == excludeSource || sp.get() == excludeGhost)
						continue;
					bool wasPortal = sp->isPortal();
					sp->setPortal(false);
					Layout *hit = sp->hitTestDroppable(p, payload, excludeSource, excludeGhost, nullptr);
					sp->setPortal(wasPortal);
					if (hit)
						return hit;
				}
			}
		}
		if (config.portal)
			return nullptr;

		Transform2D tr = currentTransform(style_.currentStyle);
		Vec2 pChildren = applyInverseTransform(tr, p);

		const bool needsClip =
			style_.currentStyle.overflowX != Overflow::Visible ||
			style_.currentStyle.overflowY != Overflow::Visible;

		Rect newClipStorage;
		const Rect *newClip = clipLocal;
		const Vec2 vp = viewportSize();
		if (needsClip)
		{
			if (clipLocal)
				newClipStorage = intersectRect(*clipLocal, rect);
			else if (vp.x > 0.0f && vp.y > 0.0f)
				newClipStorage = intersectRect(Rect{0, 0, vp.x, vp.y}, rect);
			else
				newClipStorage = rect;
			newClip = &newClipStorage;
		}

		std::vector<Layout *> negZ, normalFlow, posZ;
		for (auto &child : children)
		{
			if (child->isStackingContext())
			{
				if (child->getZIndex() < 0)
					negZ.push_back(child.get());
				else
					posZ.push_back(child.get());
			}
			else
			{
				normalFlow.push_back(child.get());
			}
		}
		auto sortByZ = [](Layout *a, Layout *b)
		{ return a->getZIndex() < b->getZIndex(); };
		std::stable_sort(negZ.begin(), negZ.end(), sortByZ);
		std::stable_sort(posZ.begin(), posZ.end(), sortByZ);

		for (auto it = posZ.rbegin(); it != posZ.rend(); ++it)
			if (Layout *hit = (*it)->hitTestDroppable(pChildren, payload, excludeSource, excludeGhost, newClip))
				return hit;
		for (auto it = normalFlow.rbegin(); it != normalFlow.rend(); ++it)
			if (Layout *hit = (*it)->hitTestDroppable(pChildren, payload, excludeSource, excludeGhost, newClip))
				return hit;
		for (auto it = negZ.rbegin(); it != negZ.rend(); ++it)
			if (Layout *hit = (*it)->hitTestDroppable(pChildren, payload, excludeSource, excludeGhost, newClip))
				return hit;

		if (config.droppable &&
			rect.width > 0.0f && rect.height > 0.0f &&
			rect.contains(p))
		{
			const auto *dh = dragHandlers();
			if (!dh || !dh->canAcceptDrop || dh->canAcceptDrop(payload))
				return this;
		}
		return nullptr;
	}

	bool Layout::scrollIntoView(float margin)
	{
		return scrollIntoView(getRect(), margin);
	}

	bool Layout::scrollIntoView(const Rect &subRect, float margin)
	{
		Layout *container = getParent().get();
		while (container)
		{
			if (container->isScrollContainer())
				break;
			container = container->getParent().get();
		}
		if (!container)
			return false;

		const Rect &view = container->rect;

		float dx = 0.0f;
		float dy = 0.0f;

		if (subRect.x < view.x + margin)
			dx = subRect.x - (view.x + margin);
		else if (subRect.x + subRect.width > view.x + view.width - margin)
			dx = (subRect.x + subRect.width) - (view.x + view.width - margin);

		if (subRect.y < view.y + margin)
			dy = subRect.y - (view.y + margin);
		else if (subRect.y + subRect.height > view.y + view.height - margin)
			dy = (subRect.y + subRect.height) - (view.y + view.height - margin);

		if (dx == 0.0f && dy == 0.0f)
			return false;

		float targetX = container->getScrollX() + dx;
		float targetY = container->getScrollY() + dy;

		targetX = std::clamp(targetX, 0.0f, container->getMaxScrollX());
		targetY = std::clamp(targetY, 0.0f, container->getMaxScrollY());

		if (targetX == container->getScrollX() &&
			targetY == container->getScrollY())
			return false;

		container->scrollTo(targetX, targetY);
		return true;
	}

	void Layout::arrangeWrapFlow(const Rect &inner, float gapX, float gapY)
	{
		struct Line
		{
			std::vector<Layout *> items;
			float width = 0.0f;
			float height = 0.0f;
			float totalGrow = 0.0f;
		};
		std::vector<Line> lines;
		Line curLine;

		const Vec2 vp = viewportSize();

		for (auto &c : children)
		{
			if (!c->isVisible())
				continue;
			const auto &cst = c->getStyle();
			if (cst.position == Position::Absolute || c->isPortal())
				continue;

			float ml = cst.margin.left.resolveH(inner.width, inner.height, vp);
			float mr = cst.margin.right.resolveH(inner.width, inner.height, vp);
			float mt = cst.margin.top.resolveV(inner.width, inner.height, vp);
			float mb = cst.margin.bottom.resolveV(inner.width, inner.height, vp);

			float rawBaseW = cst.flexBasis.isAuto() ? c->measuredSize.x : cst.flexBasis.resolveH(inner.width, inner.height, vp);
			float minW = cst.minWidth.isAuto() ? 0.0f : cst.minWidth.resolveH(inner.width, inner.height, vp);
			float maxW = cst.maxWidth.isAuto() ? 1e9f : cst.maxWidth.resolveH(inner.width, inner.height, vp);
			float baseW = clampSafe(rawBaseW, minW, maxW);
			float childW = baseW + ml + mr;
			float childH = c->measuredSize.y + mt + mb;

			float spaceNeeded = childW + (curLine.items.empty() ? 0.0f : gapX);

			if (!curLine.items.empty() && curLine.width + spaceNeeded > inner.width && inner.width > 0.0f)
			{
				lines.push_back(curLine);
				curLine = Line();
				spaceNeeded = childW;
			}

			curLine.width += spaceNeeded;
			curLine.height = std::max(curLine.height, childH);
			curLine.totalGrow += cst.grow;
			curLine.items.push_back(c.get());
		}
		if (!curLine.items.empty())
			lines.push_back(curLine);

		const bool rtl = (style_.currentStyle.dir == TextDirection::RTL);
		float curY = inner.y;
		for (auto &line : lines)
		{
			std::vector<FlexItem> lineFlex;
			lineFlex.reserve(line.items.size());
			float lineMarginsX = 0.0f;

			for (auto *c : line.items)
			{
				const auto &cst = c->getStyle();
				float ml = cst.margin.left.resolveH(inner.width, inner.height, vp);
				float mr = cst.margin.right.resolveH(inner.width, inner.height, vp);
				float rawBaseW = cst.flexBasis.isAuto() ? c->measuredSize.x : cst.flexBasis.resolveH(inner.width, inner.height, vp);
				float minW = cst.minWidth.isAuto() ? 0.0f : cst.minWidth.resolveH(inner.width, inner.height, vp);
				float maxW = cst.maxWidth.isAuto() ? 1e9f : cst.maxWidth.resolveH(inner.width, inner.height, vp);
				lineFlex.push_back({rawBaseW, minW, maxW, cst.grow, 0.0f});
				lineMarginsX += ml + mr;
			}

			float lineGaps = (line.items.size() > 1) ? gapX * (line.items.size() - 1) : 0.0f;
			float availLineMain = inner.width - lineMarginsX - lineGaps;
			std::vector<float> finalWidths = resolveFlexSizes(lineFlex, availLineMain);

			float actualLineW = lineMarginsX + lineGaps;
			for (float w : finalWidths)
				actualLineW += w;

			float freeSpace = inner.width - actualLineW;
			float startX = rtl ? (inner.x + inner.width) : inner.x;
			float extraGap = 0.0f;

			if (freeSpace > 0.0f && line.totalGrow <= 0.0f && !line.items.empty())
			{
				switch (style_.currentStyle.justify)
				{
				case Justify::Center:
					startX += rtl ? (-freeSpace * 0.5f) : (freeSpace * 0.5f);
					break;
				case Justify::End:
					startX += rtl ? (-freeSpace) : freeSpace;
					break;
				case Justify::SpaceBetween:
					if (line.items.size() > 1)
						extraGap = freeSpace / (line.items.size() - 1);
					break;
				default:
					break;
				}
			}

			float curX = startX;
			for (size_t idx = 0; idx < line.items.size(); ++idx)
			{
				Layout *c = line.items[idx];
				const auto &cst = c->getStyle();
				float ml = cst.margin.left.resolveH(inner.width, inner.height, vp);
				float mr = cst.margin.right.resolveH(inner.width, inner.height, vp);
				float mt = cst.margin.top.resolveV(inner.width, inner.height, vp);
				float mb = cst.margin.bottom.resolveV(inner.width, inner.height, vp);

				float cw = finalWidths[idx];
				float ch = c->measuredSize.y;
				float minH = cst.minHeight.isAuto() ? 0.0f : cst.minHeight.resolveV(inner.width, inner.height, vp);
				float maxH = cst.maxHeight.isAuto() ? 1e9f : cst.maxHeight.resolveV(inner.width, inner.height, vp);
				float availH = std::max(0.0f, line.height - mt - mb);
				ch = clampSafe(ch, minH, std::min(availH, maxH));

				float cy = curY + mt;
				Align aV = (cst.alignV == Align::Auto) ? style_.currentStyle.alignItems : cst.alignV;
				if (aV == Align::Stretch && cst.height.isAuto())
					ch = clampSafe(availH, minH, std::min(availH, maxH));
				else if (aV == Align::Center)
					cy += (availH - ch) * 0.5f;
				else if (aV == Align::End)
					cy += availH - ch;

				if (rtl)
				{
					curX -= mr + cw;
					c->arrange({curX, cy, cw, ch});
					curX -= ml + gapX + extraGap;
				}
				else
				{
					c->arrange({curX + ml, cy, cw, ch});
					curX += ml + cw + mr + gapX + extraGap;
				}
			}
			curY += line.height + gapY;
		}
	}

	Vec2 Layout::measureConstrainedW(float constrainedW, float parent_w, float parent_h)
	{
		float prev = forcedMeasureW_;
		forcedMeasureW_ = constrainedW;
		Vec2 s = measure(parent_w, parent_h);
		forcedMeasureW_ = prev;
		return s;
	}

} // namespace ZenitUI