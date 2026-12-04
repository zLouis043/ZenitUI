#include "Layout.hpp"
#include "Debug.hpp"

namespace ZenitUI
{

    void Anim::syncRefs(std::vector<ActiveCssAnimation> &anims,
                        const std::vector<AnimationRef> &refs,
                        double now)
    {
        anims.erase(
            std::remove_if(anims.begin(), anims.end(),
                           [&](const ActiveCssAnimation &a)
                           {
                               for (const auto &r : refs)
                                   if (r.name == a.name)
                                       return false;
                               return true;
                           }),
            anims.end());

        for (const auto &r : refs)
        {
            bool found = false;
            for (auto &a : anims)
            {
                if (a.name == r.name)
                {
                    a.duration = r.duration;
                    a.delay = r.delay;
                    a.iterations = r.iterations;
                    a.alternate = r.alternate;
                    a.fillForwards = r.fillForwards;
                    a.ease = r.ease;
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                ActiveCssAnimation a;
                a.name = r.name;
                a.startTime = now;
                a.duration = r.duration;
                a.delay = r.delay;
                a.iterations = r.iterations;
                a.alternate = r.alternate;
                a.fillForwards = r.fillForwards;
                a.ease = r.ease;
                anims.push_back(std::move(a));
            }
        }
    }

    void Anim::tickIncremental(std::vector<ActiveCssAnimation> &anims, float dt, const Theme &theme)
    {
        for (auto &anim : anims)
        {
            if (anim.finished)
                continue;
            anim.elapsed += dt;
            auto it = theme.keyframes.find(anim.name);
            if (it == theme.keyframes.end())
            {
                anim.finished = true;
                continue;
            }
            bool fin = false;
            (void)sampleActiveCached(anim, fin);
            if (fin)
                anim.finished = true;
        }

        anims.erase(
            std::remove_if(anims.begin(), anims.end(),
                           [](const ActiveCssAnimation &a)
                           { return a.finished && !a.fillForwards; }),
            anims.end());
    }

    void Anim::tickAbsolute(std::vector<ActiveCssAnimation> &anims, double now, const Theme &theme)
    {
        for (auto &anim : anims)
        {
            if (anim.finished)
                continue;
            anim.elapsed = (float)(now - anim.startTime);
            auto it = theme.keyframes.find(anim.name);
            if (it == theme.keyframes.end())
            {
                anim.finished = true;
                continue;
            }
            bool fin = false;
            (void)sampleActiveCached(anim, fin);
            if (fin)
                anim.finished = true;
        }

        anims.erase(
            std::remove_if(anims.begin(), anims.end(),
                           [](const ActiveCssAnimation &a)
                           { return a.finished && !a.fillForwards; }),
            anims.end());
    }

    void Anim::overlayCssStyle(Style &out, const std::vector<ActiveCssAnimation> &anims, const Theme &theme)
    {
        for (const auto &anim : anims)
        {
            auto it = theme.keyframes.find(anim.name);
            if (it == theme.keyframes.end())
                continue;
            bool fin = false;
            float localT = sampleActiveCached(anim, fin);
            if (fin && !anim.fillForwards)
                continue;
            Style frame = evaluateKeyframes(it->second, localT, anim.ease);
            out.overlay(frame);
        }
    }

    void Anim::overlayCssComputed(ComputedStyle &out, const std::vector<ActiveCssAnimation> &anims, const Theme &theme)
    {
        for (const auto &anim : anims)
        {
            auto it = theme.keyframes.find(anim.name);
            if (it == theme.keyframes.end())
                continue;
            bool fin = false;
            float localT = sampleActiveCached(anim, fin);
            if (fin && !anim.fillForwards)
                continue;
            Style frame = evaluateKeyframes(it->second, localT, anim.ease);
            overlayComputed(out, frame);
        }
    }

    void AnimationPlayer::play(Layout &node, const std::string &name, bool playReverse)
    {
        (void)node;
        if (!state_)
            return;
        auto it = state_->imperative.find(name);
        if (it == state_->imperative.end())
            return;

        auto &state = it->second;
        state.reverse = playReverse;
        state.playing = 1;

        if (!state.reverse && state.elapsed >= state.anim->duration)
            state.elapsed = 0.0f;
        else if (state.reverse && state.elapsed <= 0.0f)
            state.elapsed = state.anim->duration;

        state.delayElapsed = state.anim->delay;
    }

    bool AnimationPlayer::hasActive(const Layout &node) const
    {
        if (hasActiveLocal())
            return true;
        for (const auto &c : node.children)
            if (c->hasActiveAnimations())
                return true;
        return false;
    }

    bool AnimationPlayer::tickImperative(Layout &node, float dt)
    {
        if (!state_ || state_->imperative.empty())
            return false;

        bool localBlocks = false;
        for (auto &[n, s] : state_->imperative)
        {
            if (!s.playing)
                continue;

            if (s.anim->blocksInput)
                localBlocks = true;

            if (s.delayElapsed > 0.0f)
            {
                s.delayElapsed -= dt;
                continue;
            }

            s.elapsed += (s.reverse ? -dt : dt);
            bool justFinished = false;

            if (s.elapsed <= 0.0f)
            {
                s.elapsed = 0.0f;
                s.playing = false;
            }
            if (s.elapsed >= s.anim->duration)
            {
                s.elapsed = s.anim->duration;
                if (s.playing && !s.reverse)
                    justFinished = true;
                s.playing = false;
            }

            float t = (s.anim->duration > 0.0f) ? (s.elapsed / s.anim->duration) : 1.0f;
            for (auto &track : s.anim->tracks)
                track->apply(t, &node);

            node.internal_.pendingTransition = 1;

            if (justFinished)
            {
                auto cb = s.anim->onFinished;
                if (cb)
                    cb();
            }
        }

        return localBlocks;
    }

    void AnimationPlayer::syncCss(Layout &node)
    {
        const auto &refs = node.style_.effectiveTargetStyle().animations;
        if (refs.empty() && (!state_ || state_->css.empty()))
            return;
        auto *ctx = node.context();
        Anim::syncRefs(ensureState().css, refs, ctx ? ctx->time : 0.0);
    }

    void AnimationPlayer::tickCss(Layout &node, float dt)
    {
        if (!state_ || state_->css.empty())
            return;
        Anim::tickIncremental(state_->css, dt, node.theme());
    }

    void AnimationPlayer::applyCssToPart(Layout &node, const std::string &partName, Style &out)
    {
        const bool hasRefs = out.animations.is_set && !out.animations.value.empty();
        if (!hasRefs && (!state_ || state_->parts.find(partName) == state_->parts.end()))
            return;

        static const std::vector<AnimationRef> kEmptyRefs;
        const std::vector<AnimationRef> &refs = hasRefs
                                                    ? out.animations.value.asVector()
                                                    : kEmptyRefs;

        auto &anims = ensureState().parts[partName];
        auto *ctx = node.context();
        const double now = ctx ? ctx->time : 0.0;
        const auto &activeTheme = node.theme();

        Anim::syncRefs(anims, refs, now);
        Anim::tickAbsolute(anims, now, activeTheme);
        Anim::overlayCssStyle(out, anims, activeTheme);
    }

} // namespace ZenitUI