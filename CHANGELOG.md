# Changelog

All notable changes to **ZenitUI** are documented in this file.

## [1.0.0] — 2026-12-15

First stable production release of **ZenitUI**, a retained-mode C++20 UI framework.

### Highlights

- **Plug-and-play `ZenitUI::App` Runner:** High-level application wrapper (`include/app/ZenitApp.hpp`) with automatic host selection (`glfw_opengl` default), embedded Inter Regular fallback font (`ZENITUI_APP_EMBED_DEFAULT_FONT`), Emscripten WebAssembly main loop integration, and one-line `Inspector` attachment.
- **Core & Layout Engine:** Retained `Layout` / `TLayout` node tree with Flexbox-inspired `Stack`, `Vertical`, and `Horizontal` containers (`grow`, `shrink`, `wrap` + `min-width`, `gap`, `margin: auto`), native 2D `Grid` (`fr`, `auto`, `repeat()`, `grid-column`/`row`, `column-gap`/`row-gap`), `position: absolute`, `overflow: scroll | auto | hidden`, `z-index`, RTL mirroring, portals, and compact 8-byte `Value` units with `calc()`/`min()`/`max()`/`clamp()`.
- **ZStyle Styling Engine:** CSS-like cascade (`#id` > `.class` > `Tag`), combinators (` `, `>`, `+`, `~`), `:not()`, interaction pseudo-classes (`:hover`, `:pressed`, `:focus`, `:checked`, `:disabled`), `::part` sub-element styling, live Copy-on-Write custom properties (`--token` / `var()`), `@media` queries, `dir:` / `cursor:`, nine-slice textures, and structured lint diagnostics with typo suggestions.
- **ZMarkup DSL & Reactive Data Binding:** Per-context `UIContext::markupRegistry()` (no global singletons), reusable `UIPrefab` components with anonymous and named `<Slot>` zones & fallbacks, `@ref` helpers, `WeakUINode`, structural `If` and keyed `Each`, and RAII-scoped `Bindable<T>`.
- **Built-in Widget Suite:** `Text`, `Button`, `Panel`, `Toggle`, `Checkbox`, `Slider`, `ProgressBar`, `TextInput`, `TextArea`, `ScrollView`, `VirtualView`, `VirtualList` (50k+ rows with FIFO prefab recycling), `Table` (10k+ rows, sorting, column resize, sticky header, custom cells), `TabView`, `SplitPane`, `TreeView` (`FlatTreeModel`), `MenuBar`, `Dropdown`, `Modal`, `Tooltip`, `Popup`, `ContextMenu`, `CanvasLayout`, and `ImageContainer`.
- **Animations, Effects & GPU Rendering:** Opt-in property transitions, CSS `@keyframes`, imperative `UIAnimation` chains, `filter: blur(...)` / `drop-shadow(...)`, custom shaders (`GLSL`, `HLSL`, `SPIR-V`, `MSL`, `WGSL`), analytical GPU SDF rendering, `TargetPool`, and static `LayerCache`.
- **Dual Text & i18n Stack:** Configurable `-DZENITUI_TEXT_BACKEND=full | lite` (`FreeType` + `HarfBuzz` + `SheenBidi` UAX #9 Bidi/RTL/CJK shaping in `full`; zero-dependency vendored `stb_truetype` in `lite`).
- **Modular Backends & WebAssembly:** Separated `IPlatform` × `IGpuBackend` (+ `Renderer`) × `IAssetProvider` architecture with composite hosts for **SDL3**, **GLFW**, **OpenGL 3.3**, **Direct3D 11**, **Direct3D 12**, **Vulkan 1.1**, **Metal**, **WebGPU**, **Raylib**, headless **Mock**, and **Emscripten WebGL 2**.
- **Runtime Visual Debugger (`ZenitUI::Inspector`):** Isolated-context DevTools with Element Picker, Box-Model & Grid overlay, live tree search, inline style editor, frame-time graph, and live `DiagnosticSink`.
- **Documentation & Examples:** 8-step Getting Started tutorial (`docs/getting_started/`), auto-generated ZStyle/ZMarkup references, and 19 cross-backend examples (`00_demo` through `18_zenit_app`).

## [1.0.1] — 2026-12-16

### Fixed & Changed

- **Documentation (`README.md`):** Cleaned up Quick Start snippets, links, and CMake integration notes.
- **Release Packaging (`release.yml`):** Added prebuilt `windows-x64-mingw` (`full` and `lite`) archives alongside Linux, macOS, and Windows MSVC.

## [1.0.2] — 2026-12-16

### Fixed
- **Popup & ContextMenu:** prevented same-frame outside-click dismissal when opening a popup from mouse-down / `onRightClick` handlers.
- **Popup & ContextMenu:** fixed `ContextMenu` auto-sizing (shrink-to-fit via `Align::Stretch` instead of `width: 100%` items), respected explicit `width`/`height`/`min-*`/`max-*` style constraints in `Popup::computePopupSize()`, closed menus before firing item callbacks, and guarded viewport clamping against oversized popups.
- **Style animations:** switched `lerpProp(Color, Color, float)` to premultiplied-alpha interpolation (CSS Color 4), eliminating dark/gray mid-frame artifacts when transitioning to or from `transparent`.
- **Box & border rendering:** snapped box draw rects and border widths to physical pixels (`dpiScale`), fixing asymmetric `2px` blurred horizontal/vertical borders on subpixel-centered widgets.

## [1.1.0] — 2026-12-21

### Added
- **Text rendering:** 4-phase subpixel glyph rasterization in FreeType (`TextEngine`) paired with luminance-aware gamma-corrected text blending in the uber-shader (`UberMode::TextGlyph`) for crisper text on both dark and light themes at 100%–125% DPI.
- **Style transitions:** added `Layout::snapStyleTransitions()` to resolve pending style transitions immediately across a subtree (e.g., for instant bulk theme switches).
- **Scrollbar:** added `::scrollbar-track` and `::scrollbar-thumb` pseudo-element parts with adaptive default contrast, and dynamic scrollbar gutter reservation so space is only reserved when a scrollbar is actually visible.
- **Modal:** enabled backdrop click dismissal by default via `Modal::closeOnBackdropClick`.
- **Dropdown:** enabled text ellipsis and automatic full-text tooltips on triggers and items.

### Fixed
- **Transform-aware culling:** exposed `hasActiveTransform()`, `transformRectToPass()`, and `currentPassClip()` on `Renderer`, evaluating `Layout::draw` culling bounds in active pass space so descendants inside transformed clipping containers (such as animated modals or drawers) are no longer erroneously culled.
- **Coherent pixel snapping:** added `UIContext::effectivePixelScale()` for target-aware snapping across chrome, borders, box shadows, scrollbars, pure axis-aligned translations, and HiDPI offscreen `Canvas` targets.
- **Scroll inertia & snapping:** tightened scroll inertia decay and snapped scroll translation offsets to integer physical pixels.
- **Text caret:** aligned the text input caret vertically with font baseline metrics.
- **Popup:** closed open popups on outside mouse-wheel scroll by default.
- **Drag & Drop:** inherited ancestor style context and CSS variables (`--token`) on drag ghosts.
- **Hidden subtrees & selectors:** snapped pending style transitions immediately when a hidden subtree becomes visible, and fixed descendant selector matching to traverse `styleParent`.
- **Docs & Examples:** ran `web-examples` before `docs` in the `docs-web` target, and kept the nine-slice badge aligned while scrolling in `00_demo`.

### Performance
- **Render hot path:** moved transform-aware culling into `Layout::drawResolved()` to avoid constructing `ComputedStyle` when no CSS animations are active, eliminated duplicate `currentTransform()` and AABB evaluations across `draw`/`drawInline`/`drawLayer`, early-outed on zero opacity, and inlined `Renderer::currentPassClip()` and `Renderer::inTarget()`.