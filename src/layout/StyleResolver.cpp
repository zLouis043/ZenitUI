#include "Layout.hpp"
#include "Debug.hpp"
#include "StyleResolver.hpp"

#define ZENIT_COUNT_FIELD(T, name, def) +1
static_assert(0 BUBBLE_STYLE_PROPS(ZENIT_COUNT_FIELD) <= 64,
			  "TransitionState::dirtyMask is a uint64_t: add a second field "
			  "or upgrade to unsigned __int128");
#undef ZENIT_COUNT_FIELD

namespace ZenitUI
{
	namespace
	{
		bool hasTransitionDuration(const ComputedStyle &st) noexcept
		{
			if (st.transitionTime > 0.001f)
				return true;
			for (const auto &spec : st.transitions)
				if (spec.duration > 0.001f)
					return true;
			return false;
		}

		uint64_t computeTransitionDirtyMask(const ComputedStyle &a, const ComputedStyle &b)
		{
			uint64_t mask = 0;
			int i = 0;
#define X(T, name, def)      \
	if (!(a.name == b.name)) \
		mask |= (1ULL << i); \
	++i;
			BUBBLE_STYLE_PROPS(X)
#undef X
			return mask;
		}

		void writeInheritedSnapshot(StyleResolver::InheritedSnapshot &dst,
									const Layout &node,
									const ComputedStyle &st)
		{
			dst.hovered = node.isHoveredState();
			dst.pressed = node.isPressedState();
			dst.focused = node.isFocusedState();
			dst.enabled = node.getEnabled();
			dst.checked = node.isCheckedState();
			dst.font = st.font;
			dst.fontSize = st.fontSize;
			dst.color = st.color;
			dst.letterSpacing = st.letterSpacing;
			dst.textAlign = st.textAlign;
			dst.cursor = st.cursor;
			dst.dir = st.dir;
			dst.customProps = st.customProps;
		}
	} // namespace

	void StyleResolver::initImmediate(Layout &node)
	{
		currentStyle = resolveFor(node);
		transition_.reset();
	}

	void StyleResolver::restartTransition()
	{
		if (!transition_)
		{
			transition_ = std::make_unique<TransitionState>();
			transition_->target = currentStyle;
		}
		transition_->start = currentStyle;
		transition_->timer = 0.0f;
	}

	void StyleResolver::applyInlineOverlays(const Layout &node, ComputedStyle &result) const
	{
		if (inlineStates_)
		{
			if (!node.getEnabled())
				overlayComputed(result, inlineStates_->disabled);
			else
			{
				if (node.isHoveredState() || node.isPressedState())
					overlayComputed(result, inlineStates_->hover);
				if (node.isPressedState())
					overlayComputed(result, inlineStates_->pressed);
				if (node.isFocusedState())
					overlayComputed(result, inlineStates_->focus);
				if (node.isCheckedState())
					overlayComputed(result, inlineStates_->checked);
			}
		}

		if (inlineBase_)
		{
			overlayComputed(result, *inlineBase_);
			if (inlineBase_->transitions.is_set)
				result.transitions = inlineBase_->transitions.value;
			if (inlineBase_->animations.is_set)
				result.animations = inlineBase_->animations.value;
		}
	}

