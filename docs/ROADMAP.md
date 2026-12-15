# ZenitUI Roadmap

## v1.0.0 — Released

All core architecture, layout, styling, widget, tooling, and portability milestones for **1.0.0** are complete:

- [x] Retained-mode C++20 `Layout` / `TLayout` engine with Flexbox flows and native 2D `Grid`
- [x] ZStyle cascade, `::part` pseudo-elements, live CSS variables, `@media`, transitions, `@keyframes`, and linter diagnostics
- [x] Per-context ZMarkup DSL with `UIPrefab`, anonymous & named `<Slot>` fallbacks, `If`, keyed `Each`, and `Bindable<T>`
- [x] Full desktop & data widget suite (`VirtualList`, `Table`, `TabView`, `SplitPane`, `TreeView`, `MenuBar`, forms, portals, Drag & Drop)
- [x] Modular `IPlatform` × `IGpuBackend` (+ `Renderer`) × `IAssetProvider` architecture across OpenGL 3.3, D3D11, D3D12, Vulkan 1.1, Metal, WebGPU, Raylib, and Emscripten WebGL 2
- [x] Dual text stack (`full` FreeType + HarfBuzz + SheenBidi UAX #9 vs zero-dependency `lite` `stb_truetype`)
- [x] Isolated runtime visual debugger (`ZenitUI::Inspector`)
- [x] Plug-and-play `ZenitUI::App` runner with embedded fallback font and 8-step Getting Started tutorial

---

## Post-1.0 (v1.x & v2.0)

Planned improvements following the 1.0.0 release:

- [ ] **Package ecosystem:** Official `vcpkg` port and `Conan 2` recipe (`full` and `lite` profiles)
- [ ] **Off-screen layer rendering fidelity:** Resolve subtle alpha/gamma coverage differences when rasterizing glyphs and rounded borders onto transparent off-screen targets (`Layout::drawLayer`)
- [ ] **IDE tooling:** VS Code extension with syntax highlighting, formatter, and Language Server for `.zstyle` and ZMarkup
- [ ] **Multi-window routing:** Multi-window platform/event routing on top of isolated `UIContext` instances
- [ ] **Native OS accessibility (A11y):** Optional `IPlatform` bridge exposing roles, labels, and states to UI Automation (Windows), NSAccessibility (macOS), and AT-SPI (Linux)
- [ ] **Mobile & GPU transitions:** Safe-area insets, virtual keyboard handling, and GPU-accelerated property transitions