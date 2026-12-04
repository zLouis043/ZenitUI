#pragma once

/**
 * \file AnimationPlayer.hpp
 * \brief Per-node owner of imperative and CSS animation state.
 *
 * Every `Layout` embeds one `AnimationPlayer` (as `anim_`). It is
 * responsible for:
 *
 *  - Advancing imperative animations (`tickImperative`).
 *  - Keeping the CSS animation list in sync with the node's target style
 *    (`syncCss`, driven by `Style::animations`).
 *  - Advancing CSS animations (`tickCss`).
 *  - Sampling CSS animations onto a style at draw time
 *    (`overlayCssStyle`, `overlayCssComputed`).
 *  - Managing per-pseudo-element animations (`applyCssToPart`), which use
 *    wall-clock time (`UIContext::time`) instead of a per-frame delta.
 *
 * The `Anim` namespace in `AnimationPlayer.cpp` holds the free functions
 * that mutate `ActiveCssAnimation` lists; this header only declares them.
 * The `AnimationPlayer` struct itself is the stateful facade.
 */

#include "Common.hpp"
#include "CoreTypes.hpp"
#include "Style.hpp"
#include "AnimPrimitives.hpp"
#include "Theme.hpp"

namespace ZenitUI
{
    /** \addtogroup grp_anim
     *  @{
     */

    class Layout;
    class Theme;

    /** \brief Internal helpers; called from `AnimationPlayer` and from `Layout::draw`. */
    namespace Anim
    {
        /**
         * \brief Synchronize the active-animation list with a new set of references.
         *
         * Removes entries whose `name` is no longer in \p refs, updates
         * parameters on entries that are still referenced, and creates new
         * entries (starting at \p now) for names that were just added.
         */
        void syncRefs(std::vector<ActiveCssAnimation> &anims,
                      const std::vector<AnimationRef> &refs,
                      double now);

        /** \brief Advance active CSS animations incrementally by \p dt seconds. */
		void tickIncremental(std::vector<ActiveCssAnimation> &anims, float dt, const Theme &theme);

		/** \brief Update active CSS animations against absolute timestamp \p now. */
		void tickAbsolute(std::vector<ActiveCssAnimation> &anims, double now, const Theme &theme);

		/** \brief Overlay active CSS keyframe frames onto a sparse `Style`. */
		void overlayCssStyle(Style &out, const std::vector<ActiveCssAnimation> &anims, const Theme &theme);

		/** \brief Overlay active CSS keyframe frames onto a `ComputedStyle`. */
		void overlayCssComputed(ComputedStyle &out, const std::vector<ActiveCssAnimation> &anims, const Theme &theme);
	}

    /**
     * \struct AnimationPlayer
     * \brief Per-node animation state and operations.
     *
     * Fields are public by design: `Layout` and `Render.cpp` read and write
     * them directly in hot paths.
     */
    struct AnimationPlayer
    {

        struct State
        {
            // ---- Imperative animations ----
            std::unordered_map<std::string, AnimState> imperative;
            // ---- CSS animations (main node) ----
            std::vector<ActiveCssAnimation> css;
            // ---- CSS animations (per-part) ----
            std::unordered_map<std::string, std::vector<ActiveCssAnimation>> parts;
        };

        void addImperative(const std::string &name, std::shared_ptr<UIAnimation> anim)
        {
            ensureState().imperative[name] = {std::move(anim), 0.0f, 0.0f, false, false};
        }

        /**
         * \brief Start (or restart) the imperative animation named \p name.
         */
        void play(Layout &node, const std::string &name, bool reverse);

        /**
         * \brief `true` if this node or any descendant has an active animation.
         */
        bool hasActive(const Layout &node) const;

        /**
         * \brief Advance imperative animations by \p dt seconds.
         *
         * \return `true` if any active animation has `blocksInput` set.
         */
        bool tickImperative(Layout &node, float dt);

        void addCss(const std::string &name, double startTime)
        {
            auto &css = ensureState().css;
            for (auto &a : css)
                if (a.name == name)
                    return;
            ActiveCssAnimation a;
            a.name = name;
            a.startTime = startTime;
            css.push_back(std::move(a));
        }

        void stopCss(const std::string &name)
        {
            if (!state_)
                return;
            for (auto &a : state_->css)
                if (a.name == name)
                    a.finished = true;
        }

        bool hasCss() const noexcept { return state_ && !state_->css.empty(); }

        void overlayCssComputed(ComputedStyle &out, const Theme &theme) const
        {
            if (state_ && !state_->css.empty())
                Anim::overlayCssComputed(out, state_->css, theme);
        }

        /**
         * \brief Sync `css` with `node.style_.targetStyle.animations`.
         */
        void syncCss(Layout &node);

        /** \brief Advance CSS animations by \p dt seconds. */
        void tickCss(Layout &node, float dt);

        /**
         * \brief Resolve and overlay CSS animations for pseudo-element \p partName.
         */
        void applyCssToPart(Layout &node, const std::string &partName, Style &out);

        /**
         * \brief `true` if any part is currently animating.
         */
        bool hasActivePartAnims() const
        {
            if (!state_)
                return false;
            for (const auto &[n, v] : state_->parts)
                if (!v.empty())
                    return true;
            return false;
        }

        /**
         * \brief `true` if this node itself (not descendants) has any active animation.
         */
        bool hasActiveLocal() const
        {
            if (!state_)
                return false;
            for (const auto &[n, s] : state_->imperative)
                if (s.playing)
                    return true;
            if (!state_->css.empty())
                return true;
            for (const auto &[pn, v] : state_->parts)
                if (!v.empty())
                    return true;
            return false;
        }

        /**
         * \brief `true` if any imperative animation is currently playing.
         */
        bool hasActiveImperative() const
        {
            if (!state_)
                return false;
            for (const auto &[n, s] : state_->imperative)
                if (s.playing)
                    return true;
            return false;
        }
    private:
        std::unique_ptr<State> state_;

        State &ensureState()
        {
            if (!state_)
                state_ = std::make_unique<State>();
            return *state_;
        }
    };
    static_assert(sizeof(AnimationPlayer) == sizeof(void *), "AnimationPlayer must remain pointer-sized");
    /** @} */
} // namespace ZenitUI