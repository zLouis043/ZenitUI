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

### Bundled font assets (`assets/fonts/`)
- **Fonts:** Inter, Noto Sans Arabic, Noto Sans Hebrew
- **License:** [SIL Open Font License 1.1](assets/fonts/OFL.txt)

## Optional / Fetched dependencies (`ZENITUI_TEXT_BACKEND=full` & backends)

- **FreeType** — FreeType License (FTL) / GPLv2 (https://freetype.org)
- **HarfBuzz** — Old MIT License (https://harfbuzz.github.io)
- **SheenBidi** — Apache License 2.0 (https://github.com/Tehreer/SheenBidi)
- **Raylib** *(optional backend)* — zlib/libpng License (https://www.raylib.com)
- **SDL3** *(optional backend)* — zlib License (https://libsdl.org)