	ComputedStyle StyleResolver::resolveFor(Layout &node)
	{
		const auto &theme = node.theme();
		const Vec2 vp = node.viewportSize();

		const auto parent = node.getParent();
		const bool cacheable =
			(!inlineBase_ || (inlineBase_->customProps.empty() && inlineBase_->unresolvedProps.empty())) &&
			(!parent || parent->getStyle().customProps.empty());

		uint64_t key = 0;
		if (cacheable)
		{
			auto mix = [&key](uint64_t v)
			{
				key ^= v;
				key *= 1099511628211ULL;
			};

			mix(theme.version);
			auto *ctx = node.context();
			mix((uint64_t)(ctx ? ctx->viewportGeneration : 0u));
			mix((uint64_t)reinterpret_cast<uintptr_t>(&node));
			mix(node.getEnabled() ? 1u : 0u);
			mix((uint32_t)node.isHoveredState());
			mix((uint32_t)node.isPressedState());
			mix((uint32_t)node.isFocusedState());
			mix((uint32_t)node.isCheckedState());

			for (char c : node.getStyleTag())
				mix((uint64_t)(unsigned char)c);

			for (auto &c : node.getStyleClasses())
			{
				for (char ch : c)
					mix((uint64_t)(unsigned char)ch);
				mix(0xFF);
			}

			for (auto p = node.getParent(); p; p = p->getParent())
			{
				mix(p->getEnabled() ? 1u : 0u);
				mix((uint32_t)p->isHoveredState());
				mix((uint32_t)p->isPressedState());
				mix((uint32_t)p->isFocusedState());
				mix((uint32_t)p->isCheckedState());
			}

			if (theme.hasSiblingCombinators && parent)
			{
				mix(0x5B1B5B1BULL);
				for (const auto &sib : parent->children)
				{
					if (sib.get() == &node)
						break;
					if (!sib || sib->getStyleTag() == "EachAnchor")
						continue;
					mix((uint64_t)reinterpret_cast<uintptr_t>(sib.get()));
					mix(sib->getEnabled() ? 1u : 0u);
					mix((uint32_t)sib->isHoveredState());
					mix((uint32_t)sib->isPressedState());
					mix((uint32_t)sib->isFocusedState());
					mix((uint32_t)sib->isCheckedState());
					for (char c : sib->getStyleTag())
						mix((uint64_t)(unsigned char)c);
					mix(0xFE);
					for (const auto &cls : sib->getStyleClasses())
					{
						for (char ch : cls)
							mix((uint64_t)(unsigned char)ch);
						mix(0xFD);
					}
					mix(0xFC);
				}
			}

			if (themeCache_ && themeCache_->valid && themeCache_->key == key)
			{
				ComputedStyle result = themeCache_->style;
				applyInlineOverlays(node, result);

				deriveAlignAliases(node, inlineBase_.get(),
								   themeCache_->alignItemsSet,
								   themeCache_->itemsHSet,
								   themeCache_->itemsVSet,
								   themeCache_->style.itemsH,
								   themeCache_->style.itemsV,
								   result);

				return result;
			}
		}

		struct Match
		{
			const ThemeRule *rule;
		};
		std::vector<Match> matches;

		{
			const std::string &tag = node.getStyleTag();

			auto it = theme.rulesByTag.find(tag);
			if (it != theme.rulesByTag.end())
			{
				for (size_t idx : it->second)
				{
					const auto &r = theme.rules[idx];
					if (ruleMatches(r, &node, vp))
						matches.push_back({&r});
				}
			}

			for (size_t idx : theme.rulesNoTag)
			{
				const auto &r = theme.rules[idx];
				if (ruleMatches(r, &node, vp))
					matches.push_back({&r});
			}
		}

		std::stable_sort(matches.begin(), matches.end(),
						 [](const Match &a, const Match &b)
						 {
							 if (a.rule->specificity != b.rule->specificity)
								 return a.rule->specificity < b.rule->specificity;
							 return a.rule->order < b.rule->order;
						 });

		Style finalStyle;
		if (inlineDefaults_)
			finalStyle.overlay(*inlineDefaults_);
		for (const auto &m : matches)
			finalStyle.overlay(m.rule->style);

		std::unordered_map<std::string, std::string> allCustomProps;
		if (parent)
			allCustomProps = parent->getStyle().customProps;
		else
			allCustomProps = theme.root.customProps;

		for (const auto &[k, v] : finalStyle.customProps)
			allCustomProps[k] = v;

		if (!finalStyle.unresolvedProps.empty())
		{
			Style resolved = resolveUnresolvedProps(finalStyle.unresolvedProps, allCustomProps);
			finalStyle.overlay(resolved);
			finalStyle.unresolvedProps.clear();
		}

		const ComputedStyle *parentStyle = parent ? &parent->getStyle() : nullptr;

		ComputedStyle result = ComputedStyle::from(finalStyle, parentStyle, &theme.root);
		result.customProps = std::move(allCustomProps);

		if (cacheable)
		{
			if (!themeCache_)
				themeCache_ = std::make_unique<ThemeCache>();
			themeCache_->alignItemsSet = finalStyle.alignItems.is_set;
			themeCache_->itemsHSet = finalStyle.itemsH.is_set;
			themeCache_->itemsVSet = finalStyle.itemsV.is_set;
			themeCache_->style = result;
			themeCache_->key = key;
			themeCache_->valid = true;
		}
		else
		{
			themeCache_.reset();
		}

		applyInlineOverlays(node, result);

		deriveAlignAliases(node, inlineBase_.get(),
						   finalStyle.alignItems.is_set,
						   finalStyle.itemsH.is_set,
						   finalStyle.itemsV.is_set,
						   finalStyle.itemsH.get_or(Align::Start),
						   finalStyle.itemsV.get_or(Align::Start),
						   result);

		node.relevantSymbols_.clear();

		auto collectFrom = [&](SimpleSelector::Kind kind, const std::string &name)
		{
			auto it = theme.rulesByLastSymbol.find(
				Theme::SymbolKey{kind, name});
			if (it == theme.rulesByLastSymbol.end())
				return;
			for (uint32_t idx : it->second)
			{
				const auto &r = theme.rules[idx];
				for (const auto &sel : r.chain)
				{
					if (sel.kind != SimpleSelector::Kind::Any)
						node.relevantSymbols_.push_back({sel.kind, sel.name});
					for (const auto &[k, n] : sel.extras)
						if (k != SimpleSelector::Kind::Any)
							node.relevantSymbols_.push_back({k, n});
					for (const auto &neg : sel.negations)
					{
						for (const auto &item : neg.items)
						{
							if (item.kind != SimpleSelector::Kind::Any)
								node.relevantSymbols_.push_back({item.kind, item.name});
							for (const auto &[k, n] : item.extras)
								if (k != SimpleSelector::Kind::Any)
									node.relevantSymbols_.push_back({k, n});
						}
					}
				}
			}
		};

		collectFrom(SimpleSelector::Kind::Any, "");
		collectFrom(SimpleSelector::Kind::Tag, node.getStyleTag());
		for (const auto &cls : node.getStyleClasses())
			collectFrom(SimpleSelector::Kind::Class, cls);
		if (!node.nodeId.empty())
			collectFrom(SimpleSelector::Kind::Id, node.nodeId);

		node.relevantThemeVersion_ = theme.version;

		return result;
	}

