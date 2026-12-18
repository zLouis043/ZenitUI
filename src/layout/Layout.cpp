#include "Layout.hpp"
#include "Debug.hpp"

namespace ZenitUI
{

	void Layout::update(float dt, bool ancestorBlocked, bool ancestorScrolling, bool forceStyleSnap)
	{
		auto selfGuard = weak_from_this().lock();

		if (!config.visible)
		{
			internal_.wasHidden = 1;
			internal_.snapNextStyle = 0;
			cullRemovedChildren();
			internal_.subtreeDirty = 0;
			internal_.layoutDirty = 0;
			return;
		}

		const bool snapNow = forceStyleSnap || (internal_.wasHidden != 0) || (internal_.snapNextStyle != 0);
		internal_.wasHidden = 0;
		internal_.snapNextStyle = 0;

		bool wasPending = internal_.pendingTransition;
		ComputedStyle styleBefore = style_.currentStyle;

		initStyleIfNeeded();

		auto *ctx = context();
		uint32_t gen = ctx ? ctx->viewportGeneration : 0u;

		bool viewportChanged = (gen != lastViewportGen_);
		if (viewportChanged)
		{
			lastViewportGen_ = gen;
			internal_.pendingTransition = 1;
		}

		bool localAnimBlocks = anim_.tickImperative(*this, dt);
		bool blockSubtree = ancestorBlocked || localAnimBlocks;
		bool selfBlocked = blockSubtree || !config.enabled || (!config.interactive && config.blocksRaycast);

		const bool scrolling = ancestorScrolling || scroll_.scrolling;
		input_.updateFlags(*this, selfBlocked, scrolling);

		UIState prevState = style_.currentState;
		UIState nextState = input_.computeNextState(*this);
		bool stateChanged = (style_.currentState != nextState);

		const bool needsSnap = snapNow && (wasPending || internal_.pendingTransition || stateChanged);
		if (viewportChanged || needsSnap)
		{
			style_.currentState = nextState;
			style_.resolvePendingTransition(*this, true);
			anim_.syncCss(*this);
		}
		else if (stateChanged)
		{
			style_.beginStateTransition(*this, nextState);
			anim_.syncCss(*this);
		}
		else if (internal_.pendingTransition)
		{
			style_.resolvePendingTransition(*this, false);
			anim_.syncCss(*this);
		}

		if (stateChanged && theme().hasSiblingCombinators)
			invalidateFollowingSiblingsCache();

		style_.tick(*this, dt);
		anim_.tickCss(*this, dt);
		style_.propagateInheritance(*this);

		scroll_.resetIfOverflowChanged(*this);

		{
			bool anyLocal = anim_.hasActiveLocal();
			if (internal_.hadLocalAnimationsLast && !anyLocal && onAnimationsFinished)
				onAnimationsFinished();
			internal_.hadLocalAnimationsLast = anyLocal;
		}

		{
			auto childrenSnapshot = children;
			for (auto &child : childrenSnapshot)
			{
				if (child && child->getParent().get() == this && !child->internal_.wantsRemoval)
					child->update(dt, blockSubtree, scrolling, snapNow);
			}
		}

		scroll_.tickInput(*this);
		input_.handleKeyInput(*this);
		input_.fireCallbacks(*this, prevState, nextState, stateChanged);
		cullRemovedChildren();
		recomputeDirty(wasPending, styleBefore);

		if (config.enabled || config.updateWhenDisabled)
			onUpdate(dt);
	}

	void Layout::initStyleIfNeeded()
	{
		if (!internal_.styleInitialized)
		{
			internal_.styleInitialized = 1;
			style_.initImmediate(*this);
			internal_.pendingTransition = 0;
			anim_.syncCss(*this);
		}
	}
	void Layout::cullRemovedChildren()
	{
		bool removed = false;
		for (auto it = children.begin(); it != children.end();)
		{
			if ((*it)->internal_.wantsRemoval)
			{
				(*it)->detachContext();
				(*it)->parent.reset();
				it = children.erase(it);
				removed = true;
			}
			else
				++it;
		}
		if (removed)
		{
			internal_.hadRemovedChildren = 1;
			if (theme().hasSiblingCombinators)
				invalidateChildrenForSiblingRules();
		}
	}

