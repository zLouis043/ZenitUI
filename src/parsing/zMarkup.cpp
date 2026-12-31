#include "ZMarkup.hpp"
#include "ZenitUIComponents.hpp"
#include "StyleAttr.hpp"

#include <fstream>
#include <sstream>

namespace ZenitUI::ZMarkup
{

    // ---- Element ----

    std::string Element::attr(std::string_view k, std::string_view d) const
    {
        for (const auto &kv : attrs)
            if (kv.first == k)
                return kv.second;
        return std::string(d);
    }

    bool Element::has(std::string_view k) const
    {
        for (const auto &kv : attrs)
            if (kv.first == k)
                return true;
        return false;
    }

    float Element::attrFloat(std::string_view k, float d) const
    {
        auto v = attr(k);
        if (v.empty())
            return d;
        try
        {
            return std::stof(v);
        }
        catch (...)
        {
            return d;
        }
    }

    bool Element::attrBool(std::string_view k, bool d) const
    {
        auto v = attr(k);
        if (v.empty())
            return d;
        return v == "true" || v == "1" || v == "yes";
    }

    // ---- Parser ----

    char Parser::get()
    {
        if (eof())
            return '\0';
        char c = s[p++];
        if (c == '\n')
        {
            ++line_;
            col_ = 1;
        }
        else
        {
            ++col_;
        }
        return c;
    }

    bool Parser::isIdentStart(char c)
    {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
    }

    bool Parser::isIdentChar(char c)
    {
        return isIdentStart(c) || (c >= '0' && c <= '9') || c == '-';
    }

    void Parser::skipBlockComment()
    {
        const std::uint32_t openLine = line_;
        const std::uint32_t openCol = col_;
        (void)get(); // '/'
        (void)get(); // '*'
        while (!eof())
        {
            if (peek() == '*' && p + 1 < s.size() && s[p + 1] == '/')
            {
                (void)get();
                (void)get();
                return;
            }
            (void)get();
        }
        errors_.push_back(makeDiagnostic(
            DiagnosticCode::UnexpectedToken,
            DiagnosticSeverity::Error,
            spanAt(openLine, openCol, 2),
            "unterminated block comment"));
    }

    void Parser::skipWs()
    {
        while (!eof())
        {
            char c = peek();
            if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
            {
                (void)get();
                continue;
            }
            if (c == '/' && p + 1 < s.size() && s[p + 1] == '/')
            {
                while (!eof() && peek() != '\n')
                    (void)get();
                continue;
            }
            if (c == '/' && p + 1 < s.size() && s[p + 1] == '*')
            {
                skipBlockComment();
                continue;
            }
            break;
        }
    }

    void Parser::skipInlineWs()
    {
        while (!eof())
        {
            char c = peek();
            if (c == ' ' || c == '\t')
            {
                (void)get();
                continue;
            }
            if (c == '/' && p + 1 < s.size() && s[p + 1] == '*')
            {
                skipBlockComment();
                continue;
            }
            break;
        }
    }

    std::string Parser::readIdent()
    {
        std::string out;
        while (!eof() && isIdentChar(peek()))
            out.push_back(get());
        return out;
    }

    std::string Parser::readQuoted()
    {
        std::string out;
        if (peek() != '"')
            return out;
        const std::uint32_t strLine = line_;
        const std::uint32_t strCol = col_;
        (void)get();
        while (!eof() && peek() != '"')
        {
            if (peek() == '\\' && p + 1 < s.size())
            {
                (void)get();
                char c = get();
                if (c == 'n')
                    out.push_back('\n');
                else if (c == 't')
                    out.push_back('\t');
                else
                    out.push_back(c);
            }
            else
            {
                out.push_back(get());
            }
        }
        if (eof())
        {
            errors_.push_back(makeDiagnostic(
                DiagnosticCode::UnterminatedString,
                DiagnosticSeverity::Error,
                spanAt(strLine, strCol, 1),
                "unterminated string literal"));
        }
        else
        {
            (void)get();
        }
        return out;
    }

    std::string Parser::readBareToken()
    {
        std::string out;
        while (!eof())
        {
            char c = peek();
            if (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '{' || c == '}' || c == '"')
                break;
            out.push_back(get());
        }
        return out;
    }

    Element Parser::parseElement()
    {
        Element e;
        const std::uint32_t tagLine = line_;
        const std::uint32_t tagCol = col_;
        e.tag = readIdent();
        e.span = spanAt(tagLine, tagCol, static_cast<std::uint32_t>(e.tag.size()));

        if (e.tag.empty())
        {
            if (!eof())
                (void)get();
            return e;
        }

        while (peek() == '.' || peek() == '#' || peek() == '@')
        {
            char m = get();
            std::string name = readIdent();
            if (m == '.')
            {
                e.classes.push_back(std::move(name));
            }
            else if (m == '#')
            {
                e.id = std::move(name);
            }
            else // '@'
            {
                if (!e.ref.empty())
                {
                    logWarn("ZMarkup", fileName_, line_, col_,
                            "duplicate @ref '" + name +
                                "' on the same tag, keeping the last one");
                }
                e.ref = std::move(name);
            }
        }

        while (true)
        {
            skipInlineWs();
            char c = peek();
            if (c == '"' || c == '{' || c == '}' || c == '\0' || c == '\n' || c == '\r')
                break;
            if (!isIdentStart(c))
                break;

            const std::uint32_t attrLine = line_;
            const std::uint32_t attrCol = col_;
            std::string key = readIdent();
            const SourceSpan keySpan = spanAt(attrLine, attrCol, static_cast<std::uint32_t>(key.size()));

            skipInlineWs();
            if (peek() == '=')
            {
                (void)get();
                skipInlineWs();
                std::string val = (peek() == '"') ? readQuoted() : readBareToken();
                e.attrs.emplace_back(std::move(key), std::move(val));
            }
            else
            {
                e.attrs.emplace_back(std::move(key), "true");
            }
            e.attrSpans.push_back(keySpan);
        }

        skipInlineWs();
        if (peek() == '"')
            e.text = readQuoted();

        skipInlineWs();
        if (peek() == '{')
        {
            const std::uint32_t openLine = line_;
            const std::uint32_t openCol = col_;
            (void)get();
            while (true)
            {
                skipWs();
                if (eof() || peek() == '}')
                    break;
                e.children.push_back(parseElement());
            }
            if (peek() == '}')
            {
                (void)get();
            }
            else
            {
                errors_.push_back(makeDiagnostic(
                    DiagnosticCode::UnbalancedBrace,
                    DiagnosticSeverity::Error,
                    spanAt(openLine, openCol, 1),
                    "missing closing '}' for '" + e.tag + "'"));
            }
        }
        return e;
    }

    Element Parser::parseRoot()
    {
        skipWs();
        Element root = eof() ? Element{} : parseElement();
        skipWs();
        if (!eof() && peek() == '}')
        {
            errors_.push_back(makeDiagnostic(
                DiagnosticCode::UnbalancedBrace,
                DiagnosticSeverity::Error,
                spanAt(line_, col_, 1),
                "unexpected closing '}'"));
        }
        root.parseErrors = std::move(errors_);
        return root;
    }