	Style StyleResolver::partFor(Layout &node, const std::string &partName)
	{
		const auto &theme = node.theme();

		std::vector<const ThemeRule *> matches;
		for (const auto &r : theme.rules)
		{
			if (r.part != partName)
				continue;
			if (!ruleMatches(r, &node, node.viewportSize()))
				continue;
			matches.push_back(&r);
		}

		std::stable_sort(matches.begin(), matches.end(),
						 [](const ThemeRule *a, const ThemeRule *b)
						 {
							 if (a->specificity != b->specificity)
								 return a->specificity < b->specificity;
							 return a->order < b->order;
						 });

		Style target;
		for (const auto *r : matches)
			target.overlay(r->style);

		if (!target.unresolvedProps.empty())
		{
			const auto &props = node.getStyle().customProps.empty()
									? theme.root.customProps
									: node.getStyle().customProps;
			Style resolved = resolveUnresolvedProps(target.unresolvedProps, props);
			target.overlay(resolved);
			target.unresolvedProps.clear();
		}

		auto *ctx = node.context();
		double now = ctx ? ctx->time : 0.0;
		if (!partTransitions_)
			partTransitions_ = std::make_unique<std::unordered_map<std::string, PartTransition>>();
		auto &st = (*partTransitions_)[partName];

		if (!st.initialized)
		{
			st.target = target;
			st.current = target;
			st.active = false;
			st.initialized = true;
		}
		else if (stylesDiffer(target, st.target))
		{
			float tp = 1.0f;
			if (st.active && st.duration > 0.001f)
				tp = (float)std::clamp((now - st.startTime) / st.duration, 0.0, 1.0);

			st.current = lerpStyleParts(st.current, st.target, getRatio(tp, st.ease));

			st.target = target;
			st.startTime = now;

			float maxDur = 0.0f;
			TransitionFunction ease = TransitionFunction::Linear;
			if (target.transitions.is_set)
			{
				for (const auto &spec : target.transitions.value)
				{
					if (spec.duration > maxDur)
					{
						maxDur = spec.duration;
						ease = spec.ease;
					}
				}
			}
			st.duration = maxDur;
			st.ease = ease;
			st.active = (maxDur > 0.001f);
		}

		float partT = 1.0f;
		if (st.active)
		{
			partT = (float)std::clamp((now - st.startTime) / st.duration, 0.0, 1.0);
			if (partT >= 1.0f)
			{
				st.active = false;
				partT = 1.0f;
			}
		}

		Style result = lerpStyleParts(st.current, st.target, getRatio(partT, st.ease));

		node.anim_.applyCssToPart(node, partName, result);

		return result;
	}