	void Layout::recomputeDirty(bool wasPending, const ComputedStyle &styleBefore)
	{
		bool anyChildDirty = false;
		for (auto &c : children)
		{
			if (c->internal_.subtreeDirty)
			{
				anyChildDirty = true;
				break;
			}
		}

		bool styleChanged = (style_.currentStyle != styleBefore);
		bool inTransition = style_.isTransitioning();

		internal_.subtreeDirty = wasPending || internal_.pendingTransition ||
								 anyChildDirty || styleChanged || inTransition ||
								 internal_.hadRemovedChildren || internal_.layoutDirty;
		internal_.hadRemovedChildren = 0;
		internal_.layoutDirty = 0;
	}

	std::vector<const ThemeRule *> Layout::getMatchingRules() const
	{
		std::vector<const ThemeRule *> out;
		const auto &t = theme();
		for (const auto &r : t.rules)
		{
			if (!r.part.empty())
				continue;
			if (ruleMatches(r, this, viewportSize()))
				out.push_back(&r);
		}
		return out;
	}

	static void collectFocusables(Layout *node, std::vector<Layout *> &out)
	{
		if (!node->getEnabled() || !node->isVisible())
			return;
		if (node->isFocusable())
			out.push_back(node);
		for (auto &c : node->children)
			collectFocusables(c.get(), out);
	}

	static void notifyFocusAncestors(Layout *node)
	{
		if (!node)
			return;
		auto parent = node->getParent();
		while (parent)
		{
			parent->notifyDescendantFocused(node);
			parent = parent->getParent();
		}
	}

