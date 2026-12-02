#pragma once

/**
 * \file ZMarkupDocs.hpp
 * \brief Executable metadata, typed attribute accessor, and fluent TagBuilder for ZMarkup.
 *
 * Single source of truth consumed by:
 *  - `Registry::tag(...)` (parses and applies defaults before invoking tag factories),
 *  - `Registry::validate(...)` (`UnknownTag`, `UnknownAttribute`, `InvalidValue`),
 *  - `zenit_docgen` (generates the ZMarkup reference page),
 *  - `ZMarkupDocs` unit tests.
 */

#include <charconv>
#include <functional>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <variant>
#include <vector>

namespace ZenitUI
{
    class Layout;
}

namespace ZenitUI::ZMarkup
{
    /** \addtogroup grp_zmarkup
     *  @{
     */

    struct Element;
    class Registry;

    /** \brief Value type of a declared ZMarkup attribute. */
    enum class AttrType
    {
        String,
        Float,
        Int,
        Bool,
        List ///< Comma-separated list (e.g. Dropdown `options`).
    };

    [[nodiscard]] const char *toString(AttrType t) noexcept;

    /** \brief Typed storage for a parsed or default attribute value. */
    using AttrValue = std::variant<std::string, float, int, bool, std::vector<std::string>>;

    /** \brief Metadata and single-source default for one tag attribute. */
    struct AttrDoc
    {
        std::string name;
        AttrType type{AttrType::String};
        std::string defaultValue; ///< Human-readable default derived from `defaultTyped`.
        AttrValue defaultTyped{std::string{}};
        std::string example;     ///< Valid value verified by tests and used in generated examples.
        std::string description; ///< One or two sentences.
    };

    /** \brief Metadata of one ZMarkup tag (only tag-specific attributes live in `attrs`). */
    struct TagDoc
    {
        std::string name;        ///< Markup tag, e.g. "Slider".
        std::string widget;      ///< Doxygen symbol of the C++ class, e.g. "ZenitUI::UI::Slider".
        std::string description; ///< One or two sentences.
        std::string text;        ///< Meaning of quoted text ("button label"), or "" if unused.
        std::vector<AttrDoc> attrs;
        std::vector<std::string> parts; ///< `::part` names exposed by the widget.
    };

    /** \brief Documentation entry for basic ZMarkup syntax constructs (`#id`, `.class`, `@ref`, ...). */
    struct MarkupSyntaxDoc
    {
        std::string_view name;
        std::string_view syntax;
        std::string_view description;
        std::string_view example{};
    };

    namespace detail
    {
        template <typename T>
        constexpr AttrType attrTypeFor()
        {
            if constexpr (std::is_same_v<T, std::string>)
                return AttrType::String;
            else if constexpr (std::is_same_v<T, float>)
                return AttrType::Float;
            else if constexpr (std::is_same_v<T, int>)
                return AttrType::Int;
            else if constexpr (std::is_same_v<T, bool>)
                return AttrType::Bool;
            else if constexpr (std::is_same_v<T, std::vector<std::string>>)
                return AttrType::List;
            else
                static_assert(!sizeof(T), "Unsupported ZMarkup attribute type");
        }

        template <typename T>
        std::string formatDefaultValue(const T &v)
        {
            if constexpr (std::is_same_v<T, std::string>)
            {
                return v.empty() ? std::string("\"\"") : v;
            }
            else if constexpr (std::is_same_v<T, bool>)
            {
                return v ? "true" : "false";
            }
            else if constexpr (std::is_same_v<T, int>)
            {
                return std::to_string(v);
            }
            else if constexpr (std::is_same_v<T, float>)
            {
                char buf[32];
                auto [ptr, ec] = std::to_chars(buf, buf + sizeof(buf), v);
                if (ec == std::errc())
                    return std::string(buf, ptr);
                return std::to_string(v);
            }
            else if constexpr (std::is_same_v<T, std::vector<std::string>>)
            {
                std::string out;
                for (size_t i = 0; i < v.size(); ++i)
                {
                    if (i)
                        out += ", ";
                    out += v[i];
                }
                return out.empty() ? std::string("\"\"") : out;
            }
        }
    } // namespace detail

    /**
     * \class Attrs
     * \brief Pre-parsed, type-safe attribute bag passed to factories registered via `Registry::tag()`.
     *
     * Reading an undeclared attribute or requesting the wrong type throws `std::logic_error`,
     * preventing factories from silently drifting out of sync with their `TagDoc`.
     */
    class Attrs
    {
    public:
        /** \brief Build an `Attrs` bag by parsing \p el according to \p doc (defaults come solely from \p doc). */
        static Attrs fromElement(const TagDoc &doc, const Element &el);

        /** \brief Return the typed value of a declared attribute (or its declared default). */
        template <typename T>
        const T &get(std::string_view name) const
        {
            auto it = values_.find(std::string(name));
            if (it == values_.end())
                throw std::logic_error("ZMarkup::Attrs::get: undeclared attribute '" + std::string(name) +
                                       "' on tag '" + tagName_ + "'");
            const T *ptr = std::get_if<T>(&it->second.value);
            if (!ptr)
                throw std::logic_error("ZMarkup::Attrs::get: type mismatch for attribute '" + std::string(name) +
                                       "' on tag '" + tagName_ + "'");
            return *ptr;
        }

        /** \brief `true` if the declared attribute was explicitly present in the markup element. */
        bool has(std::string_view name) const;

        /** \brief Quoted text content of the element. */
        const std::string &text() const { return text_; }

    private:
        struct Entry
        {
            AttrValue value;
            bool explicitPresent{false};
        };

        std::string tagName_;
        std::string text_;
        std::unordered_map<std::string, Entry> values_;
    };

    /**
     * \class TagBuilder
     * \brief Fluent builder returned by `Registry::tag(name)`.
     */
    class TagBuilder
    {
    public:
        TagBuilder(Registry &reg, std::string_view name);

        TagBuilder &widget(std::string_view doxygenSymbol);
        TagBuilder &describe(std::string_view desc);
        TagBuilder &textContent(std::string_view meaning);
        TagBuilder &part(std::string_view partName);

        template <typename T>
        TagBuilder &attr(std::string_view name,
                         T defaultValue,
                         std::string_view example,
                         std::string_view description)
        {
            AttrDoc ad;
            ad.name = std::string(name);
            ad.type = detail::attrTypeFor<T>();
            ad.defaultValue = detail::formatDefaultValue(defaultValue);
            ad.defaultTyped = AttrValue(std::move(defaultValue));
            ad.example = std::string(example);
            ad.description = std::string(description);
            doc_.attrs.push_back(std::move(ad));
            return *this;
        }

        /** \brief Finalize registration using a typed factory receiving pre-parsed `Attrs`. */
        void create(std::function<std::shared_ptr<Layout>(const Attrs &)> fn);

    private:
        Registry &reg_;
        TagDoc doc_;
    };

    /** \brief Attributes accepted by every tag (besides ZStyle properties). */
    [[nodiscard]] const std::vector<AttrDoc> &universalAttrDocs();

    /** \brief Documentation of the structural pseudo-tags `Slot`, `If`, `Each`. */
    [[nodiscard]] const std::vector<TagDoc> &structuralTagDocs();

    /** \brief Documentation of basic ZMarkup syntax constructs (`#id`, `.class`, `@ref`, ...). */
    [[nodiscard]] const std::vector<MarkupSyntaxDoc> &markupSyntaxDocs();

    /** @} */
} // namespace ZenitUI::ZMarkup