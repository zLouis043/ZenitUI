# ZenitUI — Roadmap

This document tracks the path from the current **alpha** state toward a
**beta** release and, eventually, **1.0**. It's both a plan and a
snapshot of the current state: each section lists what's done, what's
pending, and what's blocking.

It's derived from a full code + documentation review. The **blocking**
items (bugs, missing API, critical test gaps) are prioritized. The
**nice-to-have** items are collected at the end.

Last updated: after §7.7a (conditional `find_dependency` in `ZenitUIConfig`),
§4.10 (lean `Layout` & lazy `StyleResolver`), §4.11 (`src/components/*.cpp`
split), §5.45 (widget API & overlay consistency pass), §5.43 (per-context
`ZMarkup::Registry`), §5.44 (system cursors), §5.46 (extended ZStyle
selectors), §5.23 (`VirtualList` with node recycling), §5.22 (Drag & Drop),
§6.3 (IME & keyboard composition support), and §6.2 (RTL layout & Unicode Bidi).

---

## Status

**Current:** 🗓️ beta — the core API is frozen, no known critical bugs,
test coverage on every widget, documentation complete. Breaking
changes are still possible for post-beta work (Phases 4–8) but the
surface described in Phases 1–3 is stable.

**Next milestone:** 🚀 1.0 — feature-complete for a typical game /
tool use case, stable API, tooling available. Requires Phases 4 and 5.

**What "beta" means in this project:**

- Phase 1 (bug fixes) — complete.
- Phase 2 (missing core API) — complete.
- Phase 3 (test coverage) — complete.
- Documentation — audited and updated.

Phases 4–8 are post-beta work. They are additive and don't require
breaking the API.

### Path to 1.0 (dependency-ordered)

1. ~~**§7.7a** — Conditional `find_dependency` in `ZenitUIConfig.cmake.in`~~ ✅
2. ~~**§4.10** — Lean `Layout` & lazy `StyleResolver` (Proposal 13)~~ ✅
3. ~~**§4.11** — Split heavy widgets into `src/components/*.cpp`~~ ✅
4. ~~**§5.45** — Widget API & overlay consistency pass~~ ✅
5. ~~**§5.43** — Per-context `ZMarkup::Registry` (Proposal 14)~~ ✅
6. ~~**§5.44** — System cursors (`IPlatform::setCursor` & ZStyle `cursor:`, Proposal 15)~~ ✅
7. ~~**§5.46** — Extended ZStyle selectors (`>`, `+`, `~`, `*`, `:not()`, Proposal 16)~~ ✅
8. ~~**§5.23** — `VirtualList` with node recycling (Proposal 6)~~ ✅
9. ~~**§5.22** — Drag & Drop (Proposal 7)~~ ✅
10. ~~**§6.3** — IME & keyboard composition support~~ ✅

---

## Phase 1 — Bug fixes

Before anything else. These are known bugs or behaviors that don't
match the documented intent. They should be fixed before adding new
features.

### 1.1 `onHoverExit` fires on `Hover → Pressed`

**Severity:** high — affects every widget that uses hover callbacks
(tooltips, highlights).

**Location:** `src/Input.cpp`, `InputController::fireCallbacks`.

**Problem:** when a node is hovered and then pressed, the state
transition is `Hover → Pressed`, and the current logic fires
`onHoverExit` because `Pressed != Hover`.

**Expected:** `onHoverExit` should only fire when the pointer actually
leaves the node. `Pressed` is a geometric subset of `Hover`.

**Fix:** treat both `Hover` and `Pressed` as "hovered" in the callback
condition:

```cpp
bool wasHovered = (prevState == UIState::Hover || prevState == UIState::Pressed);
bool isHovered  = (nextState  == UIState::Hover || nextState  == UIState::Pressed);
if (isHovered && !wasHovered && node.onHoverEnter) node.onHoverEnter();
else if (!isHovered && wasHovered && node.onHoverExit) node.onHoverExit();
```

**Test:** add a test in `test_interaction.cpp` that verifies
`onHoverEnter` fires once and `onHoverExit` doesn't fire on press.

- [x] Fix the condition in `InputController::fireCallbacks`
- [x] Add regression test
- [x] Update documentation (remove the "known issue" note in
      `internals/07-input-system.md`)

---

### 1.2 `resetIfOverflowChanged` uses a stale snapshot

**Severity:** medium — causes spurious scroll resets in some sequences.

**Location:** `src/ScrollController.cpp`,
`ScrollController::resetIfOverflowChanged`; `src/StyleResolver.cpp`,
`StyleResolver::propagateInheritance`.

**Problem:** `resetIfOverflowChanged` compares the current `overflow`
against `lastInherited.overflowX/Y`. But `propagateInheritance` only
updates `lastInherited` when *some other* property changed — overflow
is not in the `changed` check. So the snapshot is updated
inconsistently, and `resetIfOverflowChanged` can see spurious changes.

**Fix:** either (a) add `overflowX` / `overflowY` to the `changed`
check in `propagateInheritance`, or (b) give the scroll controller its
own overflow snapshot, updated after `resetIfOverflowChanged` runs.

Option (b) is cleaner — it decouples the scroll system from the
inheritance snapshot, which has a different purpose.

**Test:** add a test that changes `overflow` without changing anything
else and verifies that `reset()` is called exactly once.

- [x] Move the overflow snapshot into `ScrollController`
- [x] Update `resetIfOverflowChanged` to use the local snapshot
- [x] Add regression test in `test_interaction.cpp`
- [x] Remove the "known issue" note in `internals/08-scroll-system.md`

---

### 1.3 `translateSubtree` translates portals

**Severity:** medium — affects portals inside scroll containers.

**Location:** `src/Measure.cpp`, `Layout::translateSubtree`.

**Problem:** the `isPortal()` check is commented out. Portal nodes and
their descendants get translated by the scroll offset. The portal's own
`rect` is usually overwritten in its `onUpdate`, but its **children**
are translated, which can move them unexpectedly.

**Expected:** portals should be opaque to `translateSubtree` — their
position is independent of the scroll container.

**Fix:** re-enable the check:

```cpp
void Layout::translateSubtree(float dx, float dy) {
    for (auto& c : children) {
        if (c->isPortal())
            continue;
        c->rect.x += dx;
        c->rect.y += dy;
        c->translateSubtree(dx, dy);
    }
}
```

**Test:** create a `ScrollView` with a `Popup` child, scroll it, verify
the popup's rect doesn't move.

- [x] Re-enable the `isPortal()` check
- [x] Add regression test
- [x] Verify `Dropdown` still works inside a `ScrollView`
- [x] Update `internals/08-scroll-system.md`

---

### 1.4 `Vec3` / `Vec4` filter params scale to `[0, 255]`

**Severity:** medium — affects every filter that uses those types.

**Location:** `src/FilterRegistry.cpp`, `setParams`.

**Problem:** `Vec3` and `Vec4` interpret their float arguments as
`[0, 1]`, clamp, and multiply by 255. The shader receives a `vec4` in
`[0, 255]`. This is not what a shader author expects for a `vec3` or
`vec4` uniform.

**Fix (preferred):** make `Vec3` / `Vec4` pass their values as-is (in
`[0, 1]`) via a new `setEffectVec3` / updated `setEffectVec4`. Keep
`Color` as the `uint8_t`-based type.

**Fix (alternative):** document the current behavior explicitly and
require shaders to normalize. Worse, but cheaper.

**Test:** add a filter test that sets a `Vec4` param and verifies the
uniform value. Requires a way to read back uniforms from the mock
renderer.

- [x] Decide between preferred and alternative
- [x] Implement
- [x] Add test
- [x] Update `user/09-effects.md` and `api/FilterRegistry.md`

---

### 1.5 `hitTest` ignores the current clip

**Severity:** low-medium — causes clicks on invisible parts of clipped
nodes.

**Location:** `src/Measure.cpp`, `Layout::hitTest`.

**Problem:** the final `rect.contains(p)` check doesn't account for the
active clip rect. A node clipped by an ancestor's `overflow: hidden` is
still hit-testable on its full rect.

**Fix:** intersect `rect` with `renderer->getClipRect()` before
`contains(p)`. The clip is in screen coordinates, so this requires
careful transform handling.

**Test:** create a clipped node, hit-test outside the clip but inside
the rect, verify no hit.

- [x] Implement clip-aware hit-testing
- [x] Add regression test
- [x] Consider performance (a `getClipRect()` call per node per
      hit-test)

---

### 1.6 `notifyFocusAncestors` not called on click-focus

**Severity:** low — asymmetry between Tab and click focus.

**Location:** `src/Layout.cpp`, `Layout::updateTree`.

**Problem:** when focus is granted via click, `notifyFocusAncestors` is
not called. So a container's `onDescendantFocused` doesn't fire on
click, only on Tab.

**Fix:** call `notifyFocusAncestors` after the `requestFocus` in the
pointer-pressed branch.

**Test:** create a focusable node inside a container with
`onDescendantFocused`, click it, verify the callback fired.

- [x] Add the call
- [x] Add test
- [x] Update `internals/07-input-system.md`

### 1.7 `Dropdown` hardcoda `height: VH(3.0f)` in `inlineBase`

**Severity:** medium — affects every dropdown whose trigger needs a
different height than the default.

**Location:** `src/ui/components/Dropdown.hpp`, `Dropdown::onBuild`.

**Problem:** the trigger button's `height` (and most of its visual
properties) are set with `getInlineBase()`, which wins over any
`.zstyle` rule. A user can't change the trigger's height via CSS, and
if they add padding larger than the baked-in height, the text gets
clipped to invisibility.

**Expected:** visual defaults should live in `inlineDefaults` (the
"user agent" layer), so a `.zstyle` rule can override them. Only
structural properties — like `width: 100%`, which is what makes the
trigger fill its dropdown — should stay in `inlineBase`.

**Fix:** in `onBuild`, move `height`, `background`, `radius`,
`borderColor`, `borderWidth`, `itemsH`, `itemsV` from `inlineBase` to
`inlineDefaults` for both the trigger button and the list container.

**Test:** add a test that sets `.dropdown-trigger { height: 60px; }`
in a stylesheet and verifies the trigger's actual rect height.

- [x] Move visual properties to `inlineDefaults`
- [x] Add regression test
- [x] Update `user/03-widgets.md` (Dropdown section)

### 1.8 Imperative animations don't progress

**Severity:** high — breaks every imperative animation that writes
into `inlineBase`.

**Location:** `src/ui/layout/StyleResolver.cpp`,
`StyleResolver::resolvePendingTransition`.

**Problem:** an imperative animation writes its interpolated value
into `inlineBase` on every frame. This sets `pendingTransition = true`,
which triggers `resolvePendingTransition` on the next frame. When the
new target differs from the previous one, the method resets
`transitionTimer = 0.0f` and `transitionStartStyle = currentStyle`.
Since the target changes every frame, the timer is reset every frame
and `currentStyle` never reaches it. As a result, imperative
animations produce no visible movement.

**Expected:** while an imperative animation is running, the CSS
transition system must step aside. `currentStyle` should follow the
target directly (snap), with no interpolation — the animation itself
provides the interpolation, and the resolver must not layer a second
transition on top.

**Fix:** added `AnimationPlayer::hasActiveImperative()`. In
`resolvePendingTransition`, when this returns true, `currentStyle` is
aligned immediately to the target instead of starting a transition.

**Test:** added `Anim_imperative.drives_current_style_without_transition`
in `tests/test_animations.cpp`.

- [x] Add `hasActiveImperative` to `AnimationPlayer`
- [x] Update `resolvePendingTransition`
- [x] Add the regression test
- [x] Update `internals/03-style-system.md`
- [x] Update `internals/04-animation-system.md`
- [x] Update `user/07-animations.md`

### 1.9 `CanvasLayout` draws with wrong coordinates inside the target

**Severity:** high — the canvas renders empty or clipped.

**Location:** `src/ui/components/Canvas.hpp`, `CanvasLayout::draw`.

