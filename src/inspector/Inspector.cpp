#include "Inspector.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <iomanip>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace ZenitUI
{
    namespace
    {
        struct FrameSnapshot
        {
            Vec2 viewport{1280.0f, 720.0f};
            EdgeInsets safeArea{};
            PointerState pointer{};
            ModifierState modifiers{};
            InputEvents inputEvents{};
            double time{0.0};
            float dpiScale{1.0f};
        };

        class SnapshotPlatformProxy final : public IPlatform
        {
        public:
            void bind(IPlatform *real, const FrameSnapshot *snap) noexcept
            {
                real_ = real;
                snap_ = snap;
            }

            void setMasks(bool maskPointer, bool maskKeyboard, bool allowCursor, bool allowIme) noexcept
            {
                maskPointer_ = maskPointer;
                maskKeyboard_ = maskKeyboard;
                allowCursor_ = allowCursor;
                allowIme_ = allowIme;
            }

            Vec2 viewportSize() override
            {
                return snap_ ? snap_->viewport : Vec2{1280.0f, 720.0f};
            }

            PointerState pointer() override
            {
                if (!snap_)
                    return {};
                if (!maskPointer_)
                    return snap_->pointer;
                PointerState masked{};
                masked.pos = {-1e6f, -1e6f};
                masked.wheelY = 0.0f;
                return masked;
            }

            double time() override
            {
                return snap_ ? snap_->time : 0.0;
            }

            ModifierState modifiers() override
            {
                if (!snap_ || maskKeyboard_)
                    return {};
                return snap_->modifiers;
            }

            InputEvents pollInputEvents() override
            {
                if (!snap_ || maskKeyboard_)
                    return {};
                return snap_->inputEvents;
            }

            float dpiScale() override
            {
                return snap_ ? snap_->dpiScale : 1.0f;
            }

            EdgeInsets safeArea() override
            {
                return snap_ ? snap_->safeArea : EdgeInsets{};
            }

            void setClipboardText(const std::string &text) override
            {
                if (real_)
                    real_->setClipboardText(text);
            }

            std::string getClipboardText() override
            {
                return real_ ? real_->getClipboardText() : std::string{};
            }

            void setCursor(CursorShape cursor) override
            {
                if (allowCursor_ && real_)
                    real_->setCursor(cursor);
            }

            void setTextInputRect(Rect inputRect, float cursorXOffset) override
            {
                if (allowIme_ && real_)
                    real_->setTextInputRect(inputRect, cursorXOffset);
            }

        private:
            IPlatform *real_{nullptr};
            const FrameSnapshot *snap_{nullptr};
            bool maskPointer_{false};
            bool maskKeyboard_{false};
            bool allowCursor_{true};
            bool allowIme_{true};
        };

        // ---- Standalone formatting & hashing helpers (independent of ZENITUI_DEBUG) ----

        constexpr uint64_t kFnvOffset = 14695981039346656037ULL;
        constexpr uint64_t kFnvPrime = 1099511628211ULL;

        inline void mixU64(uint64_t &h, uint64_t v) noexcept
        {
            h ^= v;
            h *= kFnvPrime;
        }

        inline void mixStr(uint64_t &h, std::string_view s) noexcept
        {
            mixU64(h, s.size());
            for (unsigned char c : s)
            {
                h ^= c;
                h *= kFnvPrime;
            }
        }

        std::string_view trimView(std::string_view s)
        {
            while (!s.empty() && std::isspace(static_cast<unsigned char>(s.front())))
                s.remove_prefix(1);
            while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back())))
                s.remove_suffix(1);
            return s;
        }

        std::string toLowerAscii(std::string_view s)
        {
            std::string out;
            out.reserve(s.size());
            for (unsigned char c : s)
                out.push_back(static_cast<char>(std::tolower(c)));
            return out;
        }

        std::string formatFloat(float v)
        {
            if (std::fabs(v - std::round(v)) < 0.05f)
                return std::to_string(static_cast<int>(std::lround(v)));
            std::ostringstream os;
            os << std::fixed << std::setprecision(2) << v;
            std::string s = os.str();
            while (s.size() > 1 && s.back() == '0')
                s.pop_back();
            if (!s.empty() && s.back() == '.')
                s.pop_back();
            return s;
        }

        std::string formatColorHex(Color c)
        {
            char buf[16];
            std::snprintf(buf, sizeof(buf), "#%02X%02X%02X%02X",
                          (unsigned)c.r, (unsigned)c.g, (unsigned)c.b, (unsigned)c.a);
            return std::string(buf);
        }

        const char *unitSuffix(Unit u)
        {
            switch (u)
            {
            case Unit::Auto:    return "auto";
            case Unit::Number:  return "";
            case Unit::Pixel:   return "px";
            case Unit::Percent: return "%";
            case Unit::VW:      return "vw";
            case Unit::VH:      return "vh";
            case Unit::PW:      return "pw";
            case Unit::PH:      return "ph";
            }
            return "";
        }

        std::string formatValue(const Value &v)
        {
            if (v.isAuto())
                return "auto";
            if (v.getOp() != ValueOp::None)
            {
                auto opName = [](ValueOp op) -> const char *
                {
                    switch (op)
                    {
                    case ValueOp::Add:   return "add";
                    case ValueOp::Sub:   return "sub";
                    case ValueOp::Mul:   return "mul";
                    case ValueOp::Div:   return "div";
                    case ValueOp::Min:   return "min";
                    case ValueOp::Max:   return "max";
                    case ValueOp::Clamp: return "clamp";
                    case ValueOp::Round: return "round";
                    case ValueOp::Floor: return "floor";
                    case ValueOp::Ceil:  return "ceil";
                    case ValueOp::Mod:   return "mod";
                    default:             return "calc";
                    }
                };
                std::string out = std::string(opName(v.getOp())) + "(";
                if (const auto *args = v.astArgs())
                {
                    for (size_t i = 0; i < args->size(); ++i)
                    {
                        if (i > 0)
                            out += ", ";
                        out += formatValue((*args)[i]);
                    }
                }
                out += ")";
                return out;
            }
            std::string out;
            const size_t n = v.termCount();
            for (size_t i = 0; i < n; ++i)
            {
                const auto t = v.termAt(i);
                if (i == 0)
                {
                    if (t.coeff < 0.0f)
                        out += "-";
                    out += formatFloat(std::fabs(t.coeff)) + unitSuffix(t.unit);
                }
                else
                {
                    out += (t.coeff < 0.0f ? " - " : " + ");
                    out += formatFloat(std::fabs(t.coeff)) + unitSuffix(t.unit);
                }
            }
            return out.empty() ? "0px" : out;
        }

        std::string formatSpacing(const Spacing &s)
        {
            if (s.top == s.right && s.right == s.bottom && s.bottom == s.left)
                return formatValue(s.top);
            if (s.top == s.bottom && s.left == s.right)
                return formatValue(s.top) + " " + formatValue(s.right);
            return formatValue(s.top) + " " + formatValue(s.right) + " " +
                   formatValue(s.bottom) + " " + formatValue(s.left);
        }

        std::string formatStyleField(bool v) { return v ? "true" : "false"; }
        std::string formatStyleField(float v) { return formatFloat(v); }
        std::string formatStyleField(const Value &v) { return formatValue(v); }
        std::string formatStyleField(const Color &c) { return formatColorHex(c); }
        std::string formatStyleField(const Spacing &s) { return formatSpacing(s); }
        std::string formatStyleField(const std::string &s) { return s.empty() ? "none" : s; }
        std::string formatStyleField(const ZIndex &z) { return z.isAuto ? "auto" : std::to_string(z.value); }

        std::string formatStyleField(const FontStack &fs)
        {
            if (fs.empty())
                return "default";
            std::string out;
            for (size_t i = 0; i < fs.size(); ++i)
            {
                if (i > 0)
                    out += ", ";
                out += fs[i];
            }
            return out;
        }

        std::string formatStyleField(const TextureRef &t)
        {
            if (t.name.empty())
                return "none";
            if (!t.isNineSlice())
                return t.name;
            return t.name + " [" + std::to_string(t.left) + " " + std::to_string(t.top) +
                   " " + std::to_string(t.right) + " " + std::to_string(t.bottom) + "]";
        }

        std::string formatStyleField(const SharedVector<FilterRef> &fs)
        {
            if (fs.empty())
                return "none";
            std::string out;
            for (size_t i = 0; i < fs.size(); ++i)
            {
                if (i > 0)
                    out += ", ";
                out += fs[i].name;
                if (!fs[i].args.empty())
                {
                    out += "(";
                    for (size_t j = 0; j < fs[i].args.size(); ++j)
                    {
                        if (j > 0)
                            out += ", ";
                        out += fs[i].args[j];
                    }
                    out += ")";
                }
            }
            return out;
        }

        std::string formatStyleField(const BoxShadow &b)
        {
            if (!b.enabled)
                return "none";
            return formatValue(b.x) + " " + formatValue(b.y) + " " +
                   formatValue(b.blur) + " " + formatColorHex(b.color);
        }

        std::string formatStyleField(const SharedVector<GridTrack> &ts)
        {
            if (ts.empty())
                return "none";
            std::string out;
            for (size_t i = 0; i < ts.size(); ++i)
            {
                if (i > 0)
                    out += " ";
                const auto &t = ts[i];
                switch (t.kind)
                {
                case GridTrack::Kind::Auto:  out += "auto"; break;
                case GridTrack::Kind::Fixed: out += formatValue(t.size); break;
                case GridTrack::Kind::Flex:  out += formatFloat(t.fr) + "fr"; break;
                }
            }
            return out;
        }

        std::string formatStyleField(const GridPlacement &p)
        {
            if (p.isAuto())
                return (p.span <= 1) ? "auto" : ("span " + std::to_string(p.span));
            if (p.span <= 1)
                return std::to_string(p.start);
            return std::to_string(p.start) + " / span " + std::to_string(p.span);
        }

        std::string formatStyleField(Align a)
        {
            switch (a)
            {
            case Align::Auto:    return "auto";
            case Align::Start:   return "start";
            case Align::Center:  return "center";
            case Align::End:     return "end";
            case Align::Stretch: return "stretch";
            }
            return "auto";
        }

        std::string formatStyleField(Justify j)
        {
            switch (j)
            {
            case Justify::Start:        return "start";
            case Justify::Center:       return "center";
            case Justify::End:          return "end";
            case Justify::SpaceBetween: return "space-between";
            }
            return "start";
        }

        std::string formatStyleField(Position p)
        {
            switch (p)
            {
            case Position::Static:   return "static";
            case Position::Relative: return "relative";
            case Position::Absolute: return "absolute";
            }
            return "static";
        }

        std::string formatStyleField(Overflow o)
        {
            switch (o)
            {
            case Overflow::Visible: return "visible";
            case Overflow::Hidden:  return "hidden";
            case Overflow::Scroll:  return "scroll";
            case Overflow::Auto:    return "auto";
            }
            return "visible";
        }

        std::string formatStyleField(WhiteSpace w)
        {
            return (w == WhiteSpace::Nowrap) ? "nowrap" : "normal";
        }

        std::string formatStyleField(TextOverflow t)
        {
            return (t == TextOverflow::Ellipsis) ? "ellipsis" : "visible";
        }

        std::string formatStyleField(Direction d)
        {
            switch (d)
            {
            case Direction::Auto:   return "auto";
            case Direction::Row:    return "row";
            case Direction::Column: return "column";
            }
            return "auto";
        }

        std::string formatStyleField(TextDirection d)
        {
            switch (d)
            {
            case TextDirection::Auto: return "auto";
            case TextDirection::LTR:  return "ltr";
            case TextDirection::RTL:  return "rtl";
            }
            return "auto";
        }

        std::string formatStyleField(CursorShape c)
        {
            switch (c)
            {
            case CursorShape::Auto:       return "auto";
            case CursorShape::Default:    return "default";
            case CursorShape::Pointer:    return "pointer";
            case CursorShape::Text:       return "text";
            case CursorShape::Move:       return "move";
            case CursorShape::Grab:       return "grab";
            case CursorShape::Grabbing:   return "grabbing";
            case CursorShape::ResizeEW:   return "ew-resize";
            case CursorShape::ResizeNS:   return "ns-resize";
            case CursorShape::ResizeNESW: return "nesw-resize";
            case CursorShape::ResizeNWSE: return "nwse-resize";
            case CursorShape::NotAllowed: return "not-allowed";
            case CursorShape::Crosshair:  return "crosshair";
            case CursorShape::Wait:       return "wait";
            }
            return "auto";
        }

        std::string formatStyleField(TransitionFunction f)
        {
            switch (f)
            {
            case TransitionFunction::Linear:         return "linear";
            case TransitionFunction::EaseInQuad:     return "ease-in-quad";
            case TransitionFunction::EaseOutQuad:    return "ease-out-quad";
            case TransitionFunction::EaseInOutQuad:  return "ease-in-out-quad";
            case TransitionFunction::EaseInCubic:    return "ease-in-cubic";
            case TransitionFunction::EaseOutCubic:   return "ease-out-cubic";
            case TransitionFunction::EaseInOutCubic: return "ease-in-out-cubic";
            case TransitionFunction::EaseInBack:     return "ease-in-back";
            case TransitionFunction::EaseOutBack:    return "ease-out-back";
            case TransitionFunction::EaseOutElastic: return "ease-out-elastic";
            case TransitionFunction::EaseOutBounce:  return "ease-out-bounce";
            }
            return "linear";
        }

        std::string formatPropValue(const PropValue &pv)
        {
            return std::visit([](const auto &x) { return formatStyleField(x); }, pv);
        }

        std::string formatSelectorComponent(SimpleSelector::Kind kind, const std::string &name)
        {
            switch (kind)
            {
            case SimpleSelector::Kind::Class: return "." + name;
            case SimpleSelector::Kind::Id:    return "#" + name;
            case SimpleSelector::Kind::Any:   return "*";
            case SimpleSelector::Kind::Tag:   return name;
            }
            return name;
        }

        std::string formatSelector(const ThemeRule &r)
        {
            std::string out;
            for (size_t i = 0; i < r.chain.size(); ++i)
            {
                const auto &ss = r.chain[i];
                if (i > 0)
                {
                    switch (ss.combinator)
                    {
                    case SelectorCombinator::Descendant:      out += " "; break;
                    case SelectorCombinator::Child:           out += " > "; break;
                    case SelectorCombinator::AdjacentSibling: out += " + "; break;
                    case SelectorCombinator::GeneralSibling:  out += " ~ "; break;
                    }
                }
                const bool implicitAny =
                    ss.kind == SimpleSelector::Kind::Any &&
                    (!ss.extras.empty() || !ss.negations.empty() ||
                     ss.requireHover || ss.requirePressed || ss.requireFocus ||
                     ss.requireDisabled || ss.requireChecked);
                if (!implicitAny)
                    out += formatSelectorComponent(ss.kind, ss.name);
                for (const auto &[kind, name] : ss.extras)
                    out += formatSelectorComponent(kind, name);

                if (ss.requireHover)    out += ":hover";
                if (ss.requirePressed)  out += ":pressed";
                if (ss.requireFocus)    out += ":focus";
                if (ss.requireDisabled) out += ":disabled";
                if (ss.requireChecked)  out += ":checked";

                for (const auto &neg : ss.negations)
                {
                    out += ":not(";
                    for (size_t j = 0; j < neg.items.size(); ++j)
                    {
                        if (j > 0)
                            out += ", ";
                        const auto &it = neg.items[j];
                        const bool imp =
                            it.kind == SimpleSelector::Kind::Any &&
                            (!it.extras.empty() || it.requireHover || it.requirePressed ||
                             it.requireFocus || it.requireDisabled || it.requireChecked);
                        if (!imp)
                            out += formatSelectorComponent(it.kind, it.name);
                        for (const auto &[k, n] : it.extras)
                            out += formatSelectorComponent(k, n);
                        if (it.requireHover)    out += ":hover";
                        if (it.requirePressed)  out += ":pressed";
                        if (it.requireFocus)    out += ":focus";
                        if (it.requireDisabled) out += ":disabled";
                        if (it.requireChecked)  out += ":checked";
                    }
                    out += ")";
                }
            }
            if (!r.part.empty())
                out += "::" + r.part;
            return out;
        }

        std::string formatSparseStyle(const Style &s)
        {
            std::string out;
            auto append = [&](std::string_view prop, const std::string &val)
            {
                if (!out.empty())
                    out += "; ";
                out += std::string(prop) + ": " + val;
            };

#define X(T, name, def) \
    if (s.name.is_set)  \
        append(camelToKebab(#name), formatStyleField(s.name.value));
            BUBBLE_STYLE_PROPS(X)
#undef X

            if (s.transitions.is_set && !s.transitions.value.empty())
                append("transition", std::to_string(s.transitions.value.size()) + " spec(s)");
            if (s.animations.is_set && !s.animations.value.empty())
                append("animation", std::to_string(s.animations.value.size()) + " anim(s)");

            if (!s.customProps.empty())
            {
                std::vector<std::pair<std::string, std::string>> sorted(
                    s.customProps.begin(), s.customProps.end());
                std::sort(sorted.begin(), sorted.end(),
                          [](const auto &a, const auto &b) { return a.first < b.first; });
                for (const auto &[k, v] : sorted)
                    append(k, v);
            }
            if (!s.unresolvedProps.empty())
            {
                std::vector<std::pair<std::string, std::string>> sorted(
                    s.unresolvedProps.begin(), s.unresolvedProps.end());
                std::sort(sorted.begin(), sorted.end(),
                          [](const auto &a, const auto &b) { return a.first < b.first; });
                for (const auto &[k, v] : sorted)
                    append(k, v);
            }
            return out.empty() ? "(empty)" : out;
        }

        std::string formatNodeIdentity(const Layout &node)
        {
            std::string out = node.getStyleTag().empty() ? "Layout" : node.getStyleTag();
            if (!node.nodeId.empty())
                out += "#" + node.nodeId;
            for (const auto &cls : node.getStyleClasses())
                out += "." + cls;
            if (!node.ref.empty())
                out += " @" + node.ref;
            return out;
        }

        std::string formatCompactStateBadges(const Layout &node)
        {
            std::string s;
            if (node.isHoveredState())  s += "H";
            if (node.isPressedState())  s += "P";
            if (node.isFocusedState())  s += "F";
            if (node.isCheckedState())  s += "C";
            if (node.isDisabledState()) s += "D";
            if (node.isPortal())        s += (s.empty() ? "Ptl" : " Ptl");
            if (!node.isVisible())      s += (s.empty() ? "Hid" : " Hid");
            return s;
        }

        std::string formatStateFlags(const Layout &node)
        {
            std::string s = formatCompactStateBadges(node);
            return s.empty() ? "idle" : s;
        }

        const char *layoutTypeName(LayoutType t)
        {
            switch (t)
            {
            case LayoutType::Stack:      return "Stack";
            case LayoutType::Vertical:   return "Vertical";
            case LayoutType::Horizontal: return "Horizontal";
            case LayoutType::Grid:       return "Grid";
            }
            return "Layout";
        }

        Rect intersectRect(const Rect &a, const Rect &b)
        {
            const float x1 = std::max(a.x, b.x);
            const float y1 = std::max(a.y, b.y);
            const float x2 = std::min(a.x + a.width, b.x + b.width);
            const float y2 = std::min(a.y + a.height, b.y + b.height);
            return {x1, y1, std::max(0.0f, x2 - x1), std::max(0.0f, y2 - y1)};
        }

        Transform2D nodeTransform(const Layout &node, Vec2 vp)
        {
            const Rect r = node.getRect();
            const ComputedStyle &st = node.getStyle();
            Transform2D tr;
            tr.pivot = {r.x + r.width * 0.5f, r.y + r.height * 0.5f};
            tr.translate = {
                st.translateX.resolveSelfH(r.width, r.height, vp),
                st.translateY.resolveSelfV(r.width, r.height, vp)};
            tr.rotationDeg = st.rotation;
            tr.scale = st.scale;
            return tr;
        }

        std::shared_ptr<Layout> pickNodeRecursive(Layout &node,
                                                  Vec2 p,
                                                  Vec2 vp,
                                                  const Rect *clipLocal,
                                                  bool skipPortals)
        {
            if (!node.isVisible())
                return nullptr;
            if (skipPortals && node.isPortal())
                return nullptr;
            if (clipLocal && !clipLocal->contains(p))
                return nullptr;

            const Rect r = node.getRect();
            const ComputedStyle &st = node.getStyle();

            Vec2 pChildren = p;
            const Transform2D tr = nodeTransform(node, vp);
            if (std::fabs(tr.scale) > 1e-4f &&
                (tr.translate.x != 0.0f || tr.translate.y != 0.0f ||
                 tr.rotationDeg != 0.0f || tr.scale != 1.0f))
            {
                pChildren = applyInverseTransform(tr, p);
            }

            const bool needsClip =
                st.overflowX != Overflow::Visible ||
                st.overflowY != Overflow::Visible;
            Rect newClipStorage{};
            const Rect *newClip = clipLocal;
            if (needsClip)
            {
                newClipStorage = clipLocal ? intersectRect(*clipLocal, r) : r;
                newClip = &newClipStorage;
            }

            SmallVector<Layout *, 8> negZ, normalFlow, posZ;
            for (const auto &child : node.children)
            {
                if (!child || !child->isVisible())
                    continue;
                if (child->isStackingContext())
                {
                    if (child->getZIndex() < 0)
                        negZ.push_back(child.get());
                    else
                        posZ.push_back(child.get());
                }
                else
                {
                    normalFlow.push_back(child.get());
                }
            }
            auto sortByZ = [](Layout *a, Layout *b)
            { return a->getZIndex() < b->getZIndex(); };
            std::stable_sort(negZ.begin(), negZ.end(), sortByZ);
            std::stable_sort(posZ.begin(), posZ.end(), sortByZ);

            for (size_t i = posZ.size(); i-- > 0;)
                if (auto hit = pickNodeRecursive(*posZ[i], pChildren, vp, newClip, true))
                    return hit;
            for (size_t i = normalFlow.size(); i-- > 0;)
                if (auto hit = pickNodeRecursive(*normalFlow[i], pChildren, vp, newClip, true))
                    return hit;
            for (size_t i = negZ.size(); i-- > 0;)
                if (auto hit = pickNodeRecursive(*negZ[i], pChildren, vp, newClip, true))
                    return hit;

            if (r.width > 0.0f && r.height > 0.0f && r.contains(p))
            {
                if (auto self = node.weak_from_this().lock())
                    return self;
            }
            return nullptr;
        }

        std::shared_ptr<Layout> pickNodeAt(UIContext &appCtx, Layout &root, Vec2 p)
        {
            const Vec2 vp = appCtx.viewport;
            for (auto it = appCtx.activePortals.rbegin(); it != appCtx.activePortals.rend(); ++it)
            {
                if (auto portal = it->lock(); portal && portal->isVisible())
                {
                    if (auto hit = pickNodeRecursive(*portal, p, vp, nullptr, false))
                        return hit;
                }
            }
            return pickNodeRecursive(root, p, vp, nullptr, true);
        }

        struct BoxMetrics
        {
            Rect marginBox{};
            Rect borderBox{};
            Rect paddingBox{};
            Rect contentBox{};
            EdgeInsets margin{};
            EdgeInsets border{};
            EdgeInsets padding{};
        };

        BoxMetrics computeBoxMetrics(const Layout &node, Vec2 vp)
        {
            BoxMetrics m{};
            const Rect r = node.getRect();
            const ComputedStyle &st = node.getStyle();

            float parentW = vp.x;
            float parentH = vp.y;
            if (auto p = node.getParent())
            {
                const Rect pr = p->getRect();
                parentW = pr.width;
                parentH = pr.height;
            }

            m.margin.left   = st.margin.left.isAuto()   ? 0.0f : std::max(0.0f, st.margin.left.resolveH(parentW, parentH, vp));
            m.margin.right  = st.margin.right.isAuto()  ? 0.0f : std::max(0.0f, st.margin.right.resolveH(parentW, parentH, vp));
            m.margin.top    = st.margin.top.isAuto()    ? 0.0f : std::max(0.0f, st.margin.top.resolveV(parentW, parentH, vp));
            m.margin.bottom = st.margin.bottom.isAuto() ? 0.0f : std::max(0.0f, st.margin.bottom.resolveV(parentW, parentH, vp));

            m.border.left   = std::max(0.0f, st.borderWidth.left.resolveH(r.width, r.height, vp));
            m.border.right  = std::max(0.0f, st.borderWidth.right.resolveH(r.width, r.height, vp));
            m.border.top    = std::max(0.0f, st.borderWidth.top.resolveV(r.width, r.height, vp));
            m.border.bottom = std::max(0.0f, st.borderWidth.bottom.resolveV(r.width, r.height, vp));

            m.padding.left   = std::max(0.0f, st.padding.left.resolveH(r.width, r.height, vp));
            m.padding.right  = std::max(0.0f, st.padding.right.resolveH(r.width, r.height, vp));
            m.padding.top    = std::max(0.0f, st.padding.top.resolveV(r.width, r.height, vp));
            m.padding.bottom = std::max(0.0f, st.padding.bottom.resolveV(r.width, r.height, vp));

            m.borderBox = r;
            m.marginBox = {
                r.x - m.margin.left,
                r.y - m.margin.top,
                r.width + m.margin.left + m.margin.right,
                r.height + m.margin.top + m.margin.bottom};
            m.paddingBox = {
                r.x + m.border.left,
                r.y + m.border.top,
                std::max(0.0f, r.width - m.border.left - m.border.right),
                std::max(0.0f, r.height - m.border.top - m.border.bottom)};
            m.contentBox = {
                m.paddingBox.x + m.padding.left,
                m.paddingBox.y + m.padding.top,
                std::max(0.0f, m.paddingBox.width - m.padding.left - m.padding.right),
                std::max(0.0f, m.paddingBox.height - m.padding.top - m.padding.bottom)};
            return m;
        }

        void fingerprintAndCountTree(const Layout &node,
                                     bool showHidden,
                                     bool filtering,
                                     uint64_t &structFp,
                                     uint64_t &metaFp,
                                     size_t &total,
                                     size_t &visible)
        {
            ++total;
            const bool vis = node.isVisible();
            if (vis)
                ++visible;

            if (!vis && !showHidden)
                return;

            mixU64(structFp, reinterpret_cast<uintptr_t>(&node));
            mixU64(structFp, node.children.size());

            const uint64_t flags =
                (vis ? 1ULL : 0ULL) |
                (node.isPortal() ? 2ULL : 0ULL) |
                (node.isHoveredState() ? 4ULL : 0ULL) |
                (node.isPressedState() ? 8ULL : 0ULL) |
                (node.isFocusedState() ? 16ULL : 0ULL) |
                (node.isCheckedState() ? 32ULL : 0ULL) |
                (node.isDisabledState() ? 64ULL : 0ULL);
            mixU64(metaFp, flags);

            const Rect r = node.getRect();
            mixU64(metaFp, static_cast<uint64_t>(static_cast<int32_t>(std::lround(r.width))));
            mixU64(metaFp, static_cast<uint64_t>(static_cast<int32_t>(std::lround(r.height))));

            mixStr(metaFp, node.getStyleTag());
            mixStr(metaFp, node.nodeId);
            mixStr(metaFp, node.ref);
            const auto &classes = node.getStyleClasses();
            mixU64(metaFp, classes.size());
            for (const auto &c : classes)
                mixStr(metaFp, c);

            if (filtering)
            {
                mixStr(structFp, node.getStyleTag());
                mixStr(structFp, node.nodeId);
                mixStr(structFp, node.ref);
                mixU64(structFp, classes.size());
                for (const auto &c : classes)
                    mixStr(structFp, c);
            }

            for (const auto &c : node.children)
            {
                if (c)
                    fingerprintAndCountTree(*c, showHidden, filtering, structFp, metaFp, total, visible);
            }
        }

        struct TreeRowEntry
        {
            uintptr_t key{0};
            std::weak_ptr<Layout> node;
            int depth{0};
            bool hasChildren{false};
            bool expanded{false};
            bool visible{true};
            bool directMatch{false};
            std::string identity;
            std::string badges;
            std::string sizeLabel;
        };

        bool nodeMatchesQuery(const Layout &node, const std::string &lowerQuery)
        {
            if (lowerQuery.empty())
                return true;
            const std::string idLower = toLowerAscii(formatNodeIdentity(node));
            return idLower.find(lowerQuery) != std::string::npos;
        }

        bool hasDisplayableChildren(const Layout &node, bool showHidden)
        {
            for (const auto &c : node.children)
            {
                if (c && (showHidden || c->isVisible()))
                    return true;
            }
            return false;
        }

        bool collectTreeRows(Layout &node,
                             int depth,
                             bool showHidden,
                             const std::string &lowerQuery,
                             const std::unordered_set<uintptr_t> &expandedNodes,
                             std::unordered_set<uintptr_t> &liveKeys,
                             std::vector<TreeRowEntry> &out)
        {
            const bool vis = node.isVisible();
            if (!vis && !showHidden)
                return false;

            const uintptr_t key = reinterpret_cast<uintptr_t>(&node);
            liveKeys.insert(key);

            const bool filtering = !lowerQuery.empty();
            const bool directMatch = nodeMatchesQuery(node, lowerQuery);
            const bool hasKids = hasDisplayableChildren(node, showHidden);
            const bool isExpanded = filtering ? true : (expandedNodes.find(key) != expandedNodes.end());

            const size_t selfIndex = out.size();
            TreeRowEntry entry;
            entry.key = key;
            entry.node = node.weak_from_this();
            entry.depth = depth;
            entry.hasChildren = hasKids;
            entry.expanded = isExpanded;
            entry.visible = vis;
            entry.directMatch = filtering && directMatch;
            entry.identity = formatNodeIdentity(node);
            entry.badges = formatCompactStateBadges(node);
            const Rect r = node.getRect();
            entry.sizeLabel = formatFloat(r.width) + "x" + formatFloat(r.height);
            out.push_back(std::move(entry));

            bool anyChildMatched = false;
            if (hasKids && (isExpanded || filtering))
            {
                for (const auto &c : node.children)
                {
                    if (!c)
                        continue;
                    if (collectTreeRows(*c, depth + 1, showHidden, lowerQuery,
                                        expandedNodes, liveKeys, out))
                    {
                        anyChildMatched = true;
                    }
                }
            }

            if (filtering && !directMatch && !anyChildMatched)
            {
                out.resize(selfIndex);
                return false;
            }
            return true;
        }

        void collectAllExpandableKeys(const Layout &node,
                                      bool showHidden,
                                      std::unordered_set<uintptr_t> &expandedNodes)
        {
            if (!node.isVisible() && !showHidden)
                return;
            if (hasDisplayableChildren(node, showHidden))
                expandedNodes.insert(reinterpret_cast<uintptr_t>(&node));
            for (const auto &c : node.children)
                if (c)
                    collectAllExpandableKeys(*c, showHidden, expandedNodes);
        }

        static constexpr const char *kInspectorStyle = R"zs(
            :root {
                font: inspector, inter;
                font-size: 12px;
                letter-spacing: 0px;
                color: #E2E8F0;
            }

            .insp-root {
                width: 100%;
                height: 100%;
                background: transparent;
            }

            .insp-dock {
                position: absolute;
                background: #111520F2;
                border-color: #2A3348;
                box-shadow: 0px 0px 18px #00000099;
            }

            .insp-handle {
                background: #1B2233;
            }
            .insp-handle:hover {
                background: #38BDF8;
            }

            .insp-body {
                grow: 1;
                min-width: 0;
                min-height: 0;
                background: transparent;
            }

            .insp-toolbar {
                width: 100%;
                padding: 6px 8px;
                gap: 6px;
                align-items: center;
                background: #161B29;
                border-width: 0px 0px 1px 0px;
                border-color: #252E42;
            }

            .insp-title {
                font: inspector-bold, inspector, inter-semibold;
                font-size: 12px;
                color: #7DD3FC;
                grow: 1;
            }

            Button.insp-btn {
                padding: 4px 8px;
                radius: 4px;
                background: #1E2638;
                border-width: 1px;
                border-color: #303B54;
                color: #CBD5E1;
                font-size: 11px;
                cursor: pointer;
            }
            Button.insp-btn:hover {
                background: #28334C;
                border-color: #38BDF8;
                color: #FFFFFF;
            }
            Button.insp-btn:checked {
                background: #2563EB;
                border-color: #60A5FA;
                color: #FFFFFF;
            }

            Button.insp-mini {
                padding: 3px 6px;
                radius: 4px;
                background: #1B2233;
                border-width: 1px;
                border-color: #2C364F;
                color: #CBD5E1;
                font-size: 11px;
                cursor: pointer;
            }
            Button.insp-mini:hover {
                background: #253048;
                border-color: #38BDF8;
                color: #FFFFFF;
            }
            Button.insp-mini:checked {
                background: #1D4ED8;
                border-color: #60A5FA;
                color: #FFFFFF;
            }

            .insp-selection {
                width: 100%;
                padding: 7px 10px;
                gap: 2px;
                background: #141926;
                border-width: 0px 0px 1px 0px;
                border-color: #252E42;
            }

            .insp-sel-id {
                font: inspector-bold, inspector, inter-semibold;
                font-size: 12px;
                color: #F8FAFC;
            }

            .insp-muted {
                font-size: 11px;
                color: #94A3B8;
            }

            .insp-status-ok {
                font-size: 11px;
                color: #4ADE80;
            }

            .insp-status-err {
                font-size: 11px;
                color: #F87171;
            }

            TabView {
                width: 100%;
                grow: 1;
                min-height: 0;
                background: transparent;
            }

            TabBar {
                background: #151A27;
                border-width: 0px 0px 1px 0px;
                border-color: #252E42;
                padding: 4px 8px;
                gap: 4px;
            }

            TabBar .tab-button {
                padding: 4px 10px;
                radius: 4px;
                background: transparent;
                border-width: 0px;
                color: #94A3B8;
                font-size: 11px;
            }
            TabBar .tab-button:hover {
                background: #1F273B;
                color: #F1F5F9;
            }
            TabBar .tab-button:checked {
                background: #2563EB;
                color: #FFFFFF;
            }

            TabContent {
                padding: 8px;
                min-height: 0;
            }

            Tab {
                width: 100%;
                height: 100%;
                min-height: 0;
                gap: 6px;
            }

            .insp-tree-bar {
                width: 100%;
                gap: 4px;
                align-items: center;
            }

            TextInput.insp-search {
                grow: 1;
                min-width: 0;
                height: 26px;
                padding: 4px 8px;
                radius: 4px;
                background: #0D111B;
                border-width: 1px;
                border-color: #28324A;
                color: #F1F5F9;
                font-size: 11px;
            }
            TextInput.insp-search:focus {
                border-color: #38BDF8;
            }

            .insp-tree-host {
                width: 100%;
                grow: 1;
                min-height: 80px;
                background: #0C1018;
                border-width: 1px;
                border-color: #232C40;
                radius: 5px;
                padding: 3px;
            }

            .insp-tree-row {
                width: 100%;
                height: 100%;
                align-items: center;
                gap: 4px;
                radius: 3px;
                cursor: pointer;
            }
            .insp-tree-row:hover {
                background: #1B2336;
            }
            .insp-tree-row:checked {
                background: #1D4ED8;
                color: #FFFFFF;
            }
            .insp-tree-row.hidden-node {
                opacity: 0.55;
            }
            .insp-tree-row.search-match {
                border-width: 0px 0px 0px 2px;
                border-color: #38BDF8;
            }

            Button.insp-tree-toggle {
                width: 16px;
                height: 16px;
                padding: 0px;
                background: transparent;
                border-width: 0px;
                color: #94A3B8;
                font-size: 10px;
            }
            Button.insp-tree-toggle:hover {
                color: #FFFFFF;
            }

            .insp-tree-label {
                grow: 1;
                min-width: 0;
                font-size: 11px;
                color: #E2E8F0;
                white-space: nowrap;
                text-overflow: ellipsis;
                overflow: hidden;
            }

            .insp-tree-badge {
                padding: 1px 4px;
                radius: 3px;
                background: #1E293B;
                color: #FBBF24;
                font-size: 10px;
            }

            .insp-tree-size {
                font-size: 10px;
                color: #64748B;
            }

            .insp-card {
                width: 100%;
                padding: 7px 9px;
                radius: 6px;
                background: #161C2B;
                border-width: 1px;
                border-color: #252E42;
                gap: 4px;
            }

            .insp-card-title {
                font: inspector-bold, inspector, inter-semibold;
                font-size: 11px;
                color: #7DD3FC;
            }

            .insp-mono {
                font-size: 11px;
                color: #E2E8F0;
            }

            /* ---- T1C Style Inspector rows & rule cards ---- */
            .insp-prop-row {
                width: 100%;
                height: 100%;
                padding: 2px 6px;
                gap: 6px;
                align-items: center;
                border-width: 0px 0px 1px 0px;
                border-color: #161D2C;
            }
            .insp-prop-row.default-prop {
                opacity: 0.62;
            }
            .insp-prop-name {
                width: 46%;
                min-width: 0;
                font-size: 11px;
                color: #93C5FD;
                white-space: nowrap;
                text-overflow: ellipsis;
                overflow: hidden;
            }
            .insp-prop-name.custom-var {
                color: #C084FC;
            }
            .insp-prop-swatch {
                width: 10px;
                height: 10px;
                radius: 2px;
                border-width: 1px;
                border-color: #64748B;
            }
            .insp-prop-val {
                grow: 1;
                min-width: 0;
                font-size: 11px;
                color: #E2E8F0;
                white-space: nowrap;
                text-overflow: ellipsis;
                overflow: hidden;
            }

            .insp-rules-scroll {
                width: 100%;
                grow: 1;
                min-height: 80px;
                background: #0C1018;
                border-width: 1px;
                border-color: #232C40;
                radius: 5px;
                padding: 6px;
            }

            .insp-rule-card {
                width: 100%;
                padding: 6px 8px;
                radius: 5px;
                background: #141A28;
                border-width: 1px;
                border-color: #242E44;
                gap: 3px;
            }

            .insp-rule-head {
                width: 100%;
                gap: 6px;
                align-items: center;
            }

            .insp-rule-sel {
                grow: 1;
                min-width: 0;
                font: inspector-bold, inspector, inter-semibold;
                font-size: 11px;
                color: #38BDF8;
            }

            .insp-rule-spec {
                padding: 1px 5px;
                radius: 3px;
                background: #1E293B;
                color: #94A3B8;
                font-size: 10px;
            }
        )zs";

        static constexpr const char *kInspectorMarkup = R"zm(
            Stack.insp-root {
                HStack.insp-dock@dock {
                    Stack.insp-handle@resize-handle {}
                    VStack.insp-body@body {
                        HStack.insp-toolbar {
                            Text.insp-title "ZenitUI DevTools"
                            Button.insp-btn@btn-pick "Pick"
                            Button.insp-btn@btn-box "Box"
                            Button.insp-btn@btn-dock "Bottom"
                            Button.insp-btn@btn-close "X"
                        }

                        VStack.insp-selection {
                            Text.insp-sel-id@sel-id wrap="true" "No element selected"
                            Text.insp-muted@sel-meta wrap="true" "Click Pick or select a node in Elements."
                        }

                        TabView@insp-tabs selected="0" position="top" {
                            Tab title="Elements" {
                                HStack.insp-tree-bar {
                                    TextInput.insp-search@tree-search placeholder="Filter tag, #id, .class, @ref..."
                                    Button.insp-mini@btn-tree-expand "+"
                                    Button.insp-mini@btn-tree-collapse "-"
                                    Button.insp-mini@btn-tree-hidden "Hid"
                                }

                                Stack.insp-tree-host {
                                    VirtualView@elem-tree uniform-height="24" width="100%" height="100%"
                                }

                                Text.insp-muted@elem-tree-summary "Nodes: 0"

                                VStack.insp-card {
                                    Text.insp-card-title "BOX MODEL"
                                    Text.insp-mono@elem-box-summary wrap="true" "-"
                                }
                            }

                            Tab title="Styles" {
                                VStack.insp-card {
                                    Text.insp-card-title "LIVE EDIT (SELECTED NODE)"
                                    HStack.insp-tree-bar {
                                        Button.insp-mini@btn-edit-vis "Vis"
                                        Button.insp-mini@btn-edit-en "En"
                                        Button.insp-mini@btn-edit-op-dec "Op-"
                                        Button.insp-mini@btn-edit-op-inc "Op+"
                                        TextInput.insp-search@class-edit-input placeholder="class..."
                                        Button.insp-mini@btn-cls-add "+Cls"
                                        Button.insp-mini@btn-cls-rem "-Cls"
                                    }
                                    HStack.insp-tree-bar {
                                        TextInput.insp-search@style-edit-input placeholder="background: #2563EB; padding: 12px;"
                                        Button.insp-mini@btn-style-apply "Apply"
                                    }
                                    Text.insp-muted@style-edit-status wrap="true" ""
                                }

                                HStack.insp-tree-bar {
                                    Button.insp-mini@btn-sub-computed "Computed"
                                    Button.insp-mini@btn-sub-rules "Rules"
                                    TextInput.insp-search@style-search placeholder="Filter prop or value..."
                                    Button.insp-mini@btn-style-defaults "All"
                                }

                                Stack.insp-tree-host@style-computed-pane {
                                    VirtualView@style-props-list uniform-height="22" width="100%" height="100%"
                                }

                                ScrollView.insp-rules-scroll@style-rules-pane {
                                    VStack@style-rules-list width="100%" gap="6px" {}
                                }

                                Text.insp-muted@style-footer "Select a node to inspect styles."
                            }

                            Tab title="Perf" {
                                ScrollView width="100%" grow="1" min-height="0" {
                                    VStack width="100%" gap="8px" {
                                        VStack.insp-card {
                                            Text.insp-card-title "FRAME & RENDER STATS"
                                            Text.insp-mono@perf-summary wrap="true" "-"
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        )zm";
    } // namespace

    struct Inspector::Impl
    {
        struct MaterializedRowWidgets
        {
            std::weak_ptr<Layout> row;
            std::weak_ptr<UI::Text> label;
            std::weak_ptr<UI::Text> badge;
            std::weak_ptr<UI::Text> size;
        };

        InspectorConfig cfg;
        UIContext *appCtx{nullptr};
        std::weak_ptr<Layout> explicitRoot;
        IPlatform *realPlatform{nullptr};
        IRenderer *realRenderer{nullptr};
        IAssetProvider *realAssets{nullptr};

        FrameSnapshot snap{};
        SnapshotPlatformProxy appProxy;
        SnapshotPlatformProxy inspectorProxy;
        UIContext inspectorCtx;

        std::optional<ZMarkup::UINode> ui;
        std::shared_ptr<Layout> dockNode;
        std::shared_ptr<Layout> resizeHandle;
        std::shared_ptr<UI::VirtualView> treeView;
        std::shared_ptr<UI::TextInput> searchInput;

        // ---- T1C Style Inspector widget refs ----
        std::shared_ptr<UI::VirtualView> stylePropsView;
        std::shared_ptr<Layout> styleComputedPane;
        std::shared_ptr<Layout> styleRulesPane;
        std::shared_ptr<Layout> styleRulesList;
        std::shared_ptr<UI::TextInput> styleSearchInput;
        std::shared_ptr<UI::TextInput> styleEditInput;
        std::shared_ptr<UI::TextInput> classEditInput;
        std::shared_ptr<UI::Text> styleEditStatus;

        bool attached{false};
        bool open{false};
        bool picking{false};
        bool resizing{false};
        float panelSize{360.0f};
        float smoothedDt{1.0f / 60.0f};

        bool wantsCapturePointer{false};
        bool wantsCaptureKeyboard{false};

        std::weak_ptr<Layout> selectedNode;
        std::weak_ptr<Layout> hoveredNode;
        std::weak_ptr<Layout> treeHoveredNode;

        // ---- Live Tree Explorer state (T1B) ----
        std::string searchQuery;
        std::string searchQueryLower;
        std::unordered_set<uintptr_t> expandedNodes;
        std::vector<TreeRowEntry> treeRows;
        std::unordered_map<uintptr_t, MaterializedRowWidgets> materializedTreeRows;
        uint64_t lastStructFingerprint{0};
        uint64_t lastMetaFingerprint{0};
        const Layout *lastRootPtr{nullptr};
        bool initialExpandDone{false};
        bool treeModelDirty{true};
        bool treeViewDirty{true};
        int pendingScrollRow{-1};
        size_t totalNodeCount{0};
        size_t visibleNodeCount{0};

        // ---- Style Inspector state (T1C) ----
        std::string styleSearchQuery;
        std::string styleSearchLower;
        bool showingRulesSubtab{false};
        std::vector<InspectedStyleProp> styleProps;
        std::vector<InspectedMatchedRule> matchedRules;
        const Layout *lastStyleTargetPtr{nullptr};
        uint64_t lastStyleMetaFp{0};
        ComputedStyle lastInspectedComputed{};
        SharedPropMap lastInspectedCustomProps{};
        bool styleModelDirty{true};
        bool stylePropsViewDirty{true};
        bool styleRulesViewDirty{true};

        explicit Impl(InspectorConfig c)
            : cfg(c), panelSize(std::max(c.minSize, c.initialSize)) {}

        Layout *resolveAppRoot() const
        {
            if (auto r = explicitRoot.lock())
                return r.get();
            return appCtx ? appCtx->mountedRoot() : nullptr;
        }

        void setEditStatus(const std::string &msg, bool isError)
        {
            if (!styleEditStatus)
                return;
            styleEditStatus->setText(msg);
            styleEditStatus->setVisible(!msg.empty());
            styleEditStatus->removeClass("insp-status-ok");
            styleEditStatus->removeClass("insp-status-err");
            if (!msg.empty())
                styleEditStatus->addClass(isError ? "insp-status-err" : "insp-status-ok");
        }

        void buildUi()
        {
            inspectorCtx.theme.clear();
            ZMarkup::loadStyleString(kInspectorStyle, inspectorCtx.theme, "inspector.zstyle");

            ui.emplace(ZMarkup::build(kInspectorMarkup, inspectorCtx));
            auto root = ui->root();
            if (!root)
                return;

            root->setInteractive(false);
            root->setBlocksRaycast(false);

            dockNode = ui->ref("dock");
            resizeHandle = ui->ref("resize-handle");
            treeView = ui->ref<UI::VirtualView>("elem-tree");
            searchInput = ui->ref<UI::TextInput>("tree-search");

            stylePropsView = ui->ref<UI::VirtualView>("style-props-list");
            styleComputedPane = ui->ref("style-computed-pane");
            styleRulesPane = ui->ref("style-rules-pane");
            styleRulesList = ui->ref("style-rules-list");
            styleSearchInput = ui->ref<UI::TextInput>("style-search");
            styleEditInput = ui->ref<UI::TextInput>("style-edit-input");
            classEditInput = ui->ref<UI::TextInput>("class-edit-input");
            styleEditStatus = ui->ref<UI::Text>("style-edit-status");

            if (styleEditStatus)
                styleEditStatus->setVisible(false);

            if (dockNode)
            {
                dockNode->setInteractive(true);
                dockNode->setBlocksRaycast(true);
            }
            if (resizeHandle)
            {
                resizeHandle->setInteractive(true);
                resizeHandle->setBlocksRaycast(true);
            }

            if (searchInput)
            {
                searchInput->onTextChanged = [this](const std::string &q)
                {
                    setSearchFilter(q, /*syncWidget=*/false);
                };
            }

            if (styleSearchInput)
            {
                styleSearchInput->onTextChanged = [this](const std::string &q)
                {
                    setStyleFilter(q, /*syncWidget=*/false);
                };
            }

            ui->onClickRef("btn-tree-expand", [this]() { expandAll(); });
            ui->onClickRef("btn-tree-collapse", [this]() { collapseAll(); });
            ui->onClickRef("btn-tree-hidden", [this]()
            {
                cfg.showHiddenNodes = !cfg.showHiddenNodes;
                treeModelDirty = true;
                rebuildTreeRows();
                syncToolbarButtons();
            });

            if (treeView)
            {
                treeView->setItemFactory([this](int index) -> std::shared_ptr<Layout>
                {
                    return buildTreeRowWidget(index);
                });
            }

            if (stylePropsView)
            {
                stylePropsView->setItemFactory([this](int index) -> std::shared_ptr<Layout>
                {
                    return buildStylePropRowWidget(index);
                });
            }

            // ---- T1C Live Edit & Sub-tab controls ----
            ui->onClickRef("btn-edit-vis", [this]()
            {
                if (toggleVisible())
                    setEditStatus("Toggled visibility", false);
            });
            ui->onClickRef("btn-edit-en", [this]()
            {
                if (toggleEnabled())
                    setEditStatus("Toggled enabled state", false);
            });
            ui->onClickRef("btn-edit-op-dec", [this]()
            {
                if (auto target = selectedNode.lock())
                {
                    const float next = std::clamp(target->getStyle().opacity - 0.1f, 0.0f, 1.0f);
                    if (setOpacity(next))
                        setEditStatus("opacity -> " + formatFloat(next), false);
                }
            });
            ui->onClickRef("btn-edit-op-inc", [this]()
            {
                if (auto target = selectedNode.lock())
                {
                    const float next = std::clamp(target->getStyle().opacity + 0.1f, 0.0f, 1.0f);
                    if (setOpacity(next))
                        setEditStatus("opacity -> " + formatFloat(next), false);
                }
            });
            ui->onClickRef("btn-cls-add", [this]()
            {
                if (!classEditInput)
                    return;
                const std::string cls(trimView(classEditInput->getText()));
                if (cls.empty())
                    return;
                if (addClass(cls))
                    setEditStatus("Added ." + cls, false);
            });
            ui->onClickRef("btn-cls-rem", [this]()
            {
                if (!classEditInput)
                    return;
                const std::string cls(trimView(classEditInput->getText()));
                if (cls.empty())
                    return;
                if (removeClass(cls))
                    setEditStatus("Removed ." + cls, false);
            });
            ui->onClickRef("btn-style-apply", [this]()
            {
                if (!styleEditInput)
                    return;
                std::string err;
                if (applyInlineStyleDecls(styleEditInput->getText(), &err))
                    setEditStatus("Applied inline style", false);
                else
                    setEditStatus(err.empty() ? "Invalid style" : err, true);
            });
            ui->onClickRef("btn-sub-computed", [this]()
            {
                showingRulesSubtab = false;
                syncStyleSubtabs();
            });
            ui->onClickRef("btn-sub-rules", [this]()
            {
                showingRulesSubtab = true;
                syncStyleSubtabs();
            });
            ui->onClickRef("btn-style-defaults", [this]()
            {
                cfg.showDefaultStyleProps = !cfg.showDefaultStyleProps;
                styleModelDirty = true;
                rebuildStyleData();
                syncToolbarButtons();
            });

            // ---- Top toolbar controls ----
            ui->onClickRef("btn-pick", [this]()
            {
                if (picking)
                    stopPicking();
                else
                    startPicking();
            });

            ui->onClickRef("btn-box", [this]()
            {
                cfg.showBoxModel = !cfg.showBoxModel;
                syncToolbarButtons();
            });

            ui->onClickRef("btn-dock", [this]()
            {
                cfg.dock = (cfg.dock == InspectorDock::Right)
                               ? InspectorDock::Bottom
                               : InspectorDock::Right;
                applyDockLayout();
                syncToolbarButtons();
            });

            ui->onClickRef("btn-close", [this]()
            {
                open = false;
                picking = false;
                resizing = false;
                treeHoveredNode.reset();
                syncToolbarButtons();
            });

            inspectorCtx.mount(root);
            applyDockLayout();
            syncStyleSubtabs();
            syncToolbarButtons();
        }

        void syncStyleSubtabs()
        {
            if (styleComputedPane)
                styleComputedPane->setVisible(!showingRulesSubtab);
            if (styleRulesPane)
                styleRulesPane->setVisible(showingRulesSubtab);
            if (ui && ui->root())
            {
                if (auto b = ui->ref<UI::Button>("btn-sub-computed"))
                    b->setChecked(!showingRulesSubtab);
                if (auto b = ui->ref<UI::Button>("btn-sub-rules"))
                    b->setChecked(showingRulesSubtab);
            }
        }

        void syncTreeRowSelectionInPlace()
        {
            auto sel = selectedNode.lock();
            const uintptr_t selKey = sel ? reinterpret_cast<uintptr_t>(sel.get()) : 0;
            for (auto it = materializedTreeRows.begin(); it != materializedTreeRows.end();)
            {
                if (auto row = it->second.row.lock())
                {
                    row->setChecked(selKey != 0 && it->first == selKey);
                    ++it;
                }
                else
                {
                    it = materializedTreeRows.erase(it);
                }
            }
        }

        void syncTreeRowsMetadataInPlace()
        {
            auto sel = selectedNode.lock();
            const uintptr_t selKey = sel ? reinterpret_cast<uintptr_t>(sel.get()) : 0;

            for (auto &entry : treeRows)
            {
                auto target = entry.node.lock();
                if (!target)
                    continue;

                entry.visible = target->isVisible();
                entry.identity = formatNodeIdentity(*target);
                entry.badges = formatCompactStateBadges(*target);
                const Rect r = target->getRect();
                entry.sizeLabel = formatFloat(r.width) + "x" + formatFloat(r.height);

                auto it = materializedTreeRows.find(entry.key);
                if (it == materializedTreeRows.end())
                    continue;

                auto row = it->second.row.lock();
                if (!row)
                {
                    materializedTreeRows.erase(it);
                    continue;
                }

                row->setChecked(selKey != 0 && entry.key == selKey);
                if (!entry.visible && !row->hasClass("hidden-node"))
                    row->addClass("hidden-node");
                else if (entry.visible && row->hasClass("hidden-node"))
                    row->removeClass("hidden-node");

                if (auto lbl = it->second.label.lock(); lbl && lbl->getText() != entry.identity)
                    lbl->setText(entry.identity);
                if (auto bdg = it->second.badge.lock())
                {
                    if (bdg->getText() != entry.badges)
                        bdg->setText(entry.badges);
                    bdg->setVisible(!entry.badges.empty());
                }
                if (auto sz = it->second.size.lock(); sz && sz->getText() != entry.sizeLabel)
                    sz->setText(entry.sizeLabel);
            }
        }

        std::shared_ptr<Layout> buildTreeRowWidget(int index)
        {
            if (index < 0 || static_cast<size_t>(index) >= treeRows.size())
                return nullptr;

            const TreeRowEntry &entry = treeRows[static_cast<size_t>(index)];
            const uintptr_t key = entry.key;
            const std::weak_ptr<Layout> weakTarget = entry.node;

            auto row = UI::HStack();
            row->addClass("insp-tree-row");
            if (!entry.visible)
                row->addClass("hidden-node");
            if (entry.directMatch)
                row->addClass("search-match");

            row->setInteractive(true);
            row->setBlocksRaycast(true);
            row->setSize(Percent(100.0f), Px(24.0f));
            const float indentPx = 4.0f + static_cast<float>(entry.depth) * 14.0f;
            row->getInlineBase().padding = Spacing(Px(2.0f), Px(6.0f), Px(2.0f), Px(indentPx));

            auto curSel = selectedNode.lock();
            row->setChecked(curSel && reinterpret_cast<uintptr_t>(curSel.get()) == key);

            const bool canToggle = entry.hasChildren && searchQueryLower.empty();
            auto toggle = UI::Button::create(nullptr);
            toggle->addClass("insp-tree-toggle");
            toggle->setFocusable(false);
            toggle->setInteractive(canToggle);
            toggle->setBlocksRaycast(canToggle);
            toggle->setText(entry.hasChildren ? (entry.expanded ? "v" : ">") : "");
            if (canToggle)
            {
                toggle->onClick = [this, key]()
                {
                    if (expandedNodes.find(key) != expandedNodes.end())
                        expandedNodes.erase(key);
                    else
                        expandedNodes.insert(key);
                    treeModelDirty = true;
                };
            }
            row->addChild(toggle);

            auto label = UI::Text::create(entry.identity);
            label->addClass("insp-tree-label");
            label->setInteractive(false);
            label->setBlocksRaycast(false);
            row->addChild(label);

            auto badge = UI::Text::create(entry.badges);
            badge->addClass("insp-tree-badge");
            badge->setInteractive(false);
            badge->setBlocksRaycast(false);
            badge->setVisible(!entry.badges.empty());
            row->addChild(badge);

            auto sz = UI::Text::create(entry.sizeLabel);
            sz->addClass("insp-tree-size");
            sz->setInteractive(false);
            sz->setBlocksRaycast(false);
            row->addChild(sz);

            row->onClick = [this, weakTarget]()
            {
                if (auto target = weakTarget.lock())
                {
                    selectedNode = target;
                    syncTreeRowSelectionInPlace();
                    styleModelDirty = true;
                    setEditStatus("", false);
                }
            };
            row->onHoverEnter = [this, weakTarget]()
            {
                treeHoveredNode = weakTarget;
            };
            row->onHoverExit = [this, weakTarget]()
            {
                auto cur = treeHoveredNode.lock();
                auto left = weakTarget.lock();
                if (cur && left && cur.get() == left.get())
                    treeHoveredNode.reset();
            };

            materializedTreeRows[key] = {row, label, badge, sz};
            return row;
        }

        std::shared_ptr<Layout> buildStylePropRowWidget(int index)
        {
            if (index < 0 || static_cast<size_t>(index) >= styleProps.size())
                return nullptr;

            const InspectedStyleProp &p = styleProps[static_cast<size_t>(index)];

            auto row = UI::HStack();
            row->addClass("insp-prop-row");
            if (p.isDefault)
                row->addClass("default-prop");
            row->setInteractive(false);
            row->setBlocksRaycast(false);
            row->setSize(Percent(100.0f), Px(22.0f));

            auto name = UI::Text::create(p.name);
            name->addClass("insp-prop-name");
            if (p.isCustomProp)
                name->addClass("custom-var");
            name->setInteractive(false);
            name->setBlocksRaycast(false);
            row->addChild(name);

            if (p.hasColor)
            {
                auto sw = UI::Box();
                sw->addClass("insp-prop-swatch");
                sw->getInlineBase().background = p.color;
                sw->setInteractive(false);
                sw->setBlocksRaycast(false);
                row->addChild(sw);
            }

            auto val = UI::Text::create(p.value);
            val->addClass("insp-prop-val");
            val->setInteractive(false);
            val->setBlocksRaycast(false);
            row->addChild(val);

            return row;
        }

        // ---- T1B Tree Explorer helpers ----

        void setSearchFilter(std::string_view q, bool syncWidget)
        {
            if (searchQuery == q)
                return;
            searchQuery = std::string(q);
            searchQueryLower = toLowerAscii(searchQuery);
            if (syncWidget && searchInput && searchInput->getText() != searchQuery)
                searchInput->setText(searchQuery);
            treeModelDirty = true;
            rebuildTreeRows();
        }

        void expandAll()
        {
            if (Layout *appRoot = resolveAppRoot())
                collectAllExpandableKeys(*appRoot, cfg.showHiddenNodes, expandedNodes);
            initialExpandDone = true;
            treeModelDirty = true;
            rebuildTreeRows();
        }

        void collapseAll()
        {
            expandedNodes.clear();
            initialExpandDone = true;
            treeModelDirty = true;
            rebuildTreeRows();
        }

        void setNodeExpanded(const Layout *node, bool expanded)
        {
            if (!node)
                return;
            const uintptr_t key = reinterpret_cast<uintptr_t>(node);
            if (expanded)
                expandedNodes.insert(key);
            else
                expandedNodes.erase(key);
            initialExpandDone = true;
            treeModelDirty = true;
            rebuildTreeRows();
        }

        bool isNodeExpanded(const Layout *node) const
        {
            if (!node)
                return false;
            return expandedNodes.find(reinterpret_cast<uintptr_t>(node)) != expandedNodes.end();
        }

        void revealNode(const std::shared_ptr<Layout> &node)
        {
            if (!node)
                return;
            auto cur = node->getParent();
            while (cur)
            {
                expandedNodes.insert(reinterpret_cast<uintptr_t>(cur.get()));
                cur = cur->getParent();
            }
            initialExpandDone = true;
            treeModelDirty = true;
            rebuildTreeRows();

            const uintptr_t targetKey = reinterpret_cast<uintptr_t>(node.get());
            for (size_t i = 0; i < treeRows.size(); ++i)
            {
                if (treeRows[i].key == targetKey)
                {
                    pendingScrollRow = static_cast<int>(i);
                    break;
                }
            }
        }

        void rebuildTreeRows()
        {
            Layout *appRoot = resolveAppRoot();
            if (appRoot != lastRootPtr)
            {
                lastRootPtr = appRoot;
                initialExpandDone = false;
                expandedNodes.clear();
            }

            treeRows.clear();
            totalNodeCount = 0;
            visibleNodeCount = 0;

            if (!appRoot)
            {
                lastStructFingerprint = 0;
                lastMetaFingerprint = 0;
                treeModelDirty = false;
                treeViewDirty = true;
                return;
            }

            if (!initialExpandDone)
            {
                expandedNodes.insert(reinterpret_cast<uintptr_t>(appRoot));
                initialExpandDone = true;
            }

            uint64_t structFp = kFnvOffset;
            uint64_t metaFp = kFnvOffset;
            fingerprintAndCountTree(*appRoot, cfg.showHiddenNodes, !searchQueryLower.empty(),
                                    structFp, metaFp, totalNodeCount, visibleNodeCount);
            lastStructFingerprint = structFp;
            lastMetaFingerprint = metaFp;

            std::unordered_set<uintptr_t> liveKeys;
            collectTreeRows(*appRoot, 0, cfg.showHiddenNodes, searchQueryLower,
                            expandedNodes, liveKeys, treeRows);

            for (auto it = expandedNodes.begin(); it != expandedNodes.end();)
            {
                if (liveKeys.find(*it) == liveKeys.end())
                    it = expandedNodes.erase(it);
                else
                    ++it;
            }

            treeModelDirty = false;
            treeViewDirty = true;
        }

        void checkAndSyncTree()
        {
            Layout *appRoot = resolveAppRoot();
            if (appRoot != lastRootPtr)
                treeModelDirty = true;

            if (!treeModelDirty && appRoot)
            {
                uint64_t structFp = kFnvOffset;
                uint64_t metaFp = kFnvOffset;
                size_t total = 0;
                size_t visible = 0;
                fingerprintAndCountTree(*appRoot, cfg.showHiddenNodes, !searchQueryLower.empty(),
                                        structFp, metaFp, total, visible);
                totalNodeCount = total;
                visibleNodeCount = visible;
                if (structFp != lastStructFingerprint)
                {
                    treeModelDirty = true;
                }
                else if (metaFp != lastMetaFingerprint)
                {
                    lastMetaFingerprint = metaFp;
                    syncTreeRowsMetadataInPlace();
                }
            }

            if (treeModelDirty)
                rebuildTreeRows();
        }

        void flushTreeView()
        {
            if (!treeView || !treeViewDirty)
                return;
            treeViewDirty = false;

            materializedTreeRows.clear();
            const int count = static_cast<int>(treeRows.size());
            treeView->removeAllChildren();
            if (treeView->getItemCount() == count)
                treeView->setItemCount(0);
            treeView->setItemCount(count);

            if (pendingScrollRow >= 0 && pendingScrollRow < count)
            {
                treeView->scrollToItem(pendingScrollRow);
                pendingScrollRow = -1;
            }
        }

        // ---- T1C Style Inspector & Live Editing helpers ----

        void setStyleFilter(std::string_view q, bool syncWidget)
        {
            if (styleSearchQuery == q)
                return;
            styleSearchQuery = std::string(q);
            styleSearchLower = toLowerAscii(styleSearchQuery);
            if (syncWidget && styleSearchInput && styleSearchInput->getText() != styleSearchQuery)
                styleSearchInput->setText(styleSearchQuery);
            styleModelDirty = true;
            rebuildStyleData();
        }

        uint64_t computeStyleMetaFp(const Layout &target) const
        {
            uint64_t h = kFnvOffset;
            mixU64(h, reinterpret_cast<uintptr_t>(&target));
            mixU64(h, appCtx ? appCtx->theme.version : 0u);
            mixU64(h, appCtx ? appCtx->viewportGeneration : 0u);
            mixU64(h, (target.isVisible() ? 1ULL : 0ULL) |
                          (target.getEnabled() ? 2ULL : 0ULL) |
                          (target.isHoveredState() ? 4ULL : 0ULL) |
                          (target.isPressedState() ? 8ULL : 0ULL) |
                          (target.isFocusedState() ? 16ULL : 0ULL) |
                          (target.isCheckedState() ? 32ULL : 0ULL) |
                          (target.hasActiveAnimations() ? 64ULL : 0ULL));
            mixStr(h, target.getStyleTag());
            mixStr(h, target.nodeId);
            const auto &classes = target.getStyleClasses();
            mixU64(h, classes.size());
            for (const auto &c : classes)
                mixStr(h, c);
            return h;
        }

        void rebuildStyleData()
        {
            styleProps.clear();
            matchedRules.clear();

            auto target = selectedNode.lock();
            if (!target)
            {
                lastStyleTargetPtr = nullptr;
                lastStyleMetaFp = 0;
                styleModelDirty = false;
                stylePropsViewDirty = true;
                styleRulesViewDirty = true;
                return;
            }

            const ComputedStyle &st = target->getStyle();
            static const ComputedStyle kDefaultComputed{};

            lastStyleTargetPtr = target.get();
            lastStyleMetaFp = computeStyleMetaFp(*target);
            lastInspectedComputed = st;
            lastInspectedCustomProps = st.customProps;

            auto matchesFilter = [&](std::string_view kebab, std::string_view camel, std::string_view val)
            {
                if (styleSearchLower.empty())
                    return true;
                if (toLowerAscii(kebab).find(styleSearchLower) != std::string::npos)
                    return true;
                if (!camel.empty() && toLowerAscii(camel).find(styleSearchLower) != std::string::npos)
                    return true;
                return toLowerAscii(val).find(styleSearchLower) != std::string::npos;
            };

            // 1. Custom properties (--*) in scope first (sorted)
            if (!st.customProps.empty())
            {
                std::vector<std::pair<std::string, std::string>> vars(
                    st.customProps.begin(), st.customProps.end());
                std::sort(vars.begin(), vars.end(),
                          [](const auto &a, const auto &b) { return a.first < b.first; });
                for (const auto &[k, v] : vars)
                {
                    if (!matchesFilter(k, "", v))
                        continue;
                    InspectedStyleProp entry;
                    entry.name = k;
                    entry.value = v;
                    entry.isCustomProp = true;
                    entry.isDefault = false;
                    styleProps.push_back(std::move(entry));
                }
            }

            // 2. All computed properties via propTable()
            for (const auto &desc : propTable())
            {
                const PropValue curVal = desc.get(st);
                const PropValue defVal = desc.get(kDefaultComputed);
                const bool isDef = (curVal == defVal);
                if (isDef && !cfg.showDefaultStyleProps && styleSearchLower.empty())
                    continue;

                const std::string kebab = camelToKebab(desc.name);
                const std::string formatted = formatPropValue(curVal);
                if (!matchesFilter(kebab, desc.name, formatted))
                    continue;

                InspectedStyleProp entry;
                entry.name = kebab;
                entry.camelName = desc.name;
                entry.value = formatted;
                entry.isDefault = isDef;
                if (const auto *col = std::get_if<Color>(&curVal))
                {
                    entry.hasColor = true;
                    entry.color = *col;
                }
                styleProps.push_back(std::move(entry));
            }

            // 3. Matched stylesheet rules ordered by descending specificity & source order
            auto rules = target->getMatchingRules();
            std::sort(rules.begin(), rules.end(), [](const ThemeRule *a, const ThemeRule *b)
            {
                if (a->specificity.ids != b->specificity.ids)
                    return a->specificity.ids > b->specificity.ids;
                if (a->specificity.classes != b->specificity.classes)
                    return a->specificity.classes > b->specificity.classes;
                if (a->specificity.tags != b->specificity.tags)
                    return a->specificity.tags > b->specificity.tags;
                return a->order > b->order;
            });

            matchedRules.reserve(rules.size());
            for (const ThemeRule *r : rules)
            {
                if (!r)
                    continue;
                InspectedMatchedRule mr;
                mr.selector = formatSelector(*r);
                mr.specificity = std::to_string(r->specificity.ids) + "." +
                                 std::to_string(r->specificity.classes) + "." +
                                 std::to_string(r->specificity.tags);
                mr.declarations = formatSparseStyle(r->style);
                matchedRules.push_back(std::move(mr));
            }

            styleModelDirty = false;
            stylePropsViewDirty = true;
            styleRulesViewDirty = true;
        }

        void checkAndSyncStyles()
        {
            auto target = selectedNode.lock();
            if (!target)
            {
                if (lastStyleTargetPtr != nullptr)
                    styleModelDirty = true;
            }
            else if (!styleModelDirty)
            {
                const uint64_t metaFp = computeStyleMetaFp(*target);
                const ComputedStyle &st = target->getStyle();
                if (target.get() != lastStyleTargetPtr ||
                    metaFp != lastStyleMetaFp ||
                    st != lastInspectedComputed ||
                    st.customProps != lastInspectedCustomProps)
                {
                    styleModelDirty = true;
                }
            }

            if (styleModelDirty)
                rebuildStyleData();
        }

        void flushStyleViews()
        {
            if (stylePropsView && stylePropsViewDirty)
            {
                stylePropsViewDirty = false;
                const int count = static_cast<int>(styleProps.size());
                stylePropsView->removeAllChildren();
                if (stylePropsView->getItemCount() == count)
                    stylePropsView->setItemCount(0);
                stylePropsView->setItemCount(count);
            }

            if (styleRulesList && styleRulesViewDirty)
            {
                styleRulesViewDirty = false;
                styleRulesList->removeAllChildren();

                if (matchedRules.empty())
                {
                    auto emptyLbl = UI::Text::create(
                        selectedNode.expired()
                            ? "No element selected."
                            : "No stylesheet rules match this node.");
                    emptyLbl->addClass("insp-muted");
                    emptyLbl->setWrap(true);
                    styleRulesList->addChild(emptyLbl);
                }
                else
                {
                    for (const auto &mr : matchedRules)
                    {
                        auto card = UI::VStack();
                        card->addClass("insp-rule-card");

                        auto head = UI::HStack();
                        head->addClass("insp-rule-head");

                        auto sel = UI::Text::create(mr.selector);
                        sel->addClass("insp-rule-sel");
                        sel->setWrap(true);
                        head->addChild(sel);

                        auto spec = UI::Text::create(mr.specificity);
                        spec->addClass("insp-rule-spec");
                        head->addChild(spec);

                        auto decls = UI::Text::create(mr.declarations);
                        decls->addClass("insp-mono");
                        decls->setWrap(true);

                        card->addChild(head);
                        card->addChild(decls);
                        styleRulesList->addChild(card);
                    }
                }
            }
        }

        bool applyInlineStyleDecls(std::string_view zstyleDecls, std::string *errorOut)
        {
            auto target = selectedNode.lock();
            if (!target)
            {
                if (errorOut)
                    *errorOut = "No node selected";
                return false;
            }
            const std::string_view trimmed = trimView(zstyleDecls);
            if (trimmed.empty())
            {
                if (errorOut)
                    *errorOut = "Empty style declaration";
                return false;
            }

            std::string body(trimmed);
            if (body.back() != ';')
                body.push_back(';');
            const std::string css = "* { " + body + " }";

            Theme tmpTheme;
            CollectingDiagnosticSink sink;
            const ZMarkup::Registry *reg = appCtx ? appCtx->markupRegistryPtr() : nullptr;
            const bool ok = ZMarkup::loadStyleString(css, tmpTheme, "inspector-edit", &sink, /*strict=*/true, reg);
            if (!ok || tmpTheme.rules.empty())
            {
                if (errorOut)
                {
                    const auto &diags = sink.diagnostics();
                    *errorOut = diags.empty() ? "Failed to parse style declaration" : diags.front().message;
                }
                return false;
            }

            target->getInlineBase().overlay(tmpTheme.rules.front().style);
            if (appCtx)
                appCtx->invalidateStyles();
            styleModelDirty = true;
            return true;
        }

        bool clearInlineProp(std::string_view propName)
        {
            auto target = selectedNode.lock();
            if (!target)
                return false;
            const std::string_view trimmed = trimView(propName);
            if (trimmed.empty())
                return false;

            Style &inlineStyle = target->getInlineBase();
            bool cleared = false;
            if (trimmed.size() >= 2 && trimmed[0] == '-' && trimmed[1] == '-')
            {
                cleared = inlineStyle.customProps.erase(std::string(trimmed)) > 0;
            }
            else
            {
                cleared = clearStyleProp(inlineStyle, trimmed);
                const std::string camel = kebabToCamel(trimmed);
                const std::string kebab = camelToKebab(camel);
                cleared |= inlineStyle.unresolvedProps.erase(std::string(trimmed)) > 0;
                cleared |= inlineStyle.unresolvedProps.erase(camel) > 0;
                cleared |= inlineStyle.unresolvedProps.erase(kebab) > 0;
            }

            if (cleared && appCtx)
                appCtx->invalidateStyles();
            if (cleared)
                styleModelDirty = true;
            return cleared;
        }

        bool toggleVisible()
        {
            auto target = selectedNode.lock();
            if (!target)
                return false;
            target->setVisible(!target->isVisible());
            treeModelDirty = true;
            styleModelDirty = true;
            return true;
        }

        bool toggleEnabled()
        {
            auto target = selectedNode.lock();
            if (!target)
                return false;
            target->setEnabled(!target->getEnabled());
            styleModelDirty = true;
            return true;
        }

        bool setOpacity(float opacity)
        {
            auto target = selectedNode.lock();
            if (!target)
                return false;
            target->getInlineBase().opacity = std::clamp(opacity, 0.0f, 1.0f);
            if (appCtx)
                appCtx->invalidateStyles();
            styleModelDirty = true;
            return true;
        }

        bool addClass(std::string_view className)
        {
            auto target = selectedNode.lock();
            const std::string_view trimmed = trimView(className);
            if (!target || trimmed.empty())
                return false;
            target->addClass(std::string(trimmed));
            styleModelDirty = true;
            return true;
        }

        bool removeClass(std::string_view className)
        {
            auto target = selectedNode.lock();
            const std::string_view trimmed = trimView(className);
            if (!target || trimmed.empty())
                return false;
            target->removeClass(std::string(trimmed));
            styleModelDirty = true;
            return true;
        }

        // ---- Dock & Panel sync ----

        void clampPanelSize()
        {
            const float axis = (cfg.dock == InspectorDock::Right)
                                   ? snap.viewport.x
                                   : snap.viewport.y;
            const float maxAllowed = std::max(cfg.minSize, axis * cfg.maxFraction);
            panelSize = std::clamp(panelSize, cfg.minSize, maxAllowed);
        }

        void applyDockLayout()
        {
            if (!dockNode || !resizeHandle)
                return;
            clampPanelSize();

            auto &ds = dockNode->getInlineBase();
            auto &hs = resizeHandle->getInlineBase();

            if (cfg.dock == InspectorDock::Right)
            {
                ds.direction = Direction::Row;
                ds.top = Px(0.0f);
                ds.right = Px(0.0f);
                ds.bottom = Px(0.0f);
                ds.left = Auto();
                ds.width = Px(panelSize);
                ds.height = Percent(100.0f);
                ds.borderWidth = Spacing(Px(0.0f), Px(0.0f), Px(0.0f), Px(1.0f));

                hs.width = Px(6.0f);
                hs.height = Percent(100.0f);
                hs.cursor = CursorShape::ResizeEW;
            }
            else
            {
                ds.direction = Direction::Column;
                ds.left = Px(0.0f);
                ds.right = Px(0.0f);
                ds.bottom = Px(0.0f);
                ds.top = Auto();
                ds.width = Percent(100.0f);
                ds.height = Px(panelSize);
                ds.borderWidth = Spacing(Px(1.0f), Px(0.0f), Px(0.0f), Px(0.0f));

                hs.width = Percent(100.0f);
                hs.height = Px(6.0f);
                hs.cursor = CursorShape::ResizeNS;
            }
        }

        void syncToolbarButtons()
        {
            if (!ui || !ui->root())
                return;
            if (auto b = ui->ref<UI::Button>("btn-pick"))
                b->setChecked(picking);
            if (auto b = ui->ref<UI::Button>("btn-box"))
                b->setChecked(cfg.showBoxModel);
            if (auto b = ui->ref<UI::Button>("btn-dock"))
                b->setText(cfg.dock == InspectorDock::Right ? "Bottom" : "Right");
            if (auto b = ui->ref<UI::Button>("btn-tree-hidden"))
                b->setChecked(cfg.showHiddenNodes);
            if (auto b = ui->ref<UI::Button>("btn-style-defaults"))
            {
                b->setChecked(cfg.showDefaultStyleProps);
                b->setText(cfg.showDefaultStyleProps ? "All" : "Diff");
            }
        }

        void startPicking()
        {
            picking = true;
            hoveredNode.reset();
            treeHoveredNode.reset();
            syncToolbarButtons();
        }

        void stopPicking()
        {
            picking = false;
            hoveredNode.reset();
            syncToolbarButtons();
        }

        void syncPanels(float dt)
        {
            if (!ui || !ui->root())
                return;

            if (dt > 0.0f && dt < 1.0f)
                smoothedDt = smoothedDt * 0.9f + dt * 0.1f;

            checkAndSyncTree();
            flushTreeView();

            checkAndSyncStyles();
            flushStyleViews();

            auto headerTarget = picking ? hoveredNode.lock() : treeHoveredNode.lock();
            if (!headerTarget)
                headerTarget = selectedNode.lock();

            if (headerTarget)
            {
                const Rect r = headerTarget->getRect();
                const BoxMetrics bm = computeBoxMetrics(*headerTarget, snap.viewport);
                const auto rules = headerTarget->getMatchingRules();

                ui->setTextRef("sel-id", formatNodeIdentity(*headerTarget));
                ui->setTextRef(
                    "sel-meta",
                    std::string(layoutTypeName(headerTarget->getEffectiveLayoutType())) +
                        " | " + formatFloat(r.width) + "x" + formatFloat(r.height) +
                        " @ (" + formatFloat(r.x) + ", " + formatFloat(r.y) + ")" +
                        " | " + formatStateFlags(*headerTarget) +
                        " | rules: " + std::to_string(rules.size()));

                std::ostringstream boxOs;
                boxOs << "content : " << formatFloat(bm.contentBox.width) << " x " << formatFloat(bm.contentBox.height) << "\n"
                      << "padding : " << formatFloat(bm.padding.top) << " " << formatFloat(bm.padding.right) << " "
                      << formatFloat(bm.padding.bottom) << " " << formatFloat(bm.padding.left) << "\n"
                      << "border  : " << formatFloat(bm.border.top) << " " << formatFloat(bm.border.right) << " "
                      << formatFloat(bm.border.bottom) << " " << formatFloat(bm.border.left) << "\n"
                      << "margin  : " << formatFloat(bm.margin.top) << " " << formatFloat(bm.margin.right) << " "
                      << formatFloat(bm.margin.bottom) << " " << formatFloat(bm.margin.left);
                ui->setTextRef("elem-box-summary", boxOs.str());
            }
            else
            {
                ui->setTextRef("sel-id", "No element selected");
                ui->setTextRef("sel-meta", "Click Pick or select a node in Elements.");
                ui->setTextRef("elem-box-summary", "-");
            }

            // Sync Styles tab live-edit toggles and counts against selectedNode
            auto sel = selectedNode.lock();
            if (auto b = ui->ref<UI::Button>("btn-edit-vis"))
                b->setChecked(sel && sel->isVisible());
            if (auto b = ui->ref<UI::Button>("btn-edit-en"))
                b->setChecked(sel && sel->getEnabled());
            if (auto b = ui->ref<UI::Button>("btn-sub-computed"))
                b->setText("Computed (" + std::to_string(styleProps.size()) + ")");
            if (auto b = ui->ref<UI::Button>("btn-sub-rules"))
                b->setText("Rules (" + std::to_string(matchedRules.size()) + ")");

            if (sel)
            {
                std::string footer = "Vars: " + std::to_string(sel->getStyle().customProps.size()) +
                                     " | Rules: " + std::to_string(matchedRules.size()) +
                                     " | Opacity: " + formatFloat(sel->getStyle().opacity);
                if (sel->hasActiveAnimations())
                    footer += " | Animating";
                ui->setTextRef("style-footer", footer);
            }
            else
            {
                ui->setTextRef("style-footer", "Select a node to inspect and edit styles.");
            }

            std::string treeSummary =
                "Rows: " + std::to_string(treeRows.size()) +
                " | Total: " + std::to_string(totalNodeCount) +
                " | Visible: " + std::to_string(visibleNodeCount);
            if (appCtx && !appCtx->activePortals.empty())
                treeSummary += " | Portals: " + std::to_string(appCtx->activePortals.size());
            ui->setTextRef("elem-tree-summary", treeSummary);

            if (appCtx)
            {
                const float fps = (smoothedDt > 1e-5f) ? (1.0f / smoothedDt) : 0.0f;
                const auto &rs = appCtx->renderStats;
                const auto ts = appCtx->textEngine.stats();
                std::ostringstream perfOs;
                perfOs << "FPS / frame : " << formatFloat(fps) << " FPS ("
                       << formatFloat(smoothedDt * 1000.0f) << " ms)\n"
                       << "Targets     : live=" << rs.liveTargets
                       << " created=" << rs.targetsCreated
                       << " destroyed=" << rs.targetsDestroyed << "\n"
                       << "Passes      : pushTarget=" << rs.pushTargetCalls
                       << " filterPasses=" << rs.filterPasses << "\n"
                       << "Text Atlas  : pages=" << ts.pageCount
                       << " glyphs=" << ts.cachedGlyphs
                       << " layoutCache=" << ts.layoutCacheSize;
                ui->setTextRef("perf-summary", perfOs.str());
            }
        }

        void drawOverlayForNode(IRenderer &r, const Layout &node)
        {
            const BoxMetrics bm = computeBoxMetrics(node, snap.viewport);
            if (bm.borderBox.width <= 0.0f && bm.borderBox.height <= 0.0f)
                return;

            if (!bm.margin.empty())
                r.fillBorder(bm.marginBox, bm.margin, Color{249, 115, 22, 85});
            if (!bm.border.empty())
                r.fillBorder(bm.borderBox, bm.border, Color{250, 204, 21, 120});
            if (!bm.padding.empty())
                r.fillBorder(bm.paddingBox, bm.padding, Color{34, 197, 94, 95});
            if (bm.contentBox.width > 0.0f && bm.contentBox.height > 0.0f)
                r.fillRect(bm.contentBox, Color{56, 189, 248, 70});

            r.strokeRect(bm.borderBox, 1.0f, Color{56, 189, 248, 230});

            if (cfg.showGridOverlay && node.getEffectiveLayoutType() == LayoutType::Grid)
            {
                for (const auto &ch : node.children)
                {
                    if (!ch || !ch->isVisible() || ch->isPortal())
                        continue;
                    const Rect cr = ch->getRect();
                    if (cr.width > 0.0f && cr.height > 0.0f)
                        r.strokeRect(cr, 1.0f, Color{168, 85, 247, 175});
                }
            }

            if (cfg.showDimensionsBadge)
            {
                const std::string label =
                    formatNodeIdentity(node) + "  " +
                    formatFloat(bm.borderBox.width) + "x" + formatFloat(bm.borderBox.height);

                TextMeasureSpec spec;
                spec.fontStack = FontStack{"inspector", "inter"};
                spec.fontSize = 11.0f;
                TextLayoutOptions opts;
                opts.wrap = false;
                const TextLayout tl = inspectorCtx.textEngine.layout(label, spec, opts);

                const float padX = 6.0f;
                const float padY = 3.0f;
                const float bw = tl.size.x + padX * 2.0f;
                const float bh = std::max(16.0f, tl.size.y + padY * 2.0f);

                float bx = bm.borderBox.x;
                float by = bm.borderBox.y - bh - 4.0f;
                if (by < 4.0f)
                    by = bm.borderBox.y + bm.borderBox.height + 4.0f;
                if (by + bh > snap.viewport.y - 4.0f)
                    by = std::max(4.0f, bm.borderBox.y + 4.0f);
                bx = std::clamp(bx, 4.0f, std::max(4.0f, snap.viewport.x - bw - 4.0f));

                const Rect badgeRect{bx, by, bw, bh};
                r.fillRoundedRect(badgeRect, 4.0f, Color{15, 23, 42, 235});
                r.strokeRoundedRect(badgeRect, 4.0f, 1.0f, Color{56, 189, 248, 220});

                const Rect textRect{bx + padX, by + padY, tl.size.x, bh - padY * 2.0f};
                inspectorCtx.textEngine.draw(
                    r, tl, textRect, Color{241, 245, 249, 255}, spec, Align::Start, label);
            }
        }
    };

    // ---- Public Inspector API ----

    Inspector::Inspector(InspectorConfig config)
        : impl_(std::make_unique<Impl>(config)) {}

    Inspector::~Inspector()
    {
        detach();
    }

    void Inspector::attach(UIContext &appCtx)
    {
        attach(appCtx, {});
    }

    void Inspector::attach(UIContext &appCtx, std::shared_ptr<Layout> explicitRoot)
    {
        detach();

        impl_->appCtx = &appCtx;
        impl_->explicitRoot = explicitRoot;
        impl_->realPlatform = appCtx.platform;
        impl_->realRenderer = appCtx.renderer;
        impl_->realAssets = appCtx.assets;

        impl_->appProxy.bind(impl_->realPlatform, &impl_->snap);
        impl_->inspectorProxy.bind(impl_->realPlatform, &impl_->snap);

        if (impl_->realPlatform)
            appCtx.platform = &impl_->appProxy;

        impl_->inspectorCtx.attachBackend(impl_->realRenderer, &impl_->inspectorProxy, impl_->realAssets);
        impl_->buildUi();

        impl_->attached = true;
        impl_->open = impl_->cfg.openOnAttach;
        impl_->initialExpandDone = false;
        impl_->treeModelDirty = true;
        impl_->styleModelDirty = true;
        impl_->rebuildTreeRows();
        impl_->rebuildStyleData();
    }

    void Inspector::detach()
    {
        if (!impl_ || !impl_->attached)
            return;

        if (impl_->appCtx && impl_->appCtx->platform == &impl_->appProxy)
            impl_->appCtx->platform = impl_->realPlatform;

        impl_->inspectorCtx.unmount();
        impl_->inspectorCtx.detachBackend();
        impl_->ui.reset();
        impl_->dockNode.reset();
        impl_->resizeHandle.reset();
        impl_->treeView.reset();
        impl_->searchInput.reset();
        impl_->stylePropsView.reset();
        impl_->styleComputedPane.reset();
        impl_->styleRulesPane.reset();
        impl_->styleRulesList.reset();
        impl_->styleSearchInput.reset();
        impl_->styleEditInput.reset();
        impl_->classEditInput.reset();
        impl_->styleEditStatus.reset();
        impl_->selectedNode.reset();
        impl_->hoveredNode.reset();
        impl_->treeHoveredNode.reset();
        impl_->explicitRoot.reset();
        impl_->expandedNodes.clear();
        impl_->treeRows.clear();
        impl_->materializedTreeRows.clear();
        impl_->styleProps.clear();
        impl_->matchedRules.clear();
        impl_->searchQuery.clear();
        impl_->searchQueryLower.clear();
        impl_->styleSearchQuery.clear();
        impl_->styleSearchLower.clear();

        impl_->appCtx = nullptr;
        impl_->realPlatform = nullptr;
        impl_->realRenderer = nullptr;
        impl_->realAssets = nullptr;
        impl_->lastRootPtr = nullptr;
        impl_->lastStructFingerprint = 0;
        impl_->lastMetaFingerprint = 0;
        impl_->lastStyleTargetPtr = nullptr;
        impl_->lastStyleMetaFp = 0;
        impl_->initialExpandDone = false;
        impl_->treeModelDirty = true;
        impl_->treeViewDirty = true;
        impl_->styleModelDirty = true;
        impl_->stylePropsViewDirty = true;
        impl_->styleRulesViewDirty = true;
        impl_->pendingScrollRow = -1;
        impl_->attached = false;
        impl_->picking = false;
        impl_->resizing = false;
        impl_->wantsCapturePointer = false;
        impl_->wantsCaptureKeyboard = false;
    }

    bool Inspector::isAttached() const noexcept
    {
        return impl_ && impl_->attached;
    }

    void Inspector::loadFont(std::string_view regularPath, std::string_view boldPath)
    {
        if (!impl_)
            return;
        auto regular = impl_->inspectorCtx.loadFont("inspector", regularPath);
        if (regular.valid())
            impl_->inspectorCtx.setDefaultFont(regular);
        if (!boldPath.empty())
            impl_->inspectorCtx.loadFont("inspector-bold", boldPath);
    }

    void Inspector::loadFontFromMemory(const void *data, size_t size)
    {
        if (!impl_)
            return;
        auto regular = impl_->inspectorCtx.loadFontFromMemory("inspector", data, size);
        if (regular.valid())
            impl_->inspectorCtx.setDefaultFont(regular);
    }

    void Inspector::update(float dt)
    {
        if (!impl_ || !impl_->attached || !impl_->appCtx)
            return;

        if (impl_->appCtx->renderer != impl_->realRenderer)
        {
            impl_->realRenderer = impl_->appCtx->renderer;
            impl_->realAssets = impl_->appCtx->assets;
            impl_->inspectorCtx.attachBackend(impl_->realRenderer, &impl_->inspectorProxy, impl_->realAssets);
        }

        if (impl_->realPlatform)
        {
            impl_->snap.viewport = impl_->realPlatform->viewportSize();
            impl_->snap.safeArea = impl_->realPlatform->safeArea();
            impl_->snap.pointer = impl_->realPlatform->pointer();
            impl_->snap.modifiers = impl_->realPlatform->modifiers();
            impl_->snap.inputEvents = impl_->realPlatform->pollInputEvents();
            impl_->snap.time = impl_->realPlatform->time();
            impl_->snap.dpiScale = impl_->realPlatform->dpiScale();
        }
        else
        {
            impl_->snap.viewport = impl_->appCtx->viewport;
            impl_->snap.dpiScale = impl_->appCtx->dpiScale;
            impl_->snap.time += dt;
        }

        if (!impl_->open && !impl_->picking)
        {
            impl_->wantsCapturePointer = false;
            impl_->wantsCaptureKeyboard = false;
            impl_->treeHoveredNode.reset();
            impl_->appProxy.setMasks(false, false, true, true);
            impl_->inspectorProxy.setMasks(true, true, false, false);
            return;
        }

        const bool wasPicking = impl_->picking;
        const bool appHasCapture = !impl_->appCtx->pointerCapture.expired();
        const auto &leftBtn = impl_->snap.pointer[MouseButton::Left];
        const auto &rightBtn = impl_->snap.pointer[MouseButton::Right];

        // 1. Handle dock resize handle drag
        if (impl_->resizing)
        {
            if (!leftBtn.down || leftBtn.released)
            {
                impl_->resizing = false;
            }
            else
            {
                if (impl_->cfg.dock == InspectorDock::Right)
                    impl_->panelSize = impl_->snap.viewport.x - impl_->snap.pointer.pos.x;
                else
                    impl_->panelSize = impl_->snap.viewport.y - impl_->snap.pointer.pos.y;
                impl_->applyDockLayout();
            }
        }
        else if (impl_->open && !wasPicking && !appHasCapture &&
                 leftBtn.pressed && impl_->resizeHandle &&
                 impl_->resizeHandle->getRect().contains(impl_->snap.pointer.pos))
        {
            impl_->resizing = true;
        }

        // 2. Keep dock clamped on viewport resize
        impl_->applyDockLayout();

        // 3. Determine pointer hit over the Inspector UI
        auto inspRoot = impl_->ui ? impl_->ui->root() : nullptr;
        const bool pointerOverInspector =
            impl_->open &&
            (impl_->resizing ||
             !impl_->inspectorCtx.pointerCapture.expired() ||
             (inspRoot && inspRoot->hitTest(impl_->snap.pointer.pos, false, nullptr) != nullptr));

        if (!pointerOverInspector)
            impl_->treeHoveredNode.reset();

        // 4. Advance Inspector UI when open
        if (impl_->open)
        {
            const bool maskInspPtr = (appHasCapture && !wasPicking && !impl_->resizing) ||
                                     (wasPicking && !pointerOverInspector);
            const bool maskInspKeys = wasPicking;
            const bool allowInspCursor = pointerOverInspector && !wasPicking;
            const bool allowInspIme = !impl_->inspectorCtx.focusedNode.expired();

            impl_->inspectorProxy.setMasks(maskInspPtr, maskInspKeys, allowInspCursor, allowInspIme);
            impl_->syncPanels(dt);
            impl_->inspectorCtx.runFrame(dt);

            if (impl_->treeModelDirty)
                impl_->rebuildTreeRows();
            if (impl_->styleModelDirty)
                impl_->rebuildStyleData();
        }

        // 5. Handle Element Picker when active at the start of this frame
        if (wasPicking)
        {
            bool escapePressed = false;
            for (int k : impl_->snap.inputEvents.keys)
            {
                if (k == Key::Escape)
                {
                    escapePressed = true;
                    break;
                }
            }

            if (escapePressed || rightBtn.pressed)
            {
                impl_->stopPicking();
            }
            else if (!pointerOverInspector)
            {
                if (Layout *appRoot = impl_->resolveAppRoot())
                    impl_->hoveredNode = pickNodeAt(*impl_->appCtx, *appRoot, impl_->snap.pointer.pos);
                else
                    impl_->hoveredNode.reset();

                if (leftBtn.pressed)
                {
                    if (auto picked = impl_->hoveredNode.lock())
                    {
                        impl_->selectedNode = picked;
                        impl_->revealNode(picked);
                        impl_->styleModelDirty = true;
                    }
                    impl_->stopPicking();
                    impl_->open = true;
                    impl_->syncPanels(dt);
                }
            }
            else
            {
                impl_->hoveredNode.reset();
            }
        }

        // 6. Configure input/cursor/IME routing to the inspected app
        const bool capturePtr =
            (!appHasCapture || wasPicking || impl_->resizing) &&
            (wasPicking || impl_->picking || pointerOverInspector);
        const bool captureKeys =
            wasPicking || impl_->picking || !impl_->inspectorCtx.focusedNode.expired();

        impl_->wantsCapturePointer = capturePtr;
        impl_->wantsCaptureKeyboard = captureKeys;

        impl_->appProxy.setMasks(capturePtr, captureKeys, !capturePtr, !captureKeys);

        if ((wasPicking || impl_->picking) && impl_->realPlatform)
        {
            impl_->realPlatform->setCursor(CursorShape::Crosshair);
        }
        else if (impl_->resizing && impl_->realPlatform)
        {
            impl_->realPlatform->setCursor(
                impl_->cfg.dock == InspectorDock::Right ? CursorShape::ResizeEW : CursorShape::ResizeNS);
        }
    }

    void Inspector::render()
    {
        if (!impl_ || !impl_->attached || !impl_->realRenderer)
            return;
        if (!impl_->open && !impl_->picking)
            return;

        IRenderer &r = *impl_->realRenderer;
        r.setDpiScale(impl_->snap.dpiScale);
        r.beginFrame();

        // 1. Box-model overlay over the inspected app
        if (impl_->cfg.showBoxModel || impl_->picking)
        {
            auto target = impl_->picking ? impl_->hoveredNode.lock() : impl_->treeHoveredNode.lock();
            if (!target && !impl_->picking)
                target = impl_->selectedNode.lock();
            if (target && target->isVisible())
                impl_->drawOverlayForNode(r, *target);
        }

        // 2. Docked DevTools UI
        if (impl_->open)
        {
            if (auto root = impl_->ui ? impl_->ui->root() : nullptr)
                root->draw(1.0f);
            impl_->inspectorCtx.endFrame();
        }

        r.endFrame();
    }

    void Inspector::open()
    {
        if (!impl_)
            return;
        impl_->open = true;
        impl_->treeModelDirty = true;
        impl_->styleModelDirty = true;
        impl_->syncToolbarButtons();
    }

    void Inspector::close()
    {
        if (!impl_)
            return;
        impl_->open = false;
        impl_->picking = false;
        impl_->resizing = false;
        impl_->treeHoveredNode.reset();
        impl_->syncToolbarButtons();
    }

    void Inspector::toggle()
    {
        if (isOpen())
            close();
        else
            open();
    }

    bool Inspector::isOpen() const noexcept
    {
        return impl_ && impl_->open;
    }

    void Inspector::setDock(InspectorDock dock)
    {
        if (!impl_)
            return;
        impl_->cfg.dock = dock;
        impl_->applyDockLayout();
        impl_->syncToolbarButtons();
    }

    InspectorDock Inspector::dock() const noexcept
    {
        return impl_ ? impl_->cfg.dock : InspectorDock::Right;
    }

    void Inspector::setPanelSize(float px)
    {
        if (!impl_)
            return;
        impl_->panelSize = px;
        impl_->applyDockLayout();
    }

    float Inspector::panelSize() const noexcept
    {
        return impl_ ? impl_->panelSize : 0.0f;
    }

    void Inspector::startPicking()
    {
        if (impl_)
            impl_->startPicking();
    }

    void Inspector::stopPicking()
    {
        if (impl_)
            impl_->stopPicking();
    }

    bool Inspector::isPicking() const noexcept
    {
        return impl_ && impl_->picking;
    }

    void Inspector::selectNode(const std::shared_ptr<Layout> &node)
    {
        if (!impl_)
            return;
        impl_->selectedNode = node;
        if (node)
            impl_->revealNode(node);
        else
            impl_->syncTreeRowSelectionInPlace();
        impl_->styleModelDirty = true;
        impl_->rebuildStyleData();
    }

    void Inspector::clearSelection()
    {
        if (!impl_)
            return;
        impl_->selectedNode.reset();
        impl_->syncTreeRowSelectionInPlace();
        impl_->styleModelDirty = true;
        impl_->rebuildStyleData();
    }

    std::shared_ptr<Layout> Inspector::selectedNode() const
    {
        return impl_ ? impl_->selectedNode.lock() : nullptr;
    }

    std::shared_ptr<Layout> Inspector::hoveredNode() const
    {
        if (!impl_)
            return nullptr;
        return impl_->picking ? impl_->hoveredNode.lock() : impl_->treeHoveredNode.lock();
    }

    void Inspector::setShowBoxModel(bool show)
    {
        if (!impl_)
            return;
        impl_->cfg.showBoxModel = show;
        impl_->syncToolbarButtons();
    }

    bool Inspector::showBoxModel() const noexcept
    {
        return impl_ && impl_->cfg.showBoxModel;
    }

    void Inspector::setShowGridOverlay(bool show)
    {
        if (impl_)
            impl_->cfg.showGridOverlay = show;
    }

    bool Inspector::showGridOverlay() const noexcept
    {
        return impl_ && impl_->cfg.showGridOverlay;
    }

    void Inspector::setTreeSearchFilter(std::string_view query)
    {
        if (impl_)
            impl_->setSearchFilter(query, /*syncWidget=*/true);
    }

    std::string_view Inspector::treeSearchFilter() const noexcept
    {
        return impl_ ? std::string_view(impl_->searchQuery) : std::string_view{};
    }

    void Inspector::setShowHiddenNodes(bool show)
    {
        if (!impl_ || impl_->cfg.showHiddenNodes == show)
            return;
        impl_->cfg.showHiddenNodes = show;
        impl_->treeModelDirty = true;
        impl_->rebuildTreeRows();
        impl_->syncToolbarButtons();
    }

    bool Inspector::showHiddenNodes() const noexcept
    {
        return impl_ ? impl_->cfg.showHiddenNodes : false;
    }

    void Inspector::expandAllTreeNodes()
    {
        if (impl_)
            impl_->expandAll();
    }

    void Inspector::collapseAllTreeNodes()
    {
        if (impl_)
            impl_->collapseAll();
    }

    void Inspector::setTreeNodeExpanded(const Layout *node, bool expanded)
    {
        if (impl_)
            impl_->setNodeExpanded(node, expanded);
    }

    bool Inspector::isTreeNodeExpanded(const Layout *node) const
    {
        return impl_ && impl_->isNodeExpanded(node);
    }

    void Inspector::revealNodeInTree(const std::shared_ptr<Layout> &node)
    {
        if (impl_)
            impl_->revealNode(node);
    }

    size_t Inspector::visibleTreeRowCount() const noexcept
    {
        return impl_ ? impl_->treeRows.size() : 0u;
    }

    std::shared_ptr<Layout> Inspector::visibleTreeRowNode(size_t index) const
    {
        if (!impl_ || index >= impl_->treeRows.size())
            return nullptr;
        return impl_->treeRows[index].node.lock();
    }

    void Inspector::setStyleSearchFilter(std::string_view query)
    {
        if (impl_)
            impl_->setStyleFilter(query, /*syncWidget=*/true);
    }

    std::string_view Inspector::styleSearchFilter() const noexcept
    {
        return impl_ ? std::string_view(impl_->styleSearchQuery) : std::string_view{};
    }

    void Inspector::setShowDefaultStyleProps(bool show)
    {
        if (!impl_ || impl_->cfg.showDefaultStyleProps == show)
            return;
        impl_->cfg.showDefaultStyleProps = show;
        impl_->styleModelDirty = true;
        impl_->rebuildStyleData();
        impl_->syncToolbarButtons();
    }

    bool Inspector::showDefaultStyleProps() const noexcept
    {
        return impl_ && impl_->cfg.showDefaultStyleProps;
    }

    const std::vector<InspectedStyleProp> &Inspector::inspectedStyleProps() const noexcept
    {
        return impl_->styleProps;
    }

    const std::vector<InspectedMatchedRule> &Inspector::inspectedMatchedRules() const noexcept
    {
        return impl_->matchedRules;
    }

    bool Inspector::applyInlineStyle(std::string_view zstyleDecls, std::string *errorOut)
    {
        return impl_ && impl_->applyInlineStyleDecls(zstyleDecls, errorOut);
    }

    bool Inspector::clearInlineStyleProp(std::string_view propName)
    {
        return impl_ && impl_->clearInlineProp(propName);
    }

    bool Inspector::toggleSelectedVisible()
    {
        return impl_ && impl_->toggleVisible();
    }

    bool Inspector::toggleSelectedEnabled()
    {
        return impl_ && impl_->toggleEnabled();
    }

    bool Inspector::setSelectedOpacity(float opacity)
    {
        return impl_ && impl_->setOpacity(opacity);
    }

    bool Inspector::addClassToSelected(std::string_view className)
    {
        return impl_ && impl_->addClass(className);
    }

    bool Inspector::removeClassFromSelected(std::string_view className)
    {
        return impl_ && impl_->removeClass(className);
    }

    bool Inspector::wantsCapturePointer() const noexcept
    {
        return impl_ && impl_->wantsCapturePointer;
    }

    bool Inspector::wantsCaptureKeyboard() const noexcept
    {
        return impl_ && impl_->wantsCaptureKeyboard;
    }

    UIContext &Inspector::inspectorContext() noexcept
    {
        return impl_->inspectorCtx;
    }

    const InspectorConfig &Inspector::config() const noexcept
    {
        return impl_->cfg;
    }

} // namespace ZenitUI