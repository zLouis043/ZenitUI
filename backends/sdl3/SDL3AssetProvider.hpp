#pragma once

#include "UIContext.hpp"

#include <memory>

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \class SDL3AssetProvider
	 * \ingroup grp_backends
	 * \brief Reference `IAssetProvider` loading textures (`stb_image`) and
	 *        GLSL 330 shaders through `IRenderer`.
	 */
	class SDL3AssetProvider final : public IAssetProvider
	{
	public:
		explicit SDL3AssetProvider(IRenderer &renderer);
		~SDL3AssetProvider() override;

		SDL3AssetProvider(const SDL3AssetProvider &) = delete;
		SDL3AssetProvider &operator=(const SDL3AssetProvider &) = delete;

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