    Element parse(std::string_view src, std::string fileName)
    {
        Parser p(src, std::move(fileName));
        return p.parseRoot();
    }

    // ---- BuildContext ----

    bool BuildContext::isConditionVisible(const std::string &condName) const
    {
        if (condName.empty())
            return true;
        auto it = conditions.find(condName);
        return it != conditions.end() ? it->second.effectiveVisible : true;
    }

    const Registry *BuildContext::resolveRegistry(std::shared_ptr<const Registry> &keepAlive) const
    {
        if (usesOwnedRegistry)
        {
            keepAlive = registryOwner.lock();
            return keepAlive.get();
        }
        return registry ? registry : &getGlobalRegistry();
    }

    // ---- Registry ----

    Registry Registry::withBuiltins()
    {
        Registry r;
        registerBuiltins(r);
        return r;
    }

    void Registry::reg(const std::string &tag, Factory f)
    {
        factories[tag] = std::move(f);
    }

    TagBuilder Registry::tag(std::string_view name)
    {
        return TagBuilder(*this, name);
    }

    void Registry::reg(TagDoc doc, Factory f)
    {
        const std::string name = doc.name;
        factories[name] = std::move(f);
        for (auto &d : docs_)
        {
            if (d.name == doc.name)
            {
                d = std::move(doc);
                return;
            }
        }
        docs_.push_back(std::move(doc));
    }

    const TagDoc *Registry::findTagDoc(std::string_view name) const
    {
        for (const auto &d : docs_)
            if (d.name == name)
                return &d;
        return nullptr;
    }

    bool Registry::hasTag(const std::string &tagName) const
    {
        return factories.count(tagName) > 0;
    }

    bool Registry::hasPrefab(const std::string &tagName) const
    {
        return prefabs.count(tagName) > 0;
    }

    void Registry::registerPrefab(const std::string &tagName, const std::string &markupSource)
    {
        Element root = parse(markupSource);
        prefabs[tagName] = std::move(root);
    }

    bool Registry::registerPrefabFile(const std::string &tagName, const std::filesystem::path &path)
    {
        std::ifstream f(path, std::ios::binary);
        if (!f)
        {
            logError("ZMarkup", path.string(), 0, 0, "cannot open prefab file");
            return false;
        }
        std::stringstream ss;
        ss << f.rdbuf();
        prefabs[tagName] = parse(ss.str(), path.string());
        return true;
    }

    bool Registry::unregisterPrefab(const std::string &tagName)
    {
        return prefabs.erase(tagName) > 0;
    }

    void Registry::clearPrefabs()
    {
        prefabs.clear();
    }

    void Registry::bindContext(BuildContext &ctx) const
    {
        if (auto weakSelf = weak_from_this(); !weakSelf.expired())
        {
            ctx.registryOwner = std::move(weakSelf);
            ctx.usesOwnedRegistry = true;
            ctx.registry = nullptr;
        }
        else
        {
            ctx.registry = this;
            ctx.usesOwnedRegistry = false;
            ctx.registryOwner.reset();
        }
    }

    std::vector<std::shared_ptr<Layout>> Registry::create_impl(
        const Element &el, BuildContext &ctx, bool isPrefabRoot) const
    {
        if (!ctx.usesOwnedRegistry && !ctx.registry)
            bindContext(ctx);
        auto created = create_nodes_impl(el, ctx, isPrefabRoot);
        std::vector<std::shared_ptr<Layout>> out;
        out.reserve(created.size());
        for (auto &cn : created)
            out.push_back(std::move(cn.node));
        return out;
    }

    std::shared_ptr<Layout> Registry::create(const Element &el, BuildContext &ctx) const
    {
        auto res = create_impl(el, ctx);
        return res.empty() ? nullptr : res.front();
    }

