# Third-Party Notices

ZenitUI itself is licensed under the [MIT License](LICENSE).
Depending on the selected build profile and bundled assets, the following
third-party components are included or fetched:

## Vendored in repository

### `stb_truetype` (`third_party/stb/stb_truetype.h`)
- **Used by:** `ZENITUI_TEXT_BACKEND=lite` (compiled statically into `ZenitUI` with `STBTT_STATIC`)
- **Author:** Sean Barrett and contributors
- **License:** Dual-licensed under Public Domain (Unlicense) or MIT License
- **Source:** https://github.com/nothings/stb

### `stb_image` (`third_party/stb/stb_image.h`)
- **Used by:** `DefaultAssetProvider` (compiled statically into `ZenitUI` with `STB_IMAGE_STATIC`)
- **Author:** Sean Barrett and contributors
- **License:** Dual-licensed under Public Domain (Unlicense) or MIT License
- **Source:** https://github.com/nothings/stb

### Bundled font assets (`assets/fonts/`)
- **Fonts:** Inter, Noto Sans Arabic, Noto Sans Hebrew
- **License:** [SIL Open Font License 1.1](assets/fonts/OFL.txt)
- **Embedded binary:** Inter_18pt-Regular.ttf is embedded into ZenitUI::App by default (ZENITUI_APP_EMBED_DEFAULT_FONT=ON)

### `doxygen-awesome-css` (`docs/theme/`)
- **Used by:** HTML documentation theme (`Doxyfile`)
- **Author:** jothepro
- **License:** MIT License
- **Source:** https://github.com/jothepro/doxygen-awesome-css

## Optional / Fetched dependencies (`ZENITUI_TEXT_BACKEND=full` & backends)

- **FreeType** — FreeType License (FTL) / GPLv2 (https://freetype.org)
- **HarfBuzz** — Old MIT License (https://harfbuzz.github.io)
- **SheenBidi** — Apache License 2.0 (https://github.com/Tehreer/SheenBidi)
- **LunaSVG** *(optional SVG rasterizer, `ZENITUI_ENABLE_SVG`)* — MIT License (https://github.com/sammycage/lunasvg)
- **PlutoVG** *(fetched by LunaSVG)* — MIT License (https://github.com/sammycage/plutovg)
- **Raylib** *(optional host backend)* — zlib/libpng License (https://www.raylib.com)
- **SDL3** *(optional platform backend)* — zlib License (https://libsdl.org)
- **GLFW** *(optional platform backend)* — zlib/libpng License (https://www.glfw.org)
- **Vulkan-Headers** *(optional GPU backend)* — Apache License 2.0 / MIT License (https://github.com/KhronosGroup/Vulkan-Headers)
- **wgpu-native** *(optional WebGPU backend)* — Dual-licensed under MIT / Apache License 2.0 ([https://github.com/gfx-rs/wgpu-native](https://github.com/gfx-rs/wgpu-native))