	void Layout::updateTree(float dt)
	{
		auto *ctx = context();
		if (!ctx)
			return;
		auto captured = ctx->pointerCapture.lock();
		if (!captured || !captured->getEnabled() || !captured->isVisible())
		{
			ctx->pointerCapture.reset();
			ctx->topmostConsumer = hitTest(ctx->pointer.pos, false, nullptr);
		}
		else
		{
			ctx->topmostConsumer = captured.get();
		}

		ctx->hoverTarget = ctx->topmostConsumer;

		bool anyPressed = false;
		bool anyReleased = false;
		bool anyDown = false;
		for (size_t i = 0; i < (size_t)MouseButton::Count; ++i)
		{
			const auto &b = ctx->pointer.buttons[i];
			if (b.pressed)
				anyPressed = true;
			if (b.released)
				anyReleased = true;
			if (b.down)
				anyDown = true;
		}

		if (anyPressed)
			ctx->pressTarget = ctx->hoverTarget;
		if (anyReleased)
			ctx->releaseTarget = ctx->hoverTarget;

		if (ctx->pointer[MouseButton::Left].pressed)
		{
			if (ctx->topmostConsumer && ctx->topmostConsumer->isFocusable())
			{
				ctx->requestFocus(ctx->topmostConsumer->shared_from_this());
				notifyFocusAncestors(ctx->focusedNode.lock().get());
			}
			else
			{
				ctx->releaseFocus();
			}
		}

		for (int k : ctx->inputEvents.keys)
		{
			if (k != Key::Tab)
				continue;

			Layout *scope = this;
			{
				auto focused = ctx->focusedNode.lock();
				if (focused)
				{
					Layout *n = focused.get();
					while (n)
					{
						if (n->isFocusScope())
						{
							scope = n;
							break;
						}
						n = n->getParent().get();
					}
				}
			}

			std::vector<Layout *> focusables;
			collectFocusables(scope, focusables);
			if (focusables.empty())
				break;

			auto cur = ctx->focusedNode.lock();
			Layout *curPtr = cur.get();

			int idx = -1;
			for (size_t i = 0; i < focusables.size(); ++i)
				if (focusables[i] == curPtr)
				{
					idx = (int)i;
					break;
				}

			int next = 0;
			if (idx >= 0)
			{
				int n = (int)focusables.size();
				next = ctx->modifiers.shift ? (idx - 1 + n) % n
											: (idx + 1) % n;
			}
			ctx->requestFocus(focusables[next]->shared_from_this());
			notifyFocusAncestors(ctx->focusedNode.lock().get());
		}

		// ---- Drag & Drop state machine  ----
		{
			const auto &leftBtn = ctx->pointer[MouseButton::Left];

			// 1. Start a pending drag on left press over a draggable node (or its descendant).
			if (leftBtn.pressed && !ctx->activeDrag.active && !ctx->activeDrag.pending)
			{
				Layout *cand = ctx->topmostConsumer;
				while (cand)
				{
					if (!cand->getEnabled() || !cand->isVisible())
					{
						cand = nullptr;
						break;
					}
					if (cand->isDraggable())
						break;
					cand = cand->getParent().get();
				}

				if (cand && !cand->weak_from_this().expired())
				{
					ctx->activeDrag = ActiveDrag{};
					ctx->activeDrag.source = cand->shared_from_this();
					ctx->activeDrag.startPos = ctx->pointer.pos;
					ctx->activeDrag.currentPos = ctx->pointer.pos;
					ctx->activeDrag.grabOffset = {
						ctx->pointer.pos.x - cand->rect.x,
						ctx->pointer.pos.y - cand->rect.y};
					ctx->activeDrag.pending = true;
				}
			}

			// 2. Pending drag: cancel if invalid/released, promote to active past threshold.
			if (ctx->activeDrag.pending)
			{
				auto src = ctx->activeDrag.source.lock();
				if (!src || src->context() != ctx || !src->getEnabled() || !src->isVisible() ||
					!leftBtn.down || leftBtn.released)
				{
					ctx->clearDragState();
				}
				else
				{
					ctx->activeDrag.currentPos = ctx->pointer.pos;
					const float dx = ctx->pointer.pos.x - ctx->activeDrag.startPos.x;
					const float dy = ctx->pointer.pos.y - ctx->activeDrag.startPos.y;
					const float threshold = std::max(0.0f, ctx->dragThreshold);
					const float distSq = dx * dx + dy * dy;
					if (distSq > 0.0f && distSq >= threshold * threshold)
					{
						ctx->activeDrag.pending = false;
						ctx->activeDrag.active = true;
						ctx->activeDrag.payload = DragPayload{};
						ctx->pressTarget = nullptr;
						ctx->pointerCapture = src;
						if (const auto *dh = src->dragHandlers(); dh && dh->onDragStart)
							dh->onDragStart(ctx->activeDrag.payload);

						std::function<std::shared_ptr<Layout>(const DragPayload &)> ghostFactory;
						if (const auto *dh = src->dragHandlers(); dh && dh->onGhostFactory)
							ghostFactory = dh->onGhostFactory;
						else if (ctx->dragGhostFactory)
							ghostFactory = ctx->dragGhostFactory;

						if (ghostFactory)
						{
							if (auto ghost = ghostFactory(ctx->activeDrag.payload))
							{
								ghost->setInteractive(false);
								ghost->setBlocksRaycast(false);
								if (ghost->isPortal())
									ghost->setPortal(false);
								ghost->attachContext(ctx);
								if (auto sp = src->getParent())
									ghost->setStyleParent(sp);
								else
									ghost->setStyleParent(src);
								ctx->dragGhost_ = ghost;
								ctx->activeDrag.ghost = ghost;
							}
						}
					}
				}
			}

			// 3. Active drag: handle source loss, Escape cancel, drop-target hover, or drop.
			if (ctx->activeDrag.active)
			{
				ctx->activeDrag.currentPos = ctx->pointer.pos;
				auto src = ctx->activeDrag.source.lock();
				const bool sourceValid =
					src && src->context() == ctx && src->getEnabled() && src->isVisible();

				bool escapePressed = false;
				auto &keys = ctx->inputEvents.keys;
				if (auto it = std::find(keys.begin(), keys.end(), Key::Escape); it != keys.end())
				{
					escapePressed = true;
					keys.erase(it);
				}

				if (!sourceValid || escapePressed)
				{
					if (Layout *prevDrop = ctx->activeDrag.hoverTarget)
					{
						auto prevGuard = prevDrop->weak_from_this().lock();
						ctx->activeDrag.hoverTarget = nullptr;
						if (prevGuard)
						{
							if (const auto *dh = prevGuard->dragHandlers(); dh && dh->onDragLeave)
								dh->onDragLeave();
						}
					}
					if (src)
					{
						if (const auto *dh = src->dragHandlers(); dh && dh->onDragCancel)
							dh->onDragCancel();
					}
					ctx->clearDragState();
					ctx->pressTarget = nullptr;
					if (!src || ctx->pointerCapture.lock().get() == src.get())
						ctx->pointerCapture.reset();
					ctx->topmostConsumer = hitTest(ctx->pointer.pos, false, nullptr);
					ctx->hoverTarget = ctx->topmostConsumer;
				}
				else
				{
					auto ghostSp = ctx->activeDrag.ghost.lock();
					Layout *nextDrop = hitTestDroppable(
						ctx->pointer.pos,
						ctx->activeDrag.payload,
						src.get(),
						ghostSp.get(),
						nullptr);

					Layout *prevDrop = ctx->activeDrag.hoverTarget;
					if (nextDrop != prevDrop)
					{
						auto prevGuard = prevDrop ? prevDrop->weak_from_this().lock() : nullptr;
						auto nextGuard = nextDrop ? nextDrop->weak_from_this().lock() : nullptr;
						ctx->activeDrag.hoverTarget = nextDrop;

						if (prevGuard)
						{
							if (const auto *dh = prevGuard->dragHandlers(); dh && dh->onDragLeave)
								dh->onDragLeave();
						}
						if (nextGuard && nextGuard->context() == ctx &&
							nextGuard->getEnabled() && nextGuard->isVisible())
						{
							if (const auto *dh = nextGuard->dragHandlers(); dh && dh->onDragEnter)
								dh->onDragEnter();
						}
					}

					if (!leftBtn.down || leftBtn.released)
					{
						auto dropTarget = ctx->activeDrag.hoverTarget
											  ? ctx->activeDrag.hoverTarget->weak_from_this().lock()
											  : nullptr;
						const DragPayload payloadCopy = ctx->activeDrag.payload;

						if (dropTarget && dropTarget->context() == ctx &&
							dropTarget->isDroppable() && dropTarget->getEnabled() &&
							dropTarget->isVisible())
						{
							if (const auto *dh = dropTarget->dragHandlers(); dh && dh->onDrop)
								dh->onDrop(payloadCopy);
						}

						if (dropTarget && ctx->activeDrag.hoverTarget == dropTarget.get())
						{
							ctx->activeDrag.hoverTarget = nullptr;
							if (dropTarget->context() == ctx)
							{
								if (const auto *dh = dropTarget->dragHandlers(); dh && dh->onDragLeave)
									dh->onDragLeave();
							}
						}

						if (src)
						{
							if (const auto *dh = src->dragHandlers(); dh && dh->onDragEnd)
								dh->onDragEnd();
						}
						ctx->clearDragState();
						ctx->pressTarget = nullptr;
						if (ctx->pointerCapture.lock().get() == src.get())
							ctx->pointerCapture.reset();
						ctx->topmostConsumer = hitTest(ctx->pointer.pos, false, nullptr);
						ctx->hoverTarget = ctx->topmostConsumer;
					}
				}
			}
		}

		ctx->imeRectUpdatedThisFrame_ = false;
		update(dt, false);

		if (ctx->isDragging() && ctx->dragGhost_)
		{
			auto ghost = ctx->dragGhost_;
			if (ghost->context() != ctx)
				ghost->attachContext(ctx);
			ghost->update(dt, /*ancestorBlocked=*/true, /*scrolling=*/false);
			const Vec2 sz = ghost->measure(ctx->viewport.x, ctx->viewport.y);
			const float gx = ctx->activeDrag.currentPos.x - ctx->activeDrag.grabOffset.x;
			const float gy = ctx->activeDrag.currentPos.y - ctx->activeDrag.grabOffset.y;
			ghost->arrange({gx, gy, sz.x, sz.y});
		}

		if (!ctx->imeRectUpdatedThisFrame_)
			ctx->setTextInputRect({});

		if (anyReleased)
			ctx->pressTarget = nullptr;
		if (!anyDown && !ctx->pointerCapture.expired())
		{
			ctx->pointerCapture.reset();
			ctx->hoverTarget = hitTest(ctx->pointer.pos, false, nullptr);
		}

		CursorShape desiredCursor = CursorShape::Default;
		if (ctx->isDragging())
		{
			desiredCursor = CursorShape::Grabbing;
		}
		else
		{
			Layout *cursorTarget = nullptr;
			if (auto cap = ctx->pointerCapture.lock(); cap && cap->getEnabled() && cap->isVisible())
				cursorTarget = cap.get();
			else
				cursorTarget = ctx->hoverTarget;

			desiredCursor = cursorTarget ? cursorTarget->getStyle().cursor : CursorShape::Default;
		}
		ctx->applyCursor(desiredCursor);
	}