    std::vector<Registry::CreatedNode> Registry::create_nodes_impl(
        const Element &el, BuildContext &ctx, bool /*isPrefabRoot*/) const
    {
        std::vector<CreatedNode> result;

        if (el.tag == "Slot")
        {
            const std::string slotName = el.attr("name", "");

            if (ctx.slotStack.empty())
            {
                logWarn("ZMarkup", "", 0, 0,
                        slotName.empty()
                            ? "default Slot used outside of a prefab; rendering fallback"
                            : "Slot name='" + slotName + "' used outside of a prefab; rendering fallback");
                for (const auto &child : el.children)
                {
                    auto childNodes = create_nodes_impl(child, ctx);
                    result.insert(result.end(),
                                  std::make_move_iterator(childNodes.begin()),
                                  std::make_move_iterator(childNodes.end()));
                }
                return result;
            }

            auto &top = ctx.slotStack.back();
            if (!top.seenSlots.insert(slotName).second)
            {
                logWarn("ZMarkup", "", 0, 0,
                        slotName.empty()
                            ? "duplicate default Slot in prefab '" + top.prefabName + "', ignoring duplicate"
                            : "duplicate Slot name='" + slotName + "' in prefab '" + top.prefabName + "', ignoring duplicate");
                return result;
            }

            auto bucketIt = top.buckets.find(slotName);
            const bool hasInjected = (bucketIt != top.buckets.end() && !bucketIt->second.empty());

            if (hasInjected)
            {
                top.consumedSlots.insert(slotName);

                SlotFrame saved = std::move(ctx.slotStack.back());
                ctx.slotStack.pop_back();

                for (const Element *child : saved.buckets[slotName])
                {
                    auto childNodes = create_nodes_impl(*child, ctx);
                    result.insert(result.end(),
                                  std::make_move_iterator(childNodes.begin()),
                                  std::make_move_iterator(childNodes.end()));
                }

                ctx.slotStack.push_back(std::move(saved));
            }
            else if (!el.children.empty())
            {
                for (const auto &child : el.children)
                {
                    auto childNodes = create_nodes_impl(child, ctx);
                    result.insert(result.end(),
                                  std::make_move_iterator(childNodes.begin()),
                                  std::make_move_iterator(childNodes.end()));
                }
            }
            return result;
        }

        if (el.tag == "If")
        {
            if (el.ref.empty())
            {
                logWarn("ZMarkup", "", 0, 0,
                        "If block missing @ref (e.g. If@flag { ... }); skipping");
                return result;
            }
            if (ctx.conditions.count(el.ref) > 0)
            {
                logWarn("ZMarkup", "", 0, 0,
                        "duplicate If @" + el.ref + " in same build context; ignoring duplicate");
                return result;
            }

            const bool initial = el.attrBool("initial", false);
            const std::string parentCond = ctx.conditionStack.empty() ? "" : ctx.conditionStack.back();
            const bool parentEff = ctx.isConditionVisible(parentCond);
            const bool effVisible = initial && parentEff;

            ConditionBinding binding;
            binding.ownState = initial;
            binding.effectiveVisible = effVisible;
            binding.parentCondition = parentCond;
            ctx.conditions[el.ref] = std::move(binding);

            if (!parentCond.empty())
                ctx.conditions[parentCond].childConditions.push_back(el.ref);

            ctx.conditionStack.push_back(el.ref);

            for (const auto &child : el.children)
            {
                auto childNodes = create_nodes_impl(child, ctx);
                auto &curBinding = ctx.conditions[el.ref];
                for (auto &cn : childNodes)
                {
                    if (!cn.ownedByStructural && cn.node)
                    {
                        cn.node->setVisible(effVisible);
                        curBinding.directNodes.push_back(cn.node);
                    }
                    result.push_back({std::move(cn.node), true});
                }
            }

            ctx.conditionStack.pop_back();
            return result;
        }

        if (el.tag == "Each")
        {
            if (el.ref.empty())
            {
                logWarn("ZMarkup", "", 0, 0,
                        "Each block missing @ref (e.g. Each@items prefab=\"Card\"); skipping");
                return result;
            }
            if (ctx.eaches.count(el.ref) > 0)
            {
                logWarn("ZMarkup", "", 0, 0,
                        "duplicate Each @" + el.ref + " in same build context; ignoring duplicate");
                return result;
            }
            const std::string prefabName = el.attr("prefab", "");
            if (prefabName.empty())
            {
                logWarn("ZMarkup", "", 0, 0,
                        "Each @" + el.ref + " missing prefab=\"...\" attribute; skipping");
                return result;
            }
            if (!hasPrefab(prefabName))
            {
                logWarn("ZMarkup", "", 0, 0,
                        "Each @" + el.ref + " references unregistered prefab '" + prefabName + "'");
            }

            auto anchor = std::make_shared<Layout>(LayoutType::Stack);
            anchor->setStyleTag("EachAnchor");
            anchor->setVisible(false);

            const std::string parentCond = ctx.conditionStack.empty() ? "" : ctx.conditionStack.back();
            const bool effVisible = ctx.isConditionVisible(parentCond);

            EachBinding binding;
            binding.anchor = anchor;
            binding.prefabName = prefabName;
            binding.parentCondition = parentCond;
            binding.fallbackAst = el.children;

            if (!el.children.empty())
            {
                auto fbCtx = std::make_shared<BuildContext>();
                bindContext(*fbCtx);
                binding.showingFallback = true;
                for (const auto &fbEl : el.children)
                {
                    auto fbNodes = create_nodes_impl(fbEl, *fbCtx);
                    for (auto &cn : fbNodes)
                    {
                        if (cn.node)
                        {
                            cn.node->setVisible(effVisible);
                            binding.spawnedNodes.push_back(cn.node);
                            result.push_back({cn.node, true});
                        }
                    }
                }
            }

            ctx.eaches[el.ref] = std::move(binding);
            if (!parentCond.empty())
                ctx.conditions[parentCond].childEaches.push_back(el.ref);

            result.push_back({std::move(anchor), true});
            return result;
        }

        bool alreadyExpanding = false;
        for (const auto &frame : ctx.slotStack)
        {
            if (frame.prefabName == el.tag)
            {
                alreadyExpanding = true;
                break;
            }
        }

        if (!alreadyExpanding)
        {
            auto prefabIt = prefabs.find(el.tag);
            if (prefabIt != prefabs.end())
            {
                return expandPrefab(el.tag, prefabIt->second,
                                    el.classes, el.id, el.ref,
                                    el.attrs, el.children, ctx);
            }
        }

        auto it = factories.find(el.tag);
        if (it == factories.end())
            return {};

        auto node = it->second(el);
        if (!node)
            return {};

        if (el.has("passthrough"))
            node->setPassThrough(el.attrBool("passthrough"));
        if (el.has("draggable"))
            node->setDraggable(el.attrBool("draggable"));
        if (el.has("droppable"))
            node->setDroppable(el.attrBool("droppable"));

        for (const auto &c : el.classes)
            node->cls(c);
        if (!el.id.empty())
        {
            node->id(el.id);
            ctx.byId[el.id] = node;
        }
        if (!el.ref.empty())
        {
            node->setRef(el.ref);
            ctx.byRef[el.ref].push_back(node);
        }

        const TagDoc *doc = findTagDoc(el.tag);
        for (const auto &[k, v] : el.attrs)
        {
            if (k == "slot" || k == "passthrough" || k == "draggable" || k == "droppable")
                continue;
            bool isTagOwnAttr = false;
            if (doc)
            {
                for (const auto &ad : doc->attrs)
                {
                    if (ad.name == k)
                    {
                        isTagOwnAttr = true;
                        break;
                    }
                }
            }
            if (isTagOwnAttr)
                continue;
            applyStyleAttr(node->getInlineBase(), k, v);
        }

        Layout *target = node->contentTarget();

        for (const auto &child : el.children)
        {
            auto childNodes = create_nodes_impl(child, ctx);
            for (auto &cn : childNodes)
            {
                target->addChild(std::move(cn.node));
            }
        }

        result.push_back({std::move(node), false});
        return result;
    }

    std::vector<Registry::CreatedNode> Registry::expandPrefab(
        const std::string &tagName,
        const Element &prefabAst,
        const std::vector<std::string> &extraClasses,
        const std::string &id,
        const std::string &ref,
        const std::vector<std::pair<std::string, std::string>> &extraAttrs,
        const std::vector<Element> &callerChildren,
        BuildContext &ctx) const
    {
        Element instanceTree = prefabAst;

        for (const auto &c : extraClasses)
            instanceTree.classes.push_back(c);
        if (!id.empty())
            instanceTree.id = id;
        if (!ref.empty())
            instanceTree.ref = ref;
        for (const auto &attr : extraAttrs)
        {
            if (attr.first != "slot")
                instanceTree.attrs.push_back(attr);
        }

        SlotFrame frame;
        frame.prefabName = tagName;
        for (const auto &child : callerChildren)
        {
            std::string targetSlot = child.attr("slot", "");
            frame.buckets[targetSlot].push_back(&child);
        }

        ctx.slotStack.push_back(std::move(frame));
        auto nodes = create_nodes_impl(instanceTree, ctx, true);

        SlotFrame finished = std::move(ctx.slotStack.back());
        ctx.slotStack.pop_back();

        for (const auto &[slotName, elems] : finished.buckets)
        {
            if (!elems.empty() && !finished.consumedSlots.count(slotName))
            {
                if (slotName.empty())
                {
                    logWarn("ZMarkup", "", 0, 0,
                            "prefab '" + tagName +
                                "' has no default Slot; ignoring " +
                                std::to_string(elems.size()) + " child(ren)");
                }
                else
                {
                    logWarn("ZMarkup", "", 0, 0,
                            "prefab '" + tagName +
                                "' has no Slot named '" + slotName +
                                "'; ignoring " +
                                std::to_string(elems.size()) + " child(ren)");
                }
            }
        }

        return nodes;
    }

