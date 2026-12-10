#include "MockAssetProvider.hpp"

#include <utility>

namespace ZenitUI::Test
{
	void MockAssetProvider::registerEffect(std::string name)
	{
		effects_[std::move(name)] = EffectHandle{nextEffectId_++};
	}

	TextureHandle MockAssetProvider::getTexture(std::string_view name)
	{
		auto it = textures_.find(std::string(name));
		return it != textures_.end() ? it->second : TextureHandle{};
	}

	EffectHandle MockAssetProvider::getEffect(std::string_view name)
	{
		auto it = effects_.find(std::string(name));
		return it != effects_.end() ? it->second : EffectHandle{};
	}

	TextureHandle MockAssetProvider::loadTexture(std::string_view name, std::string_view)
	{
		if (name.empty())
			return {};
		const std::string key(name);
		if (auto it = textures_.find(key); it != textures_.end())
			return it->second;
		const TextureHandle h{nextTextureId_++, 64, 64};
		textures_[key] = h;
		return h;
	}

	TextureHandle MockAssetProvider::loadTextureFromMemory(std::string_view name,
														   const void *data,
														   size_t size)
	{
		if (name.empty() || !data || size == 0)
			return {};
		const std::string key(name);
		if (auto it = textures_.find(key); it != textures_.end())
			return it->second;
		const TextureHandle h{nextTextureId_++, 64, 64};
		textures_[key] = h;
		return h;
	}

	void MockAssetProvider::unloadTexture(std::string_view name)
	{
		textures_.erase(std::string(name));
	}

	EffectHandle MockAssetProvider::loadEffect(std::string_view name,
											   std::string_view,
											   std::string_view)
	{
		if (name.empty())
			return {};
		const std::string key(name);
		if (auto it = effects_.find(key); it != effects_.end())
			return it->second;
		const EffectHandle h{nextEffectId_++};
		effects_[key] = h;
		return h;
	}

	EffectHandle MockAssetProvider::loadEffectFromMemory(std::string_view name,
														 std::string_view fsSource,
														 std::string_view)
	{
		if (name.empty() || fsSource.empty())
			return {};
		const std::string key(name);
		if (auto it = effects_.find(key); it != effects_.end())
			return it->second;
		const EffectHandle h{nextEffectId_++};
		effects_[key] = h;
		return h;
	}

	void MockAssetProvider::unloadEffect(std::string_view name)
	{
		effects_.erase(std::string(name));
	}
} // namespace ZenitUI::Test