	void Layout::runFrame(float dt)
	{
		if (auto *ctx = context())
			ctx->runFrame(*this, dt);
	}

	void Layout::renderFrame()
	{
		if (auto *ctx = context())
			ctx->renderFrame(*this);
	}

	void Layout::attachContext(UIContext *newCtx)
	{
		if (!newCtx)
		{
			detachContext();
			return;
		}
		if (ctx_ == newCtx)
		{
			if (!hasParent())
				newCtx->registerRoot(this);
			return;
		}
		if (ctx_)
			detachContext();

		ctx_ = newCtx;
		if (!hasParent())
			newCtx->registerRoot(this);

		style_.invalidateCache();
		internal_.pendingTransition = 1;
		lastViewportGen_ = 0;

		for (auto &c : children)
			if (c)
				c->attachContext(newCtx);
	}

	void Layout::detachContext()
	{
		if (!ctx_)
			return;

		UIContext *oldCtx = ctx_;
		oldCtx->unregisterRoot(this);

		if (oldCtx->pressTarget == this)
			oldCtx->pressTarget = nullptr;
		if (oldCtx->releaseTarget == this)
			oldCtx->releaseTarget = nullptr;
		if (oldCtx->topmostConsumer == this)
			oldCtx->topmostConsumer = nullptr;
		if (oldCtx->hoverTarget == this)
			oldCtx->hoverTarget = nullptr;
		if (oldCtx->focusedNode.lock().get() == this)
			oldCtx->focusedNode.reset();
		if (oldCtx->pointerCapture.lock().get() == this)
			oldCtx->pointerCapture.reset();
		if (oldCtx->activeDrag.hoverTarget == this)
			oldCtx->activeDrag.hoverTarget = nullptr;

		onDetachContext(oldCtx);
		releaseLayerCache();
		ctx_ = nullptr;

		for (auto &c : children)
			if (c)
				c->detachContext();
	}

} // namespace ZenitUI