    UINode Registry::build(std::string_view source, DiagnosticSink *sink) const
    {
        auto ctx = std::make_shared<BuildContext>();
        bindContext(*ctx);
        auto el = parse(source);
        if (sink)
        {
            for (auto &d : validate(el))
                sink->report(std::move(d));
        }
        auto root = create(el, *ctx);
        return UINode(root, ctx);
    }

    UINode Registry::loadMarkupFile(const std::filesystem::path &path, DiagnosticSink *sink) const
    {
        std::ifstream f(path, std::ios::binary);
        if (!f)
        {
            logError("ZMarkup", path.string(), 0, 0, "cannot open file");
            auto ctx = std::make_shared<BuildContext>();
            bindContext(*ctx);
            return UINode(nullptr, ctx);
        }
        std::stringstream ss;
        ss << f.rdbuf();
        auto ctx = std::make_shared<BuildContext>();
        bindContext(*ctx);
        auto el = parse(ss.str(), path.string());
        if (sink)
        {
            for (auto &d : validate(el))
            {
                sink->report(std::move(d));
            }
        }
        auto root = create(el, *ctx);
        return UINode(root, ctx);
    }

    UINode Registry::instantiate(
        const std::string &tagName,
        const std::vector<std::string> &extraClasses,
        const std::string &id,
        const std::string &ref) const
    {
        auto ctx = std::make_shared<BuildContext>();
        bindContext(*ctx);
        auto it = prefabs.find(tagName);
        if (it == prefabs.end())
        {
            logWarn("ZMarkup", "", 0, 0,
                    "Registry::instantiate('" + tagName + "'): no prefab registered with this name");
            return UINode(nullptr, ctx);
        }
        auto nodes = expandPrefab(tagName, it->second, extraClasses, id, ref, {}, {}, *ctx);
        return UINode(nodes.empty() ? nullptr : nodes.front().node, ctx);
    }

    // ---- Built-in registry ----