	void StyleResolver::beginStateTransition(Layout &node, UIState newState)
	{
		currentState = newState;
		ComputedStyle newTarget = resolveFor(node);
		node.internal_.pendingTransition = 0;

		if (!hasTransitionDuration(newTarget))
		{
			currentStyle = std::move(newTarget);
			transition_.reset();
			return;
		}

		const uint64_t mask = computeTransitionDirtyMask(currentStyle, newTarget);
		if (mask == 0)
		{
			currentStyle = std::move(newTarget);
			transition_.reset();
			return;
		}

		if (!transition_)
			transition_ = std::make_unique<TransitionState>();
		transition_->start = currentStyle;
		transition_->target = std::move(newTarget);
		transition_->timer = 0.0f;
		transition_->dirtyMask = mask;
		currentStyle.customProps = transition_->target.customProps;
	}

	void StyleResolver::resolvePendingTransition(Layout &node, bool instant)
	{
		ComputedStyle newTarget = resolveFor(node);
		node.internal_.pendingTransition = 0;

		if (instant || node.anim_.hasActiveImperative() || !hasTransitionDuration(newTarget))
		{
			currentStyle = std::move(newTarget);
			transition_.reset();
			return;
		}

		const ComputedStyle &prevTarget = effectiveTargetStyle();
		if (newTarget != prevTarget)
		{
			const uint64_t mask = computeTransitionDirtyMask(currentStyle, newTarget);
			if (mask == 0)
			{
				currentStyle = std::move(newTarget);
				transition_.reset();
				return;
			}

			if (!transition_)
				transition_ = std::make_unique<TransitionState>();
			transition_->start = currentStyle;
			transition_->target = std::move(newTarget);
			transition_->timer = 0.0f;
			transition_->dirtyMask = mask;
			currentStyle.customProps = transition_->target.customProps;
		}
		else if (transition_ && transition_->timer < 1.0f)
		{
			transition_->target = std::move(newTarget);
			currentStyle.customProps = transition_->target.customProps;
		}
		else
		{
			currentStyle = std::move(newTarget);
			transition_.reset();
		}
	}