namespace ZenitUI
{
	void Layout::addClass(const std::string &className)
	{
		for (const auto &c : styleClasses)
			if (c == className)
				return;
		styleClasses.push_back(className);

		style_.invalidateCache();
		internal_.pendingTransition = 1;

		for (auto &c : children)
			c->invalidateIfRelevant(SimpleSelector::Kind::Class, className);

		if (theme().hasSiblingCombinators)
			invalidateFollowingSiblings(SimpleSelector::Kind::Class, className);
	}

	void Layout::removeClass(const std::string &className)
	{
		auto it = std::remove(styleClasses.begin(),
							  styleClasses.end(),
							  className);
		if (it == styleClasses.end())
			return;
		styleClasses.erase(it, styleClasses.end());

		style_.invalidateCache();
		internal_.pendingTransition = 1;

		for (auto &c : children)
			c->invalidateIfRelevant(SimpleSelector::Kind::Class, className);

		if (theme().hasSiblingCombinators)
			invalidateFollowingSiblings(SimpleSelector::Kind::Class, className);
	}

	void Layout::clearStyleClasses()
	{
		if (styleClasses.empty())
			return;

		auto removed = styleClasses;
		styleClasses.clear();

		style_.invalidateCache();
		internal_.pendingTransition = 1;

		for (const auto &name : removed)
		{
			for (auto &c : children)
				c->invalidateIfRelevant(SimpleSelector::Kind::Class, name);
			if (theme().hasSiblingCombinators)
				invalidateFollowingSiblings(SimpleSelector::Kind::Class, name);
		}
	}

	void Layout::setStyleTag(const std::string &t)
	{
		const std::string oldTag = styleTag;
		styleTag = t;

		style_.invalidateCache();
		internal_.pendingTransition = 1;

		if (oldTag != t)
		{
			for (auto &c : children)
			{
				c->invalidateIfRelevant(SimpleSelector::Kind::Tag, oldTag);
				c->invalidateIfRelevant(SimpleSelector::Kind::Tag, t);
			}
			if (theme().hasSiblingCombinators)
			{
				invalidateFollowingSiblings(SimpleSelector::Kind::Tag, oldTag);
				invalidateFollowingSiblings(SimpleSelector::Kind::Tag, t);
			}
		}
	}

	bool Layout::hasClass(const std::string &className) const
	{
		for (const auto &c : styleClasses)
			if (c == className)
				return true;
		return false;
	}

	void Layout::setId(const std::string &node_id)
	{
		if (nodeId == node_id)
			return;
		const std::string oldId = nodeId;
		nodeId = node_id;
		style_.invalidateCache();
		internal_.pendingTransition = 1;
		for (auto &c : children)
		{
			if (!oldId.empty())
				c->invalidateIfRelevant(SimpleSelector::Kind::Id, oldId);
			if (!nodeId.empty())
				c->invalidateIfRelevant(SimpleSelector::Kind::Id, nodeId);
		}
		if (theme().hasSiblingCombinators)
		{
			if (!oldId.empty())
				invalidateFollowingSiblings(SimpleSelector::Kind::Id, oldId);
			if (!nodeId.empty())
				invalidateFollowingSiblings(SimpleSelector::Kind::Id, nodeId);
		}
	}