    void registerBuiltins(Registry &r)
    {
        using namespace ZenitUI::UI;

        r.tag("Stack")
            .widget("ZenitUI::Layout")
            .describe("Generic container (Stack layout type).")
            .create([](const Attrs &)
                    {
                     auto l = std::make_shared<Layout>(LayoutType::Stack);
                     l->setStyleTag("Stack");
                     return l; });

        r.tag("Spacer")
            .widget("ZenitUI::Layout")
            .describe("Empty node used to absorb free space (give it `grow`).")
            .create([](const Attrs &)
                    {
                     auto l = std::make_shared<Layout>(LayoutType::Stack);
                     l->setStyleTag("Spacer");
                     return l; });

        r.tag("VStack")
            .widget("ZenitUI::UI::VStack")
            .describe("Vertical flex container.")
            .create([](const Attrs &)
                    { return VStack(); });

        r.tag("HStack")
            .widget("ZenitUI::UI::HStack")
            .describe("Horizontal flex container.")
            .create([](const Attrs &)
                    { return HStack(); });

        r.tag("Box")
            .widget("ZenitUI::UI::Box")
            .describe("Plain container with the default layout.")
            .create([](const Attrs &)
                    { return Box(); });

        r.tag("Grid")
            .widget("ZenitUI::Layout")
            .describe("2D CSS-style grid container (`LayoutType::Grid`).")
            .create([](const Attrs &)
                    { return Grid(); });

        r.tag("Text")
            .widget("ZenitUI::UI::Text")
            .describe("Static text.")
            .textContent("the text to display")
            .attr<bool>("wrap", false, "true", "Wrap text onto multiple lines.")
            .create([](const Attrs &a)
                    {
                     auto t = Text::create(a.text());
                     if (a.has("wrap"))
                         t->setWrap(a.get<bool>("wrap"));
                     return t; });

        r.tag("Label")
            .widget("ZenitUI::UI::Text")
            .describe("Alias of `Text`.")
            .textContent("the text to display")
            .attr<bool>("wrap", false, "true", "Wrap text onto multiple lines.")
            .create([](const Attrs &a)
                    {
                     auto t = Text::create(a.text());
                     if (a.has("wrap"))
                         t->setWrap(a.get<bool>("wrap"));
                     return t; });

        r.tag("TextInput")
            .widget("ZenitUI::UI::TextInput")
            .describe("Single-line text field (selection, clipboard, IME, undo/redo).")
            .textContent("initial value (used when `value` is absent)")
            .attr<std::string>("value", "", "hello", "Initial text.")
            .attr<std::string>("placeholder", "", "Type here", "Hint shown while empty.")
            .attr<bool>("placeholder-wrap", false, "true", "Wrap the placeholder text.")
            .part(TextInput::PART_SELECTION)
            .part(TextInput::PART_PLACEHOLDER)
            .part(TextInput::PART_CURSOR)
            .create([](const Attrs &a)
                    {
                     auto ti = TextInput::create(a.has("value") ? a.get<std::string>("value") : a.text());
                     if (a.has("placeholder"))
                         ti->setPlaceholder(a.get<std::string>("placeholder"));
                     if (a.has("placeholder-wrap"))
                         ti->setPlaceholderWrap(a.get<bool>("placeholder-wrap"));
                     return ti; });

        r.tag("TextArea")
            .widget("ZenitUI::UI::TextArea")
            .describe("Multi-line text editor.")
            .textContent("initial value (used when `value` is absent)")
            .attr<std::string>("value", "", "line 1", "Initial text.")
            .attr<int>("rows", 3, "5", "Visible rows (minimum 1).")
            .attr<std::string>("placeholder", "", "Write notes", "Hint shown while empty.")
            .attr<bool>("placeholder-wrap", true, "false", "Wrap the placeholder text.")
            .part(TextArea::PART_SELECTION)
            .part(TextArea::PART_PLACEHOLDER)
            .part(TextArea::PART_CURSOR)
            .create([](const Attrs &a)
                    {
                     auto ta = TextArea::create(
                         a.has("value") ? a.get<std::string>("value") : a.text(),
                         std::max(1, a.get<int>("rows")));
                     if (a.has("placeholder"))
                         ta->setPlaceholder(a.get<std::string>("placeholder"));
                     if (a.has("placeholder-wrap"))
                         ta->setPlaceholderWrap(a.get<bool>("placeholder-wrap"));
                     return ta; });

        r.tag("Checkbox")
            .widget("ZenitUI::UI::Checkbox")
            .describe("Checkbox.")
            .attr<bool>("checked", false, "true", "Initial checked state.")
            .part(Checkbox::PART_BOX)
            .part(Checkbox::PART_MARK)
            .create([](const Attrs &a)
                    { return Checkbox::create(a.get<bool>("checked")); });

        r.tag("ProgressBar")
            .widget("ZenitUI::UI::ProgressBar")
            .describe("Progress indicator.")
            .attr<float>("value", 0.0f, "0.4", "Progress in `[0, 1]`.")
            .part(ProgressBar::PART_TRACK)
            .part(ProgressBar::PART_FILL)
            .create([](const Attrs &a)
                    { return ProgressBar::create(a.get<float>("value")); });

        r.tag("Dropdown")
            .widget("ZenitUI::UI::Dropdown")
            .describe("Drop-down selector.")
            .attr<std::vector<std::string>>("options", {"Default"}, "Low, Medium, High",
                                            "Comma-separated options (no escaping: an option cannot contain a comma).")
            .attr<int>("selected", 0, "1", "Initially selected index (clamped).")
            .create([](const Attrs &a)
                    {
                     auto opts = a.get<std::vector<std::string>>("options");
                     if (opts.empty())
                         opts.push_back("Default");
                     int sel = std::clamp(a.get<int>("selected"), 0, static_cast<int>(opts.size()) - 1);
                     return Dropdown::create(std::move(opts), sel); });

        r.tag("Button")
            .widget("ZenitUI::UI::Button")
            .describe("Push button.")
            .textContent("button label")
            .create([](const Attrs &a)
                    { return Btn(a.text()); });

        r.tag("Panel")
            .widget("ZenitUI::UI::Panel")
            .describe("Styled container.")
            .create([](const Attrs &)
                    { return Pan(); });

        r.tag("Slider")
            .widget("ZenitUI::UI::Slider")
            .describe("Normalized slider.")
            .attr<float>("value", 0.5f, "0.25", "Initial value in `[0, 1]`.")
            .part(Slider::PART_TRACK)
            .part(Slider::PART_FILL)
            .part(Slider::PART_KNOB)
            .create([](const Attrs &a)
                    { return Slider::create(a.get<float>("value")); });

        r.tag("Toggle")
            .widget("ZenitUI::UI::Toggle")
            .describe("On/off switch.")
            .attr<bool>("checked", false, "true", "Initial checked state.")
            .create([](const Attrs &a)
                    { return Toggle::create(a.get<bool>("checked")); });

        r.tag("ScrollView")
            .widget("ZenitUI::UI::ScrollView")
            .describe("Scrollable container.")
            .create([](const Attrs &)
                    { return ScrollView::create(); });

        r.tag("SplitPane")
            .widget("ZenitUI::UI::SplitPane")
            .describe("Two-pane resizable split container with a draggable divider.")
            .attr<std::string>("orientation", "horizontal", "vertical",
                               "Split direction: `horizontal` (left/right) or `vertical` (top/bottom).")
            .attr<float>("ratio", 0.5f, "0.35", "Initial split ratio in `[0, 1]` for the first pane.")
            .attr<float>("splitter-size", 6.0f, "8", "Divider thickness in pixels.")
            .attr<float>("min-pane-size", 40.0f, "80", "Minimum size in pixels for each pane.")
            .part(SplitPane::PART_SPLITTER)
            .create([](const Attrs &a)
                    {
                     SplitOrientation ori = SplitOrientation::Horizontal;
                     if (a.has("orientation"))
                         SplitPane::parseOrientation(a.get<std::string>("orientation"), ori);
                     auto sp = SplitPane::create(ori, a.get<float>("ratio"));
                     if (a.has("splitter-size"))
                         sp->setSplitterSize(a.get<float>("splitter-size"));
                     if (a.has("min-pane-size"))
                         sp->setMinPaneSize(a.get<float>("min-pane-size"));
                     return sp; });

        r.tag("TabView")
            .widget("ZenitUI::UI::TabView")
            .describe("Tabbed container displaying a strip of tab buttons and one active `Tab` page at a time.")
            .attr<int>("selected", 0, "0", "Initial 0-based active tab index.")
            .attr<std::string>("position", "top", "bottom",
                               "Tab bar placement: `top` or `bottom`.")
            .create([](const Attrs &a)
                    {
                     TabBarPosition pos = TabBarPosition::Top;
                     if (a.has("position"))
                         TabView::parseTabBarPosition(a.get<std::string>("position"), pos);
                     return TabView::create(std::max(0, a.get<int>("selected")), pos); });

        r.tag("Tab")
            .widget("ZenitUI::UI::Tab")
            .describe("Single page inside a `TabView`.")
            .attr<std::string>("title", "", "General", "Label shown on the corresponding tab button.")
            .attr<bool>("disabled", false, "false", "When `true`, the tab cannot be selected.")
            .create([](const Attrs &a)
                    {
                     auto tab = Tab::create(a.get<std::string>("title"));
                     if (a.has("disabled") && a.get<bool>("disabled"))
                         tab->setEnabled(false);
                     return tab; });

        r.tag("TreeView")
            .widget("ZenitUI::UI::TreeView")
            .describe("Scrollable hierarchical tree view with expandable items and keyboard navigation.")
            .attr<float>("indent", 18.0f, "20", "Horizontal indentation per nesting level in pixels.")
            .create([](const Attrs &a)
                    { return TreeView::create(a.get<float>("indent")); });

        r.tag("TreeItem")
            .widget("ZenitUI::UI::TreeItem")
            .describe("Single hierarchical node inside a `TreeView` or another `TreeItem`.")
            .textContent("item label (used when `label` is absent)")
            .attr<std::string>("label", "", "Assets", "Text label displayed on the row.")
            .attr<std::string>("value", "", "assets", "Optional identifier or data payload string.")
            .attr<bool>("expanded", false, "true", "Initial expanded state when the item has children.")
            .attr<bool>("selected", false, "false", "When `true`, selects this item initially inside the `TreeView`.")
            .attr<bool>("expandable", false, "false",
                        "Show expand arrow even when no child items are mounted yet (for lazy loading).")
            .create([](const Attrs &a)
                    {
                        const std::string lbl = a.has("label") ? a.get<std::string>("label") : a.text();
                        auto item = TreeItem::create(lbl, a.get<std::string>("value"), a.get<bool>("expanded"));
                        if (a.has("selected") && a.get<bool>("selected"))
                            item->requestInitialSelection(true);
                        if (a.has("expandable") && a.get<bool>("expandable"))
                            item->setForceExpandable(true);
                        return item; });

        r.tag("VirtualList")
            .widget("ZenitUI::UI::VirtualList")
            .describe("Virtualized list that recycles prefab instances.")
            .attr<std::string>("prefab", "", "LogRow", "Name of the prefab used for each row.")
            .attr<int>("items", 0, "50000", "Number of rows.")
            .attr<float>("row-height", 32.0f, "28", "Fixed row height in pixels.")
            .create([](const Attrs &a)
                    { return VirtualList::create(
                          a.get<std::string>("prefab"),
                          std::max(0, a.get<int>("items")),
                          a.get<float>("row-height")); });

        r.tag("Canvas")
            .widget("ZenitUI::UI::CanvasLayout")
            .describe("Container for custom rendering.")
            .create([](const Attrs &)
                    { return CanvasLayout::create(); });

        r.tag("Modal")
            .widget("ZenitUI::UI::Modal")
            .describe("Modal overlay.")
            .create([](const Attrs &)
                    { return Modal::create(); });

        r.tag("Popup")
            .widget("ZenitUI::UI::Popup")
            .describe("Anchored popup overlay.")
            .create([](const Attrs &)
                    { return Popup::create(); });

        r.tag("ImageContainer")
            .widget("ZenitUI::UI::ImageContainer")
            .describe("Single-texture or vector SVG image node (bind via `src`, `setTexture`, or `setSvg`).")
            .attr<std::string>("src", "", "logo",
                               "Logical asset name resolved from `UIContext` (SVG first, then 2D texture).")
            .attr<std::string>("fit", "fill", "contain",
                               "Fit mode: `fill`, `contain`, `cover`, `none`, or `scale-down`.")
            .create([](const Attrs &a)
                    {
                        auto img = ImageContainer::create(TextureHandle{});
                        if (a.has("src"))
                            img->setAsset(a.get<std::string>("src"));
                        if (a.has("fit"))
                        {
                            ObjectFit mode = ObjectFit::Fill;
                            if (ImageContainer::parseObjectFit(a.get<std::string>("fit"), mode))
                                img->setObjectFit(mode);
                        }
                        return img; });

        r.tag("Tooltip")
            .widget("ZenitUI::UI::Tooltip")
            .describe("Portal-based hover label.")
            .textContent("tooltip text")
            .attr<float>("delay", 0.4f, "0.3", "Hover delay in seconds before showing.")
            .create([](const Attrs &a)
                    {
                     auto tip = Tooltip::create(a.text());
                     if (a.has("delay"))
                         tip->setShowDelay(a.get<float>("delay"));
                     return tip; });

        r.tag("VirtualView")
            .widget("ZenitUI::UI::VirtualView")
            .describe("Virtualized scrolling list (bind item factory from C++ via `setItemFactory`).")
            .attr<int>("items", 0, "1000", "Initial number of items.")
            .attr<float>("uniform-height", 0.0f, "32", "Fixed item height in pixels (`0` measures each item).")
            .create([](const Attrs &a)
                    {
                     auto vv = VirtualView::create(
                         [](int) -> std::shared_ptr<Layout> { return Box(); },
                         std::max(0, a.get<int>("items")));
                     if (a.has("uniform-height") && a.get<float>("uniform-height") > 0.0f)
                         vv->setUniformHeight(a.get<float>("uniform-height"));
                     return vv; });

        r.tag("MenuBar")
            .widget("ZenitUI::UI::MenuBar")
            .describe("Horizontal application menu bar hosting top-level `Menu` dropdowns.")
            .create([](const Attrs &)
                    { return MenuBar::create(); });

        r.tag("Menu")
            .widget("ZenitUI::UI::Menu")
            .describe("Structured dropdown or context menu supporting shortcuts, checkable items, separators, and submenus.")
            .attr<std::string>("title", "", "File", "Top-level label shown when placed inside a `MenuBar`.")
            .create([](const Attrs &a)
                    { return Menu::create(a.get<std::string>("title")); });

        r.tag("MenuItem")
            .widget("ZenitUI::UI::MenuItem")
            .describe("Action, checkable item, or nested submenu entry inside a `Menu`.")
            .textContent("item label (used when `label` is absent)")
            .attr<std::string>("label", "", "Save", "Text label displayed on the menu row.")
            .attr<std::string>("shortcut", "", "Ctrl+S", "Optional right-aligned shortcut hint.")
            .attr<std::string>("value", "", "file.save", "Optional command identifier string.")
            .attr<bool>("checkable", false, "true", "When `true`, triggering toggles the checked state.")
            .attr<bool>("checked", false, "false", "Initial checked state (enables checkable mode when `true`).")
            .attr<bool>("disabled", false, "false", "When `true`, the item cannot be triggered.")
            .create([](const Attrs &a)
                    {
                     const std::string lbl = a.has("label") ? a.get<std::string>("label") : a.text();
                     auto item = MenuItem::create(lbl, a.get<std::string>("shortcut"), a.get<std::string>("value"));
                     if (a.has("checkable") && a.get<bool>("checkable"))
                         item->setCheckable(true);
                     if (a.has("checked") && a.get<bool>("checked"))
                         item->setItemChecked(true, false);
                     if (a.has("disabled") && a.get<bool>("disabled"))
                         item->setEnabled(false);
                     return item; });

        r.tag("MenuSeparator")
            .widget("ZenitUI::UI::MenuSeparator")
            .describe("Horizontal divider line between entries inside a `Menu`.")
            .create([](const Attrs &)
                    { return MenuSeparator::create(); });

        r.tag("Table")
            .widget("ZenitUI::UI::Table")
            .describe("Virtualized data table with sticky header, resizable columns, sorting, and row selection.")
            .attr<float>("row-height", 32.0f, "32", "Uniform height of each virtualized body row in pixels.")
            .attr<float>("header-height", 34.0f, "34", "Height of the sticky header bar in pixels.")
            .create([](const Attrs &a)
                    { return Table::create(a.get<float>("row-height"), a.get<float>("header-height")); });

        r.tag("TableColumn")
            .widget("ZenitUI::UI::TableColumn")
            .describe("Column descriptor placed inside a `Table` container.")
            .textContent("column title (used when `title` is absent)")
            .attr<std::string>("title", "", "Name", "Column header label.")
            .attr<std::string>("id", "", "name", "Optional column identifier string.")
            .attr<float>("width", 140.0f, "200", "Initial column width in pixels.")
            .attr<float>("min-width", 48.0f, "64", "Minimum column width allowed during drag resize.")
            .attr<std::string>("align", "start", "end", "Horizontal cell alignment: `start`, `center`, or `end`.")
            .attr<bool>("sortable", false, "true", "When `true`, clicking the header cycles sort order.")
            .attr<bool>("resizable", true, "true", "When `true`, adds a draggable resize handle to the column header.")
            .create([](const Attrs &a)
                    {
                     TableColumnSpec spec;
                     spec.title = a.has("title") ? a.get<std::string>("title") : a.text();
                     spec.id = a.get<std::string>("id");
                     spec.width = a.get<float>("width");
                     spec.minWidth = a.get<float>("min-width");
                     if (a.has("align"))
                         Table::parseAlign(a.get<std::string>("align"), spec.align);
                     spec.sortable = a.get<bool>("sortable");
                     spec.resizable = a.get<bool>("resizable");
                     return TableColumn::create(std::move(spec)); });
    }