	void StyleResolver::tick(Layout & /*node*/, float dt)
	{
		if (!transition_ || transition_->timer >= 1.0f)
			return;

		const ComputedStyle &target = transition_->target;
		float maxDur = target.transitionTime;
		for (const auto &spec : target.transitions)
			maxDur = std::max(maxDur, spec.duration);

		if (maxDur <= 0.001f)
		{
			currentStyle = std::move(transition_->target);
			transition_.reset();
			return;
		}

		transition_->timer += dt / maxDur;
		if (transition_->timer >= 1.0f)
		{
			currentStyle = std::move(transition_->target);
			transition_.reset();
			return;
		}

		const float elapsed = transition_->timer * maxDur;
		const uint64_t mask = transition_->dirtyMask;
		if (mask == 0)
			return;

		auto timingFor = [&](const char *propName) -> std::pair<float, TransitionFunction>
		{
			for (const auto &spec : target.transitions)
			{
				if (spec.prop == propName || spec.prop == "all")
					return {spec.duration, spec.ease};
			}
			return {target.transitionTime, target.ease};
		};

		const ComputedStyle &start = transition_->start;
		int i = 0;
#define X(T, name, def)                                                         \
	if (mask & (1ULL << i))                                                     \
	{                                                                           \
		auto [dur, ease] = timingFor(#name);                                    \
		float tp = (dur > 0.0f) ? std::clamp(elapsed / dur, 0.0f, 1.0f) : 1.0f; \
		currentStyle.name = lerpProp(start.name, target.name,                   \
									 getRatio(tp, ease));                       \
	}                                                                           \
	++i;
		BUBBLE_STYLE_PROPS(X)
#undef X
	}

	void StyleResolver::propagateInheritance(Layout &node)
	{
		if (node.children.empty())
		{
			lastInherited_.reset();
			return;
		}

		if (!lastInherited_)
		{
			lastInherited_ = std::make_unique<InheritedSnapshot>();
			writeInheritedSnapshot(*lastInherited_, node, currentStyle);
			for (auto &c : node.children)
				c->markInheritanceDirty();
			return;
		}

		const auto &prev = *lastInherited_;
		bool changed =
			prev.hovered != node.isHoveredState() ||
			prev.pressed != node.isPressedState() ||
			prev.focused != node.isFocusedState() ||
			prev.enabled != node.getEnabled() ||
			prev.checked != node.isCheckedState() ||
			prev.font != currentStyle.font ||
			!(prev.fontSize == currentStyle.fontSize) ||
			!(prev.color == currentStyle.color) ||
			!(prev.letterSpacing == currentStyle.letterSpacing) ||
			!(prev.textAlign == currentStyle.textAlign) ||
			prev.cursor != currentStyle.cursor ||
			prev.dir != currentStyle.dir ||
			prev.customProps != currentStyle.customProps;

		if (!changed)
			return;

		for (auto &c : node.children)
			c->markInheritanceDirty();

		writeInheritedSnapshot(*lastInherited_, node, currentStyle);
	}

	void StyleResolver::deriveAlignAliases(Layout &node,
										   const Style *inlineBase,
										   bool alignItemsSet, bool itemsHSet, bool itemsVSet,
										   Align styleItemsH, Align styleItemsV,
										   ComputedStyle &result)
	{
		const bool ibAlignSet = inlineBase && inlineBase->alignItems.is_set;
		if (alignItemsSet || ibAlignSet)
			return;

		const LayoutType selfType = node.getLayoutType();
		const bool ibHasH = inlineBase && inlineBase->itemsH.is_set;
		const bool ibHasV = inlineBase && inlineBase->itemsV.is_set;
		const bool hasH = itemsHSet || ibHasH;
		const bool hasV = itemsVSet || ibHasV;
		const Align hVal = ibHasH ? inlineBase->itemsH.value : styleItemsH;
		const Align vVal = ibHasV ? inlineBase->itemsV.value : styleItemsV;

		if (selfType == LayoutType::Stack)
		{
			if (hasH)
				result.alignItems = hVal;
			else if (hasV)
				result.alignItems = vVal;
			else
				result.alignItems = Align::Start;
		}
		else if (selfType == LayoutType::Vertical && hasH)
		{
			result.alignItems = hVal;
		}
		else if (selfType == LayoutType::Horizontal && hasV)
		{
			result.alignItems = vVal;
		}
	}
} // namespace ZenitUI