#pragma once

#include "UIContext.hpp"

#include <memory>

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \class RaylibAssetProvider
	 * \ingroup grp_backends
	 * \brief Reference `IAssetProvider` for loading and caching Raylib textures
	 *        and shaders through `IRenderer`.
	 */
	class RaylibAssetProvider final : public IAssetProvider
	{
	public:
		explicit RaylibAssetProvider(IRenderer &renderer);
		~RaylibAssetProvider() override;

		RaylibAssetProvider(const RaylibAssetProvider &) = delete;
		RaylibAssetProvider &operator=(const RaylibAssetProvider &) = delete;

		TextureHandle getTexture(std::string_view name) override;
		EffectHandle getEffect(std::string_view name) override;

		TextureHandle loadTexture(std::string_view name, std::string_view path) override;
		TextureHandle loadTextureFromMemory(std::string_view name,
											const void *data,
											size_t size) override;
		void unloadTexture(std::string_view name) override;

		EffectHandle loadEffect(std::string_view name,
								std::string_view fsPath,
								std::string_view vsPath = {}) override;
		EffectHandle loadEffectFromMemory(std::string_view name,
										  std::string_view fsSource,
										  std::string_view vsSource = {}) override;
		void unloadEffect(std::string_view name) override;

	private:
		struct Impl;
		std::unique_ptr<Impl> impl_;
	};

	/** @} */
} // namespace ZenitUI