    Registry &getGlobalRegistry()
    {
        static Registry registry;
        static bool initialized = false;
        if (!initialized)
        {
            registerBuiltins(registry);
            initialized = true;
        }
        return registry;
    }

    // ---- UINode ----

    WeakUINode UINode::weak() const
    {
        attachToRoot_();
        return WeakUINode(root_, ctx_);
    }

    std::shared_ptr<Layout> UINode::find(const std::string &id) const
    {
        auto it = ctx_->byId.find(id);
        if (it == ctx_->byId.end())
        {
            warnOnce("find:" + id,
                     "UINode::find('" + id + "'): no node with this id");
            return nullptr;
        }
        return it->second.lock();
    }

    UINode &UINode::onClick(const std::string &id, std::function<void()> cb)
    {
        if (auto n = find(id))
            n->onClick = std::move(cb);
        return *this;
    }

    UINode &UINode::onPress(const std::string &id, std::function<void()> cb)
    {
        if (auto n = find(id))
            n->onPress = std::move(cb);
        return *this;
    }

    UINode &UINode::onRelease(const std::string &id, std::function<void()> cb)
    {
        if (auto n = find(id))
            n->onRelease = std::move(cb);
        return *this;
    }

    UINode &UINode::onHoverEnter(const std::string &id, std::function<void()> cb)
    {
        if (auto n = find(id))
            n->onHoverEnter = std::move(cb);
        return *this;
    }