	void Layout::insertChildBefore(const Layout *anchor, std::shared_ptr<Layout> child)
	{
		if (!child)
			return;

		if (weak_from_this().expired())
		{
			logWarn("Layout", "", 0, 0,
					"insertChildBefore called on a node not handled with shared_ptr.");
			return;
		}

		if (child->ctx_)
		{
			if (child->ctx_ == ctx_)
				ctx_->unregisterRoot(child.get());
			else
				child->detachContext();
		}

		child->parent = weak_from_this();
		if (ctx_ && child->ctx_ != ctx_)
			child->attachContext(ctx_);

		auto it = std::find_if(children.begin(), children.end(),
							   [anchor](const std::shared_ptr<Layout> &c)
							   { return c.get() == anchor; });
		children.insert(it, std::move(child));
		internal_.pendingTransition = 1;
		if (theme().hasSiblingCombinators)
			invalidateChildrenForSiblingRules();
		markLayoutDirtyUpward();
	}

	bool Layout::moveChildBefore(const Layout *anchor, const Layout *child)
	{
		if (!child)
			return false;
		auto it = std::find_if(children.begin(), children.end(),
							   [child](const std::shared_ptr<Layout> &c)
							   { return c.get() == child; });
		if (it == children.end())
			return false;
		if (anchor == child)
			return true;

		auto anchorIt = std::find_if(children.begin(), children.end(),
									 [anchor](const std::shared_ptr<Layout> &c)
									 { return c.get() == anchor; });
		if (std::next(it) == anchorIt)
			return true;

		if (it < anchorIt)
			std::rotate(it, std::next(it), anchorIt);
		else
			std::rotate(anchorIt, it, std::next(it));

		internal_.pendingTransition = 1;
		if (theme().hasSiblingCombinators)
			invalidateChildrenForSiblingRules();
		markLayoutDirtyUpward();
		return true;
	}

	bool Layout::removeChild(const Layout *child)
	{
		if (!child)
			return false;
		auto it = std::find_if(children.begin(), children.end(),
							   [child](const std::shared_ptr<Layout> &c)
							   { return c.get() == child; });
		if (it == children.end())
			return false;
		(*it)->detachContext();
		(*it)->parent.reset();
		children.erase(it);
		internal_.hadRemovedChildren = 1;
		internal_.pendingTransition = 1;
		if (theme().hasSiblingCombinators)
			invalidateChildrenForSiblingRules();
		markLayoutDirtyUpward();
		return true;
	}

	void Layout::removeAllChildren()
	{
		for (auto &c : children)
		{
			if (c)
			{
				c->detachContext();
				c->parent.reset();
			}
		}
		children.clear();
		internal_.pendingTransition = 1;
	}

	void Layout::setEnabled(bool e)
	{
		if ((config.enabled != 0) == e)
			return;
		config.enabled = e ? 1 : 0;
		internal_.pendingTransition = 1;

		if (!e)
		{
			if (auto *ctx = context())
			{
				if (ctx->focusedNode.lock().get() == this)
					ctx->focusedNode.reset();
				if (ctx->pointerCapture.lock().get() == this)
					ctx->pointerCapture.reset();
			}
		}

		if (theme().hasSiblingCombinators)
			invalidateFollowingSiblingsCache();

		onEnabledChanged(e);
	}

	void Layout::setVisible(bool v)
	{
		if ((config.visible != 0) == v)
			return;
		config.visible = v ? 1 : 0;
		internal_.pendingTransition = 1;
		lastMeasureW_ = -1.0f;
		lastMeasureH_ = -1.0f;

		if (!v)
		{
			rect = {0.0f, 0.0f, 0.0f, 0.0f};
			measuredSize = {0.0f, 0.0f};
			clearSubtreeInteractionOnHide();
			releaseLayerCache();
		}

		markLayoutDirtyUpward();
	}

	void Layout::clearSubtreeInteractionOnHide()
	{
		state.hovered = 0;
		state.pressed = 0;
		state.focused = 0;

		if (auto *ctx = context())
		{
			if (ctx->focusedNode.lock().get() == this)
				ctx->focusedNode.reset();
			if (ctx->pointerCapture.lock().get() == this)
				ctx->pointerCapture.reset();
			if (ctx->pressTarget == this)
				ctx->pressTarget = nullptr;
			if (ctx->releaseTarget == this)
				ctx->releaseTarget = nullptr;
			if (ctx->topmostConsumer == this)
				ctx->topmostConsumer = nullptr;
			if (ctx->hoverTarget == this)
				ctx->hoverTarget = nullptr;
			if (ctx->activeDrag.hoverTarget == this)
				ctx->activeDrag.hoverTarget = nullptr;
		}

		for (auto &c : children)
			if (c)
				c->clearSubtreeInteractionOnHide();
	}

