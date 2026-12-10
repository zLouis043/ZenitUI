#pragma once

#include "UIContext.hpp"

#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_map>

namespace ZenitUI::Test
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \class MockAssetProvider
	 * \ingroup grp_backends
	 * \brief In-memory `IAssetProvider` that mints synthetic texture and shader
	 *        handles without touching the filesystem or GPU.
	 */
	class MockAssetProvider final : public IAssetProvider
	{
	public:
		/// \name Test Registration Helpers
		/// @{
		void registerEffect(std::string name);
		/// @}

		/// \name IAssetProvider Overrides
		/// @{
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
		/// @}

	private:
		std::unordered_map<std::string, EffectHandle> effects_;
		std::unordered_map<std::string, TextureHandle> textures_;
		uint32_t nextEffectId_{100};
		uint32_t nextTextureId_{300};
	};

	/** @} */
} // namespace ZenitUI::Test