    UINode &UINode::onHoverExit(const std::string &id, std::function<void()> cb)
    {
        if (auto n = find(id))
            n->onHoverExit = std::move(cb);
        return *this;
    }

    UINode &UINode::onValueChanged(const std::string &id, std::function<void(float)> cb)
    {
        if (auto s = std::dynamic_pointer_cast<UI::Slider>(find(id)))
            s->onValueChanged = std::move(cb);
        return *this;
    }

    UINode &UINode::onToggle(const std::string &id, std::function<void(bool)> cb)
    {
        auto n = find(id);
        if (!n)
            return *this;
        if (auto t = std::dynamic_pointer_cast<UI::Toggle>(n))
            t->onToggle = std::move(cb);
        else if (auto c = std::dynamic_pointer_cast<UI::Checkbox>(n))
            c->onToggle = std::move(cb);
        return *this;
    }

    UINode &UINode::setTextRef(const std::string &refName, const std::string &text)
    {
        auto n = ref<Layout>(refName);
        if (!n)
            return *this;
        if (auto t = std::dynamic_pointer_cast<UI::Text>(n))
            t->setText(text);
        else if (auto b = std::dynamic_pointer_cast<UI::Button>(n))
            b->setText(text);
        else if (auto ti = std::dynamic_pointer_cast<UI::TextInput>(n))
            ti->setText(text);
        else if (auto ta = std::dynamic_pointer_cast<UI::TextArea>(n))
            ta->setText(text);
        else
            warnOnce("setTextRef-type:" + refName,
                     "UINode::setTextRef('" + refName + "'): node does not support setText");
        return *this;
    }

    UINode &UINode::setButtonTextRef(const std::string &refName, const std::string &text)
    {
        auto n = ref<Layout>(refName);
        if (!n)
            return *this;
        if (auto b = std::dynamic_pointer_cast<UI::Button>(n))
            b->setText(text);
        else
            warnOnce("setButtonTextRef-type:" + refName,
                     "UINode::setButtonTextRef('" + refName + "'): node is not a Button");
        return *this;
    }

    UINode &UINode::addClassRef(const std::string &refName, const std::string &cls)
    {
        if (auto n = ref<Layout>(refName))
            n->addClass(cls);
        return *this;
    }

    UINode &UINode::removeClassRef(const std::string &refName, const std::string &cls)
    {
        if (auto n = ref<Layout>(refName))
            n->removeClass(cls);
        return *this;
    }

    UINode &UINode::toggleClassRef(const std::string &refName, const std::string &cls, bool active)
    {
        if (auto n = ref<Layout>(refName))
        {
            if (active)
                n->addClass(cls);
            else
                n->removeClass(cls);
        }
        return *this;
    }

    UINode &UINode::setEnabledRef(const std::string &refName, bool enabled)
    {
        if (auto n = ref<Layout>(refName))
            n->setEnabled(enabled);
        return *this;
    }

    UINode &UINode::setInteractiveRef(const std::string &refName, bool interactive)
    {
        if (auto n = ref<Layout>(refName))
            n->setInteractive(interactive);
        return *this;
    }

    UINode &UINode::setVisibleRef(const std::string &refName, bool visible)
    {
        if (auto n = ref<Layout>(refName))
            n->setVisible(visible);
        return *this;
    }

    UINode &UINode::onClickRef(const std::string &refName, std::function<void()> cb)
    {
        if (auto n = ref<Layout>(refName))
            n->onClick = std::move(cb);
        return *this;
    }

    UINode &UINode::onPressRef(const std::string &refName, std::function<void()> cb)
    {
        if (auto n = ref<Layout>(refName))
            n->onPress = std::move(cb);
        return *this;
    }

    UINode &UINode::onReleaseRef(const std::string &refName, std::function<void()> cb)
    {
        if (auto n = ref<Layout>(refName))
            n->onRelease = std::move(cb);
        return *this;
    }

    UINode &UINode::onHoverEnterRef(const std::string &refName, std::function<void()> cb)
    {
        if (auto n = ref<Layout>(refName))
            n->onHoverEnter = std::move(cb);
        return *this;
    }

    UINode &UINode::onHoverExitRef(const std::string &refName, std::function<void()> cb)
    {
        if (auto n = ref<Layout>(refName))
            n->onHoverExit = std::move(cb);
        return *this;
    }

    UINode &UINode::onTextChangedRef(const std::string &refName,
                                     std::function<void(const std::string &)> cb)
    {
        auto n = ref<Layout>(refName);
        if (!n)
            return *this;
        if (auto ti = std::dynamic_pointer_cast<UI::TextInput>(n))
            ti->onTextChanged = std::move(cb);
        else if (auto ta = std::dynamic_pointer_cast<UI::TextArea>(n))
            ta->onTextChanged = std::move(cb);
        else
            warnOnce("onTextChangedRef-type:" + refName,
                     "UINode::onTextChangedRef('" + refName + "'): node is not a TextInput or TextArea");
        return *this;
    }

    UINode &UINode::onValueChangedRef(const std::string &refName, std::function<void(float)> cb)
    {
        auto n = ref<Layout>(refName);
        if (!n)
            return *this;
        if (auto s = std::dynamic_pointer_cast<UI::Slider>(n))
            s->onValueChanged = std::move(cb);
        else
            warnOnce("onValueChangedRef-type:" + refName,
                     "UINode::onValueChangedRef('" + refName + "'): node is not a Slider");
        return *this;
    }

    UINode &UINode::onToggleRef(const std::string &refName, std::function<void(bool)> cb)
    {
        auto n = ref<Layout>(refName);
        if (!n)
            return *this;
        if (auto t = std::dynamic_pointer_cast<UI::Toggle>(n))
            t->onToggle = std::move(cb);
        else if (auto c = std::dynamic_pointer_cast<UI::Checkbox>(n))
            c->onToggle = std::move(cb);
        else
            warnOnce("onToggleRef-type:" + refName,
                     "UINode::onToggleRef('" + refName + "'): node is not a Toggle or Checkbox");
        return *this;
    }

    UINode &UINode::setCondition(const std::string &condRef, bool value)
    {
        auto it = ctx_->conditions.find(condRef);
        if (it == ctx_->conditions.end())
        {
            warnOnce("cond:" + condRef,
                     "UINode::setCondition('" + condRef + "'): no If with this ref");
            return *this;
        }
        it->second.ownState = value;
        bool parentEff = ctx_->isConditionVisible(it->second.parentCondition);
        propagateCondition_(*ctx_, condRef, parentEff);
        return *this;
    }