**Problem:** `pushTarget()` resets the coordinate system to `(0, 0)` at
the target's top-left, but the node's `rect` (and its children's rects,
and `renderChrome`'s use of `rect`) are still in **screen coordinates**.
Drawing at screen coordinates inside a target of a smaller size produces
nothing visible: everything is drawn outside the target bounds.

**Expected:** the subtree must be offset by `-rect.x, -rect.y` while
drawing inside the target, so it starts at the target's `(0, 0)`.

**Fix:** push an offset transform around the subtree draw, exactly like
`Layout::drawLayer` does:

```cpp
Transform2D offsetTr;
offsetTr.pivot = {0.0f, 0.0f};
offsetTr.translate = {-rect.x, -rect.y};

r->pushTarget(target);
r->pushTransform(offsetTr);
// ... renderChrome, renderContent, children
r->popTransform();
r->popTarget();
```

**Test:** render a canvas with a child that has a known color, then
verify the target's pixels contain that color. Requires a framebuffer
readback, so this test is easiest with the real Raylib backend rather
than the mock.

- [x] Add the offset transform
- [x] Add a regression test (needs framebuffer readback)
- [x] Update `user/10-custom-widgets.md` if the canvas is mentioned

### 1.10 `pressTarget` dangling after `cullRemovedChildren`

**Severity:** high — crashes on the common pattern "onClick removes
its own item from a list".

**Location:** `src/ui/Layout.hpp`, `Layout::~Layout()`.

**Problem:** during `updateTree`, `UIContext::pressTarget` (and
`releaseTarget`, `topmostConsumer`, `hoverTarget`) are set at the
start of the frame and reset only at the end of `updateTree`. During
the recursive `update`, a node can be removed from the tree (via
`cullRemovedChildren`, after `removeFromParent()`), which frees it.
If the freed node was in one of those four pointers, any later
ancestor's `fireCallbacks` — which calls
`node.isAncestorOf(ctx.pressTarget)` — dereferences a dangling
pointer.

The pattern triggers whenever `onClick` calls `removeFromParent()`
on the clicked node (or on one of its ancestors), and a higher
ancestor of the removed node still runs `fireCallbacks` in the same
frame.

**Fix:** in `~Layout()`, reset any of the four context pointers
that equal `this`. A destroyed node leaves the context in a
consistent state, so the ancestor's check becomes a no-op.

- [x] Clear `pressTarget` / `releaseTarget` / `topmostConsumer` / `hoverTarget` in `~Layout` if they equal `this`
- [x] Add regression test in `test_interaction.cpp`
- [x] Update `internals/07-input-system.md` §10 (new pitfall: "the context pointers are cleared in `~Layout`")

### 1.11 Container doesn't shrink after a child is removed

**Severity:** medium — visible stale layout in scroll containers whose
content shrinks.

**Location:** `src/ui/Layout.hpp`, `Layout::cullRemovedChildren` and
`Layout::recomputeDirty`; `NodeInternal` bitfield.

**Problem:** when a child is removed (`removeFromParent` followed by
`cullRemovedChildren`), no dirty flag is set on the parent. So
`recomputeDirty` sees an unchanged subtree and `measure` short-circuits
on the next frame. The parent's `contentSize` and any scroll
container's `maxScroll` stay at their pre-removal values. Visible as
"the scrollbar won't disappear until the last child is removed" —
the container stays at its maximum height and keeps a scrollbar even
after the content shrinks well below it.

**Fix:** added a per-node `internal_.hadRemovedChildren` bit. Set by
`cullRemovedChildren` when at least one child is actually erased.
Consumed (OR'd and cleared) by `recomputeDirty`, which forces
`subtreeDirty = 1` on the frame of the removal. The flag propagates
upward through the normal `anyChildDirty` check.

- [x] Add `hadRemovedChildren` to `NodeInternal`
- [x] Set the flag in `cullRemovedChildren` when a child is erased
- [x] OR the flag into `recomputeDirty` and clear it
- [x] Add regression test in `test_interaction.cpp`
- [x] Update `internals/05-layout-engine.md` §7 (dirty tracking) to
      mention the "removed children" bit

### 1.12 Border clipped by `pushClip` in `drawInline`

**Severity:** high — every node with a `border` and non-`visible`
`overflow` renders the border only at rounded corners (the straight
sides are clipped).

**Location:** `src/Render.cpp`, `Layout::drawInline`.

**Problem:** `pushClip(rect)` was called before `renderChrome`, so the
border (drawn by `strokeRoundedRect` with the stroke centered on the
boundary of `rect`) was partially clipped. Only the portion inside the
rounded corners survived.

**Expected:** per the CSS box model, `overflow` clips the *content*
(padding box), not the border. The border is always visible.

**Fix:** moved `renderChrome` before `pushClip(rect)` in `drawInline`.
Children and content remain clipped; the chrome does not.

**Test:** visual verification on a node with `border: 10px;
overflow-y: auto`. No automated test was added because it requires
framebuffer readback; documented under `tests/manual/`.

- [x] Move `renderChrome` before `pushClip`
- [x] Verify that nodes with only `overflow` (no border) have no
      regressions

### 1.13 Border not subtracted from the content box in `arrangeInto`

**Severity:** high — children of a node with a `border` overlapped the
border itself.

**Location:** `src/Measure.cpp`, `Layout::arrangeInto`.

**Problem:** `arrangeInto` computed `inner = rect - padding`, but the
border stayed inside `inner`. Children were positioned on top of the
border instead of inside the padding box.

**Expected:** consistent border-box model: the content box is
`rect - padding - border`.

**Fix:**

```cpp
float bw = style_.currentStyle.borderWidth.resolveH(space.width, space.height);
Rect inner = {
    space.x + pl + bw,
    space.y + pt + bw,
    std::max(0.0f, space.width  - pl - pr - bw * 2.0f),
    std::max(0.0f, space.height - pt - pb - bw * 2.0f)};
```

The `arrange*Flow` functions receive `inner` as a parameter, so they
inherit the new computation automatically.

**Test:** `tests/test_layout.cpp`,
`Layout_arrange.border_subtracted_from_content_box`.

- [x] Subtract the border in `arrangeInto`
- [x] Add regression test

---

## Phase 2 — Missing core API

Small, high-impact additions that unblock common use cases. No new
features — just filling gaps.

### 2.1 `Slider::setValue(float)`

Add a public setter that clamps to `[0, 1]` and optionally fires
`onValueChanged`. A `bool notify` parameter (default `true`) lets
callers suppress the callback for programmatic updates.

- [x] Add method to `Slider`
- [x] Add test
- [x] Update `user/03-widgets.md` and `api/Widgets.md`

### 2.2 `Layout::removeClass` / `clearStyleClasses`

Without these, CSS animations declared under a class can't be stopped
without rebuilding the node. Also blocks dynamic styling use cases.

- [x] Add `removeClass(const std::string&)`
- [x] Add `clearStyleClasses()`
- [x] Add `hasClass(const std::string&) const`
- [x] Add tests
- [x] Update `api/Layout.md`

### 2.3 `TextInput` cursor positioning

- [x] `setCursorPos(int)` with clamping
- [x] `getCursorPos() const`
- [x] Click-to-position: on click, compute the cursor index from the
      pointer's x position
- [x] Add tests
- [x] Update documentation

### 2.4 `Layout::scrollIntoView`

Scroll the nearest scroll-container ancestor so the node is visible.
Common pattern after `requestFocus`.

- [x] Implement `scrollIntoView()` walking up to find the scroll
      ancestor
- [x] Implement `scrollIntoView(const Rect& subRect)` for partial
      visibility
- [x] Add tests
- [x] Update documentation

### 2.5 `Button` text accessor

`Btn(text, cb)` creates a `Text` child but there's no accessor. Add:

- [x] `Button::text() const` returning the current label
- [x] `Button::setText(std::string)` updating the child

### 2.6 `Text::getText()`

`setText` exists, `getText` doesn't.

- [x] Add `const std::string& getText() const`

### 2.7 `Layout::removeAllChildren()`

A safe bulk-clear for the `children` vector. Useful for rebuilding
lists.

- [x] Add method
- [x] Consider whether it should also clear `parent` pointers of the
      removed children

### 2.8 Compound selectors in ZStyle

**Severity:** high — ZStyle doesn't support `Tag.class`,
`.class1.class2`, `Tag#id`, or `Tag.class:pseudo`. The parser reads
the whole token as a single name, so `Button.btn-primary` never
matches any node.

**Location:** `src/ui/StyleParser.hpp`, the selector-splitting step
inside `parseRule`; `Style.hpp`, `SimpleSelector`; `Layout.hpp`,
`nodeMatchesSimple` and `ruleMatches`.

**Problem:** a token like `Button.btn-primary` is parsed as
`SimpleSelector{kind=Tag, name="Button.btn-primary"}`, which matches
nothing. The parser only handles a single component per token:
`Tag`, `.class`, `#id`, and their `:pseudo` variants. It does not
distinguish a *compound* selector (`Tag.class`, one node) from a
*descendant* selector (`Tag .class`, two nodes).

**Expected:** the parser must recognise compound selectors and the
matcher must require all their components to match the same node.

**Design options:**

- **A.** Extend `SimpleSelector` with optional extra components
  (`Opt<TagName>`, `std::vector<ClassName>`, `Opt<IdName>`) and
  update `computeSpecificity`, `nodeMatchesSimple`,
  `Debug::selectorToString`.
- **B.** Introduce a `CompoundSelector` struct and change
  `ThemeRule::chain` to `std::vector<CompoundSelector>`.
- **C.** Pre-process the selector string at parse time: emit one
  `SimpleSelector` per component and add a `bool compound` flag
  on the `SimpleSelector` to indicate "same node as next".

**Recommendation:** option C is the smallest change and keeps the
existing chain semantics for descendant matching.

**Test:** a stylesheet with `Button.btn-primary { background: red; }`
applied to a `Button` with class `btn-primary` must produce a red
button.

- [x] Extend the parser to split compound selectors
- [x] Update `nodeMatchesSimple` / `ruleMatches`
- [x] Update `computeSpecificity`
- [x] Add tests for `Tag.class`, `.class1.class2`, `Tag#id`, `Tag.class:hover`
- [x] Update `user/05-zstyle.md` (add a section on compound selectors)
- [x] Update `api/ZStyle.md`

### 2.9 `Modal` intercepts clicks while hidden

**Severity:** high — a hidden `Modal` blocks input to any node under it.

**Location:** `src/ui/components/Modal.hpp`, `show` / `hide` / `onBuild`.

**Problem:** the `Modal` is full-screen (`width: 100%; height: 100%`) and
`onBuild` only sets `setInteractive(false)`. Its content VStack and the
content's descendants remain enabled and interactive. The `hitTest`
doesn't check opacity, so the invisible content captures clicks on any
node that happens to be under its rect — including buttons in the page
behind it.

**Expected:** while the modal is hidden, it must not participate in
hit-testing at all. While visible, it must capture input (that's the
point of a modal).

**Fix:** `setEnabled(false)` in `onBuild` (and after `hide()`), and
`setEnabled(true)` in `show()`. Since `hitTest` returns early when
`!isEnabled`, disabling the modal prevents the recursion into its
content — the click falls through to the page.

**Test:** add a test that adds a `Modal` on the same tree as a
clickable button, positioned so that the button's rect overlaps the
modal's full-screen rect. Verify that clicking the button works while
the modal is hidden, and does not work while the modal is shown.

- [x] Disable the modal in `onBuild`
- [x] Enable it in `show()`, disable it in `hide()`
- [x] Add the regression test
- [x] Update `user/03-widgets.md` (Modal section)
- [x] Update `api/Widgets.md`

---

## Phase 3 — Test coverage

The current test suite covers the foundations well (parsing, layout
basics, basic interaction) but has gaps on composite widgets and the
scroll system.

### 3.1 Scroll system

No tests currently exist for the scroll system. Add:

- [x] `scrollTo`, `scrollToX/Y`, `scrollToTop/Bottom/Left/Right`
- [x] `getScrollX/Y`, `getMaxScrollX/Y` after arrange with overflow
- [x] Wheel event increments velocity
- [x] Inertia decays velocity over time
- [x] `maxScroll` is zero when content fits
- [x] Scrollbar thumb hit-test and drag
- [x] `resetIfOverflowChanged` (once 1.2 is fixed)
- [x] Hover freeze during scroll

### 3.2 `TextInput`

- [x] Character insertion
- [x] `Backspace` / `Delete` with cursor position
- [x] `Left` / `Right` cursor movement
- [x] `Home` / `End`
- [x] Key repeat (initial delay + interval)
- [x] `onTextChanged` fires on edit
- [x] `onSubmit` fires on Enter
- [x] `Escape` releases focus without submitting
- [x] Horizontal scroll of the cursor
- [x] Click focuses the input

### 3.3 `Text` wrapping

- [x] `setWrap(true)` with a bounded parent width
- [x] Multiple lines
- [x] Re-wrap on width change (`onLayout`)
- [x] No wrap when parent width is unbounded

### 3.4 `Dropdown`

- [x] `setSelected` fires `onChange`
- [x] Opening the list shows options
- [x] Clicking an option sets the selection and closes
- [x] Clicking outside closes
- [x] Flip above when no space below
- [x] List scrolls when options exceed the visible area

### 3.5 State transitions end-to-end

- [x] `:hover` with `transition:` interpolates over N frames
- [x] `:checked` with transition (Toggle knob)
- [x] `:focus` styling applies on focus
- [x] `:disabled` styling applies on disable
- [x] Transition completes and snaps to target

### 3.6 CSS animations end-to-end

- [x] `@keyframes` with `animation:` changes the render style
- [x] `infinite` animation keeps ticking
- [x] `alternate` reverses every other iteration
- [x] `forwards` keeps the last keyframe
- [x] `::part` animation ticks
- [x] `onAnimationsFinished` fires

### 3.7 Focus scopes

- [x] Tab stays within a scope
- [x] Nested scopes: inner scope wins
- [x] Focus release on click outside
- [x] Focus release on disable

### 3.8 Portal hit-test delay

- [x] Verify that a newly-opened portal becomes hit-testable on the
      **next** frame, not the same one
- [x] Verify that a destroyed portal is skipped

### 3.9 Media queries on viewport change

- [x] Setting `Metrics::viewport` triggers a style re-resolve
- [x] `@media (min-width: 600px)` matches / doesn't match based on the
      viewport

---

## Phase 4 — Performance

These are measurable wins. None are blocking, but they compound.

### 4.1 `Value` without heap allocation

`Value` uses `std::vector<Term>`, which allocates for any non-empty
value. Since a `ComputedStyle` has ~30 `Value` fields and is copied
every frame per node, this is the single largest allocation source.

**Options:**

- **A:** `SmallVector<Term, 2>` — covers 1 and 2 terms without
  allocation. Requires a small custom container.
- **B:** `std::variant<Term, std::pair<Term, Term>, std::vector<Term>>`
  — variant covers 1 and 2 terms, vector covers 3+. More complex API.
- **C:** `std::array<Term, N>` with a size, and a fallback to vector
  when N is exceeded. Fixed-size array is small but wastes space for
  the common 1-term case.

Recommendation: **A** — it's the least invasive and gives the biggest
win for the common case.

- [x] Implement `SmallVector<Term, 2>`
- [x] Replace `std::vector<Term>` in `Value`
- [x] Benchmark before/after
- [x] Verify no behavioral change

### 4.2 Cache `renderStyle` in `draw`

Currently every node copies its `ComputedStyle` in `draw`:

```cpp
ComputedStyle renderStyle = style_.currentStyle;
Anim::overlayCssComputed(renderStyle, anim_.css);
```

The copy involves `std::string`, `std::vector`, and
`std::unordered_map` fields.

**Options:**

- **A:** A per-node cached `ComputedStyle renderStyle_` reused each
  frame. Apply the overlay in place.
- **B:** Skip the copy when there are no active animations (the common
  case), and use `style_.currentStyle` directly.

**Recommendation:** **B** first (simple), then **A** if the cache needs
to persist.

- [x] Implement option B (fast path with no copy)
- [x] Benchmark

The copy of `ComputedStyle` is only performed when the node has
active CSS keyframe animations (`anim_.css` non-empty). When there are
none — which is the case for the vast majority of nodes, since state
transitions are handled by `StyleResolver` and not by
`AnimationPlayer::css` — `draw` skips the copy and calls
`drawWithStyle` directly with `style_.currentStyle`.

This is a pure performance optimization: the two paths behave
identically. `ComputedStyle` is ~720 bytes with the current `Value`
layout, so skipping the copy saves ~0.15 us per drawn node per frame.
On a scene with 20 visible nodes, that's ~3 us per frame — a
measurable fraction of the frame budget.

### 4.3 Rule indexing by tag

`StyleResolver::resolveFor` scans all `Theme::rules` linearly. For
stylesheets with hundreds of rules and nodes that change state
frequently, this is a hotspot.

**Fix:** `Theme` now maintains two indices, updated incrementally by
`addRule`:

- `rulesByTag[tag]` — rules whose rightmost selector is that tag.
- `rulesNoTag` — rules whose rightmost selector is a class or an id
  (they can match any node and must always be tested).

`resolveFor` scans only the bucket for the node's tag plus
`rulesNoTag`, instead of the full rule list. `::part` rules are not
indexed; they are resolved by `partFor`, not by `resolveFor`.

**Benchmark:** `system.frame.200rules` — 100 nodes, 200 rules, style
re-resolve on every node per frame.

| Before 4.3 (estimated) | After 4.3 | 
|------------------------|-----------|
| ~2.3 ms per frame      | ~1.63 ms per frame |

The estimated "before" is based on a local run with the index
disabled; see the analysis below. Because the cost of `resolveFor`
is dominated by `ComputedStyle::from` (cascade, var resolution,
inheritance) rather than by `ruleMatches`, the index helps but does
not eliminate the cost. The visible win is proportional to the rule
count: with 2 rules the index changes nothing, with 200 it halves
the matching cost.

- [x] Add the index to `Theme`
- [x] Update `resolveFor` to use it
- [x] Benchmark with a large stylesheet
- [x] Handle invalidation correctly (`clear` resets both indices)

### 4.4 Cache animation evaluation

**Severity:** low — measurable improvement, not blocking.

**Location:** `src/ui/AnimPrimitives.hpp`, `src/ui/layout/AnimationPlayer.cpp`.

**Problem:** `sampleActive` is called twice per animation per frame:
once in the tick phase (`tickIncremental` / `tickAbsolute`) to detect
whether the animation just finished, and once in the overlay phase
(`overlayCssComputed` / `overlayCssStyle`) to compute `localT` for the
keyframe evaluation. Between the two calls, `elapsed` doesn't change,
so the second call is guaranteed to return the same value as the first.

**Expected:** compute `sampleActive` once per animation per frame and
reuse the result in the overlay phase.

**Fix (implemented):** added `sampleActiveCached`, a thin wrapper around
`sampleActive` that caches `localT` and `finished` keyed on `elapsed`.
The cache fields (`cachedSampleElapsed`, `cachedLocalT`, `cachedFinished`)
are `mutable` on `ActiveCssAnimation` because `sampleActive` is logically
a read-only query. There's no frame counter: the elapsed time itself is
the cache key, so the cache is invalidated automatically whenever the
animation advances, and it survives across frames if `dt == 0`.

**Benchmark:** `micro.tickCss.100` improved by 9.1% (10.06 → 9.14 µs).
`system.frame.animated100` improved by 1.8% (275 → 270 µs).

- [x] Add `cachedSampleElapsed` / `cachedLocalT` / `cachedFinished` to `ActiveCssAnimation`
- [x] Add `sampleActiveCached` wrapper in `AnimPrimitives.hpp`
- [x] Use `sampleActiveCached` in `tickIncremental`, `tickAbsolute`,
      `overlayCssStyle`, `overlayCssComputed`
- [x] Add `micro.tickCssAndOverlay.100` benchmark
- [x] Add regression tests in `test_animations.cpp`
- [x] Update `internals/04-animation-system.md`

### 4.5 Optimize `isInheritedProp`

**Severity:** low — measurable on style resolution, not blocking.

**Location:** `src/ui/Style.hpp`, `isInheritedProp`.

**Problem:** `isInheritedProp` is called once per non-set property per
call to `ComputedStyle::from` when a parent is present. For a typical
style resolution, that's ~40 calls per node per frame. Each call is a
chain of up to 5 string comparisons:

```cpp
return name == "font" || name == "fontSize" || name == "color"
    || name == "letterSpacing" || name == "textAlign";
```

For the ~40 non-inherited properties, which is the vast majority, this
walks the entire chain and returns false.

**Expected:** short-circuit on a property's string length, since the
five inherited names have unique lengths (4, 5, 8, 9, 13).

**Fix (implemented):** dispatch on `name.size()` with a switch, then
do a single string comparison inside each case:

```cpp
inline bool isInheritedProp(std::string_view name)
{
    switch (name.size()) {
        case 4:  return name == "font";
        case 5:  return name == "color";
        case 8:  return name == "fontSize";
        case 9:  return name == "textAlign";
        case 13: return name == "letterSpacing";
        default: return false;
    }
}
```

For a property with a length that doesn't match any of the five (e.g.
`width` → 5, `padding` → 7, `background` → 10), the switch returns false
after a single integer comparison. For a property with a matching
length (e.g. `width` → 5, `minWidth` → 8, `minHeight` → 9), the single
string comparison discriminates correctly.

**Benchmark:** `micro.ComputedStyle.from_with_parent` added to
isolate the cost of the parent branch (the pre-existing
`micro.ComputedStyle.from` passes `nullptr` as parent, so it never
exercised `isInheritedProp`).

- [x] Add `micro.ComputedStyle.from_with_parent` benchmark
- [x] Rewrite `isInheritedProp` with a length-based switch
- [x] Add unit tests for the length-collision cases
- [x] Benchmark (measure improvement)
- [x] Update `api/Style.md` §"Inheritance"

### 4.6 Vector resize audit

`Layout::drawChildren` uses three member vectors (`drawNegZ_`,
`drawNormal_`, `drawPosZ_`) to partition children by stacking context
before drawing. They're reused across frames (cleared with `.clear()`,
which preserves capacity) and should reach a steady state after the
first frame with the maximum child count.

**Verification:** added `micro.tree.drawChildren.500` — a root with
500 children, all with explicit z-index, so they land in the `posZ` /
`negZ` buckets. The benchmark measures pure `draw()` cost.

**Result:** 37.1 µs with sd 1.2 µs (3%). Stable timing indicates no
per-frame allocation. `clear()` + `push_back` reaches capacity within
the first run and stays there. No code change required.

- [x] Add `micro.tree.drawChildren.500` benchmark
- [x] Verify no per-frame allocation
- [x] Document the "grow-once, then reuse" pattern in
      `internals/06-render-pipeline.md`

### 4.7 Build system: `-O2` by default

**Severity:** critical — all previous benchmark numbers were measured
against an unoptimized library.

**Location:** `Makefile` (repository root).

**Problem:** the library was compiled with `-ggdb` only, no `-O2`. The
benchmarks linked the debug library, so every measurement was inflated
by 3–10x. This was discovered when `cf17e3dc` (the commit that added
the 4.4 cache) showed every single benchmark jumping by ~2x compared
to the previous commit — a pattern too uniform to be a code
regression, and specifically impossible for benchmarks like
`micro.tree.addChild.1000` that touch no animation code.

**Fix (implemented):** the default `BUILD` profile is now `release`
(`-O2 -ggdb`). `make BUILD=debug` restores the old behavior for
interactive debugging. The fix was verified by rebuilding locally
and observing 50–90% improvements across every benchmark dominated by
framework code.

**Benchmark deltas after the fix (local):**

| Benchmark                    | Before | After | Δ |
|------------------------------|--------|-------|---|
| `micro.tickCss.100`          | 10.06  | 0.91  | -91% |
| `micro.tickImperative.100`   | 198.8  | 41.5  | -79% |
| `system.frame.static100`     | 164.4  | 42.96 | -74% |
| `system.frame.200rules`      | 1632.8 | 295.6 | -82% |
| `system.frame.animated100`   | 275.0  | 114.9 | -58% |
| `system.frame.large1000`     | 1653.1 | 500.8 | -70% |

- [x] Change `Makefile` default to `-O2 -ggdb`
- [x] Add `BUILD=debug` opt-out
- [x] Regenerate `benchmarks/baseline.json`
- [x] Update `internals/11-benchmarks.md` with a note on build profiles

### §4.8 — Style resolution caching and reverse dependency (DONE)

- `StyleResolver::resolveFor` caches the theme-only result. Key includes
  `theme.version`, `viewportGeneration`, node pointer, tag, classes,
  state flags, and ancestor state flags. Inline overlays (`inlineBase`,
  hover, pressed, focus, checked, disabled) are applied on top, so
  modifying `inlineBase` (e.g. opacity every frame) does not trigger a
  full CSS re-resolve.
- `StyleResolver::tick` uses `uint64_t transitionDirtyMask_` computed at
  `resolvePendingTransition`/`beginStateTransition`, so only the fields
  that differ are lerped. Reducing the per-frame lerp from ~46 fields to
  the number of changed fields.
- `Theme::rulesByLastSymbol` indexes rules by their rightmost selector
  (and its extras). `Layout::relevantSymbols_` records, per node, the
  set of symbols that appear in rules whose rightmost selector matches
  the node. `Layout::invalidateIfRelevant(symbol)` walks the subtree and
  invalidates only nodes whose `relevantSymbols_` contain the symbol.
