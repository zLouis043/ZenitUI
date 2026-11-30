#pragma once

/**
 * \file StyleResolver.hpp
 * \brief Per-node style resolution, state transitions and per-part animations.
 *
 * A `StyleResolver` lives inside every `Layout` (as `style_`). Cold storage
 * (inline overrides, transition buffers, theme cache, part transitions, and
 * inheritance snapshots) is allocated lazily via `std::unique_ptr` so idle and
 * leaf nodes keep a minimal memory footprint.
 */

#include "Common.hpp"
#include "CoreTypes.hpp"
#include "UIEnums.hpp"
#include "Style.hpp"
#include "Theme.hpp"
#include "AnimPrimitives.hpp"
#include "StyleAttr.hpp"

#include <memory>

namespace ZenitUI
{
    /** \addtogroup grp_zstyle
     *  @{
     */

    class Layout;

    /**
     * \struct StyleResolver
     * \brief Resolves, caches, and transitions the style of a single node.
     */
    struct StyleResolver
    {
        /** \brief Inline style overrides for interaction states (allocated lazily). */
        struct InlineStateStyles
        {
            Style hover;    ///< Applied when the node is hovered or pressed.
            Style pressed;  ///< Applied on top of `hover` when pressed.
            Style disabled; ///< Applied instead of state overlays when `enabled == false`.
            Style focus;    ///< Applied when the node has keyboard focus.
            Style checked;  ///< Applied when the node is in the `:checked` state.
        };

        /** \brief Active state-transition buffers (allocated only while transitioning). */
        struct TransitionState
        {
            ComputedStyle start;   ///< Style snapshot at `timer == 0`.
            ComputedStyle target;  ///< Style the transition is heading toward.
            uint64_t dirtyMask{0}; ///< Bit per property, 1 = currently transitioning.
            float timer{1.0f};     ///< Normalized `[0, 1]`; 1 means "settled".
        };

        /** \brief Cached theme-only resolution result before inline overlays. */
        struct ThemeCache
        {
            ComputedStyle style;
            uint64_t key{0};
            bool valid{false};
            bool alignItemsSet{false};
            bool itemsHSet{false};
            bool itemsVSet{false};
        };

        /**
         * \struct PartTransition
         * \brief Independent transition state for one pseudo-element (`::part`).
         */
        struct PartTransition
        {
            bool initialized{false};
            Style target;
            Style current;
            double startTime{0.0};
            float duration{0.0f};
            TransitionFunction ease{TransitionFunction::Linear};
            bool active{false};
        };

        /**
         * \struct InheritedSnapshot
         * \brief Last-seen inherited values on container nodes with children.
         */
        struct InheritedSnapshot
        {
            bool hovered{false};
            bool pressed{false};
            bool focused{false};
            bool enabled{true};
            bool checked{false};
            FontStack font;
            Value fontSize;
            Color color;
            Value letterSpacing;
            Align textAlign{Align::Auto};
            CursorShape cursor{CursorShape::Auto};
            TextDirection dir{TextDirection::Auto};
            std::unordered_map<std::string, std::string> customProps;
        };

        // ---- Hot inline state ----
        ComputedStyle currentStyle;          ///< The value consumed by layout and render.
        UIState currentState{UIState::Idle}; ///< Last observed interaction state.

        // ---- Lazy inline style inputs ----
        Style &ensureInlineDefaults()
        {
            if (!inlineDefaults_)
                inlineDefaults_ = std::make_unique<Style>();
            return *inlineDefaults_;
        }
        Style &ensureInlineBase()
        {
            if (!inlineBase_)
                inlineBase_ = std::make_unique<Style>();
            return *inlineBase_;
        }
        InlineStateStyles &ensureInlineStates()
        {
            if (!inlineStates_)
                inlineStates_ = std::make_unique<InlineStateStyles>();
            return *inlineStates_;
        }

        const Style *inlineDefaultsPtr() const noexcept { return inlineDefaults_.get(); }
        const Style *inlineBasePtr() const noexcept { return inlineBase_.get(); }
        const InlineStateStyles *inlineStatesPtr() const noexcept { return inlineStates_.get(); }

        // ---- Transition state queries ----

        /** \brief Return the active transition target, or `currentStyle` when settled. */
        const ComputedStyle &effectiveTargetStyle() const noexcept
        {
            return transition_ ? transition_->target : currentStyle;
        }

        /** \brief `true` while a property transition is actively interpolating. */
        bool isTransitioning() const noexcept
        {
            return transition_ && transition_->timer < 1.0f;
        }

        /** \brief Normalized transition progress in `[0, 1]` (`1.0f` when settled). */
        float transitionProgress() const noexcept
        {
            return transition_ ? transition_->timer : 1.0f;
        }

        /** \brief Resolve and snap `currentStyle` immediately, clearing any transition buffer. */
        void initImmediate(Layout &node);

        /** \brief Reset the transition timer to `0` and snapshot `currentStyle` as start. */
        void restartTransition();

        /**
         * \brief Compute the fully resolved `ComputedStyle` for \p node.
         */
        ComputedStyle resolveFor(Layout &node);

        /**
         * \brief Resolve the style for pseudo-element \p partName on \p node.
         */
        Style partFor(Layout &node, const std::string &partName);

        /**
         * \brief Start a transition from the current style to \p newState's style.
         */
        void beginStateTransition(Layout &node, UIState newState);

        /**
         * \brief Re-resolve the target style after a theme or ancestor change.
         */
        void resolvePendingTransition(Layout &node, bool instant = false);

        /**
         * \brief Advance the state transition by \p dt seconds.
         * \param node Unused today; reserved for future per-node easing.
         * \param dt   Frame delta in seconds.
         */
        void tick(Layout &node, float dt);

        /**
         * \brief Propagate inherited property changes to children.
         */
        void propagateInheritance(Layout &node);

        /** \brief Invalidate the theme style cache; called on selector/inline changes. */
        void invalidateCache() noexcept
        {
            if (themeCache_)
                themeCache_->valid = false;
        }

    private:
        std::unique_ptr<Style> inlineDefaults_;
        std::unique_ptr<Style> inlineBase_;
        std::unique_ptr<InlineStateStyles> inlineStates_;
        std::unique_ptr<TransitionState> transition_;
        std::unique_ptr<ThemeCache> themeCache_;
        std::unique_ptr<std::unordered_map<std::string, PartTransition>> partTransitions_;
        std::unique_ptr<InheritedSnapshot> lastInherited_;

        void applyInlineOverlays(const Layout &node, ComputedStyle &result) const;

        void deriveAlignAliases(Layout &node,
                                const Style *inlineBase,
                                bool alignItemsSet, bool itemsHSet, bool itemsVSet,
                                Align styleItemsH, Align styleItemsV,
                                ComputedStyle &result);
    };
    /** @} */
} // namespace ZenitUI