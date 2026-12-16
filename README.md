# ZenitUI

> A retained-mode C++20 UI framework with a Flexbox & 2D Grid layout engine,
> a CSS-like styling language (**ZStyle**), a declarative UI DSL (**ZMarkup**),
> full Unicode/Bidi text shaping, and pluggable rendering/platform backends.

[![C++20](https://img.shields.io/badge/C%2B%2B-20-blue.svg)](https://en.cppreference.com/w/cpp/20)
[![Release](https://img.shields.io/badge/release-1.0.1-blue.svg)](#status)
[![Docs](https://img.shields.io/badge/docs-online-blue.svg)](https://zlouis043.github.io/ZenitUI/)
[![License: MIT](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)

---

## What is ZenitUI?

ZenitUI is a **retained-mode** UI framework written in modern C++20. It
brings the ergonomics of a web-like styling and layout model (Flexbox, 2D Grid,
CSS4 selectors, transitions, `@keyframes`, `::part`, `var()`, `calc()`,
`@media`, RTL/Bidi) without pulling in a browser engine or a scripting runtime.

You can build your UI imperatively in C++, declaratively with ZMarkup,
or mix both freely in the same node tree:

**1. Imperative C++ — fluent API**

```cpp
auto root = std::make_shared<Layout>(LayoutType::Stack);
root->size(Percent(100), Percent(100));
root->getInlineBase().justify = Justify::Center;
root->getInlineBase().alignItems = Align::Center;

auto btn = Btn("Click me", [] {
    std::printf("hello!\n");
});
btn->cls("btn-primary");

root->addChild(btn);
```

**2. Declarative — ZMarkup + ZStyle**

```cpp
auto ui = ZMarkup::build(R"zm(
    VStack.page {
        Button.btn-primary@ok "Click me"
    }
)zm", ctx);
ui.onClickRef("ok", [] { std::printf("hello!\n"); });
```

```css
/* theme.zstyle */
.btn-primary {
    background: #2563EB;
    radius: 8px;
    padding: 12px 20px;
    cursor: pointer;
    transition: background 0.16s ease-out, scale 0.12s ease-out-back;
}
.btn-primary:hover   { background: #3B82F6; scale: 1.04; }
.btn-primary:pressed { background: #1D4ED8; scale: 0.97; }
```

Both approaches produce the exact same tree of `Layout` nodes and share
the same per-context ZStyle cascade, input routing, and rendering pipeline.

---

## Feature highlights

| Area | What you get |
| --- | --- |
| **App Layer** | Optional high-level `ZenitUI::App` runner with automatic host selection (`glfw_opengl` default), embedded Inter Regular fallback font, WebAssembly main-loop support, and one-line `Inspector` integration |
| **Layout** | `Stack`, `Vertical`, `Horizontal` Flexbox-inspired flows (`grow`/`shrink`, `wrap` + `min-width`, `gap`, `margin: auto`) and native 2D **`Grid`** (`grid-template-columns`/`rows`, `fr`, `auto`, `repeat()`, `grid-column`/`row`, `column-gap`/`row-gap`), plus `setVisible` (`display: none`), `position: absolute`, `overflow: scroll \| auto \| hidden`, `z-index`, RTL mirroring, and portals |
| **ZMarkup** | Declarative UI DSL (compiled in `ZenitUI`) with per-context `UIContext::markupRegistry()` (no global singletons), reusable **Prefabs** with anonymous & named `<Slot>` fallbacks (`ZMarkup::instantiate`), `@ref` helpers, structural **`If` & `Each`** (with keyed reconciliation), and cycle-free **`WeakUINode`** |
| **Units** | `px`, `%`, `vw`, `vh`, `pw`, `ph`, `auto`, and full `calc()` / `min()` / `max()` / `clamp()` / `round()` / `floor()` / `ceil()` / `mod()` expressions |
| **Styling (ZStyle)** | CSS-like cascade (`#id` > `.class` > `Tag`), combinators (` `, `>`, `+`, `~`), universal `*` and `:not(...)`, `:hover` `:pressed` `:focus` `:checked` `:disabled`, `::part`, live inherited custom properties (`--token` / `var()`), `@media` queries, `dir: ltr \| rtl \| auto`, `cursor:`, nine-slice `background-texture`, `text-overflow: ellipsis`, `white-space: nowrap`, and structured diagnostics with typo suggestions |
| **Animations** | Opt-in per-property transitions, CSS `@keyframes`, imperative `UIAnimation` tracks with reverse/chaining, and per-`::part` animations |
| **Input & UX** | Hover / pressed / focus state machine, `Tab` focus scopes, pointer capture, `passThrough`, Drag & Drop (`draggable`, `droppable`, `DragPayload`, custom ghosts, Escape cancel), native system cursors (`CursorShape`), OS IME composition (`setTextInputRect`), right-click, context menus, and system clipboard integration |
| **Effects** | `filter: blur(...) drop-shadow(...)`, custom fragment shaders via `loadEffectAsset()` (`glsl/`, `hlsl/`, `spv/`, `wgsl/` and `msl/`), extensible `FilterRegistry`, analytical GPU SDF `box-shadow`, automatic off-screen `TargetPool` reuse, and static **`LayerCache`** baking |
| **Widgets** | `Text`, `Button`, `Panel`, `Toggle`, `Checkbox`, `Slider`, `ProgressBar`, `TextInput`, `TextArea`, `ScrollView`, `VirtualView`, `VirtualList` (50k+ rows with FIFO prefab recycling), **`Table`** (virtualized 10k+ rows, sorting, column resize, sticky synced header, custom cells), **`TabView`**, **`SplitPane`**, **`TreeView`**, **`MenuBar`**, `Dropdown`, `Modal`, `Tooltip`, `Popup`, `ContextMenu`, `CanvasLayout`, `ImageContainer` |
| **Data binding** | `Bindable<T>` — observable values with lifetime-safe RAII `Bindable<T>::Subscription` handles and zero external dependencies |
| **Performance** | Compact 8-byte tagged `Value`, Copy-on-Write `SharedPropMap` / `FontStack` / cold style vectors, lazy `StyleResolver` & `AnimationPlayer`, `ThemeCache` with `:root` token versioning, single-pass `RenderFrameData` command batching, and zero-alloc `drawChildren` fast path |
| **i18n, Unicode & Text** | Dual text backend (`-DZENITUI_TEXT_BACKEND=full \| lite`): **`full`** (default) pairs HarfBuzz OpenType shaping, **SheenBidi (UAX #9)** Bidi visual reordering and split selection rects, multi-script font fallback (Latin, Arabic, Hebrew, CJK), and FreeType HiDPI glyph atlas; **`lite`** uses vendored `stb_truetype` for a zero-external-dependency, offline-ready core build |
| **Backends & Assets** | Modular `IPlatform` × `IGpuBackend` (+ concrete `Renderer`) × `IAssetProvider` (`DefaultAssetProvider`) architecture with unified `UIContext` asset facade (`loadFont`, `loadTexture`, `loadEffectAsset`) and `zenitui_register_backend()` auto-discovery. Ships with **SDL3** / **GLFW** platforms, **OpenGL 3.3** / **Direct3D 11** / **Direct3D 12** / **Vulkan 1.1** / **Metal** / **WebGPU** GPU backends, **Raylib**, and headless **Mock** |
| **Debugging** | Optional `ZenitUI::Inspector` DevTools, `Debug::dumpStyle` / `dumpTree` / `dumpTheme` / `dumpParts` / `dumpRenderStats`, and structured `Logger` with source locations |

---

## Quick start

### Standalone apps (plug-and-play via `ZenitUI::App`)

Link `ZenitUI::App` to get window creation, a portable default host (`glfw_opengl` on desktop and Emscripten WebGL 2), an embedded Inter Regular fallback font, and optional runtime DevTools with zero backend boilerplate:

```cmake
# CMakeLists.txt
cmake_minimum_required(VERSION 3.20)
project(MyApp LANGUAGES CXX)

include(FetchContent)
set(ZENITUI_BUILD_APP ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    zenitui
    GIT_REPOSITORY [https://github.com/zLouis043/ZenitUI.git](https://github.com/zLouis043/ZenitUI.git)
    GIT_TAG v1.0.1
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(zenitui)

add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE ZenitUI::App)
```

```cpp
// main.cpp
#include "ZenitApp.hpp"
#include <string>

using namespace ZenitUI;

int main() {
    App app({ .title = "Hello ZenitUI", .width = 520, .height = 340 });
    if (!app.isReady())
        return 1;

    app.loadStyle(R"zs(
        .page { width: 100%; height: 100%; justify: center; align-items: center; gap: 16px; background: #0D1117; }
        .title { font-size: 24px; color: #F1F5F9; }
        Button.primary { padding: 10px 20px; radius: 8px; background: #3B82F6; color: #FFFFFF; cursor: pointer; transition-time: 0.12; }
        Button.primary:hover { background: #60A5FA; }
        Button.primary:pressed { scale: 0.98; }
    )zs");

    int clicks = 0;
    auto ui = app.buildMarkup(R"zm(
        VStack.page {
            Text.title@label "Clicks: 0"
            Button.primary@btn "Click me"
        }
    )zm");
    ui.onClickRef("btn", [&] {
        ui.setTextRef("label", "Clicks: " + std::to_string(++clicks));
    });

    return app.run(ui);
}
```

Switch host backend at configure time with `-DZENITUI_APP_BACKEND=sdl3_opengl` (or `glfw_d3d11`, `glfw_metal`, `glfw_vulkan`, `glfw_webgpu`, `raylib`) without changing `main.cpp`. Follow the 8-step **[Getting Started Guide](https://zlouis043.github.io/ZenitUI/page_getting_started.html)** or inspect [`examples/18_zenit_app/main.cpp`](examples/18_zenit_app/main.cpp).

> **Embedding in an existing engine?** Skip `ZenitUI::App`, link `ZenitUI::ZenitUI` directly, and drive `UIContext` with your own `IPlatform` + `IGpuBackend` (+ `Renderer`) + `IAssetProvider` — see [`docs/custom_backends.dox`](docs/custom_backends.dox).

---

## Examples & Showcase

All examples (`01`–`18` plus `00_demo`) are **backend-agnostic** and build against any registered host via `BACKEND=<name>` (`raylib`, `sdl3_opengl`, `sdl3_d3d11`, `sdl3_d3d12`, `sdl3_vulkan`, `sdl3_metal`, `sdl3_webgpu`, `glfw_opengl`, `glfw_d3d11`, `glfw_d3d12`, `glfw_vulkan`, `glfw_metal`, `glfw_webgpu`), as well as WebAssembly (`WEB_BACKEND=glfw_opengl` or `sdl3_opengl`).

| Example | Focus |
| --- | --- |
| `00_demo` | Complete multi-tab **ShowcaseApp** combining widgets, theming, virtualization, overlays, effects, and motion |
| `01_hello_markup` | Minimal 1.0 app: `IBackend` + `UIContext`, unified font loading, ZMarkup/ZStyle, `@ref` wiring |
| `02_layout_flex` | Responsive Flexbox dashboard: `flex: 1`, `wrap` + `min-width`, `margin: auto`, `@media` breakpoints, ellipsis |
| `03_selectors_theme` | Runtime `:root` CSS variable themes (`Dark` / `Light` / `Forest`) and `>`, `+`, `~`, `*`, `:not()` selectors |
| `04_widget_forms` | Complete interactive form: `TextInput`, `TextArea`, `Dropdown`, `Slider`, `ProgressBar`, `Checkbox`, `Toggle`, live validation |
| `05_data_binding` | Reactive audio mixer driven by `Bindable<T>`, `bindTo()`, two-way bindings, and RAII `Subscription` toggling |
| `06_prefabs_slots` | Context-scoped `UIPrefab` components, named & anonymous `<Slot>` routing with fallbacks, direct `instantiate()` |
| `07_dynamic_lists` | Task manager using structural `If@ref` + `bindCondition`, `Each@ref` + `bindEachKeyed` + fallback AST, `WeakUINode` |
| `08_virtual_list` | 50,000-row virtualized log viewer using `UI::VirtualList`, FIFO prefab recycling, live filtering, and `scrollToRow()` |
| `09_drag_drop` | Drag & Drop Kanban board: `draggable`/`droppable`, `DragPayload`, `canAcceptDrop()`, custom ghosts, Escape cancel |
| `10_overlays_cursors` | Portal overlays (`Modal`, anchored `Popup`, `ContextMenu`, `Tooltip::attach`) and native OS cursor gallery |
| `11_animations` | Opt-in CSS transitions, `::part` styling, looping `@keyframes`, and chained imperative `UIAnimation` tracks |
| `12_effects_canvas` | Post-processing filters (`blur`, `drop-shadow`, custom `sepia`), `CanvasLayout` + `hue_shift` shader, custom `Renderer` widget, nine-slice, `LayerCache` / `TargetPool` stats |
| `13_i18n_rtl` | Inherited `dir: rtl` layout mirroring, `SheenBidi` UAX #9 mixed-script Bidi, Arabic/Hebrew/CJK font fallback, and IME input |
| `14_desktop_workspace` | IDE-style desktop shell: `MenuBar` with checkable items & submenus, nested `SplitPane`s, lazy-loaded `TreeView` + structured `ContextMenu`, `TabView` (`Top`/`Bottom`), `ImageContainer` (`ObjectFit` + `sourceRect`), and a 5,550-node `FlatTreeModel` + `VirtualView` |
| `15_grid_dashboard` | Responsive 2D `Grid` dashboard: live track presets (`Bento`, `Equal 4-Col`, `Mixed auto+fr`), `column-gap`/`row-gap`, nested grids, RTL mirroring, and `@media` breakpoints |
| `16_data_table` | 10,000-row virtualized `Table`: declarative `TableColumn`s, sticky horizontally-synced header, drag column resize, multi-column sorting, live filters, and custom widget cells |
| `17_inspector` | Runtime DevTools (`ZenitUI::Inspector`): isolated `UIContext`, Push/Overlay viewport mode, Element Picker, Box-Model overlay, live `element.style` editing, Frame-Time graph, and `DiagnosticSink` log |
| `18_zenit_app` | Complete plug-and-play **ZenitTasks** manager built with `ZenitUI::App` (embedded font, Dark/Light CSS variables, `::part` styling, `SectionCard` prefabs with named `<Slot>` & fallbacks, search, keyed `Each`, `If`, `@media`, and one-line `Inspector`) |

Run any example directly with:

```bash
make run-18_zenit_app BACKEND=glfw_opengl           # plug-and-play ZenitUI::App Task Manager
make run-01_hello_markup                            # default host (raylib)
make run-01_hello_markup BACKEND=sdl3_opengl        # SDL3 + OpenGL 3.3
make run-01_hello_markup BACKEND=sdl3_d3d11         # SDL3 + Direct3D 11 (Windows)
make run-01_hello_markup BACKEND=glfw_d3d11         # GLFW + Direct3D 11 (Windows)
make web-run-18_zenit_app WEB_BACKEND=glfw_opengl   # run in browser (WebGL 2 / Emscripten)
```

---

## Building

ZenitUI uses **CMake** as its primary build system. A thin `Makefile`
at the repository root delegates every step to CMake so the two never drift.

### Requirements

* CMake ≥ 3.20
* A C++20 compiler (GCC, Clang, Apple Clang, MSVC, or MinGW-w64)
* Ninja (recommended; falls back to the default generator if absent)
* Git (used by `FetchContent` in `full` mode for FreeType, HarfBuzz, SheenBidi, and optional backends; **not required** for core builds with `-DZENITUI_TEXT_BACKEND=lite -DZENITUI_ALLOW_FETCH=OFF`)
* Doxygen + Graphviz (optional — only needed for `make docs`)

### From source

```bash
git clone [https://github.com/zLouis043/ZenitUI.git](https://github.com/zLouis043/ZenitUI.git)
cd ZenitUI

make                                         # build libZenitUI + unit tests (full text backend)
make test                                    # run headless tests (full)
make test TEXT_BACKEND=lite                  # run headless tests (lite, zero external deps)
make examples                                # build all examples (default: raylib)
make examples BACKEND=sdl3_opengl            # build all examples with SDL3 + GL 3.3
make run-00_demo BACKEND=glfw_d3d11          # build + run ShowcaseApp on GLFW + D3D11
make docs                                    # generate the Doxygen HTML documentation
make docs-web WEB_BACKEND=glfw_opengl        # generate Doxygen HTML + live WebAssembly demos
make bench                                   # build the benchmark harness
make dist                                    # install current TEXT_BACKEND into dist/<profile>/
make dist-all                                # install both dist/full/ and dist/lite/
```

### Without the Makefile

```bash
# Full profile (FreeType + HarfBuzz + SheenBidi)
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure

# Lite profile (vendored stb_truetype, zero external deps, offline-ready)
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DZENITUI_TEXT_BACKEND=lite -DZENITUI_ALLOW_FETCH=OFF
cmake --build build
ctest --test-dir build --output-on-failure
```

### `dist/` — consumable artifacts

```bash
make dist-all      # → dist/full/ and dist/lite/
```

```text
dist/
├── full/                         # FreeType + HarfBuzz + SheenBidi profile
│   ├── include/...               # public headers
│   ├── lib/libZenitUI.a          # static library (+ bundled text deps)
│   └── lib/cmake/ZenitUI/...     # CMake package files
└── lite/                         # stb_truetype profile (zero external deps)
    ├── include/...               # public headers
    ├── lib/libZenitUI.a          # standalone static library
    └── lib/cmake/ZenitUI/...     # CMake package files
```

---

## Integration with CMake

Whether consumed from source or from an install prefix, the core target is always `ZenitUI::ZenitUI` (propagating include paths and C++20 automatically).

### As a subdirectory or via `FetchContent`

```cmake
add_subdirectory(third_party/ZenitUI)
target_link_libraries(my_app PRIVATE ZenitUI::ZenitUI)
```

To use the plug-and-play `ZenitUI::App` runner (source consumption via `FetchContent` or `add_subdirectory`), set `-DZENITUI_BUILD_APP=ON` and link `ZenitUI::App` as shown in [Quick start](#quick-start).

### As an installed package

```cmake
find_package(ZenitUI REQUIRED)                  # exports ZenitUI::ZenitUI (+ optional COMPONENTS Inspector)
target_link_libraries(my_app PRIVATE ZenitUI::ZenitUI)
```

```bash
cmake -B build -DCMAKE_PREFIX_PATH=/path/to/ZenitUI/dist/full
```

*(Note: installed packages export the backend-agnostic `ZenitUI::ZenitUI` and `ZenitUI::Inspector` targets; `ZenitUI::App` bundles a selectable host backend and is intended for `FetchContent` / `add_subdirectory` integration.)*

### Backends & Custom Ports

The core library is backend-agnostic and separates **Platforms** (`IPlatform`), **GPU Backends** (`IGpuBackend`, driven by core `Renderer`), and **Assets** (`IAssetProvider` / `DefaultAssetProvider`), with optional composite **Hosts** (`IBackend`) for standalone apps:

| Layer | Name | CMake target | Path |
| --- | --- | --- | --- |
| **Platform** | `sdl3` | `ZenitUI::PlatformSDL3` | `backends/platforms/sdl3/` |
| **Platform** | `glfw` | `ZenitUI::PlatformGLFW` | `backends/platforms/glfw/` |
| **GPU Backend** | `opengl` | `ZenitUI::RendererOpenGL` | `backends/renderers/opengl/` |
| **GPU Backend** | `d3d11` | `ZenitUI::RendererD3D11` | `backends/renderers/d3d11/` |
| **GPU Backend** | `d3d12` | `ZenitUI::RendererD3D12` | `backends/renderers/d3d12/` |
| **GPU Backend** | `vulkan` | `ZenitUI::RendererVulkan` | `backends/renderers/vulkan/` |
| **GPU Backend** | `metal` | `ZenitUI::RendererMetal` | `backends/renderers/metal/` |
| **GPU Backend** | `webgpu` | `ZenitUI::RendererWebGPU` | `backends/renderers/webgpu/` |
| **Host** | `sdl3_opengl` | `ZenitUI::HostSDL3OpenGL` | `backends/hosts/sdl3_opengl/` |
| **Host** | `sdl3_d3d11` | `ZenitUI::HostSDL3D3D11` | `backends/hosts/sdl3_d3d11/` |
| **Host** | `sdl3_d3d12` | `ZenitUI::HostSDL3D3D12` | `backends/hosts/sdl3_d3d12/` |
| **Host** | `sdl3_vulkan` | `ZenitUI::HostSDL3Vulkan` | `backends/hosts/sdl3_vulkan/` |
| **Host** | `sdl3_metal` | `ZenitUI::HostSDL3Metal` | `backends/hosts/sdl3_metal/` |
| **Host** | `sdl3_webgpu` | `ZenitUI::HostSDL3WebGPU` | `backends/hosts/sdl3_webgpu/` |
| **Host** | `glfw_opengl` | `ZenitUI::HostGLFWOpenGL` | `backends/hosts/glfw_opengl/` |
| **Host** | `glfw_d3d11` | `ZenitUI::HostGLFWD3D11` | `backends/hosts/glfw_d3d11/` |
| **Host** | `glfw_d3d12` | `ZenitUI::HostGLFWD3D12` | `backends/hosts/glfw_d3d12/` |
| **Host** | `glfw_vulkan` | `ZenitUI::HostGLFWVulkan` | `backends/hosts/glfw_vulkan/` |
| **Host** | `glfw_metal` | `ZenitUI::HostGLFWMetal` | `backends/hosts/glfw_metal/` |
| **Host** | `glfw_webgpu` | `ZenitUI::HostGLFWWebGPU` | `backends/hosts/glfw_webgpu/` |
| **Host** | `raylib` | `ZenitUI::RaylibBackend` | `backends/hosts/raylib/` |
| **Host** | `mock` | `ZenitUI::MockBackend` | `backends/hosts/mock/` |

Enable standalone modules via `-DZENITUI_PLATFORMS="sdl3;glfw"` / `-DZENITUI_RENDERERS="opengl;d3d11;d3d12;vulkan;metal;webgpu"`, or composite hosts via `-DZENITUI_BACKENDS="raylib;sdl3_opengl;sdl3_d3d12;mock"` (tests pull in `mock` automatically; examples accept `-DZENITUI_EXAMPLES_BACKEND=<name>`).
To embed ZenitUI in an existing engine, wire your `IPlatform`, an `IGpuBackend` wrapped in `Renderer`, and `DefaultAssetProvider` (or your own `IAssetProvider`). See `docs/custom_backends.dox` and `backends/` for reference implementations.

> **Shader pipeline (dev-time only):** Built-in SDF shaders (`backends/renderers/shaders/uber.slang`) and stock effects (`assets/shaders/effects/*.slang`) are compiled offline to GLSL 330, HLSL 5.0, SPIR-V 1.3, MSL, and WGSL via `make shaders` (`tools/compile_shaders.cmake`, requires `slangc`). Generated outputs are committed to the repository, so library consumers need zero shader-compiler dependencies and can continue writing native shaders for any single backend.

```cmake
target_link_libraries(my_app PRIVATE
    ZenitUI::ZenitUI
    ZenitUI::HostSDL3OpenGL   # or HostSDL3D3D11 / HostGLFWOpenGL / HostGLFWD3D11 / RaylibBackend
)
```

---

## Documentation

The full API reference, guides, and live WebAssembly examples gallery are published online at:

👉 **[zlouis043.github.io/ZenitUI](https://zlouis043.github.io/ZenitUI/)**

You can also build the Doxygen site locally from source:

```bash
make docs                              # HTML API reference & guides
make docs-web WEB_BACKEND=glfw_opengl  # HTML docs + embedded WebAssembly demos
make docs-serve                        # serve locally at [http://127.0.0.1:5173/](http://127.0.0.1:5173/)
```

The documentation includes:

* **Getting Started Tutorial** (`docs/getting_started/`) — 8-step hands-on walkthrough from an empty folder to a complete desktop & WebAssembly app (`ZenitUI::App`).
* **Main Guide & Mental Model** (`docs/Guides.dox`) — frame pipeline, module overview, and suggested reading order.
* **Writing a Custom Backend** (`docs/custom_backends.dox`) — wiring `UIContext`, `IGpuBackend` invariants, shader contracts, and `zenitui_register_backend()` auto-registration.
* **Topic Modules** — App Layer, Core & Layout, Built-in Widgets, ZMarkup & Data Binding, ZStyle & Diagnostics, Animations & Filters, Inspector, and Backends & Debugging.
* **Examples & Backends Galleries** — automatically assembled from `examples/` and `backends/` by `docs/gen_examples.cmake` and `docs/gen_backends.cmake`.

---

## Runtime Visual Debugger (`ZenitUI::Inspector`)

ZenitUI ships an optional browser-style DevTools subsystem as a separate CMake target (`ZenitUI::Inspector`, controlled by `-DZENITUI_BUILD_INSPECTOR=ON`). It runs inside its **own isolated `UIContext`** (separate theme, markup registry, `TextEngine`, and `TargetPool`) via a single-poll `IPlatform` proxy so release builds that do not link it pay zero overhead.

- **Elements & Picker:** deepest-node Element Picker, Box-Model & `Grid` overlay, virtualized live tree with search (`Tag`, `#id`, `.class`, `@ref`), and Push/Overlay viewport docking (live `@media` reflow while resizing).
- **Styles & Live Edit:** `element.style` inline overrides with per-property undo and reset, CSS class chips, searchable `Computed` styles + `--custom` vars, and specificity-sorted `Matched Rules`.
- **Perf & Diag:** 120-sample Frame-Time graph (`16.7ms` / `33.3ms` guidelines), `RenderStats` / `TextEngine` telemetry, and a live `DiagnosticSink` (`inspector.diagnosticSink()`).

```cpp
ZenitUI::Inspector inspector;
inspector.loadFont("assets/fonts/Inter/Inter_18pt-Regular.ttf");
inspector.attach(ctx);

while (backend.pollFrame()) {
    float dt = backend.deltaTime();
    inspector.update(dt);   // polls platform once, updates DevTools & routes input
    ctx.runFrame(dt);
    backend.beginDraw(clearColor);
    ctx.renderFrame();
    inspector.render();     // draws Box-Model overlay + DevTools dock & tooltips
    backend.endDraw();
}
inspector.detach();
```

---

## Status

ZenitUI **1.0.1** is ready for production use. The core API — `ZenitUI::App`, `Layout` / `TLayout`, built-in widgets, 2D `Grid`, `Table`, ZStyle, ZMarkup, `Bindable<T>`, `VirtualList`, Drag & Drop, i18n/RTL/Bidi, animations, filters, `Inspector`, and the `IBackend` / `IPlatform` / `IGpuBackend` (+ `Renderer`) / `IAssetProvider` architecture — is stable and verified across GCC, Clang, Apple Clang, MinGW-w64, MSVC, and Emscripten WebGL 2 by the headless test suite and cross-backend example builds.

> **Accessibility note:** Keyboard navigation (`Tab` focus scopes, `Enter`, `Escape`, arrow navigation) and OS IME composition are built in, but native OS screen-reader integration (UI Automation, NSAccessibility, AT-SPI) is not yet implemented and is planned for a post-1.0 release.

---

## Contributing

Contributions, bug reports, and custom backend ports are welcome. See [CONTRIBUTING.md](CONTRIBUTING.md) for development setup, testing guidelines, and pull request conventions.

---

## License

[MIT](LICENSE) © 2026 zLouis043 — Vendored `stb_truetype` (`lite` text backend) and `stb_image` (`DefaultAssetProvider`) are dual-licensed under Public Domain (Unlicense) / MIT, and bundled font assets (Inter, Noto Sans Arabic, Noto Sans Hebrew) are licensed under the [SIL Open Font License 1.1](assets/fonts/OFL.txt). See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for full third-party license details.