- `Theme::version` is checked before using `relevantSymbols_` (the
  string_views point into `Theme::rules`); on mismatch, falls back to
  `invalidateStyleCacheRecursive` for safety.

**Impact (Windows, MinGW GCC 15.1, median of 5):**
- `system.frame.200rules`: 378 → 148 µs
- `system.frame.mixed200`: 181 → 158 µs
- `micro.tickImperative.100`: 72 → 63 µs
- `system.frame.classChange.1000` (new): ~2200 µs pre-opt → 820 µs

### 4.9 Filter layer pipeline performance

**Status:** 🟢 done (steps 0–g shipped) — design in
[PROPOSALS.md, Proposal 9](architecture/PROPOSALS.md#proposal-9--filter-layer-pipeline-performance).

**Severity:** high — severe FPS drops on animated or scrolling nodes
with `filter:`; the slowdown was much larger than the extra shader
passes alone would explain.

**Location:** `src/layout/Render.cpp` (`Layout::drawLayer`),
`src/layout/FilterRegistry.cpp`, `include/UIContext.hpp`
(`RenderStats`, `TargetPool`, `Feature::TargetSubRect`),
`backends/raylib/RaylibBackend.cpp` / `.hpp`, `include/Layout.hpp`,
`src/layout/Layout.cpp`, `include/Debug.hpp`.

**Problem (baseline before §4.9, mock backend, `master` at `b2c1046`).**
The filter region is `transformed rect ∩ clip`. Whenever its size
changed, `drawLayer` destroyed and recreated **all three** per-node
layer targets. Over 60 frames, with a 200×200 filtered node:

| Scenario | targets created (before) | targets created (after) |
|----------|-------------------------:|------------------------:|
| static, `blur` | 0 (after warm-up) | 0 (after warm-up) |
| `scale` 1.0 → 1.15, `blur + drop-shadow` | 45 | ≤ 3 |
| `rotation` +3°/frame, `blur` | 165 | ≤ 6 |
| sliding across the viewport edge, `blur` | 177 | ≤ 10 |

Also fixed: a single `drop-shadow` allocated 3 targets (now 1); a single
`blur` allocated 3 (now 2); 50 static `blur + drop-shadow` cards kept
150 targets alive (now ≤ 3 via `TargetPool`, trimmed to 0 after idle
grace period).

**Results (steps 0–f baseline; step g layer cache added on top):**

- **CPU benchmarks (Windows, MinGW GCC 15.1, mock backend, `-O3`):**
  - `system.frame.filtered50.static`: 115.87 µs
  - `system.frame.filtered50.scaleAnim`: 201.55 µs
  - `system.frame.filtered50.rotAnim`: 141.17 µs
- **Real GPU stress test (`examples/07b_effects_stress`, 50 cards):**
  - `blur + drop-shadow + rotate` (no scrolling): 400–600 FPS
  - `blur + drop-shadow + rotate` (active scrolling back and forth): ≥ 100 FPS

**Completed steps:**

- [x] **0.** `RenderStats` (`targetsCreated`, `targetsDestroyed`,
      `liveTargets`, `pushTargetCalls`, `filterPasses`) on `UIContext`,
      `Debug::renderStatsToString` / `dumpRenderStats`, and live HUD
      overlay in `examples/07b_effects_stress`
- [x] **a.** Lazy per-kind allocation: scratch only for chains of 2+
      filters, separable intermediate only when a `Separable` (with
      `downscale <= 1`) or `Custom` filter is present
- [x] **b.** Bucketed target sizes (round up to 64 px) with
      `Feature::TargetSubRect` and `IRenderer::drawTarget(t, src, dst, tint)`;
      exact-size fallback for backends without it; `FilterContext::texSize`
- [x] **c.** Shared `TargetPool` on `UIContext` (`acquire` / `release`
      in `drawLayer`, `trim` in `UIContext::endFrame`, `clear` on
      shutdown); removed `layerTarget_` / `layerScratch_` /
      `layerSeparable_` from `Layout` and `~Layout`
- [x] **d.** Raylib hygiene: colour-only framebuffers
      (`loadColorOnlyRenderTexture`, with fallback to `LoadRenderTexture`),
      move semantics for `clipStack` / `transformStack` in `pushTarget`
      / `popTarget`, cached uniform locations per shader, transparent
      string lookup in `RaylibAssetProvider` (zero `std::string`
      allocation on `getEffect` / `getFont` / `getTexture`)
- [x] **e.** Opt-in `FilterDef::downscale` (1, 2 or 4; default 1) for
      `Separable` filters; built-in `blur` stays at 1; demonstrated as
      `blur-fast` (`downscale = 2`) in `examples/07b_effects_stress`
- [x] **f.** Regression tests in `tests/test_filter.cpp` (`Filter_perf.*`:
      lazy allocation, static zero-churn, scale/rotation/clip sweeps,
      50-card pool bound + trim, nested pool layers, sub-rect fallback,
      `texSize` vs `dst`, downscale); benchmarks
      `system.frame.filtered50.{static,scaleAnim,rotAnim}` in
      `benchmarks/benches.cpp`; GPU stress example
      `examples/07b_effects_stress`
- [x] **g.** Automatic top-level layer cache in `Layout::drawLayer`:
      subtree fingerprinting (`appendSubtreeFingerprint`) with a cheap
      scalar pre-check, 2-frame stability promotion, `BlendMode::Premultiplied`
      blitting for silhouette filters, and 120-frame idle eviction
      (`maybeEvictStaleLayerCache`).

**Contract change.** `FilterContext` gained `texSize` (the real size of
the source texture). Built-in filters were updated; `assets/blur.fs`
already normalized by `texSize` and required no changes. Custom filters
that derive texel size from `dst.width` / `dst.height` must use
`texSize`.

**Docs still to update:**

- [ ] `user/09-effects.md` §1.1 and §7.4 — update target count and
      explain `TargetPool`, bucketing, and `downscale`
- [ ] `internals/06-render-pipeline.md` — update `drawLayer` and §13.2
      ("Target caching") for pooling and 64 px bucketing
- [ ] `api/FilterRegistry.md`, `internals/09-backend.md`,
      `internals/10-debug.md`, `internals/11-benchmarks.md`

### 4.10 Lean `Layout` & lazy `StyleResolver`

**Status:** 🟢 done — design in
[PROPOSALS.md, Proposal 13](architecture/PROPOSALS.md#proposal-13--lean-layout-and-lazy-styleresolver).

**Problem:** every `Layout` embedded 4 `ComputedStyle` instances, 7 sparse
`Style` structs (`inlineDefaults`, `inlineBase`, `inlineHover`,
`inlinePressed`, `inlineDisabled`, `inlineFocus`, `inlineChecked`), an
`InheritedSnapshot`, and part transition maps directly by value (~32 KB
per node), penalizing node creation, teardown, and cache locality.

**What landed:**

- Moved cold storage in `StyleResolver` behind 7 lazy `std::unique_ptr`
  members (`inlineDefaults_`, `inlineBase_`, `inlineStates_`,
  `transition_`, `themeCache_`, `partTransitions_`, `lastInherited_`).
- Transition buffers are skipped when `transitionTime == 0` and
  `transitions.empty()`, and freed as soon as a transition settles;
  `lastInherited_` is skipped on leaf nodes (`children.empty()`);
  `resolveFor` short-circuits null inline overlay blocks.
- Routed core and widget accesses through `ensureInlineBase()`,
  `ensureInlineDefaults()`, `initImmediate()`, `restartTransition()`,
  `isTransitioning()`, `transitionProgress()`, and `effectiveTargetStyle()`.
- Added portable relative `static_assert` size guardrails and lazy-storage
  tests in `tests/test_style.cpp`.

**Impact (Windows, MinGW GCC 15.1, `-O3`, median of 3 runs):**

- **Footprint:** `sizeof(StyleResolver)` dropped to `2840 B`
  (`sizeof(ComputedStyle) + 64 B`, >90% reduction); `sizeof(Layout)`
  dropped to `4016 B`.
- `parse.zmarkup.100elements`: `10.40 → 2.46 µs` (-76%)
- `micro.tree.removeAllChildren.1000`: `22.65 → 1.55 µs` (-93%)
- `system.frame.200rules`: `208.88 → 148.90 µs` (-29%)
- `system.frame.large1000`: `792.17 → 685.13 µs` (-14%)
- `system.frame.classChange.1000`: `786.57 → 671.47 µs` (-15%)
- `system.frame.filtered50.scaleAnim`: `175.49 → 133.01 µs` (-24%)
- `sdl3.frame.virtual_scroll_10k`: `1634.27 → ~540 µs` (-67%)
- `raylib.frame.virtual_scroll_10k`: `894.27 → ~675 µs` (-25%)

- [x] Move inline state overrides (`hover`/`pressed`/`focus`/`checked`/`disabled`) into lazy `InlineStateStyles`
- [x] Allocate transition state (`start`, `target`, `dirtyMask`, `timer`) lazily only while transitioning
- [x] Move `partTransitions`, `themeCache_`, and `lastInherited_` behind lazy storage
- [x] Add `sizeof(Layout)` / `sizeof(StyleResolver)` regression assertions and re-run `system.frame.large1000` benchmarks

### 4.11 Compile-time reduction: split heavy widgets into `.cpp`

**Status:** 🟢 done.

**Severity:** medium-high — all 17 built-in widgets live completely in
`include/components/*.hpp` (including ~500-line `TextInput.hpp` and
`TextArea.hpp`), and `Layout.hpp` inlines heavy bodies (`renderChrome`,
`addClass`, `setVisible`). Any edit triggers wide recompilation across
every TU including `ZenitUI.hpp`.

**Goal:** mirror the §5.39 `ZMarkup.cpp` split by moving non-template
implementations of heavy widgets into `src/components/*.cpp` and moving
large non-hot `Layout` methods into `src/layout/Layout.cpp`.

- [x] Add `src/components/*.cpp` glob to `CMakeLists.txt`
- [x] Split `TextInput`, `TextArea`, `Text`, `Dropdown`, `VirtualView`
- [x] Split `Popup`, `Tooltip`, `Modal`, `CanvasLayout`, `Slider`, `ProgressBar`, `Checkbox`
- [x] Move heavy non-inline `Layout` methods (`renderChrome`, class/id helpers) into `src/layout/Layout.cpp`
- [x] Verify clean build on GCC, Clang, Apple Clang, MinGW, and MSVC

### 4.12 Compact `Value`, COW style containers & lean `Layout`

**Status:** 🟢 done.

- [x] Tag-pack `Value` to 8 bytes (`Spacing` → 32 B) with inline single-term fast-path and ref-counted heap payload for linear sums/ASTs
- [x] Convert `customProps`, `unresolvedProps`, `transitions`, `animations`, `filters`, `gridTemplate*`, and `FontStack` to 8-byte Copy-on-Write containers (`SharedPropMap`, `SharedVector`, `FontStack`) and keep `ThemeCache` active with `:root` custom properties
- [x] Narrow style enums to `uint8_t`, pack `BUBBLE_STYLE_PROPS` by alignment, allocate `AnimationPlayer` and `effectName_` lazily, and replace per-node `drawChildren` scratch vectors with a zero-alloc fast path
- [x] Add `tests/test_memory_footprint.cpp` (`ComputedStyle`: 488 B, `Style`: 800 B, `StyleResolver`: 552 B, `Layout`: 1296 B on GCC; -32% to -51% across system frame benchmarks)

---

## Phase 5 — Feature completion

Not blocking for beta, but needed for 1.0.

### 5.1 Text input (advanced)

✅ **Done.** `TextInput` now supports selection, text replacement, and integration with the system clipboard via `IPlatform`. Mouse clipping restricts overflow. The Undo/Redo history stack and double/triple click selection have been implemented.

- [x] Selection (shift+arrow, shift+home/end, mouse drag)
- [x] Cut / copy / paste (`Ctrl+C`, `Ctrl+V`, `Ctrl+X`)
- [x] Select all (`Ctrl+A`)
- [x] Click-to-deselect / replace selection on type
- [x] Undo / redo (`Ctrl+Z`, `Ctrl+Y`) 
- [x] Double-click to select word 
- [x] Triple-click to select all

### 5.2 Font handling

- [x] Font fallback chain (e.g. `font: mont, calibri, sans`)
- [x] Runtime font loading / registration
- [x] Font metrics & layout caching — vertical metrics cached on
      `FontRecord`, shaped layouts cached per context in
      `TextEngine::layoutCached` (LRU cache, default 256 entries,
      invalidated automatically on `loadFont` / `unloadFont` / DPI change)

**Notes.**
- `FontStack` lives in `Style.hpp` as `SmallVector<std::string, 3>` with
  implicit constructors from `const char*`, `std::string`,
  `std::string_view`. The `font` property in `ComputedStyle` and
  `Style` is now `FontStack`.
- `parseFontStack` (in `StyleAttr.hpp`) splits on commas, trims, and
  honors `"..."` / `'...'` quotes for family names containing spaces.
- Font ownership and fallback moved from `IAssetProvider` into
  `UIContext::textEngine` (§5.41): `TextEngine::loadFont`,
  `loadFontFromMemory`, `unloadFont`, `getFont`, and `resolveFont`
  handle per-context font lifecycle, and `TextEngine` performs
  per-grapheme-cluster font fallback during HarfBuzz shaping.

### 5.3 `calc()` extensions

- [x] `min(a, b)` / `max(a, b)` / `clamp(min, val, max)`
- [x] `round()`, `floor()`, `ceil()`
- [x] `mod()`

### 5.4 Filter and effect chaining

Two separate limitations:

**5.4a — Filter-to-filter chaining.** ✅ Done.

Each filter in a `filter:` list now reads the previous filter's output
instead of the original `layerTarget_`. `filter: blur(2px), sepia(0.6)`
composes as `sepia(blur(original))`, matching CSS's order semantics.

The chain uses a ping-pong between `layerTarget_` and `layerScratch_`:
each filter reads from one target and writes to the other, alternating
per step. The last filter writes to the framebuffer with the node's
opacity applied; intermediate writes use full opacity to avoid
compounding alpha.

A third target (`layerSeparable_`) was added to `Layout` for `Separable`
patterns (blur): their H-pass intermediate would otherwise overwrite
one of the two ping-pong targets mid-computation. It's allocated
lazily, with the same dimensions as the other two.

`FilterContext` gained a `write_target` field. A filter that receives
a valid `write_target` renders into it; a filter that receives an
invalid one is the last in the chain and writes to `ctx.region` with
`ctx.opacity` applied. Custom filters must honor this contract.

- [x] Add `write_target` to `FilterContext`
- [x] Update `applySinglePass` / `applySeparable` / `applySilhouette`
      to write to `write_target` when valid
- [x] Add `layerSeparable_` to `Layout` (allocated lazily in `drawLayer`)
- [x] Rewrite the chain loop in `drawLayer` to ping-pong between the
      two main targets
- [x] Extend `MockRenderer` to support effects and count `pushTarget`
- [x] Add `Filter_chaining.two_filters_ping_pong_through_targets` test
- [x] Verify visually in `examples/07_effects` (three new cards:
      blur → sepia, blur → sepia → drop-shadow, drop-shadow → blur)
- [x] Update `user/09-effects.md` §1.5, §3.3, §7
- [x] Update `internals/06-render-pipeline.md` §4.5 and Pitfalls
- [x] Update `api/FilterRegistry.md` §6 and §7

**5.4b — `effect:` and `filter:` on the same node.** ✅ Done (documentation).

The two properties operate at different pipeline levels:

- `effect:` pushes a shader around the node's own draw calls. Each
  primitive is processed individually — the shader does not see the
  composited subtree.
- `filter:` renders the subtree into a target and processes the
  composited image.

When both are set, the effect runs first (during the subtree render
into the layer target, once per draw call), then the filter chain
runs on the composite. This is intentional: the two serve different
purposes and combining them is valid but rare.

Decision: document rather than unify. Unifying would collapse the
two properties into one at the cost of a breaking change to the
`.zstyle` surface, and would lose the ability to express per-primitive
shaders. Not worth it for a rare use case.

- [x] Document the behavior in `user/09-effects.md` §7.5
- [x] Explain the pipeline order, when each is appropriate, and how
      to get "one shader on the composite" semantics via a `Custom`
      filter
- [x] Note the cost when both are used together
- [ ] (Deferred) If per-primitive shader needs grow, revisit and
      consider making `effect:` a shorthand for a single-pass
      `Custom` filter that operates on the composite

A future revisit could unify `effect:` as a shorthand for a
single-pass `Custom` filter, but the current split is preserved
because it covers the per-primitive use case cleanly.

### 5.5 Nested render targets

✅ **Done.** `RaylibRenderer` now maintains a stack of active render targets and OpenGL matrices, allowing filtered nodes to be nested inside other filtered nodes seamlessly.

- [x] Implement a target stack in the backend
- [x] Update `isLayer` in `Layout::draw` to check `supports(Feature::NestedTargets)`
- [x] Verify in tests
- [x] Update documentation

### 5.6 Rotation in `drawLayer`

The transformed bounding box used for the filter region now accounts
for rotation, not just scale and translate. The four corners of `rect`
are transformed by `applyTransform` (translate, scale, rotate around
the node's center), then the AABB is taken from the four results.

This matches the same transform used by `transformClipToScreen` (in
the backend) and by `hitTest` in its inverse form, so "the node's
transformed area" is computed consistently everywhere.

- [x] Apply `Transform2D::rotationDeg` to the four corners
- [x] Compute the AABB
- [x] Use it for the region
- [x] Add test (`Filter_rotation.region_covers_rotated_bbox`)
- [x] Remove the "rotation ignored" pitfall from internals/06-render-pipeline.md

### 5.7 `Popup` / `Dropdown` open/close callbacks

- [x] `Popup::onOpen`
- [x] `Dropdown::onOpenChanged`
- [x] `Modal::onShow` / `onHide`

### 5.8 `Layout::hasClass`, `Layout::hasId`

- [x] Simple accessors

### 5.9 Vector accessor for callbacks

Currently callbacks are individual `std::function` fields. A future
version could expose a vector for multi-listener patterns. Not critical
but sometimes needed.

**Status:** ❌ declined.

Decision: single-callback model is sufficient. Frameworks that need
multi-listener (Qt, WPF) pay a complexity cost that isn't justified
for game/tool UI. When two listeners are needed, compose them with a
lambda at the call site:

```cpp
    btn->onClick = [a, b]() { a(); b(); };
```

Revisit only if real usage shows the lambda pattern becomes a
significant boilerplate source (>50 occurrences in a typical app).

### 5.10 Live reload for `.zstyle` — delegated to the consumer

**Moved out of the library scope.**

Hot reload is a consumer concern, not a library concern. ZenitUI
provides all the primitives a project needs to implement it externally:

- `Theme::get().clear()` resets the loaded stylesheets.
- `ZMarkup::loadStyleFile(path)` reloads them.
- `UIContext::get().invalidateStyles()` (added in 5.10a, see below)
  forces every node to re-resolve on the next frame.

The decision of *when* to reload (file mtime polling, native file
watchers, editor integration) and *what* to reload (all stylesheets,
just the one that changed) belongs to the project. The project for example
implements its own in `src/core/StyleHotReload.hpp`.

This is the pattern for future proposals: if the feature only makes
sense for one kind of consumer, it stays out of the library.

### 5.10a `UIContext::invalidateStyles()` — small helper

Currently the only way to force a full style re-resolve is to bump
`UIContext::viewportGeneration` manually:

```cpp
UIContext::get().viewportGeneration++;
```

This works, but it's using a media-query counter for a purpose it
wasn't designed for. The intent isn't obvious from the call site.

Add a `void invalidateStyles()` method that bumps the counter (and
does nothing else for now, but is the natural place for future
invalidation logic):

```cpp
void invalidateStyles() { viewportGeneration++; }
```

Callers become self-documenting:

```cpp
Theme::get().clear();
ZMarkup::loadStyleFile("assets/game.zstyle");
UIContext::get().invalidateStyles();
```

- [x] Add `UIContext::invalidateStyles()`
- [x] Update `api/UIContext.md`
- [x] Update the live-reload example in `user/05-zstyle.md` (if it exists)

### 5.11 `Layout.hpp` restructuring

`Layout.hpp` is the largest single header in the project. It declares
~50 public methods, ~20 protected boolean flags, ~20 protected fields,
four `friend struct` declarations, and the entire CRTP helper
`TLayout<Derived, Base>`. Every widget includes it, so it's on the
critical path for compile time.

Four strategies have been identified, in increasing order of scope and
risk. They're listed here for context — not all of them should be
adopted.

#### 5.11a — Group state flags into a bitfield struct

Today, the ~20 boolean flags on `Layout` are declared individually:

```cpp
bool isInteractive{true}, blocksRaycast{false}, isHovered{false},
     wantsRemoval{false}, pendingTransition{true}, isEnabled{true};
bool isFocused{false};
bool isFocusable_{false};
// ... etc
```

Grouping them into a single bitfield struct would:

- Cut ~20 bytes per node (marginal but real on large trees).
- Remove ~20 lines from the header.
- Make the state of a node readable at a glance.

The caveat: bitfield layout is implementation-defined by the ABI, and
you can't take the address of an individual bitfield member. The
current code reads flags by value (`node.isHovered`, `node.getEnabled()`)
and only ever takes the address of the whole `Layout` (e.g.
`ctx.hasFocus(&node)`), so the conversion is technically compatible.
But it needs careful testing, especially for anything that relies on
`memcmp` / `operator==` on a `Layout` (unlikely, but worth checking).

Priority: medium. Not blocking, low risk if tested.

#### 5.11b — Event listener array (5.9)

See 5.9. Already planned.

#### 5.11c — Remove `friend` declarations

The four subsystems (`StyleResolver`, `AnimationPlayer`,
`InputController`, `ScrollController`) are `friend`s of `Layout` so
they can write directly into its private state during the frame.

Removing the `friend`s would force the subsystems to operate on an
explicit state struct, with `Layout` applying the result:

```cpp
auto newState = input_.computeState(rect, ctx.pointer);
if (newState.isHovered != flags.isHovered) {
    flags.isHovered = newState.isHovered;
    flags.pendingTransition = true;
}
```

This is cleaner on paper. But it costs: one struct construction +
return + copy per subsystem per node per frame. On `system.frame.large1000`
(1000 nodes), that's measurable. The `friend` approach is what keeps
the per-node update path tight.

**Decision: not recommended.** The `friend` declarations are a
deliberate design choice, not a smell. If future profiling shows the
subsystems are hot spots, optimize them within the current structure
instead of paying the composition cost.

#### 5.11d — Split into `DOMNode` / `StyledNode` / `Layout`

The "fat node" pattern is what every retained-mode UI framework ends
up with (HTMLElement in the browser, Node/Node2D in Godot, etc.). A
three-level hierarchy would separate:

1. `DOMNode` — parent, children, `addChild`, `removeFromParent`,
   `nodeId`, event listeners.
2. `StyledNode : DOMNode` — classes, tag, `StyleResolver`,
   `AnimationPlayer`.
3. `Layout : StyledNode` — `rect`, `measure`, `arrange`, `draw`,
   `ScrollController`.

This is the "correct" architecture for a large framework. But:

- It breaks the `TLayout<Derived, Base = Layout>` CRTP pattern. Every
  widget would need to pick its base explicitly.
- It breaks the public API. Code that does `node->size(...)` would
  need to know whether `size` lives on `StyledNode` or `Layout`.
- It changes `friend` targets and every existing include.

**Decision: deferred to post-1.0.** Not worth the churn while the
framework is still in beta. Revisit when:
- Compile time becomes a real problem (>30s incremental builds on a
  typical machine).
- Multiple stakeholders need to work on style / layout / DOM in
  parallel without stepping on each other.
- A plugin system needs to expose "just the tree" without the drawing
  half.

- [x] 5.11a — Group state flags into a bitfield struct (low risk)
- [ ] 5.11b — Listener array (tracked in 5.9)
- [x] 5.11c — Remove `friend` — declined, deliberate design choice
- [ ] 5.11d — Split hierarchy — deferred to post-1.0

### 5.12 ZMarkup / ZStyle ergonomics

Four small gaps that made the DSL awkward for anything beyond the
simplest markup. All resolved.

**5.12a — Canvas / Modal / Popup in `registerBuiltins`.** ✅

Previously, using these three widgets from ZMarkup required building a
custom `Registry` in user code, for no reason. They're regular widgets
with no constructor arguments, so they belong in the default registry.

`Tooltip` (needs an owner) and `ImageContainer` (needs a texture) stay
unregistered — those genuinely can't be expressed by the grammar.

**5.12b — `UINode::context()`.** ✅

`UINode` held a `BuildContext` internally but didn't expose it. Any
user who wanted to look up nodes by id from outside of `find()`, or
who wanted to extend a tree at runtime with the same registry, had to
re-run `parse` + `Registry` + `create` manually. `context()` returns
the shared pointer directly.

**5.12c — `rgb()` / `rgba()` in `.zstyle`.** ✅

The color parser handled named colors and hex only. `rgb(r, g, b)`
and `rgba(r, g, b, a)` are now recognized, with values clamped to
their valid ranges. Components follow the CSS convention: 0–255 for
the color channels, 0.0–1.0 for alpha.

**5.12d — `ZMarkup::loadMarkupFile`.** ✅

Symmetric to `ZMarkup::loadStyleFile`. Reads a `.zmarkup` source from
a file and returns a `UINode`. Missing file → null root + error log.

- [x] 5.12a — Register Canvas / Modal / Popup
- [x] 5.12b — Expose `UINode::context()`
- [x] 5.12c — Support `rgb()` / `rgba()`
- [x] 5.12d — Add `loadMarkupFile`

### 5.13 Content slot for composite widgets

**Done for `Modal`. Others left as default.**

Composite widgets build internal structure in `onBuild()`. When ZMarkup
adds children to such a widget, those children used to become siblings
of the internal content wrapper instead of children of it. This broke
the wrapper's animations — the most visible case was `Modal`, whose
"Intro" slide didn't apply to markup children.

**Design (implemented):** a virtual `Layout::contentTarget()` returning
the node children should be attached to. Default: `this`. `Modal`
overrides it to return its internal `content` VStack. `ZMarkup::create`
now attaches children via `contentTarget()` instead of calling
`addChild()` directly.

| Widget | Overrides `contentTarget()`? | Why |
|--------|------------------------------|-----|
| `Layout`, `Panel`, `VStack`, `HStack`, `Stack`, `Text`, `Button`, `Checkbox`, `Slider`, `ProgressBar`, `TextInput`, `ScrollView`, `Canvas` | No (default `return this`) | No internal wrapper |
| `Modal` | Yes → `content` VStack | Children need to live inside the animated wrapper |
| `Popup` | No | Content is the direct children; no wrapper |
| `Dropdown` | No | Internal structure (trigger + list) isn't a content slot |
| `Toggle` | No | Knob is decorative; children are unusual and default behavior is documented |

- [x] Add `Layout::contentTarget()` virtual, default returns `this`
- [x] Override in `Modal`
- [x] Update `ZMarkup::create` to use `contentTarget()`
- [x] Add tests (3: Modal-with-children, Stack-with-children, nested layout)
- [x] Update `user/04-zmarkup.md` §2.6
- [x] Update `api/Layout.md` §5
- [x] Update `api/Widgets.md` (`Modal` section)

If a future widget needs its own content slot, the override is a
one-liner. The pattern is settled.

### 5.14 CanvasLayout respects `effect:`

**Done.**

`CanvasLayout` is the only widget that overrides `Layout::draw()`
completely, because it renders its subtree into an offscreen target
and composites the result. The consequence was that `effect:` in
`.zstyle` never reached the canvas — the effect was resolved during
`Layout::draw()`, which the canvas bypasses. Binding a shader required
`setShader()` from C++, even though the docs mark that API as a
legacy path.

Fix: `Layout` gains a protected helper `resolveActiveEffect()` that
returns the effect to apply, with a documented priority:

1. `effect:` from the current style (if resolved to a valid handle).
2. `setShader()` handle (if set).
3. Invalid handle (no effect).

`CanvasLayout::draw()` calls `resolveActiveEffect()` and pushes the
returned handle around the final `drawTarget`. Other widgets are
unaffected — they go through `Layout::draw()`, which already calls
`resolveEffectIfNeeded` and pushes `currentEffect_` in the same
priority order.

- [x] Add `Layout::resolveActiveEffect()` (protected)
- [x] Use it in `CanvasLayout::draw()`
- [x] Add `pushEffectCount` to `MockRenderer`
- [x] Add test (`Canvas.effect_property_pushes_shader`)
- [x] Update `api/Widgets.md` CanvasLayout section
- [x] Update `api/Layout.md` §14 with the new hook

### 5.15 Unified per-button input

**Done.** The input system used to have per-button hardcoded fields on
`PointerState` (`down`, `pressed`, `released`, `rightDown`,
`rightPressed`, `rightReleased`), separate consumption flags on
`UIContext` (`clickConsumed`, `rightClickConsumed`), and a separate
dispatch path for Left (with `onClick`/`onPress`/`onRelease`) and
Right (with `onRightClick`). Middle was not supported at all.
Extending to a new button required touching 5+ files with no
safety net.

The refactor replaces all of that with a single `MouseButton` enum
as the canonical index:

- `PointerState` exposes `std::array<ButtonState, (size_t)MouseButton::Count> buttons`
  with an `operator[]`. Each `ButtonState` carries `down` /
  `pressed` / `released`.
- `UIContext` exposes
  `std::array<bool, (size_t)MouseButton::Count> buttonConsumed`
  with `consumeClick(MouseButton)` / `wasConsumed(MouseButton)`
  helpers.
- `InputController::fireCallbacks` unifies Left and Middle through a
  `fireClickButton(MouseButton, isLeftLegacy)` lambda. Right stays on
  its own block because its semantic (one-shot on press) is different.
- `Layout` gains `onButtonPress`, `onButtonRelease`, `onButtonClick`,
  each `std::function<void(MouseButton)>`. They fire for Left and
  Middle. The legacy `onClick` / `onPress` / `onRelease` still fire
  for Left, so existing code is unaffected.

**Design decisions:**

- **Right is deliberately not unified.** Its historical semantic is
  "fire on press, one-shot" (context menus). Unifying it under the
  press+release click model would lose that behavior. If a future
  design wants the unified model for Right, it's a new decision, not
  a regression of this refactor.
- **Left fires both legacy and unified.** If a user sets both
  `onClick` and `onButtonClick`, both fire. This is the "both were
  explicitly requested" case, not a bug.
- **Middle fires only unified.** There is no legacy Middle callback,
  so `onButtonClick(MouseButton::Middle)` is the only way to react
  to it.

**Backward compatibility.** User code that uses only `onClick`,
`onPress`, `onRelease`, `onRightClick`, `pointer.pos`, `wheelY`,
`modifiers`, and `inputEvents` continues to work unchanged. The
breaking changes are limited to:

- `pointer.pressed` / `pointer.down` / `pointer.released` →
  `pointer[MouseButton::X].pressed` / `.down` / `.released`
- `pointer.rightPressed` / `rightDown` / `rightReleased` → same
  pattern with `MouseButton::Right`
- `ctx.clickConsumed` / `ctx.rightClickConsumed` →
  `ctx.wasConsumed(MouseButton::X)`
- `ctx.consumeClick()` / `ctx.consumeRightClick()` →
  `ctx.consumeClick(MouseButton::X)`

**Extending to a new button is now a 2-step change:** add an enum
value before `MouseButton::Count`, then populate it in the backend's
`IPlatform::pointer()`. The framework propagates it automatically
(array sizes, `anyPressed`/`anyReleased`/`anyDown` loops, per-button
consumption flags). See `internals/07-input-system.md` §9.2.

**Cleanup during the refactor:**

- `examples/09_custom_widget/Rating.hpp` had **two** bugs:
  `pointer.pressed` (introduced by the refactor) and
  `pendingTransition = true` (pre-existing — the field moved to
  `internal_.pendingTransition` at an earlier flag refactor and the
  example was never updated). Both fixed.
- `examples/00_demo/SettingsScreen.hpp` had `pointer.pressed` in
  `onUpdate`. Fixed.

**Known limitation introduced:** `pressTarget` is a single pointer,
not per-button. A press on Middle overwrites `pressTarget` from a
still-held Left. Multi-button simultaneous interactions aren't
supported. In practice, mouse users don't hold two buttons at once,
and the limitation is documented in
`internals/07-input-system.md` §10.

- [x] Add `MouseButton` enum (`Left`, `Right`, `Middle`, `Count`) in `CoreTypes.hpp`
- [x] Rewrite `PointerState` with `std::array<ButtonState, N>` + `operator[]`
- [x] Add `buttonConsumed` array + `consumeClick` / `wasConsumed` to `UIContext`
- [x] Rewrite `InputController::fireCallbacks` with `fireClickButton` lambda
- [x] Add `onButtonPress` / `onButtonRelease` / `onButtonClick` to `Layout`
- [x] Rewrite `Layout::updateTree` with `anyPressed` / `anyReleased` / `anyDown`
- [x] Update `RaylibPlatform::pointer()` to populate all three buttons
- [x] Verify `tests/test_interaction.cpp` covers the new callbacks (5 tests: Middle press, Middle click, Left fires both legacy+unified, Right doesn't fire unified, Middle on empty area)
- [x] Verify `tests/Mocks.hpp` has `pressMiddle` / `releaseMiddle` / `holdMiddle` helpers
- [x] Update `docs/internals/07-input-system.md` (§1.1, §1.2, §2.1, §2.4, §2.5, §3.2, §3.3, §3.6, §5.3, §5.4, §7.3, §9.2, §10)
- [x] Update `docs/internals/02-lifecycle.md` (§3.2, §3.3, §3.6)
- [x] Update `docs/user/06-events.md` (§2, §3, §3.1, §4, §5, §6.1, §10.2, §14, §15)
- [x] Update `docs/user/10-custom-widgets.md` (§5.4, §8.1)
- [x] Verify `docs/api/Layout.md` already documents `onButton*` correctly (no change needed)
- [x] Verify `docs/api/UIContext.md` already documents `buttonConsumed` array correctly (no change needed)
- [x] Fix `examples/09_custom_widget/Rating.hpp` (2 bugs)
- [x] Fix `examples/00_demo/SettingsScreen.hpp` (1 bug)

### 5.16 `ref`: separation of style identity and logic lookup

**Done.**

Today `Layout::nodeId` (set by `#id` in ZMarkup) is the only way to
look up a node from C++. This conflates two distinct concepts:

1. **Style identity** — `#id` participates in CSS specificity as an
   id selector `(1, 0, 0)`, beating any class. It's meant for unique
   elements.
2. **Logic identity** — the string C++ uses to look up the node.

For a list of 100 delete buttons, each button needs a unique logic
handle but **not** a unique style id — they all want the same style.
The old pattern forced users to set `#delete_1`, `#delete_2`, ... on
each one, polluting the cascade and the `byId` map.

The fix introduces a separate **`ref`**:

- `Layout::ref` — public `std::string` field, populated from `@name`
  in ZMarkup.
- `Layout::setRef(const std::string&)` — setter.
- `Layout::withRef(const std::string&)` — fluent, on `TLayout`.
- `Element::ref` — populated by the ZMarkup parser from `@name`.
- `BuildContext::byRef` — `unordered_map<string, vector<shared_ptr<Layout>>>`,
  populated by `Registry::create`.
- `UINode::ref<T>(name)` — returns the first match, warns if not
  found or ambiguous.
- `UINode::refAll<T>(name)` — returns all matches, `{}` + debug log
  if not found.

`find` (by `#id`) is unchanged in behavior, except that it now logs a
warning (once per `UINode` handle, not per frame) when the id is not
found. Silent `nullptr` returns are gone for the common typo case.

**Design decisions:**

- **`ref` and `id` are orthogonal.** A node can have both
  (`Button#save@main_save`), only one, or neither. They map to
  different fields (`nodeId` and `ref`) and different maps (`byId`
  and `byRef`).
- **`@ref` is not a CSS hook.** `.zstyle` has no `@` selector, no
  `[ref="..."]` attribute selector. Styling a node by ref is not
  supported and not planned. Use classes for styling, refs for
  lookup.
- **`withRef` over `ref()`.** The fluent method would shadow the
  inherited public `ref` field if it were named `ref()`. `withRef`
  matches the `with(child)` pattern and is unambiguous.
- **Per-handle warning dedup.** `find`/`ref` warnings are deduplicated
  via a per-`UINode` `unordered_set<string>`, so a typo'd id in a
  loop doesn't spam the log. `refAll` on an empty list is `Debug`,
  not `Warning`, because empty lists are legitimate.
- **`@ref` in `on*` helpers deferred.** `ui.onClick("@delete", cb)`
  would attach the callback to every node with the ref. Useful but
  not required — deferred to a follow-up, since `@` in an id is
  currently undefined behavior, so the addition would be
  backwards-compatible.

**Backward compatibility.** `#id`, `find`, `byId`, and every CSS
selector involving `#id` are unchanged. The only behavior change is
the new warning on `find` misses. Code that ignored the `nullptr`
return and kept going still works — the warning is informational.

**Known limitation.** `ref` mutation after `Registry::create` does
not update `byRef`. A future `UINode::setRef` method would fix this;
not in the current scope.

- [x] Add `Layout::ref` public field
- [x] Add `Layout::setRef` / `TLayout::withRef`
- [x] Add `Element::ref` + parser `@name`
- [x] Add `BuildContext::byRef` + `Registry::create` population
- [x] Add `UINode::ref<T>` / `refAll<T>` + warning dedup
- [x] Add warning on `UINode::find<T>` miss
- [x] Update `Debug::dumpTree` / `dumpStyle` to show `@ref`
- [x] Add tests (14 new in `test_zmarkup_build.cpp`, 4 in `test_layout.cpp`)
- [x] Update `docs/user/04-zmarkup.md` (§2.3/§2.4 split, §3 table, §4.5, §10 pitfalls)
- [x] Update `docs/api/ZMarkup.md` (§2, §4, §5, §6, §10)
- [x] Update `docs/api/Layout.md` (§3, §12)
- [x] Update `docs/CHEATSHEET.md` (Id vs Ref table)
- [x] Update `docs/GLOSSARY.md` (Ref entry)

### 5.17 `Bindable<T>`: lightweight data binding

**Done.**

Wiring a model value to one or more widgets required a `std::function`
callback on each widget and manual capture of every widget that
displayed the value. For a settings screen with a volume slider
driving a progress bar and a percentage label, the boilerplate added
up fast, and a `shared_ptr` capture in the callback created a
reference cycle that kept widgets alive after the screen was closed.

`Bindable<T>` is a header-only observable value:

- Holds a `T` and notifies subscribers when the value changes.
- `set(v)` short-circuits when `v == current` — no notification, no
  assignment.
- `onChanged(cb, fireImmediately)` returns a `Subscription`.
- `bindTo(widget, &W::method, fireImmediately)` binds a widget method
  with lifetime safety (uses `weak_ptr` internally).
- `Subscription` is a move-only RAII token. Destroying it
  unsubscribes. It's safe for a `Subscription` to outlive its
  `Bindable` (via a shared `ControlBlock` whose `alive_` flag is
  cleared by `~Bindable`).

**Design decisions:**

- **`Subscription` instead of just `bindTo`.** `bindTo` handles the
  lifetime correctly, but the caller has to remember to use it. Making
  `onChanged` the only way to subscribe — and having it return a
  `Subscription` — prevents the "dangling capture" bug by design.
- **`bindTo` deduces `Arg` from the method pointer type.** ZenitUI
  widget setters take their argument either by value
  (`ProgressBar::setValue(float)`) or by const-ref
  (`Text::setText(std::string)`). C++ doesn't convert a method pointer
  `void(W::*)(float)` to `void(W::*)(const float&)`. Deducing `Arg`
  separately lets both forms work at the call site without a wrapper
  lambda.
- **`std::vector<Entry>` for subscribers, not `std::unordered_map`.**
  Preserves registration order (the standard guarantees it for
  vector, not for unordered_map) and the snapshot cost is
  proportional to N, which is small (1–5 in practice).
- **`Bindable` is non-copyable and non-movable.** A movable
  `Bindable` would have to rewire its subscriptions on every move, or
  share the `ControlBlock` — the first is expensive, the second is
  confusing. `unique_ptr<Bindable>` covers the rare "needs to move"
  case.
- **`ControlBlock` for lifetime safety.** A `Subscription` holds a
  `shared_ptr<ControlBlock>`; `~Bindable` sets `alive_ = false`. This
  makes "`Subscription` outlives `Bindable`" a no-op instead of a
  use-after-free. Cost: 16 bytes per subscription.
- **Single-thread only.** `Bindable<T>` is not thread-safe. The
  framework is single-thread; producers on background threads must
  post to the main thread before `set()`.

**Backward compatibility.** `Bindable<T>` is opt-in. No existing code
uses it. No existing code breaks. The `on*` callbacks on widgets
(`onValueChanged`, `onToggle`, …) are untouched — `Bindable` sits on
top of them, it doesn't replace them.

**Known limitation.** `T` must have `operator==`. This is used by
`set()` to detect real changes; a `T` without equality comparison
won't compile. For `float`, the usual floating-point equality caveat
applies, but UI use is fine.

- [x] Add `src/ui/Bindable.hpp` (header-only)
- [x] Add `#include "Bindable.hpp"` to `src/ui/UI.hpp`
- [x] Add `tests/test_bindable.cpp` (24 tests: construct, set, subscription RAII, recursion, bindTo, lifetime, type constraints)
- [x] Add `docs/user/11-bindable.md` (motivation, patterns, lifetime, pitfalls)
- [x] Add `docs/api/Bindable.md` (full method reference)
- [x] Update `docs/CHEATSHEET.md` (new "Data binding" section)
- [x] Update `docs/GLOSSARY.md` ("Bindable" entry)
- [x] Update `docs/README.md` and root `README.md` (link the new docs)
- [x] Update `docs/architecture/PROPOSALS.md` (mark Proposal 2 shipped)
- [x] Add `examples/12_bindable` — model → 3 widgets, `bindTo` lifetime safety demonstrated live (follow-up commit)

### 5.18 UIPrefab

✅ **Done.** `ZMarkup::registerPrefab` parses a ZMarkup string once. Instantiation clones the AST, merges root attributes (`.class`, `#id`, `@ref`, inline styles), and provides blazing fast reusable components.

### 5.19 `<Slot>`

✅ **Done.** The `Slot` tag inside a Prefab acts as an injection point for children passed during instantiation. Supports default fallback content.

### 5.20 StyleParser Diagnostics

✅ **Done.** The `.zstyle` parser now supports full diagnostic reporting via a `DiagnosticSink`.

- Validates properties, catching typos like `colr` and suggesting `color` via Levenshtein distance.
- Catches unknown pseudo-classes (e.g., `:hovver`).
- Detects duplicate `@keyframes`.
- Introduces `strict` mode: warnings (which normally just ignore the bad rule) can be promoted to hard errors to fail the build/load step.

### 5.21: Wrap for HStack ✅ - Done.

- **Object**: Support wrapping children within the `HStack` layout.
- **Details**:
  - `HStack` now supports the `wrap` boolean property, allowing children that exceed the available container width to flow seamlessly onto the next line.
  - Fully supports `justify` alignment (`center`, `space-between`, `end`, etc.) on dynamically wrapped lines.
  - Supports cross-axis alignment (`items-v` / `align-v`) relative to the specific height of each wrapped line.

### 5.22 Drag & Drop

**Status:** 🟢 done — design in
[PROPOSALS.md, Proposal 7](architecture/PROPOSALS.md#proposal-7--drag--drop).

**Problem:** reordering items or dragging elements between zones required
ad-hoc pointer capture, custom hit-testing, and manual unclipped overlay
rendering in every widget.

**What landed (a/b/c):**

- **§5.22a (State & source lifecycle):** added `DragPayload`, `ActiveDrag`,
  `dragThreshold`, `dragGhostFactory`, and drag-state helpers on `UIContext`;
  added `draggable` / `droppable` bits to `NodeConfig` (plus ZMarkup
  `draggable` / `droppable` attributes); implemented threshold-gated drag
  activation, pointer capture, `Escape` / source-loss cancellation,
  `CursorShape::Grabbing` cursor feedback, and click suppression during active
  drags.
- **§5.22b (Drop protocol & lazy storage):** moved all 8 Drag & Drop
  callbacks into a lazily allocated `DragHandlers` struct (`Layout::drag()` /
  `dragHandlers()`) to keep `sizeof(Layout)` lean (§4.10); implemented
  `Layout::hitTestDroppable()` in `src/layout/Measure.cpp` (reverse paint
  order, skipping source/ghost, non-droppables, and rejected `canAcceptDrop`
  targets while respecting scroll clips and portals) and dispatched
  `onDragEnter` / `onDragLeave` / `onDrop` in `Layout::updateTree()`.
- **§5.22c (Unclipped ghost overlay):** wired per-source `onGhostFactory`
  (falling back to `UIContext::dragGhostFactory`), `UIContext::dragGhost_`
  lifetime ownership with `ActiveDrag::ghost` weak observation, per-frame
  pointer tracking (`currentPos - grabOffset`), and post-portal root rendering
  in `src/layout/Render.cpp` free from ancestor `overflow: hidden` clips.
- Added 21 unit tests in `tests/test_drag.cpp` (8 state/lifecycle, 8
  drop/hit-test, 5 ghost overlay).

- [x] **5.22a** — Input capture, threshold state machine, flags, and source lifecycle (`onDragStart`, `onDragEnd`, `onDragCancel`)
- [x] **5.22b** — Droppable hit-test (`hitTestDroppable`), `canAcceptDrop` / `onDrop` / `onDragEnter` / `onDragLeave`, and lazy `DragHandlers`
- [x] **5.22c** — Unclipped drag ghost overlay (`onGhostFactory` / `dragGhostFactory`) rendered above portals
- [x] Add comprehensive Drag & Drop regression suite in `tests/test_drag.cpp`

### 5.23 `VirtualList` with node recycling

**Status:** 🟢 done — design in
[PROPOSALS.md, Proposal 6](architecture/PROPOSALS.md#proposal-6--virtuallist).

**Problem:** `VirtualView` (§5.24) bounds materialized nodes to the visible
window, but destroys and re-creates row subtrees as items scroll in and out.
Long scrolling sessions over uniform 10k+ item lists still incur continuous
heap allocation and style-initialization churn.

**What landed:**

- Added `VirtualList` (`include/components/VirtualList.hpp`,
  `src/components/VirtualList.cpp`, included in `ZenitUIComponents.hpp`),
  extending `TLayout<VirtualList, ScrollView>` with fixed `rowHeight`,
  configurable overscan buffer (default: 2 rows per side), and FIFO node
  recycling (in-place reuse of outgoing rows + `freePool_` parking when
  shrinking).
- Added `Layout::resetInteractionState()` and `Layout::snapStyleImmediate()`
  in `include/Layout.hpp` / `src/layout/Layout.cpp` so recycled rows fire
  `onHoverExit` / `onHoverEnter` cleanly under the pointer, drop stale
  focus/capture, and snap styles immediately without 1-frame transition flashes.
- Registered the `VirtualList` tag in `src/zMarkup.cpp` and `StyleAttr.hpp`
  (`prefab`, `items`, `row-height`), resolving prefabs from an optional
  explicit `Registry`, then `UIContext::markupRegistryPtr()` (§5.43), then
  the global registry.
- Exposed both `onBindRow` / `onRowCreated` (`Layout*`) and `onBindRowNode` /
  `onRowNodeCreated` (`ZMarkup::UINode&`) plus `setPrefab`, `setBufferRows`,
  `setRegistry`, `refresh`, `scrollToRow`, `getFirstVisibleRow`,
  `getLastVisibleRow` (`double`-precision math to avoid float ULP drift on
  10k+ row offsets), `activeRowCount`, and `pooledRowCount`.
- Added 12 unit tests in `tests/test_virtual_list.cpp` covering 0/1 items,
  bounded creations across 10k scroll jumps, rebinding on re-entry, hover
  exit/enter during recycling, rebound click closures, `onBindRowNode` +
  `refresh`, ZMarkup registration, shrink/grow FIFO pooling, nested
  `ScrollView` independence, and idle `subtreeDirty == 0`.

- [x] Implement `VirtualList` with FIFO row recycling pool (`VirtualList.hpp` / `VirtualList.cpp`)
- [x] Add `Layout::resetInteractionState()` and `Layout::snapStyleImmediate()` for clean recycled-row interaction and styling
- [x] Register `VirtualList` in ZMarkup (`prefab`, `items`, `row-height`) with per-context `Registry` resolution
- [x] Add `tests/test_virtual_list.cpp` covering recycling bounds, hover/click rebinding, pooling, and ZMarkup integration

### 5.24 VirtualView ✅ — Done

**Object**: a lightweight virtualized vertical list that materializes
only the visible rows plus a small buffer.

**Details**:

- Extends `ScrollView` (vertical). Wheel, inertia, scrollbar, clipping
  and `scrollToY` are inherited unchanged.
- Factory-based: `ItemFactory = std::function<std::shared_ptr<Layout>(int index)>`.
  A convenience overload accepts `std::function<std::shared_ptr<Layout>()>`
  for the index-independent case.
- Two measurement modes:
  - `uniformHeight > 0` — O(N) arithmetic, no factory call during
    measurement, fast path.
  - `uniformHeight == 0` — the factory is called once per index and
    `measure` is invoked on each returned node to build
    `cumulativeHeights`.
- Materialization window: visible range expanded by 2 rows above and 2
  below. Out-of-range nodes are detached and erased; missing indices
  are built by the factory and positioned absolutely at
  `top = cumulative[i]`.
- Visibility queries: `getFirstVisibleItem`, `getLastVisibleItem`,
  both returning `-1` before the first measure and for empty lists.
- `scrollToItem(index)` aligns the top of the row with the top of the
  viewport.
- `onItemCreated(Layout*, int)` fires every time a node is
  materialized, including re-materialization after scrolling out and
  back in.
- `removeAllChildren()` clears the materialized set and the base
  children; the visible rows come back on the next frame.

**Difference from §5.23 VirtualList**: VirtualView does not recycle
nodes. Each row entering the materialization window creates a new
node; each row leaving it destroys the node. VirtualList (planned)
recycles nodes and uses prefabs, which is a larger design (depends on
§5.18 UIPrefab and §5.19 Slot). VirtualView is the simpler, already
shipped alternative.

**What does NOT change**: `ScrollView` itself, `Layout`, `Theme`,
`ZMarkup`, `ZStyle` are untouched. VirtualView is a new header-only
component in `include/components/VirtualView.hpp`.

- [x] Implementation in `include/components/VirtualView.hpp`
- [x] Tests in `tests/test_virtual_view.cpp` (14 tests)
- [x] User documentation in `docs/user/12-virtual_view.md`
- [x] API reference in `docs/api/Widgets.md`
- [x] Widgets overview in `docs/user/03-widgets.md`
- [x] `CHEATSHEET.md`, `GLOSSARY.md`, `docs/README.md` updated
- [ ] (Follow-up) ZMarkup registration — VirtualView needs a C++
      factory, which cannot be expressed in markup

### 5.25 `align-items` / `justify-content` (breaking)

**Status:** 🟢 done.

**Problem:** `itemsH` / `itemsV` are named after the geometric axis
("horizontal", "vertical"), but their meaning depends on the parent's
layout type. On a `VStack` `itemsV` is never read; on an `HStack`
`itemsH` is never read. The property that does something is always the
one opposite to the parent type, which is counterintuitive and caused
user-facing bugs (§1.7 Dropdown, §5.14 Canvas).

**Expected:** CSS semantics — two properties whose names do not depend
on the parent:

- `justify-content` → always the main axis.
- `align-items` → always the cross axis.

**What landed:**

- `align-items` and `vertical-align` are the canonical properties.
- `items-h` / `items-v` are kept as deprecated aliases, resolved in
  `StyleResolver::deriveAlignAliases` based on the parent layout type.
  Removal is deferred to 1.0.
- `deriveAlignAliases` handles both the self-level case (how a node
  aligns its own children, e.g. a Stack with `align-items: center`)
  and the child-level case (deprecated `items-h`/`items-v` on a leaf
  acting as an align-self hint, preserved for compatibility).
- Stack defaults to `Start` for its children (free-positioning
  container); VStack uses `align-items` for the cross axis; HStack
  idem.
- `Text::renderContent` uses `vertical-align` for vertical centering
  of the text block (was `itemsV`). This is the only allowed semantic
  mixing: `Text` is a leaf widget, so vertical alignment of the text
  inside its rect is a widget-internal concern, not the parent's
  cross-axis alignment.
- The parser emits a one-time warning when `items-h` or `items-v` are
  used.

**Note on `alignH` / `alignV`:** these are per-child overrides, kept
as-is in this round. They can be folded into a single `align-self` in
a follow-up; not required for the rename.

**Breaking for users:** any `.zs` that uses `items-h` / `items-v`
keeps working via the deprecated aliases, with a warning until it is
migrated. Aliases are removed in 1.0.

**Files:** `Style.hpp`, `StyleAttr.hpp`, `Measure.cpp`, `Text.hpp`,
`Render.cpp`, `StyleResolver.cpp`, `docs/user/05-zstyle.md`,
`docs/api/Style.md`.

**Tests:** HStack with `align-items: stretch` → children stretch
vertically; VStack with `align-items: stretch` → children stretch
horizontally. Regression test for the deprecated alias.

- [x] Add `alignItems` in `BUBBLE_STYLE_PROPS`; keep `itemsH`/`itemsV`
      as deprecated aliases (removal in 1.0)
- [x] Update `arrangeVerticalFlow` / `arrangeHorizontalFlow` to read
      `alignItems`
- [x] Update `Text::renderContent` (via `verticalAlign`) and other
      widgets
- [x] Parser: `align-items`, deprecated aliases with one-time warning
- [x] Update internal `.zs` / `.zm` (examples, tests)
- [x] Regression test + deprecated-alias test
- [x] Update user and API documentation
- [x] Document the leaf-widget exception: `Text::renderContent` uses
      `vertical-align` for vertical alignment of the text block (was
      `itemsV`); this is the only allowed semantic mixing, because
      `Text` has no children

### 5.26 `align-items: stretch` as default (breaking)

**Status:** 🟢 done.

**Problem:** `itemsH` / `itemsV` default to `Align::Start`. In CSS the
initial value of `align-items` is `stretch`. The current default forces
every layout to write `items-*: stretch` explicitly on the container,
and has already caused bugs in this roadmap.

**Expected:** a flex child inside an HStack / VStack stretches along
the cross axis by default. `start` / `center` / `end` are written
explicitly when needed.

**Fix:** in `BUBBLE_STYLE_PROPS`, change the default of `alignItems`
(ex `itemsH` / `itemsV`) from `Align::Start` to `Align::Stretch`.

**Breaking for users:** every layout that relies on the old `start`
default changes behavior. Must ship in the same branch as §5.25 and be
visually verified against every example.

**Files:** `Style.hpp`, plus every example and `.zs` that relies on
the old default.

**Tests:** review the existing suite to confirm the new expected rects;
add a specific test: HStack without an explicit `align-items` →
children stretch vertically.

- [x] Change the default in `BUBBLE_STYLE_PROPS`
- [x] Visually verify the examples (`examples/*`)
- [x] Update `.zs` files that relied on the old default
- [x] Regression test
- [x] Update `docs/user/05-zstyle.md` (note on the CSS default)

### 5.27 `min-height: auto` / `min-width: auto` on flex items

**Status:** 🟢 done.

**Problem:** a flex item with `shrink: 1` and no explicit `min-height`
could shrink below its own content size. The typical symptom is a
title or header collapsing to `0px` inside a constrained vertical
container, which then shifts the sibling content upward and makes the
title disappear.

In CSS this does not happen: the default `min-height: auto` on a flex
item resolves to the content's intrinsic size (for items with
`overflow: visible`), forming a floor that flex shrink cannot cross.

**Expected:** a flex item with `overflow: visible` never shrinks below
its content size. To allow shrinking, the user sets
`overflow: hidden` (or `scroll` / `auto`) or an explicit
`min-height: 0` on the item.

**What landed:**

- New helper `resolveFlexMin` in `Measure.cpp` centralises the
  resolution: explicit min wins; otherwise auto resolves to the
  content size for `overflow: visible`, and to 0 for any other
  overflow value.
- `arrangeVerticalFlow` and `arrangeHorizontalFlow` use it for the
  main-axis floor (`minH` in VStack, `minW` in HStack).
- `arrangeStackFlow` and `arrangeWrapFlow` are unchanged. Stack is a
  free-positioning container where "content size" is not a
  CSS-equivalent concept, and wrap has no shrink on the main axis.
- Cross-axis floor (`minW` in VStack, `minH` in HStack) is unchanged.
  It already had a `min(availCross, maxCross)` clamp; adding the
  content floor there is scope for a follow-up if a concrete case
  appears.

**Breaking for users:** callers no longer need `shrink: 0` on items
that should keep their content size. Layouts that relied on an item
collapsing to 0 with `overflow: visible` must set `overflow: hidden`
or `min-height: 0` explicitly.

**Files:** `Measure.cpp`, `docs/user/05-zstyle.md`,
`tests/test_layout.cpp`.

**Tests:** 3 new (`min_height_auto_prevents_collapse`,
`min_height_auto_respects_overflow_hidden`,
`min_width_auto_prevents_collapse`).

- [x] Add `resolveFlexMin` helper in `Measure.cpp`
- [x] Use it in `arrangeVerticalFlow`
- [x] Use it in `arrangeHorizontalFlow`
- [x] Tests (vertical floor, horizontal floor, `overflow: hidden` override)
- [x] Document the default and the overflow rule in §4.1

### 5.28 `flex: N` shorthand

**Status:** 🟢 done.

**Problem:** the manual pattern `width: 0; grow: 1` works but has a
known side effect: `width: 0` is propagated to children as
`parent_w = 0` during measure, so children with `width: 100%` measure 0.

**Expected:** `flex: N` equivalent to CSS. Children with `width: 100%`
measure against the flexed width, not against 0.

**What landed:**

1. Added `Opt<Value> flexBasis` to `Style`.
2. `flex: N` maps to `grow: N; shrink: 1; flex-basis: 0`.
3. `arrange*Flow` functions use `flexBasis` for free space distribution without overwriting the original dimension used in `measure`.

**Breaking for users:** none — additive. The `width: 0; grow: 1`
pattern keeps working (with its side effect).

- [x] Add `flex` to `Style`, `basis` to `ComputedStyle`
- [x] Map `flex: N` → `{ grow: N, shrink: 1, basis: 0 }`
- [x] Fix `measure` for `basis`
- [x] Regression test (`flex` + child with `width: 100%`)
- [x] Document the double-pass limitation

### 5.29 `margin: auto`

**Status:** 🟢 done.

**Problem:** `parseValueToken` already accepts `auto` as a value, so `margin: auto` is parsed, but it resolved to `0`. The most common use case (centering an element with `max-width` inside a wider container) was missing.

**Expected:** when a margin is `auto`, the parent's free space is
distributed to that side, overriding `justify`.

**What landed:**
In the `arrange*Flow` functions, auto margins are counted and free space is distributed equally among them. Main-axis and cross-axis are both supported.

- [x] Handle auto margins in `arrangeVerticalFlow`
- [x] Handle auto margins in `arrangeHorizontalFlow`
- [x] Handle auto margins in `arrangeStackFlow`
- [x] Handle auto margins in `arrangeWrapFlow` (conceptual parity applied)
- [x] Regression test (horizontal and vertical centering)
- [x] Document the interaction with `grow`

### 5.30 `borderWidth` as `Spacing` (per-side borders)

**Status:** 🟢 done.

**Problem:** `borderWidth` was a uniform `Value`, so per-side borders
were impossible. The HTML reference (DM Companion) uses asymmetric
borders in several places: `.nav-tab.active { border-bottom: 2px }`,
`.toast { border-left: 4px }`, `.card h2 { border-bottom: 1px }`.

Additionally, `measure` did not subtract the border from the content
box (§1.13 fixed only `arrangeInto`), so nodes with asymmetric borders
reported a wider size than they arranged.

**Expected:**

1. `borderWidth` becomes `Spacing` (top / right / bottom / left).
2. `measure` subtracts the border (per side) from the content box, and
   adds it back when `width`/`height` is auto.
3. `renderChrome` draws each side independently when the four sides
   differ, and keeps rounded corners when they are uniform.

**What landed:**

- `borderWidth: Spacing`. `border-width: Npx` keeps working and
  applies uniformly (implicit `Spacing(Value)` conversion).
- New CSS properties: `border-top-width`, `border-right-width`,
  `border-bottom-width`, `border-left-width` and their shorthands
  `border-top` / `border-right` / `border-bottom` / `border-left`
  (which map to the `-width` only; `border-color` stays uniform).
- `measure()` computes `innerW` / `innerH` as
  `avail - padding - border` per side, and `finalW` / `finalH` as
  `content + padding + border` per side.
- `arrangeInto()` uses the per-side border (was `2 * bw`).
- `IRenderer::fillBorder(Rect, EdgeInsets, Color)` is a new virtual
  with a default implementation (up to 4 `fillRect` calls). Backends
  do not need to override it.
- `renderChrome` uses `fillBorder` when the four sides differ, and
  falls back to `strokeRoundedRect` / `strokeRect` for uniform
  borders, preserving rounded corners.

**Breaking for users:** none. `border-width: 1px` is unchanged.
`border-color` remains a single `Color`; per-side colors are tracked
as future work.

**Known issue (deferred):** `renderContent` of `Text`, `TextInput`,
`Slider`, `ProgressBar`, `Checkbox` positions its content at
`rect + padding`, ignoring the border. When `border-width > padding`,
the content overlaps the border. This is a pre-existing issue for all
widgets and is not addressed by this change. Tracked as future work
(see §5.30a).

**Files:** `Style.hpp`, `StyleAttr.hpp`, `Measure.cpp`, `Layout.hpp`
(`renderChrome`), `UIContext.hpp`, `TextInput.hpp`, `Debug.hpp`,
`docs/user/05-zstyle.md`, `tests/test_layout.cpp`.

**Tests:** 3 new (`per_side_borders`, `measure_with_per_side_borders`,
`uniform_border_renders_rounded`). The two existing border tests
(`border_subtracted_from_content_box`, `border_added_to_auto_width`)
keep passing unchanged because uniform `Px(N)` still converts to
`Spacing(N)`.

- [x] `borderWidth: Spacing` in `Style.hpp`
- [x] Parser for individual sides
- [x] `Measure.cpp` consistent (subtracts and adds the border per side)
- [x] `IRenderer::fillBorder` + default impl
- [x] `renderChrome` uses `fillBorder` for asymmetric borders
- [x] Regression test (uniform border + per-side border)
- [x] Update documentation

#### 5.30a `renderContent` should offset by the border

**Status:** 🟢 done.

`Text`, `TextInput`, `Slider`, `ProgressBar`, `Checkbox` draw their
content at `rect + padding`, ignoring the border. With
`border-width > padding`, content overlaps the border. Fix: each
widget's `renderContent` offsets by `rect + border + padding`,
and the available inner size subtracts both. This visually fixes
asymmetric borders on content widgets.

- [x] `Text::renderContent` offsets by border
- [x] `TextInput::renderContent` offsets by border
- [x] `Slider` / `ProgressBar` / `Checkbox` offset by border
- [x] Regression test

### 5.31 `Text` wrapping completeness

**Status:** 🟢 done.

**Problem:** `Text` already supports `wrap: true` (partial) and
`onLayout` re-wraps on width change, but it has three bugs and one
shortcoming:

1. **Explicit `\n` is ignored.** `wrapText` uses
   `std::istringstream >> word`, which treats `\n` and spaces
   identically. The result is that multi-line paragraphs (Compendium
   descriptions, DM notes, stat blocks) collapse into a single
   paragraph.
2. **Long words overflow.** In `wrapText`, if `cur.empty()` the word is
   appended anyway even when `sz.x > availW`. Horizontal overflow on
   strings without spaces (URLs, hashes).
3. **No `text-overflow: ellipsis`.** With `wrap: false` and text wider
   than `availW`, it overflows and stays. DM Companion's `.init-name`
   uses `text-overflow: ellipsis; white-space: nowrap` to truncate
   long names.
4. **`renderContent` uses `itemsH` / `itemsV` for text alignment.**
   This is a semantic mix-up: `items*` are properties for *children*,
   not for the text inside the widget. It works because `Text` has no
   children, but it should be documented or replaced by `textAlign` +
   a dedicated `verticalAlign`.

**Expected:**

- Explicit `\n` produces a line break.
- Words longer than `availW` are broken (word-break).
- New properties: `white-space` (`normal` | `nowrap`), `text-overflow`
  (`visible` | `ellipsis`). With `nowrap + ellipsis`, the text stays
  on one line and gets a trailing `...` if it overflows.
- `renderContent` documented to use `textAlign` + `alignItems` only as
  a leaf-widget exception.

**Fix:**

1. `wrapText`: split the text on `\n` into logical lines, then wrap
   each line. For words longer than `availW`, break them at `availW`.
2. `renderContent`: if `whiteSpace == nowrap` and `textOverflow ==
   ellipsis`, measure and truncate, appending `...`.
3. `Style`: add `WhiteSpace whiteSpace` and `TextOverflow
   textOverflow` (new enums).
4. `renderContent`: use `style.textAlign` for horizontal alignment,
   `style.alignItems` (ex `itemsH` / `itemsV`) for vertical alignment
   (documented as the leaf-widget exception).
5. `measureSingleLine` / `measureWrapped` cache keys now include whether the last measurement was wrapped (`cachedWrapW >= 0` vs `< 0`)
   Without this, switching between wrapped and single-line modes reused a stale `cachedSize`.
6. `measureSingleLine` now also splits on `\n`.
    Previously `\n` was only honoured in wrapped mode, so single-line Text rendered the newline character literally. 
    The layout box and the number of lines are now consistent across `wrap` / `white-space` combinations.

**Breaking for users:** none — additive.

**Files:** `Text.hpp`, `Style.hpp`, `StyleAttr.hpp`,
`docs/user/03-widgets.md` (Text section), `docs/api/Widgets.md`.

**Tests:** text with `\n` → separate lines; a long word with no spaces
→ broken; `nowrap + ellipsis` on long text → one line with `...`.

- [x] Handle `\n` in `wrapText`
- [x] Break long words
- [x] Add `whiteSpace` / `textOverflow` to `Style`
- [x] Implement ellipsis in `renderContent`
- [x] Regression test
- [x] Update documentation

### 5.32 `TextArea` (multi-line text input)

**Status:** 🟢 done.

**Problem:** `TextInput` covers single-line inputs only. Forms with
descriptions, notes, or stat blocks needed a multi-line editable text
widget with line wrapping, vertical scrolling, and standard editing
shortcuts.

**What landed:**

- New `TextArea` widget supporting multi-line editing, `Enter` line
  breaks, vertical navigation (`Up` / `Down`), wrapping, placeholder
  rendering, and scrollable content.
- Registered in `ZMarkup` (`TextArea` tag, `rows` / `placeholder`
  attributes) and stylable via `.zstyle` (`TextArea`, `:focus`,
  `::placeholder`).

- [x] Implement `TextArea` widget
- [x] Register in `ZMarkup` built-ins
- [x] Wire placeholder and focus styling in `.zstyle`
- [x] Add dedicated unit test suite (`tests/test_textarea.cpp`)
- [ ] Document in `docs/user/03-widgets.md` and `docs/api/Widgets.md`

### 5.33 Opt-in CSS transitions (`transition-time: 0s` default)

**Status:** 🟢 done (breaking).

**Problem:** a non-zero default `transitionTime` animated every style
change implicitly, causing unintended animations on tab switches,
resizes, and dynamic lists.

**What landed:** default `transitionTime` set to `0.0f` (matching CSS:
state changes snap unless `transition:` or `transition-time:` is
declared). Updated `tests/test_transitions.cpp` and
`tests/test_interaction.cpp` to match the new default.

- [x] Change default `transitionTime` to `0.0f`
- [x] Update regression tests
- [ ] Document the default in `docs/user/05-zstyle.md`

### 5.34 Extended glyph range in `RaylibAssetProvider`

**Status:** 🟢 done. (Superseded by §5.41 TextEngine.)

`RaylibAssetProvider::loadFont` and `loadFontFromMemory` now pass an
explicit codepoint list covering ASCII (`32..126`), Latin-1
(`160..255`, accented European letters) and common typographic symbols
(`–`, `—`, `‘`, `’`, `“`, `”`, `•`, `…`, `€`) instead of Raylib's
95-glyph ASCII default. Does not replace full UTF-8 grapheme handling
in `Text` / `TextInput` / `TextArea` (tracked in §6.1).

- [x] Load extended codepoints in `RaylibAssetProvider`

### 5.35 Named Slots & direct prefab instantiation (`ZMarkup::instantiate`)

**Status:** 🟢 done — design in
[PROPOSALS.md, Proposal 10](architecture/PROPOSALS.md#proposal-10--named-slots-and-direct-prefab-instantiation).

**Problem:** §5.19 shipped a single anonymous `Slot` that also cleared
slot context on non-root containers inside a prefab. Multi-zone
components (header / scrollable body / footer) could not be modeled as
a single prefab, and instantiating a prefab from C++ required a string
round-trip through `ZMarkup::build("Tag.cls")`.

**What landed:**

- Replaced flat `currentSlotChildren` in `BuildContext` with a lexical
  `std::vector<SlotFrame> slotStack`, enabling named slots
  (`Slot name="..."` + `slot="..."` on children), slots at any depth
  inside a prefab, per-slot default fallbacks, and nested prefab slot
  forwarding.
- Duplicate slot names within the same prefab log a warning and
  populate only the first occurrence; children targeting missing slots
  log a warning and are ignored; `slot` and `passthrough` attributes
  are consumed before `applyStyleAttr`.
- Added `Registry::hasPrefab`, `Registry::instantiate`, and global
  wrappers `ZMarkup::hasPrefab` / `ZMarkup::instantiate` (cloning the
  cached AST directly without invoking the parser).
- Added 8 unit tests in `tests/test_zmarkup_build.cpp` covering named
  routing, multi-child order, per-slot fallbacks, nested slot
  forwarding, duplicate/unknown slot handling, and direct
  instantiation.

- [x] Parse `name` on `Slot` and `slot` attribute on child elements
- [x] Route children to matching named slots (fallback to default
      anonymous `Slot`; keep default fallback children per slot)
- [x] Support nested prefabs and slot forwarding via `slotStack`
- [x] Add `Registry::instantiate` / `hasPrefab` and `ZMarkup::instantiate` / `hasPrefab`
- [x] Add unit tests in `tests/test_zmarkup_build.cpp`
- [ ] Update `docs/user/04-zmarkup.md` §6 and `docs/api/ZMarkup.md`

### 5.36 `UINode` `@ref`-based helpers

**Status:** 🟢 done — design in
[PROPOSALS.md, Proposal 11](architecture/PROPOSALS.md#proposal-11--uinode-ref-based-helpers).

**Problem:** `UINode` previously exposed chainable wiring helpers only
for `#id` lookups via `find(id)`, while prefab-based code relies almost
exclusively on local `@ref` lookups.

**What landed:**

- Added chainable `*Ref` helpers on `UINode` in `include/ZMarkup.hpp`:
  `setTextRef`, `setButtonTextRef`, `addClassRef`, `removeClassRef`,
  `toggleClassRef`, `setEnabledRef`, `setInteractiveRef`, `onClickRef`,
  `onPressRef`, `onReleaseRef`, `onHoverEnterRef`, `onHoverExitRef`,
  `onTextChangedRef`, `onValueChangedRef`, `onToggleRef`.
- Typed helpers use `std::dynamic_pointer_cast` and log a deduplicated
  warning via `warnOnce` on type mismatch (safe no-op, no UB).
- Added unit tests in `tests/test_zmarkup_build.cpp` covering chaining,
  missing refs, and wrong-type no-ops.

- [x] Add chainable `*Ref` helpers on `UINode` (`setTextRef`,
      `setButtonTextRef`, `addClassRef`, `removeClassRef`,
      `toggleClassRef`, `setEnabledRef`, `setInteractiveRef`,
      `onClickRef`, `onPressRef`, `onReleaseRef`, `onHoverEnterRef`,
      `onHoverExitRef`, `onTextChangedRef`, `onValueChangedRef`,
      `onToggleRef`)
- [x] Add unit tests in `tests/test_zmarkup_build.cpp`
- [ ] Update `docs/api/ZMarkup.md` and `docs/user/04-zmarkup.md`

---

### 5.37 Runtime structural `If` & `Each` in ZMarkup

**Status:** 🟢 done — design in
[PROPOSALS.md, Proposal 12](architecture/PROPOSALS.md#proposal-12--runtime-structural-if-and-each-in-zmarkup).

**Problem:** Conditional sections and dynamic repeated lists inside
prefabs forced C++ to manually manage empty wrapper containers,
`removeAllChildren()`, and child ordering, hiding dynamic visual
structure from `.zm` files.

**What landed:**

- **Step `a` (`Layout::setVisible` + child insertion helpers):**
  added `NodeConfig::visible` (`display: none` semantics),
  `NodeInternal::layoutDirty`, `setVisible(bool)` / `isVisible()`,
  `insertChildBefore()`, `removeChild()`, and `UINode::setVisibleRef()`.
  Hidden nodes take zero size, are excluded from `gap`, flex
  distribution, `draw`, `hitTest`, `update`, and Tab focus traversal,
  and release focus/pointer capture cleanly when hidden.
- **Step `b` (runtime `If`):** `If@name [initial="true|false"] { ... }`
  mounts children flat into the enclosing parent (zero wrapper node)
  and registers a `ConditionBinding` in `BuildContext`; added
  `UINode::setCondition` and `UINode::bindCondition` (with
  `Bindable<bool>`), preserving nested `If` own-state across parent
  toggles.
- **Step `c` (runtime `Each`):** `Each@name prefab="ItemPrefab" { fallback }`
  places a hidden `EachAnchor` inside the parent so sibling nodes
  before and after it stay intact; added `UINode::syncEach` and
  `UINode::bindEach` (with `Bindable<std::vector<T>>`), empty-state
  fallback rendering, and visibility propagation from enclosing `If`
  blocks.
- **Step `d` (keyed reconciliation):** added `UINode::syncEachKeyed`
  and `UINode::bindEachKeyed` with type-erased per-slice keyed storage
  so unchanged keys reuse their existing `UINode` (preserving focus,
  typed text, and animations) while reordering in place.
- **Tests:** added 12 unit tests in `tests/test_zmarkup_build.cpp`
  covering `setVisible` layout/gap/grow/hitTest/focus exclusion,
  `insertChildBefore`/`removeChild`, flat and nested `If`, `Bindable`
  reactivity + auto-unsubscribe, `Each` with siblings and fallback,
  `If` wrapping `Each`, and keyed reconciliation.

- [x] **a.** `Layout::setVisible(bool)` (`display: none` semantics) +
      `insertChildBefore` / `removeChild` + `UINode::setVisibleRef`
- [x] **b.** Runtime `If` (`If@name`, `setCondition`, `bindCondition`)
- [x] **c.** Runtime `Each` (`Each@name prefab="..."`, `syncEach`,
      `bindEach`, fallback, enclosing `If` propagation)
- [x] **d.** Keyed reconciliation (`syncEachKeyed`, `bindEachKeyed`)
- [x] Add unit tests in `tests/test_zmarkup_build.cpp`
- [ ] Update `docs/user/04-zmarkup.md` and `docs/api/ZMarkup.md`

### 5.38 Root-bound `BuildContext` lifetime & `WeakUINode`

**Status:** 🟢 done.

**Problem:** `BuildContext` previously held strong `std::shared_ptr<Layout>`
references (`byId`, `byRef`, `EachBinding::spawnedNodes`), preventing the
root `Layout` from owning the context without reference cycles. Reactive
bindings silently disconnected when a local `UINode` went out of scope,
and modals had to store `UINode` externally to avoid callback cycles.

**What landed:**

- Converted `BuildContext::byId`, `byRef`, `EachBinding::spawnedNodes`,
  and `KeyedStore<KeyT>::Entry::root` to `std::weak_ptr<Layout>` (zero
  strong back-references to `Layout` nodes).
- Hoisted `KeyedStore<KeyT>` out of `UINode::syncEachKeyed` so separate
  calls with different inline lambdas share the same keyed store.
- Added `Layout::retainObject(std::shared_ptr<void>)` backed by a lazy
  `std::unique_ptr<std::vector<std::shared_ptr<void>>>` (zero heap
  allocation unless used).
- Lazily attached `BuildContext` to `root_` in `bindCondition`,
  `bindEach`, `bindEachKeyed`, and `UINode::weak()`, dropping
  `EachBinding::spawnedContexts`.
- Added `WeakUINode` (`UINode::weak()`, `lock()`, `expired()`) for
  cycle-free imperative updates from child callbacks.
- Added 4 regression tests in `tests/test_zmarkup_build.cpp` covering
  local-scope binding survival, clean detachment with zero cycles,
  `WeakUINode` expiration, and keyed removal cleanup.

- [x] Convert `BuildContext` & `EachBinding` node references to `std::weak_ptr<Layout>`
- [x] Add lazy `Layout::retainObject(std::shared_ptr<void>)`
- [x] Lazily attach `BuildContext` to `root_` on reactive bindings and `weak()`
- [x] Add `WeakUINode` (`weak()`, `lock()`, `expired()`)
- [x] Drop `EachBinding::spawnedContexts`
- [x] Add unit tests in `tests/test_zmarkup_build.cpp`
- [ ] Update `docs/api/ZMarkup.md` and `docs/user/04-zmarkup.md`

---

### 5.39 Split `ZMarkup.hpp` into header + `src/ZMarkup.cpp`

**Status:** 🟢 done.

**Problem:** `include/ZMarkup.hpp` was fully header-only, forcing every
TU including `ZenitUI.hpp` to recompile the parser, registry, built-in
factories, and all non-template `UINode` helpers, and duplicating the
inline `getGlobalRegistry()` singleton across TUs.

**What landed:**

- Created `src/ZMarkup.cpp` and added `src/*.cpp` to `ZENITUI_SOURCES`
  in `CMakeLists.txt`.
- Moved all non-template definitions (`Element`, `Parser`, `parse`,
  `BuildContext::isConditionVisible`, `Registry`, `registerBuiltins`,
  `getGlobalRegistry`, non-template `UINode` / `WeakUINode` methods, and
  free functions) into `src/ZMarkup.cpp`.
- Trimmed concrete widget and I/O headers (`ZenitUIComponents.hpp`,
  `StyleAttr.hpp`, `<fstream>`, `<sstream>`) from `include/ZMarkup.hpp`
  while keeping `ZenitUI.hpp` 100% backwards-compatible.
- Verified clean build with `-Wall -Wextra` and full `ZenitTests` pass.

- [x] Create `src/ZMarkup.cpp` and add it to `ZENITUI_SOURCES` in `CMakeLists.txt`
- [x] Move non-template definitions into `src/ZMarkup.cpp`
- [x] Keep only types, declarations, and template methods in `include/ZMarkup.hpp`
- [x] Trim unnecessary concrete widget `#include`s from `include/ZMarkup.hpp`
- [x] Verify full `make test` suite

### 5.40 Per-instance `UIContext` & unified `IBackend`

**Status:** 🟢 done.

- [x] Refactor `UIContext` from singleton to instantiable context owning
      `Theme`, `FilterRegistry`, `TextEngine`, and `TargetPool`
- [x] Add `attachBackend` / `detachBackend`, `mount` / `unmount`,
      `runFrame` / `renderFrame`
- [x] Introduce unified `IBackend` host interface and `ShaderLanguage`
      asset resolution (`IAssetProvider::loadEffectAsset`)

### 5.41 `TextEngine` (FreeType + HarfBuzz dynamic glyph atlas)

**Status:** 🟢 done.

- [x] Backend-independent text shaping (HarfBuzz) and rasterization
      (FreeType) in `TextEngine` (`include/TextEngine.hpp`, `src/TextEngine.cpp`)
- [x] Dynamic RGBA8 shelf-packed glyph atlas via `IRenderer::createTexture` /
      `updateTexture` / `destroyTexture` and batched `drawGeometry`
- [x] Per-context layout LRU cache (`layoutCached`), cluster-aware hit-testing,
      caret, and selection rects
- [x] Grayscale rendering with `FT_LOAD_TARGET_LIGHT` and 2x horizontal
      oversampling on 1x DPI displays (zero chromatic fringing, single
      `BlendMode::Alpha` path across light/dark themes and render targets)

### 5.42 `SDL3Backend` (SDL3 + OpenGL 3.3 Core)

**Status:** 🟢 done.

- [x] Implement `SDL3Platform`, `SDL3Renderer` (batched OpenGL 3.3 Core),
      `SDL3AssetProvider`, and `SDL3Backend`
- [x] Full feature parity with `RaylibBackend` (`Effects`, `NestedTargets`,
      `TargetSubRect`, HiDPI via `SDL_GetWindowPixelDensity`)

### 5.43 Per-context `ZMarkup::Registry`

**Status:** 🟢 done — design in
[PROPOSALS.md, Proposal 14](architecture/PROPOSALS.md#proposal-14--per-context-zmarkupregistry).

**Problem:** `ZMarkup::getGlobalRegistry()` was a process-wide singleton,
so prefabs and custom tag factories registered in one `UIContext` leaked
across multi-context apps and tests.

**What landed:**

- `UIContext` now owns a lazily initialized `std::shared_ptr<ZMarkup::Registry>`
  exposed via `markupRegistry()` / `markupRegistryPtr()`, with zero overhead
  when unused.
- `ZMarkup::Registry` inherits `std::enable_shared_from_this<Registry>` and
  adds `withBuiltins()`, `hasTag()`, `unregisterPrefab()`, `clearPrefabs()`,
  `build()`, and `loadMarkupFile()`.
- `BuildContext` pins a weak reference to the owning `UIContext` registry
  (`resolveRegistry()`), so runtime `Each` / `syncEach` / `syncEachKeyed` /
  `bindEach` operations always instantiate from the originating registry and
  become safe no-ops if the owning `UIContext` is destroyed.
- Added per-context and explicit-registry overloads for `registerPrefab`,
  `registerPrefabFile`, `hasPrefab`, `build`, `loadMarkupFile`, and
  `instantiate` while keeping all global free functions backwards-compatible.
- Added 5 isolation and lifetime tests in `tests/test_multi_context.cpp`.

- [x] Add lazy `UIContext::markupRegistry()` initialized with built-in widgets
- [x] Add `ZMarkup::build(..., UIContext&)` / `registerPrefab(UIContext&, ...)` / `instantiate(UIContext&, ...)` and explicit-`Registry` overloads
- [x] Bind `BuildContext` to its originating registry so `Each` / `syncEachKeyed` / `bindEach` stay isolated and lifetime-safe
- [x] Add multi-context isolation and destruction-safety tests in `tests/test_multi_context.cpp`

### 5.44 System cursors (`IPlatform::setCursor` & ZStyle `cursor:`)

**Status:** 🟢 done — design in
[PROPOSALS.md, Proposal 15](architecture/PROPOSALS.md#proposal-15--system-cursors).

**Problem:** hovering buttons, text inputs, sliders, or disabled/draggable
zones gave no OS cursor feedback because `IPlatform` had no cursor API and
ZStyle had no `cursor:` property.

**What landed:**

- Added `CursorShape` enum in `include/UIEnums.hpp` (`Auto`, `Default`,
  `Pointer`, `Text`, `Move`, `Grab`, `Grabbing`, `ResizeEW`, `ResizeNS`,
  `ResizeNESW`, `ResizeNWSE`, `NotAllowed`, `Crosshair`, `Wait`) and added
  `cursor` as an inherited property in `BUBBLE_STYLE_PROPS`, `StyleAttr.hpp`,
  `StyleParser.cpp`, `StyleResolver` (`InheritedSnapshot`), and `Debug.hpp`.
- Added virtual `IPlatform::setCursor(CursorShape)` (default no-op) and
  deduplicating `UIContext::applyCursor(CursorShape)`; `Layout::updateTree()`
  resolves the cursor from the active `pointerCapture` or `hoverTarget`
  (re-running `hitTest` on capture release so the cursor updates on the same
  frame).
- Added overridable `inlineDefaults.cursor` on built-in widgets (`Pointer`
  for `Button`, `Toggle`, `Checkbox`, `Slider`; `Text` for `TextInput`,
  `TextArea`).
- Implemented `setCursor` on `MockPlatform` (with inspection counters),
  `RaylibPlatform` (`SetMouseCursor`), and `SDL3Platform` (lazily cached
  `SDL_CreateSystemCursor` handles destroyed cleanly on teardown).
- Hardened `InputController` (`updateFlags` & `fireCallbacks`) so `hovered`
  and `onRightClick` respect the clipped `hitTest` path (`ctx->hoverTarget`
  / `ctx->pressTarget`), preventing clipped overscan rows in `VirtualView`
  from receiving hover or right-click events.
- Added cursor and clipped-overscan regression tests in
  `tests/test_interaction.cpp` and `tests/test_virtual_view.cpp`.

- [x] Add `CursorShape` enum and inherited ZStyle/ZMarkup `cursor:` property
- [x] Add `IPlatform::setCursor(CursorShape)` and deduplicated `UIContext::applyCursor()`
- [x] Resolve cursor per frame in `Layout::updateTree()` honoring `pointerCapture` and `hoverTarget`
- [x] Set overridable default cursors on interactive/text widgets
- [x] Implement `setCursor` in `MockPlatform`, `RaylibPlatform`, and `SDL3Platform`
- [x] Add unit tests for widget defaults, inheritance, deduplication, pointer capture, and clipped overscan hit-testing

### 5.45 Widget API & overlay consistency pass

**Status:** 🟢 done.

**Problem:** historical widget layers diverged in small, surprising ways:
`Button::setText()` only inspected `children.front()`, `Checkbox` and
`Toggle` duplicated checked state in a public `bool isChecked`,
`Modal`/`Popup`/`Dropdown` handled Escape and focus restoration
inconsistently, and `VirtualView::arrange()` unconditionally set
`subtreeDirty = 1` (while `computeIntrinsicSize()` mutated child inline
styles every frame, keeping `VirtualView` permanently dirty).

**What landed:**

- `Button`: tracks its `Text` child via cached `std::weak_ptr<Text>` with
  a full-children fallback scan, so leading icons no longer break
  `text()` / `setText()`.
- `Checkbox` / `Toggle`: standardized on `getChecked()` / `setChecked()`
  plus a unified `toggle(bool notify = true)` helper while keeping
  `isChecked` synchronized for backwards compatibility.
- `Modal` / `Popup` / `Dropdown`: unified Escape dismissal (including when
  focus is inside a child), event consumption so nested overlays close one
  layer per Escape press, and previous-focus restoration on close; added
  `Modal::isOpen()` and `Modal::closeOnEscape`.
- `VirtualView`: only sets `subtreeDirty = 1` when `updateMaterialization()`
  actually adds or removes items, and caches per-entry `naturalWidth` at
  materialization time to stop `computeIntrinsicSize()` from re-dirtying
  children every frame.
- Regression tests added in `tests/test_interaction.cpp`,
  `tests/test_zmarkup_build.cpp`, and `tests/test_virtual_view.cpp`.

- [x] `Button`: track label via `std::weak_ptr<Text>` (or find first `Text` child) so icons before text don't break `setText()` / `text()`
- [x] `Checkbox` / `Toggle`: standardize on `getChecked()` / `setChecked()` / `toggle()` (keep `isChecked` synchronized cleanly)
- [x] `Modal` / `Popup` / `Dropdown`: unify Escape dismissal (including when focus is on a child inside a `Popup`) and previous-focus restoration on close
- [x] `VirtualView`: only set `subtreeDirty = 1` when `updateMaterialization()` actually adds or removes items
- [x] Regression tests for each widget fix

### 5.46 Extended ZStyle selectors (`>`, `+`, `~`, `*`, `:not()`)

**Status:** 🟢 done — design in
[PROPOSALS.md, Proposal 16](architecture/PROPOSALS.md#proposal-16--extended-zstyle-selectors).

**Problem:** ZStyle only supported the descendant combinator (`A B`), making
direct-child scoping (`.card > .row`), sibling styling (`Checkbox:checked + Text`),
universal rules (`.box > *`), and exclusions (`Button:not(.ghost, :disabled)`)
impossible without extra helper classes.

**What landed:**

- Extended `SimpleSelector` in `include/Style.hpp` with `SelectorCombinator`
  (`Descendant`, `Child`, `AdjacentSibling`, `GeneralSibling`), `Kind::Any`
  (`*` / implicit base for standalone `:not(...)`), and CSS4-style
  `Negation` lists (`:not(a, b, ...)`).
- Updated `StyleParser::parseRule()` to tokenize `>`, `+`, `~` (with or
  without surrounding spaces), split selector lists respecting parentheses,
  parse `:not(...)` arguments, and report diagnostics on leading/trailing/
  consecutive combinators, empty `:not()`, combinators inside `:not()`, and
  nested functional pseudo-classes.
- Updated `computeSpecificity()` in `include/Theme.hpp` so `*` contributes
  `(0, 0, 0)` and each `:not(...)` clause contributes the highest specificity
  among its arguments; added `Theme::hasSiblingCombinators` so themes without
  `+`/`~` pay zero sibling-tracking overhead.
- Replaced `ruleMatches()` in `include/Layout.hpp` with recursive
  right-to-left backtracking across ` `, `>`, `+`, `~` (skipping `EachAnchor`
  sentinels), wired sibling cache-key mixing and `:not()`/`Kind::Any`
  reverse-dependency collection in `StyleResolver.cpp`, and added guarded
  sibling invalidation hooks in `Layout.hpp` / `Layout.cpp`.
- Added 8 test cases in `tests/test_selectors.cpp` covering `>`, mixed
  backtracking, `+`, `~`, dynamic sibling invalidation, `:not()` lists and
  specificity, `*`, and parser diagnostics.

- [x] Add `SelectorCombinator` (`Descendant`, `Child`, `AdjacentSibling`, `GeneralSibling`), `Kind::Any`, and `:not(...)` to `SimpleSelector`
- [x] Parse `>`, `+`, `~`, `*`, and `:not(...)` (including comma-separated lists) in `StyleParser` with diagnostics on malformed selectors
- [x] Update specificity calculation and backtracking `ruleMatches()` in `Theme.hpp` and `Layout.hpp`
- [x] Add zero-overhead-when-unused sibling cache key & invalidation (`Theme::hasSiblingCombinators`) in `StyleResolver` and `Layout`
- [x] Add unit tests for all combinators, `:not()`, specificity, dynamic invalidation, and diagnostics in `tests/test_selectors.cpp`

### 5.47 Desktop widgets, `Grid` / `Table` & parser diagnostics parity

**Status:** 🟢 done.

- [x] `LayoutType::Grid` 2D grid layout + virtualized `Table` widget (`examples/15_grid_dashboard`, `examples/16_data_table`)
- [x] Desktop widgets: `TabView`, `SplitPane`, `TreeView` (+ `FlatTreeModel`), `MenuBar`, and `ImageContainer` (`sourceRect` + `object-fit`) (`examples/14_desktop_workspace`)
- [x] `StyleParser` optional per-context `Registry*`, ZMarkup block comments (`/* ... */`) + structured syntax diagnostics, and linter diagnostics (`UnresolvedVariable`, `UnusedVariable`, `UnknownSelectorTag`, `SelectorMatchesNothing`)

---

## Phase 6 — Internationalization

Needed for non-English UIs.

### 6.1 Unicode-aware text

**Status:** 🟢 done.

*(Note: font loading and per-glyph measurement later moved from RaylibAssetProvider / IRenderer::measureCodepoint into §5.41 TextEngine.)*

**What landed:**

- Added `include/Utf8.hpp`: zero-dependency UTF-8 encode/decode,
  grapheme-cluster navigation (`nextCluster` / `prevCluster` /
  `clusterBoundaries` handling combining marks, ZWJ sequences,
  Regional Indicator pairs, and `\r\n`), Unicode word boundaries,
  single/multi-line clipboard sanitization, and composable
  `CodepointSet` presets (`defaultLatin`, `latinExtendedA`, `greek`,
  `cyrillic`, `symbols`, `addFromUtf8`).
- Added `IRenderer::measureCodepoint` (with default UTF-8 fallback)
  and O(1) `RaylibRenderer::measureCodepoint` override via
  `GetGlyphIndex`.
- Made glyph loading configurable on `RaylibAssetProvider` via
  `defaultCodepoints()` / `setDefaultCodepoints()` and per-font
  `CodepointSet` overloads on `loadFont` and `loadFontFromMemory`.
- Updated `Text` (wrap & ellipsis), `TextInput`, and `TextArea` to
  accept multi-byte UTF-8 input/paste and perform all cursor movement,
  deletion, word jump (`Ctrl+Arrow`/`Backspace`/`Delete`), double-click
  selection, click-to-caret, and wrapping strictly on grapheme-cluster
  boundaries.
- Updated `MockRenderer::measureText` to count UTF-8 codepoints and
  added `tests/test_utf8.cpp` (9 tests).

- [x] UTF-8 / grapheme-cluster utilities (`include/Utf8.hpp`)
- [x] Cluster-aware cursor movement, deletion, selection, and wrapping
      in `Text`, `TextInput`, and `TextArea`
- [x] Multi-byte UTF-8 typing and clipboard paste in `TextInput` / `TextArea`
- [x] Per-glyph measurement (`IRenderer::measureCodepoint`) +
      configurable `CodepointSet` atlas baking in `RaylibAssetProvider`

### 6.2 RTL layout

**Status:** 🟢 done.

**What landed (§6.2a + §6.2b):**

- **Unicode Bidi (UAX #9) & RTL shaping (§6.2a):** integrated `SheenBidi` v2.7
  in `CMakeLists.txt` (with `ZenitUIConfig.cmake.in` and CI cache/offline
  packaging support), added `TextDirection` (`Auto`, `LTR`, `RTL`) in
  `include/UIEnums.hpp`, and updated `TextEngine` to detect paragraph base
  direction (`detectDirection`), reorder wrapped lines visually, shape RTL runs
  via `HB_DIRECTION_RTL`, and make `caretXOnLine`, `hitTestLine`,
  `selectionRects`, and `Align::Start` / `Align::End` Bidi-aware.
- **Inherited `dir:` property & layout mirroring (§6.2b):** added inherited
  `dir: auto | ltr | rtl` across `Style.hpp`, `StyleAttr.hpp`, `StyleResolver`,
  and `Debug.hpp`; updated `arrangeHorizontalFlow` and `arrangeWrapFlow` in
  `src/layout/Measure.cpp` to flow right-to-left (mirroring `justify` and
  margins) and mapped logical `Start`/`End` alignment in `arrangeVerticalFlow`
  and `arrangeStackFlow`.
- **Widget integration:** wired `style.dir` into `Text`, `TextInput`, and
  `TextArea` (including RTL right-aligned click-to-caret, vertical caret
  navigation, split Bidi selection rects, and IME candidate/underline offsets).
- Added 10 unit tests in `tests/test_bidi.cpp` covering direction detection,
  visual run ordering, split Bidi selections, `Align::Start`/`End`, CSS/ZMarkup
  `dir:` inheritance, `HStack` / wrapped `HStack` / `VStack` RTL mirroring, and
  RTL `TextInput` / `TextArea` interaction.

- [x] Direction detection (LTR / RTL) per text run
- [x] Mirroring of `HStack` when direction is RTL
- [x] `text-align: start` / `end` respecting direction
- [x] Bidi algorithm for mixed runs (via `SheenBidi`)

### 6.3 IME support

**Status:** 🟢 done.

**What landed:**

- Extended `InputEvents` (`include/CoreTypes.hpp`) with IME pre-edit fields
  (`hasCompositionUpdate`, `compositionText`, `compositionCursor`,
  `compositionSelectionLen`, `compositionCommitted`) and `InputAccumulator`
  (`pushComposition`, `cancelComposition`, commit detection in `pushTextUtf8`).
- Added virtual `IPlatform::setTextInputRect(Rect, float)` (default no-op)
  and deduplicating `UIContext::setTextInputRect()` / `resetImeRectState()`,
  automatically cleared by `Layout::updateTree()` when no text widget is focused.
- Updated `TextInput` and `TextArea` to render active IME pre-edit text inline
  with underline + thickened active-clause underline, suppress navigation/Enter/
  Escape/Backspace interference during active composition and on commit/cancel
  frames, keep the composition caret scrolled into view, and report cursor rects
  for OS candidate window placement.
- Wired `SDL_EVENT_TEXT_EDITING` and `SDL_SetTextInputArea` in `SDL3Platform`,
  kept `RaylibPlatform` as a clean no-op, and added inspection/injection helpers
  in `MockPlatform` (`setComposition`, `commitComposition`, `cancelComposition`).
- Added 8 unit tests in `tests/test_ime.cpp` covering `TextInput`, `TextArea`,
  IME rect deduplication/clearing, and `InputAccumulator` ordering.

- [x] `IPlatform` extension for IME composition events (`compositionText`, `compositionCursor`, commit/cancel) and cursor-rect hint (`setTextInputRect`)
- [x] `TextInput` and `TextArea` rendering the active composition string with an underline
- [x] Backend integration (`SDL_EVENT_TEXT_EDITING` + `SDL_SetTextInputArea` in `SDL3Platform`; graceful no-op in `RaylibPlatform` / `MockPlatform`)

---

## Phase 7 — Tooling

Not needed for the framework itself, but for adoption.

### 7.1 Documentation

- [ ] `docs/SUMMARY.md` — a navigable table of contents
- [ ] Review pass to remove redundancy between `user/` and `api/`
- [ ] Standardize examples (consistent output API, consistent style)
- [x] Add a "cheatsheet" page for `.zstyle` and ZMarkup (`docs/CHEATSHEET.md`)
- [ ] Tutorial: build a complete app in 30 minutes

### 7.2 Examples

- [ ] `examples/hello-world/` — minimal
- [ ] `examples/settings-screen/` — a realistic settings panel
- [ ] `examples/game-menu/` — a game menu with animations
- [ ] `examples/editor/` — a text-heavy UI (demonstrates wrapping,
      scroll, TextInput)

### 7.3 Inspector

A runtime inspector (like React DevTools):

- [ ] Tree view with live rects and states
- [ ] Style inspector: matching rules, resolved properties
- [ ] Live editing of inline styles
- [ ] FPS / frame time graph
- [ ] Would likely require a separate render target and its own UI

### 7.4 Formatter

- [ ] `.zstyle` formatter (indentation, blank lines, sorted
      properties)
- [ ] ZMarkup formatter (indentation)
- [ ] Integration with common editors (VS Code extension)

### 7.5 Language server

- [ ] Syntax highlighting for `.zstyle` and ZMarkup
- [ ] Autocomplete for property names, tag names, class names
- [ ] Go-to-definition for keyframes, custom properties
- [ ] Diagnostics for unknown properties, typo'd names

### 7.6 — CI: build examples

**Severity:** medium — catches API drift in user-facing code that the
test suite doesn't exercise.

**Location:** `.github/workflows/ci.yml`.

**Problem:** the examples live in `examples/` and were not compiled by
CI. They exercise the public API in ways the tests don't:
`RaylibBackend.cpp` (the tests use mocks, so the real backend was
never compiled by CI), `Dropdown` / `Popup` / `Tooltip` / `Modal` /
`CanvasLayout`, the fluent API (`cls` / `id` / `size` / `with`), and
the ZMarkup → `UINode` → callback integration. A breaking change in
any of these passes CI silently — exactly what happened with the
per-button input refactor (§5.15), where two examples were left with
`pointer.pressed` and `pointer.transition` and nobody noticed until
a manual `make examples` was run.

**Fix:** add a `build-examples` job to `ci.yml`. It compiles every
example (`make -j4 examples`) without running them. It runs on
**one** row — `windows-latest` + MSYS2 MinGW — not the full test
matrix, because the errors it catches are API-drift errors which are
platform-independent.

- [x] Add `build-examples` job to `ci.yml` (windows-latest + MSYS2)
- [x] Verify it catches the `pointer.pressed` regression (revert one
      example locally, push, confirm CI fails)

**Long-term — resolved by §7.7.** The original plan was to keep the
per-directory Makefiles and extend them. During the CMake migration
(§7.7), both `examples/Makefile` and `benchmarks/Makefile` were
deleted and replaced by CMake. The three sub-items tracked here are
now closed:

- [x] ~~Make `examples/Makefile` cross-platform~~ — superseded: the
      file no longer exists. CMake handles platform differences via
      `FetchContent` + `raylib`'s own CMake config.
- [x] ~~Move `build-examples` to `ubuntu-latest`~~ — done, and
      extended: the job now runs on the full test matrix
      (Linux GCC/Clang, macOS Apple Clang, Windows MinGW/MSVC).
      X11 dev packages are installed on Linux for Raylib's GLFW.
- [x] ~~Precompile `RaylibBackend.cpp` into an object file~~ — done:
      it's now a single static library target `ZenitUI::RaylibBackend`,
      linked by every example executable. No per-example recompile.

### 7.7 — Build system: CMake migration

**Severity:** high — required for the library to be consumable as a
first-class dependency by external CMake projects.

**Context.** ZenitUI was Makefile-only. It worked well for developing
the library itself, but had three problems for consumers:

- **No `find_package` / `add_subdirectory` support.** Integrating the
  library into another project meant vendoring it and hand-writing
  include / lib paths.
- **`deps/raylib/` checked into the repo.** Platform-specific binaries,
  no way to pick a different Raylib version, and the Makefile hardcoded
  `-lraylibdll -lopengl32 -lgdi32 -lwinmm` on Windows.
- **No install rules.** `make` produced `lib/libzenit.a` in the repo
  root, which was neither relocatable nor namespaced.

**Migration.** Added a first-class CMake build supporting both
consumption modes:

- `add_subdirectory(ZenitUI)` → link `ZenitUI::ZenitUI` (source tree).
- `find_package(ZenitUI)` → link `ZenitUI::ZenitUI` (installed).

Both resolve to the same namespace, so consumer code is identical
either way. Include dirs, C++20, and warning flags propagate via
`target_*` properties; no manual `-I` / `-L`.

**Key changes:**

- New top-level `CMakeLists.txt` with `install(TARGETS ... EXPORT ...)`,
  `install(EXPORT ZenitUITargets ...)`, and
  `configure_package_config_file` / `write_basic_package_version_file`
  producing `ZenitUIConfig.cmake` + `ZenitUIConfigVersion.cmake`.
- New `cmake/ZenitUIConfig.cmake.in` template.
- New `backends/raylib/CMakeLists.txt`: fetches Raylib via
  `FetchContent`, builds `ZenitRaylibBackend` (static), exposes
  `ZenitUI::RaylibBackend`. `deps/raylib/` deleted; `.gitignore`
  updated.
- New `examples/CMakeLists.txt`: iterates `*/main.cpp`, one executable
  per folder, output under `build/examples/bin/<name>/main`.
- New `benchmarks/CMakeLists.txt`: builds `ZenitBenchmarks`, output
  `build/benchmarks/bin/bench`, keeps the historic `--update` flag.
- `Makefile` at root rewritten as a thin CMake frontend: every historic
  command preserved (`make test`, `make examples`, `make run-*`,
  `make bench-*`, `make clean`, `make rebuild`). It also forwards
  `CXX=...` to CMake via a compiler marker, so `make test CXX=clang++`
  still triggers a clean reconfigure.
- `examples/Makefile` and `benchmarks/Makefile` deleted.
- New `make dist` target: `cmake --install build --prefix dist/` →
  self-contained `dist/` with headers, `libzenit.a`, and CMake config.
- `set_target_properties(ZenitUI PROPERTIES OUTPUT_NAME zenit)` keeps
  the historic `libzenit.a` filename.
- CI updated:
  - `.github/workflows/ci.yml`: full matrix (GCC, Clang, Apple Clang,
    MinGW GCC, MSVC) for both `test` and `build-examples`. MSVC uses
    `ilammy/msvc-dev-cmd` + `choco install ninja` + `shell: cmd` with
    direct CMake invocation.
  - X11 dev packages (`libx11-dev`, `libxrandr-dev`, `libxinerama-dev`,
    `libxcursor-dev`, `libxi-dev`, `libgl1-mesa-dev`,
    `libglu1-mesa-dev`, `libasound2-dev`, `libpulse-dev`) installed
    on Linux runners before `make examples`.
  - `.github/workflows/benchmarks.yml`: `make bench` (single step,
    library built transitively), output path
    `./build/benchmarks/bin/bench`.
- Documentation updated:
  - `README.md`: new "Building ZenitUI", "Integration with CMake",
    and "Repository layout" sections.
  - `docs/user/01-getting-started.md`: new §0 "Getting ZenitUI"
    with three paths (subdirectory, `find_package`, manual).
  - `docs/user/02-…11-…` unchanged (they document the API, not the
    build).

**Consumer impact.** `ZenitUI::ZenitUI` and `ZenitUI::RaylibBackend`
are the stable public targets. `deps/` is gone. `dist/` is the
canonical artifact for downstream use. No breaking API changes.

- [x] Add root `CMakeLists.txt` with install / export
- [x] Add `cmake/ZenitUIConfig.cmake.in`
- [x] Add `backends/raylib/CMakeLists.txt` using `FetchContent`
- [x] Add `examples/CMakeLists.txt`
- [x] Add `benchmarks/CMakeLists.txt`
- [x] Rewrite root `Makefile` as CMake frontend
- [x] Delete `examples/Makefile`, `benchmarks/Makefile`
- [x] Add `make dist` → `dist/` with install rules
- [x] `OUTPUT_NAME zenit` to preserve `libzenit.a`
- [x] Delete `deps/raylib/`, update `.gitignore`
- [x] Update `ci.yml`: full matrix + X11 deps + MSVC setup
- [x] Update `benchmarks.yml`: `make bench`, new output path
- [x] Update `README.md` (Building, Integration, Layout)
- [x] Update `user/01-getting-started.md` (§0 integration paths)
- [x] Update `ROADMAP.md` (§7.6 closed, §7.7 added)

### 7.7a — Packaging `dist/` with external system dependencies

**Status:** 🟢 done

**Problem:** when ZenitUI is installed via `make dist` with
`-DZENITUI_FIND_PACKAGES=ON`, `ZenitUIConfig.cmake` does not emit
`find_dependency(Freetype)` / `find_dependency(harfbuzz)`, causing
downstream `find_package(ZenitUI)` consumers to fail at link time.

- [x] Propagate `ZENITUI_EXTERNAL_FREETYPE` / `ZENITUI_EXTERNAL_HARFBUZZ` flags into `cmake/ZenitUIConfig.cmake.in`
- [x] Call `find_dependency(...)` conditionally in `ZenitUIConfig.cmake.in`
- [x] Add an install + downstream `find_package(ZenitUI)` smoke test in CI

---

## Phase 8 — Beyond 1.0

Long-term ideas, not committed.

- [ ] Multi-window support (`UIContext` singleton refactor completed;
      multi-window backend/event routing still pending)
- [ ] GPU-accelerated transitions (currently CPU-interpolated)
- [ ] Retained-mode scene graph caching
- [ ] Accessibility tree (screen reader support)
- [ ] Native platform integration (macOS menu bar, Windows title bar)
- [ ] Web build (WASM) via an OpenGL ES backend
- [ ] Mobile-specific widgets (safe area layout, on-screen keyboard
      integration)
- [ ] A visual editor for `.zmarkup` + `.zstyle`
- [ ] Modern GPU backend (`SDL_GPU` / Vulkan / Metal) to supersede OpenGL 3.3 Core (deprecated on macOS)
- [x] `GridLayout` (2D CSS Grid-inspired container)
- [ ] **Off-screen Layer & Filter Rendering Fidelity (`Render.cpp`, `FilterRegistry.cpp`, `TextEngine.cpp`)**
  - **Symptom:** When a subtree renders through the off-screen layer pipeline (`Layout::drawLayer()`, e.g. `filter: drop-shadow(...)` or `sepia(...)`), text glyphs and rounded borders appear slightly harsher/aliased compared to direct inline rendering (`drawInline()`). The issue is backend-agnostic and reproduces consistently across applications regardless of the chosen backend.
  - **Completed so far:** Premultiplied-alpha compositing in `Render.cpp` / `FilterRegistry.cpp`, premultiplied clamping in `sepia.fs`, `0.25x` continuous sampling step in `blur.fs`, HiDPI `targetDpiScale` propagation to `TextEngine`, and dynamic margins for `Separable` filters.
  - **Next investigation:** Alpha/gamma coverage differences when rasterizing FreeType glyphs and rounded borders onto a transparent `(0, 0, 0, 0)` off-screen target versus an opaque window framebuffer.

---

## Known issues not yet prioritized

These are documented in the code or in the documentation but haven't
been turned into roadmap items. They're either rare, low-impact, or
require a bigger design decision.

| Issue | Location | Notes |
|-------|----------|-------|
| `var()` in `transition:` / `animation:` shorthand | `StyleParser.hpp` | `unresolvedProps` doesn't apply to those. |
| Custom props not in `ComputedStyle::operator==` | `Style.hpp` | Two styles differing only in custom props compare equal. |
| `pointerCapture` and `focusedNode` are weak, but `topmostConsumer` etc. are raw | `UIContext.hpp` | Raw pointers can dangle in theory. |
| `Style` macro-driven is verbose | `Style.hpp` | Adding a property touches ~1 line but generates cryptic errors. |
| `renderFrame` doesn't clear the framebuffer | `Layout.cpp` | User is responsible. |
| `pressTarget` shared across mouse buttons | `Layout.cpp`, `Input.cpp` | A press on Middle overwrites `pressTarget` from a still-held Left. Multi-button simultaneous drags not supported. |

---

## How to contribute

See `CONTRIBUTING.md` (to be written). In the meantime:

- **Bug reports** should include a minimal reproduction using the
  `Mocks.hpp` fixture when possible.
- **Feature requests** should reference a concrete use case.
- **Pull requests** should include tests for new behavior.
- **Documentation changes** should follow the existing structure
  (`user/`, `internals/`, `api/`).

---

## Version history

| Version | Date | Notes |
|---------|------|-------|
| alpha | — | Initial state. API unstable. |
| beta | 2026-10-11 | Phase 1–3 complete. API frozen for the core. |
| 1.0 | TBD | Phase 4–5 complete. Feature-complete for typical use. |

---

## See also

- [README](README.md) — overview and quick start.
- [Getting Started](user/01-getting-started.md) — first steps.
- [Architecture](internals/01-architecture.md) — how the framework is
  built.
- [Debugging](internals/10-debug.md) — how to inspect runtime state.