	void Layout::resetInteractionState()
	{
		const bool wasHovered = (style_.currentState == UIState::Hover ||
								 style_.currentState == UIState::Pressed);

		state.hovered = 0;
		state.pressed = 0;
		state.focused = 0;
		style_.currentState = UIState::Idle;
		internal_.pendingTransition = 1;

		if (auto *ctx = context())
		{
			if (ctx->focusedNode.lock().get() == this)
				ctx->focusedNode.reset();
			if (ctx->pointerCapture.lock().get() == this)
				ctx->pointerCapture.reset();
			if (ctx->pressTarget == this)
				ctx->pressTarget = nullptr;
			if (ctx->releaseTarget == this)
				ctx->releaseTarget = nullptr;
			if (ctx->topmostConsumer == this)
				ctx->topmostConsumer = nullptr;
			if (ctx->hoverTarget == this)
				ctx->hoverTarget = nullptr;
			if (ctx->activeDrag.hoverTarget == this)
				ctx->activeDrag.hoverTarget = nullptr;
		}

		if (wasHovered && onHoverExit)
			onHoverExit();

		for (auto &c : children)
			if (c)
				c->resetInteractionState();
	}

	void Layout::snapStyleImmediate()
	{
		internal_.styleInitialized = 1;
		style_.initImmediate(*this);
		internal_.pendingTransition = 0;
		lastMeasureW_ = -1.0f;
		lastMeasureH_ = -1.0f;
		anim_.syncCss(*this);
		for (auto &c : children)
			if (c)
				c->snapStyleImmediate();
	}

	void Layout::invalidateIfRelevant(SimpleSelector::Kind kind, std::string_view name)
	{
		if (relevantThemeVersion_ != theme().version)
		{
			invalidateStyleCacheRecursive();
			return;
		}

		bool relevant = false;
		for (auto &[k, n] : relevantSymbols_)
		{
			if (k == kind && n == name)
			{
				relevant = true;
				break;
			}
		}
		if (relevant)
		{
			style_.invalidateCache();
			internal_.pendingTransition = 1;
		}
		for (auto &c : children)
			c->invalidateIfRelevant(kind, name);
	}

	void Layout::invalidateStyleCacheRecursive()
	{
		style_.invalidateCache();
		internal_.pendingTransition = 1;
		for (auto &c : children)
			c->invalidateStyleCacheRecursive();
	}

	void Layout::invalidateFollowingSiblings(SimpleSelector::Kind kind, std::string_view name)
	{
		auto p = parent.lock();
		if (!p)
			return;
		bool seenSelf = false;
		for (auto &sib : p->children)
		{
			if (!sib)
				continue;
			if (sib.get() == this)
			{
				seenSelf = true;
				continue;
			}
			if (seenSelf)
				sib->invalidateIfRelevant(kind, name);
		}
	}

	void Layout::invalidateFollowingSiblingsCache()
	{
		auto p = parent.lock();
		if (!p)
			return;
		bool seenSelf = false;
		for (auto &sib : p->children)
		{
			if (!sib)
				continue;
			if (sib.get() == this)
			{
				seenSelf = true;
				continue;
			}
			if (seenSelf)
				sib->invalidateStyleCacheRecursive();
		}
	}

	void Layout::invalidateChildrenForSiblingRules()
	{
		for (auto &c : children)
			if (c)
				c->invalidateStyleCacheRecursive();
	}

