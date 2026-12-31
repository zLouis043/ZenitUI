#pragma once

#include "IAssetProvider.hpp"
#include "../render/Renderer.hpp"

#include <cstddef>
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	class DefaultAssetProvider final : public IAssetProvider
	{
	public:
		explicit DefaultAssetProvider(Renderer &renderer);
		~DefaultAssetProvider() override;

		DefaultAssetProvider(const DefaultAssetProvider &) = delete;
		DefaultAssetProvider &operator=(const DefaultAssetProvider &) = delete;

		TextureHandle getTexture(std::string_view name) override;
		EffectHandle getEffect(std::string_view name) override;

		TextureHandle loadTexture(std::string_view name, std::string_view path) override;
		TextureHandle loadTextureFromMemory(std::string_view name,
											const void *data,
											size_t size) override;
		void unloadTexture(std::string_view name) override;

		SvgHandle getSvg(std::string_view name) override;
		SvgHandle loadSvg(std::string_view name, std::string_view path) override;
		SvgHandle loadSvgFromMemory(std::string_view name,
									const void *data,
									size_t size) override;
		void unloadSvg(std::string_view name) override;
		bool rasterizeSvg(SvgHandle svg, int widthPx, int heightPx, std::vector<uint8_t> &outRgba) override;

		EffectHandle loadEffect(std::string_view name,
								std::string_view fsPath,
								std::string_view vsPath = {}) override;
		EffectHandle loadEffectFromMemory(std::string_view name,
										  std::string_view fsSource,
										  std::string_view vsSource = {}) override;
		EffectHandle loadEffectFromDesc(std::string_view name, const EffectDesc &desc);
		void unloadEffect(std::string_view name) override;

		void clear();

	private:
		struct TransparentHash
		{
			using is_transparent = void;
			size_t operator()(std::string_view sv) const noexcept
			{
				return std::hash<std::string_view>{}(sv);
			}
			size_t operator()(const std::string &s) const noexcept
			{
				return std::hash<std::string_view>{}(s);
			}
		};

		struct SvgStore;

		Renderer &renderer_;
		std::unordered_map<std::string, TextureHandle, TransparentHash, std::equal_to<>> textures_;
		std::unordered_map<std::string, EffectHandle, TransparentHash, std::equal_to<>> effects_;
		std::unique_ptr<SvgStore> svgStore_;
	};

	/** @} */
} // namespace ZenitUI