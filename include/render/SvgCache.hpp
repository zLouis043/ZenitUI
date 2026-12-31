#pragma once

#include "../CoreTypes.hpp"
#include "../assets/IAssetProvider.hpp"
#include "Renderer.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <unordered_map>
#include <vector>

namespace ZenitUI
{
        /** \addtogroup grp_core
         *  @{
         */

        /**
         * \brief On-demand HiDPI raster cache mapping `(SvgHandle, widthPx, heightPx)` to GPU textures.
         *
         * Rasterizes vector SVG documents via `IAssetProvider::rasterizeSvg` only when an exact
         * physical-pixel resolution is not yet cached, and automatically evicts textures unused
         * for `maxUnusedFrames` frames during `UIContext::endFrame()`.
         */
        class SvgCache
        {
        public:
                static constexpr int kMaxRasterDimension = 4096;

                struct Stats
                {
                        uint64_t hits{0};
                        uint64_t misses{0};
                        uint64_t evictions{0};
                };

                /** \brief Configure how many unused frames a cached raster texture survives before eviction (default 120). */
                void setMaxUnusedFrames(uint64_t frames) noexcept { maxUnusedFrames_ = frames; }
                uint64_t maxUnusedFrames() const noexcept { return maxUnusedFrames_; }

                /** \brief Configure maximum number of simultaneously cached raster textures (default 256). */
                void setMaxEntries(size_t maxEntries) noexcept { maxEntries_ = std::max<size_t>(1, maxEntries); }
                size_t maxEntries() const noexcept { return maxEntries_; }

                /**
                 * \brief Fetch or rasterize \p svg at exact physical pixel size `(widthPx, heightPx)`.
                 * \return Valid GPU `TextureHandle`, or `{}` on failure / when SVG support is disabled.
                 */
                TextureHandle acquire(IAssetProvider &assets,
                                                          Renderer &renderer,
                                                          SvgHandle svg,
                                                          int widthPx,
                                                          int heightPx)
                {
                        if (!svg.valid() || widthPx <= 0 || heightPx <= 0)
                                return {};

                        const int w = std::clamp(widthPx, 1, kMaxRasterDimension);
                        const int h = std::clamp(heightPx, 1, kMaxRasterDimension);
                        const Key key{svg.id, w, h};

                        if (auto it = entries_.find(key); it != entries_.end())
                        {
                                it->second.lastUsedFrame = frameIndex_;
                                ++stats_.hits;
                                return it->second.texture;
                        }

                        ++stats_.misses;

                        if (!assets.rasterizeSvg(svg, w, h, scratchRgba_))
                                return {};
                        if (scratchRgba_.size() != static_cast<size_t>(w) * static_cast<size_t>(h) * 4u)
                                return {};

                        TextureHandle tex = renderer.createTexture(w, h, scratchRgba_.data());
                        if (!tex.valid())
                                return {};

                        while (entries_.size() >= maxEntries_)
                                evictOldest(renderer);

                        entries_.emplace(key, Entry{tex, frameIndex_});
                        return tex;
                }

                /** \brief Advance the frame counter and destroy cached textures unused for more than `maxUnusedFrames`. */
                void trim(Renderer &renderer)
                {
                        ++frameIndex_;
                        for (auto it = entries_.begin(); it != entries_.end();)
                        {
                                if (frameIndex_ > it->second.lastUsedFrame &&
                                        (frameIndex_ - it->second.lastUsedFrame) > maxUnusedFrames_)
                                {
                                        renderer.destroyTexture(it->second.texture);
                                        it = entries_.erase(it);
                                        ++stats_.evictions;
                                }
                                else
                                {
                                        ++it;
                                }
                        }
                }

                /** \brief Immediately destroy all cached rasterizations belonging to \p svgId. */
                void invalidate(uint32_t svgId, Renderer &renderer)
                {
                        if (svgId == 0)
                                return;
                        for (auto it = entries_.begin(); it != entries_.end();)
                        {
                                if (it->first.svgId == svgId)
                                {
                                        renderer.destroyTexture(it->second.texture);
                                        it = entries_.erase(it);
                                        ++stats_.evictions;
                                }
                                else
                                {
                                        ++it;
                                }
                        }
                }

                /** \brief Destroy all cached textures and clear the cache. */
                void clear(Renderer &renderer)
                {
                        for (auto &[k, e] : entries_)
                                renderer.destroyTexture(e.texture);
                        entries_.clear();
                }

                size_t size() const noexcept { return entries_.size(); }
                const Stats &stats() const noexcept { return stats_; }
                void resetStats() noexcept { stats_ = {}; }

        private:
                struct Key
                {
                        uint32_t svgId{0};
                        int widthPx{0};
                        int heightPx{0};

                        bool operator==(const Key &o) const noexcept
                        {
                                return svgId == o.svgId && widthPx == o.widthPx && heightPx == o.heightPx;
                        }
                };

                struct KeyHash
                {
                        size_t operator()(const Key &k) const noexcept
                        {
                                uint64_t h = static_cast<uint64_t>(k.svgId) * 11400714819323198485ull;
                                h ^= static_cast<uint64_t>(static_cast<uint32_t>(k.widthPx)) * 0x9e3779b97f4a7c15ull;
                                h ^= static_cast<uint64_t>(static_cast<uint32_t>(k.heightPx)) * 0xbf58476d1ce4e5b9ull;
                                return static_cast<size_t>(h ^ (h >> 30));
                        }
                };

                struct Entry
                {
                        TextureHandle texture{};
                        uint64_t lastUsedFrame{0};
                };

                void evictOldest(Renderer &renderer)
                {
                        if (entries_.empty())
                                return;
                        auto oldest = entries_.begin();
                        for (auto it = std::next(oldest); it != entries_.end(); ++it)
                        {
                                if (it->second.lastUsedFrame < oldest->second.lastUsedFrame)
                                        oldest = it;
                        }
                        renderer.destroyTexture(oldest->second.texture);
                        entries_.erase(oldest);
                        ++stats_.evictions;
                }

                std::unordered_map<Key, Entry, KeyHash> entries_;
                std::vector<uint8_t> scratchRgba_;
                uint64_t frameIndex_{0};
                uint64_t maxUnusedFrames_{120};
                size_t maxEntries_{256};
                Stats stats_{};
        };

        /** @} */
} // namespace ZenitUI