	void Layout::renderChrome(float op, const ComputedStyle &style)
	{
		auto *ctx = context();
		auto *r = ctx ? ctx->renderer : nullptr;
		if (!r)
			return;
		if (rect.width <= 0 || rect.height <= 0)
			return;

		const Vec2 vp = viewportSize();

		float maxRadius = std::min(rect.width, rect.height) * 0.5f;
		float rPx = std::clamp(style.radius.resolveH(maxRadius * 2.0f, maxRadius * 2.0f, vp), 0.0f, maxRadius);

		if (style.boxShadow.enabled && style.boxShadow.color.a > 0)
		{
			const float sx = style.boxShadow.x.resolveSelfH(rect.width, rect.height, vp);
			const float sy = style.boxShadow.y.resolveSelfV(rect.width, rect.height, vp);
			const float blur = style.boxShadow.blur.resolveSelfH(rect.width, rect.height, vp);
			r->drawBoxShadow(rect, rPx, {sx, sy}, blur,
							 style.boxShadow.color.withAlpha(op));
		}

		const float dpiScale = (context() && context()->dpiScale > 0.01f)
								   ? context()->dpiScale
								   : 1.0f;
		const Rect drawRect = snapRectToPixels(rect, dpiScale);

		Color bg = style.background.withAlpha(op);
		if (bg.a > 0)
		{
			if (rPx > 0.0f && maxRadius > 0.0f)
				r->fillRoundedRect(drawRect, rPx, bg);
			else
				r->fillRect(drawRect, bg);
		}

		auto resolved = resolveBgTexture(style, bgTexture, bgPatchInfo);
		if (resolved.valid())
		{
			Color tint = style.tint.withAlpha(op);
			if (resolved.slice.left || resolved.slice.top ||
				resolved.slice.right || resolved.slice.bottom)
			{
				r->drawNineSlice(resolved.tex, resolved.slice, drawRect, tint);
			}
			else
			{
				Rect src{0, 0, (float)resolved.tex.width, (float)resolved.tex.height};
				r->drawTexture(resolved.tex, src, drawRect, tint);
			}
		}

		Color bc = style.borderColor.withAlpha(op);
		const auto &bws = style.borderWidth;
		float bwRef = maxRadius * 2.0f;
		auto snapBorder = [dpiScale](float bw) -> float
		{
			if (bw <= 0.0f)
				return 0.0f;
			return std::max(1.0f / dpiScale, snapToPhysicalPixel(bw, dpiScale));
		};
		float bwl = snapBorder(bws.left.resolveH(bwRef, bwRef, vp));
		float bwr = snapBorder(bws.right.resolveH(bwRef, bwRef, vp));
		float bwt = snapBorder(bws.top.resolveV(bwRef, bwRef, vp));
		float bwb = snapBorder(bws.bottom.resolveV(bwRef, bwRef, vp));

		const bool anyBorder = (bwl > 0.0f || bwr > 0.0f || bwt > 0.0f || bwb > 0.0f);
		const bool uniform = (bwl == bwr && bwr == bwb && bwb == bwt);

		if (bc.a > 0 && anyBorder)
		{
			if (uniform && rPx > 0.0f && maxRadius > 0.0f)
				r->strokeRoundedRect(drawRect, rPx, bwl, bc);
			else if (uniform)
				r->strokeRect(drawRect, bwl, bc);
			else
				r->fillBorder(drawRect, EdgeInsets{bwt, bwr, bwb, bwl}, bc);
		}
	}

	void UIContext::requestFocus(std::shared_ptr<Layout> n)
	{
		if (n && n->isFocusable())
			focusedNode = n;
		else
			focusedNode.reset();
	}

	UIContext::~UIContext()
	{
		detachAllRoots();
		detachBackend();
	}

	void UIContext::clearDragState()
	{
		if (dragGhost_)
		{
			auto g = std::move(dragGhost_);
			g->setStyleParent(nullptr);
			g->detachContext();
		}
		activeDrag = ActiveDrag{};
	}

	void UIContext::detachAllRoots()
	{
		clearDragState();
		while (!attachedRoots_.empty())
			attachedRoots_.back()->detachContext();
		primaryRoot_ = nullptr;
	}

	void UIContext::mount(Layout &root)
	{
		root.attachContext(this);
		primaryRoot_ = &root;
	}

	void UIContext::unmount(Layout &root)
	{
		if (primaryRoot_ == &root)
			primaryRoot_ = nullptr;
		if (root.context() == this)
			root.detachContext();
	}

	void UIContext::unmount()
	{
		if (primaryRoot_)
			unmount(*primaryRoot_);
	}

	void UIContext::runFrame(float deltaTime)
	{
		if (primaryRoot_)
			runFrame(*primaryRoot_, deltaTime);
	}

	void UIContext::renderFrame()
	{
		if (primaryRoot_)
			renderFrame(*primaryRoot_);
	}

	void UIContext::runFrame(Layout &root, float deltaTime)
	{
		if (root.context() != this)
			root.attachContext(this);
		beginFrame(deltaTime);
		root.updateTree(deltaTime);
		root.measure(viewport.x, viewport.y);
		root.arrange({0.0f, 0.0f, viewport.x, viewport.y});
	}

	void UIContext::renderFrame(Layout &root)
	{
		if (root.context() != this)
			root.attachContext(this);
		if (!renderer)
			return;
		renderer->beginFrame();
		root.draw();
		endFrame();
		renderer->endFrame();
	}
}