    UINode &UINode::bindCondition(const std::string &condRef,
                                  Bindable<bool> &source,
                                  bool fireImmediately)
    {
        if (ctx_->conditions.find(condRef) == ctx_->conditions.end())
        {
            warnOnce("cond:" + condRef,
                     "UINode::bindCondition('" + condRef + "'): no If with this ref");
            return *this;
        }

        attachToRoot_();

        std::weak_ptr<Layout> weakRoot = root_;
        std::weak_ptr<BuildContext> weakCtx = ctx_;
        auto sub = source.onChanged(
            [weakRoot, weakCtx, condRef](const bool &v)
            {
                auto r = weakRoot.lock();
                auto c = weakCtx.lock();
                if (!r || !c)
                    return;
                UINode ui(std::move(r), std::move(c));
                ui.setCondition(condRef, v);
            },
            fireImmediately);

        ctx_->conditionSubs[condRef] =
            std::make_shared<typename Bindable<bool>::Subscription>(std::move(sub));
        return *this;
    }

    void UINode::attachToRoot_() const
    {
        if (root_ && ctx_ && !ctx_->attachedToRoot)
        {
            ctx_->attachedToRoot = true;
            root_->retainObject(ctx_);
        }
    }

    void UINode::warnOnce(const std::string &key, const std::string &msg) const
    {
        if (warnedKeys_.insert(key).second)
            logWarn("ZMarkup", "", 0, 0, msg);
    }

    void UINode::propagateCondition_(BuildContext &ctx, const std::string &condName, bool parentEffective)
    {
        auto it = ctx.conditions.find(condName);
        if (it == ctx.conditions.end())
            return;
        auto &b = it->second;
        const bool eff = b.ownState && parentEffective;
        b.effectiveVisible = eff;

        for (auto &wp : b.directNodes)
        {
            if (auto n = wp.lock())
                n->setVisible(eff);
        }
        for (const auto &eachName : b.childEaches)
        {
            auto eit = ctx.eaches.find(eachName);
            if (eit == ctx.eaches.end())
                continue;
            for (auto &wp : eit->second.spawnedNodes)
            {
                if (auto n = wp.lock())
                    n->setVisible(eff);
            }
        }
        for (const auto &childCond : b.childConditions)
        {
            propagateCondition_(ctx, childCond, eff);
        }
    }

    void UINode::clearEachNodes_(EachBinding &binding, Layout &parent)
    {
        for (auto &wp : binding.spawnedNodes)
        {
            if (auto n = wp.lock())
                parent.removeChild(n.get());
        }
        binding.spawnedNodes.clear();
        binding.showingFallback = false;
    }

    void UINode::mountEachFallback_(const Registry &reg, EachBinding &binding, Layout &parent, const Layout *anchor, bool effVis)
    {
        if (binding.fallbackAst.empty())
            return;
        auto fbCtx = std::make_shared<BuildContext>();
        binding.showingFallback = true;
        for (const auto &fbEl : binding.fallbackAst)
        {
            auto fbNodes = reg.create_impl(fbEl, *fbCtx);
            for (auto &n : fbNodes)
            {
                if (!n)
                    continue;
                n->setVisible(effVis);
                parent.insertChildBefore(anchor, n);
                binding.spawnedNodes.push_back(n);
            }
        }
    }

    // ---- WeakUINode ----

    std::optional<UINode> WeakUINode::lock() const
    {
        auto r = root_.lock();
        auto c = ctx_.lock();
        if (!r || !c)
            return std::nullopt;
        return UINode(std::move(r), std::move(c));
    }

    bool WeakUINode::expired() const
    {
        return root_.expired() || ctx_.expired();
    }

    // ---- Free functions ----

    void registerPrefab(const std::string &tagName, const std::string &markupSource)
    {
        getGlobalRegistry().registerPrefab(tagName, markupSource);
    }

    bool registerPrefabFile(const std::string &tagName, const std::filesystem::path &path)
    {
        return getGlobalRegistry().registerPrefabFile(tagName, path);
    }

    bool hasPrefab(const std::string &tagName)
    {
        return getGlobalRegistry().hasPrefab(tagName);
    }

    UINode build(std::string_view source, DiagnosticSink *sink)
    {
        return getGlobalRegistry().build(source, sink);
    }

    UINode loadMarkupFile(const std::filesystem::path &path, DiagnosticSink *sink)
    {
        return getGlobalRegistry().loadMarkupFile(path, sink);
    }

    UINode instantiate(
        const std::string &tagName,
        const std::vector<std::string> &extraClasses,
        const std::string &id,
        const std::string &ref)
    {
        return getGlobalRegistry().instantiate(tagName, extraClasses, id, ref);
    }

    void registerPrefab(UIContext &ctx, const std::string &tagName, const std::string &markupSource)
    {
        ctx.markupRegistry().registerPrefab(tagName, markupSource);
    }

    bool registerPrefabFile(UIContext &ctx, const std::string &tagName, const std::filesystem::path &path)
    {
        return ctx.markupRegistry().registerPrefabFile(tagName, path);
    }

    bool hasPrefab(const UIContext &ctx, const std::string &tagName)
    {
        const auto *reg = ctx.markupRegistryPtr();
        return reg && reg->hasPrefab(tagName);
    }

    UINode build(std::string_view source, const Registry &registry, DiagnosticSink *sink)
    {
        return registry.build(source, sink);
    }

    UINode build(std::string_view source, UIContext &ctx, DiagnosticSink *sink)
    {
        return ctx.markupRegistry().build(source, sink);
    }

    UINode loadMarkupFile(const std::filesystem::path &path, const Registry &registry, DiagnosticSink *sink)
    {
        return registry.loadMarkupFile(path, sink);
    }

    UINode loadMarkupFile(const std::filesystem::path &path, UIContext &ctx, DiagnosticSink *sink)
    {
        return ctx.markupRegistry().loadMarkupFile(path, sink);
    }

    UINode instantiate(
        const Registry &registry,
        const std::string &tagName,
        const std::vector<std::string> &extraClasses,
        const std::string &id,
        const std::string &ref)
    {
        return registry.instantiate(tagName, extraClasses, id, ref);
    }

    UINode instantiate(
        UIContext &ctx,
        const std::string &tagName,
        const std::vector<std::string> &extraClasses,
        const std::string &id,
        const std::string &ref)
    {
        return ctx.markupRegistry().instantiate(tagName, extraClasses, id, ref);
    }

} // namespace ZenitUI::ZMarkup

namespace ZenitUI
{
    ZMarkup::Registry &UIContext::markupRegistry()
    {
        if (!markupRegistry_)
        {
            markupRegistry_ = std::make_shared<ZMarkup::Registry>();
            ZMarkup::registerBuiltins(*markupRegistry_);
        }
        return *markupRegistry_;
    }
} // namespace ZenitUI