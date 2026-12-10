#pragma once

#include "IRenderer.hpp"
#include <vector>

namespace ZenitUI
{
    /** \addtogroup grp_core
     *  @{
     */

    /**
     * \class TargetPool
     * \brief Shared, bucket-sized render-target pool owned by `UIContext` (§4.9 Step c).
     */
    class TargetPool
    {
    public:
        static constexpr int BUCKET_SIZE = 64;
        static constexpr int MAX_DIM = 4096;

        static int bucketDim(int v)
        {
            int rounded = ((v + BUCKET_SIZE - 1) / BUCKET_SIZE) * BUCKET_SIZE;
            return rounded < MAX_DIM ? rounded : MAX_DIM;
        }

        TargetHandle acquire(IRenderer &r, int w, int h, RenderStats *stats = nullptr)
        {
            if (w <= 0 || h <= 0)
                return {};

            const bool useSubRect = r.supports(Feature::TargetSubRect);
            const int reqW = useSubRect ? bucketDim(w) : w;
            const int reqH = useSubRect ? bucketDim(h) : h;

            // Ricerca LIFO di un target libero con le dimensioni richieste/arrotondate.
            for (auto it = entries_.rbegin(); it != entries_.rend(); ++it)
            {
                if (!it->inUse && it->handle.width == reqW && it->handle.height == reqH)
                {
                    it->inUse = true;
                    it->lastUsedFrame = frameIndex_;
                    return it->handle;
                }
            }

            TargetHandle hnd = r.createTarget(reqW, reqH);
            if (!hnd.valid())
                return {};

            entries_.push_back({hnd, true, frameIndex_});
            if (stats)
            {
                stats->targetsCreated++;
                stats->liveTargets++;
            }
            return hnd;
        }

        void release(TargetHandle t)
        {
            if (!t.valid())
                return;
            for (auto it = entries_.rbegin(); it != entries_.rend(); ++it)
            {
                if (it->handle.id == t.id)
                {
                    it->inUse = false;
                    it->lastUsedFrame = frameIndex_;
                    return;
                }
            }
        }

        void trim(IRenderer &r, RenderStats *stats = nullptr, int graceFrames = 120)
        {
            const uint64_t grace = graceFrames > 0 ? static_cast<uint64_t>(graceFrames) : 1u;
            for (auto it = entries_.begin(); it != entries_.end();)
            {
                if (!it->inUse && (frameIndex_ - it->lastUsedFrame) >= grace)
                {
                    r.destroyTarget(it->handle);
                    if (stats)
                    {
                        stats->targetsDestroyed++;
                        if (stats->liveTargets > 0)
                            stats->liveTargets--;
                    }
                    it = entries_.erase(it);
                }
                else
                {
                    ++it;
                }
            }
            frameIndex_++;
        }

        void clear(IRenderer &r, RenderStats *stats = nullptr)
        {
            for (auto &e : entries_)
            {
                if (e.handle.valid())
                {
                    r.destroyTarget(e.handle);
                    if (stats)
                    {
                        stats->targetsDestroyed++;
                        if (stats->liveTargets > 0)
                            stats->liveTargets--;
                    }
                }
            }
            entries_.clear();
            frameIndex_ = 0;
            generation_++;
        }

        size_t liveCount() const { return entries_.size(); }

        /** \brief Monotonic generation counter incremented whenever `clear()` destroys all targets. */
        uint64_t generation() const { return generation_; }

        /** \brief Current frame counter advanced once per `trim()` call. */
        uint64_t frameIndex() const { return frameIndex_; }

    private:
        struct Entry
        {
            TargetHandle handle{};
            bool inUse{false};
            uint64_t lastUsedFrame{0};
        };
        std::vector<Entry> entries_;
        uint64_t frameIndex_{0};
        uint64_t generation_{1};
    };

    /// @}

}