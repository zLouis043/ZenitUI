#pragma once

/**
 * \file StyleSpecs.hpp
 * \brief Executable metadata table for ZStyle properties, shorthands, and syntax constructs.
 *
 * Single source of truth consumed by:
 *  - the ZStyle declaration parser (`findStylePropSpec`),
 *  - `getKnownStyleProperties()` ("did you mean" diagnostics),
 *  - `zenit_docgen` (Doxygen reference generation),
 *  - `StyleDocs` unit tests.
 */

#include "Style.hpp"
#include "Diagnostics.hpp"

#include <cstddef>
#include <string_view>
#include <vector>

namespace ZenitUI
{
    /** \addtogroup grp_zstyle
     *  @{
     */

    /** \brief Outcome of applying a single property value via a `PropSpec`. */
    enum class ParseResult
    {
        Ok,      ///< Value parsed and applied cleanly.
        Invalid, ///< Value malformed; caller should emit `InvalidValue`.
        Reported ///< Parser already emitted a specific diagnostic (e.g. missing prelude).
    };

    /** \brief Context passed to executable property parsers. */
    struct ParseCtx
    {
        SourceSpan span{};
        DiagnosticSink *sink{nullptr};
        bool strict{false};
    };

    using StyleApplyFn = ParseResult (*)(Style &, std::string_view, const ParseCtx &);

    /** \brief Executable + documentation descriptor for one ZStyle key. */
    struct PropSpec
    {
        std::string_view name;              ///< ZStyle key (kebab-case), e.g. "justify".
        std::string_view group;             ///< Reference section ("Sizing", "Flex", ...).
        std::string_view syntax;            ///< Value grammar (auto-derived for Keyword enums).
        std::string_view example;           ///< Valid literal value checked by tests.
        std::vector<std::string_view> sets; ///< camelCase Style fields written by this key.
        std::string_view description;       ///< One or two sentences.
        StyleApplyFn apply{nullptr};        ///< Executable parser for this key.
        std::string_view prelude{};         ///< Required preceding declaration (e.g. transition longhands).
        std::string_view defaultText{};     ///< Optional human-readable override for the default column.
    };

    /** \brief Documentation entry for a language construct (value syntax, selector, pseudo-class, media feature). */
    struct StyleNameDoc
    {
        std::string_view name;
        std::string_view syntax;
        std::string_view description;
        std::string_view example{}; ///< Optional parseable snippet verified by tests.
    };

    /** \brief All documented & executable ZStyle keys (properties, shorthands, aliases). */
    [[nodiscard]] const std::vector<PropSpec> &stylePropSpecs();

    /** \brief O(1) lookup by ZStyle key; returns `nullptr` if unknown. */
    [[nodiscard]] const PropSpec *findStylePropSpec(std::string_view key);

    /** \brief Number of specs whose `apply` pointer is still `nullptr` (migration audit). */
    [[nodiscard]] std::size_t countUnmigratedStyleSpecs();

    /** \brief Shared value types (`<value>`, `<color>`, `<time>`, `<easing>`). */
    [[nodiscard]] const std::vector<StyleNameDoc> &styleValueSyntaxDocs();

    /** \brief Selector syntax (`Button`, `.cls`, `#id`, `>`, `+`, `~`, `*`, `::part`). */
    [[nodiscard]] const std::vector<StyleNameDoc> &styleSelectorDocs();

    /** \brief Top-level ZStyle constructs (`:root`, `--custom`, `var()`, `@keyframes`, `@media`, `::part`). */
    [[nodiscard]] const std::vector<StyleNameDoc> &styleConstructDocs();

    /** \brief Supported pseudo-classes (`:hover`, `:pressed`, `:focus`, `:disabled`, `:checked`, `:not()`). */
    [[nodiscard]] const std::vector<StyleNameDoc> &stylePseudoClassDocs();

    /** \brief Supported `@media` features (`min-width`, `orientation`, ...). */
    [[nodiscard]] const std::vector<StyleNameDoc> &styleMediaFeatureDocs();

    /** \brief Executable + documentation descriptor for a pseudo-class (`:hover`, `:not()`, ...). */
    struct PseudoClassSpec
    {
        std::string_view name;
        std::string_view syntax;
        std::string_view description;
        std::string_view example;
        bool functional{false};
        bool SimpleSelector::*selectorFlag{nullptr};
        bool SimpleSelector::NegatedItem::*negatedFlag{nullptr};
    };

    /** \brief Canonical identifier for each supported `@media` feature. */
    enum class MediaFeatureId
    {
        MinWidth,
        MaxWidth,
        MinHeight,
        MaxHeight,
        Orientation,
        MinAspectRatio,
        MaxAspectRatio
    };

    /** \brief Executable + documentation descriptor for a `@media` feature. */
    struct MediaFeatureSpec
    {
        std::string_view name;
        std::string_view syntax;
        std::string_view description;
        std::string_view example;
        MediaFeatureId id;
    };

    [[nodiscard]] const std::vector<PseudoClassSpec> &stylePseudoClassSpecs();
    [[nodiscard]] const PseudoClassSpec *findPseudoClassSpec(std::string_view name);

    [[nodiscard]] const std::vector<MediaFeatureSpec> &styleMediaFeatureSpecs();
    [[nodiscard]] const MediaFeatureSpec *findMediaFeatureSpec(std::string_view name);

    /** @} */
} // namespace ZenitUI