#include "SDL3AssetProvider.hpp"
#include "Logger.hpp"

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#endif
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif

#include <fstream>
#include <functional>
#include <sstream>
#include <string>
#include <unordered_map>

namespace ZenitUI
{
	namespace
	{
		struct TransparentStringHash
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

		bool readTextFile(const std::string &path, std::string &out)
		{
			std::ifstream in(path, std::ios::binary);
			if (!in)
				return false;
			std::ostringstream ss;
			ss << in.rdbuf();
			out = ss.str();
			return true;
		}
	} // namespace

	struct SDL3AssetProvider::Impl
	{
		template <typename Handle>
		using HandleMap = std::unordered_map<std::string, Handle, TransparentStringHash, std::equal_to<>>;

		explicit Impl(IRenderer &r) : renderer(r) {}

		IRenderer &renderer;
		HandleMap<TextureHandle> textures;
		HandleMap<EffectHandle> effects;
	};

	SDL3AssetProvider::SDL3AssetProvider(IRenderer &renderer)
		: impl_(std::make_unique<Impl>(renderer))
	{
	}

	SDL3AssetProvider::~SDL3AssetProvider()
	{
		if (!impl_)
			return;
		for (const auto &[k, h] : impl_->textures)
			impl_->renderer.destroyTexture(h);
		for (const auto &[k, h] : impl_->effects)
			impl_->renderer.destroyEffect(h);
	}

	TextureHandle SDL3AssetProvider::getTexture(std::string_view name)
	{
		auto it = impl_->textures.find(name);
		return it != impl_->textures.end() ? it->second : TextureHandle{};
	}

	EffectHandle SDL3AssetProvider::getEffect(std::string_view name)
	{
		auto it = impl_->effects.find(name);
		return it != impl_->effects.end() ? it->second : EffectHandle{};
	}

	TextureHandle SDL3AssetProvider::loadTexture(std::string_view name, std::string_view path)
	{
		if (name.empty() || path.empty())
			return {};
		if (auto it = impl_->textures.find(name); it != impl_->textures.end())
			return it->second;

		int w = 0, h = 0, ch = 0;
		unsigned char *pixels = stbi_load(std::string(path).c_str(), &w, &h, &ch, 4);
		if (!pixels)
		{
			logError("Assets", "", 0, 0,
					 "failed to load texture '" + std::string(name) + "' from '" + std::string(path) + "'");
			return {};
		}
		const TextureHandle handle = impl_->renderer.createTexture(w, h, pixels);
		stbi_image_free(pixels);
		if (!handle.valid())
			return {};

		impl_->textures[std::string(name)] = handle;
		return handle;
	}

	TextureHandle SDL3AssetProvider::loadTextureFromMemory(std::string_view name,
														   const void *data,
														   size_t size)
	{
		if (name.empty() || !data || size == 0)
			return {};
		if (auto it = impl_->textures.find(name); it != impl_->textures.end())
			return it->second;

		int w = 0, h = 0, ch = 0;
		unsigned char *pixels = stbi_load_from_memory(
			static_cast<const stbi_uc *>(data),
			static_cast<int>(size),
			&w, &h, &ch, 4);
		if (!pixels)
		{
			logError("Assets", "", 0, 0,
					 "failed to decode in-memory texture '" + std::string(name) + "'");
			return {};
		}
		const TextureHandle handle = impl_->renderer.createTexture(w, h, pixels);
		stbi_image_free(pixels);
		if (!handle.valid())
			return {};

		impl_->textures[std::string(name)] = handle;
		return handle;
	}

	void SDL3AssetProvider::unloadTexture(std::string_view name)
	{
		if (auto it = impl_->textures.find(name); it != impl_->textures.end())
		{
			impl_->renderer.destroyTexture(it->second);
			impl_->textures.erase(it);
		}
	}

	EffectHandle SDL3AssetProvider::loadEffect(std::string_view name,
											   std::string_view fsPath,
											   std::string_view vsPath)
	{
		if (name.empty() || fsPath.empty())
			return {};
		if (auto it = impl_->effects.find(name); it != impl_->effects.end())
			return it->second;

		std::string fsSrc;
		if (!readTextFile(std::string(fsPath), fsSrc))
		{
			logError("Assets", "", 0, 0,
					 "failed to read fragment shader '" + std::string(fsPath) + "'");
			return {};
		}

		std::string vsSrc;
		if (!vsPath.empty() && !readTextFile(std::string(vsPath), vsSrc))
		{
			logError("Assets", "", 0, 0,
					 "failed to read vertex shader '" + std::string(vsPath) + "'");
			return {};
		}

		return loadEffectFromMemory(name, fsSrc, vsSrc);
	}

	EffectHandle SDL3AssetProvider::loadEffectFromMemory(std::string_view name,
														 std::string_view fsSource,
														 std::string_view vsSource)
	{
		if (name.empty() || fsSource.empty())
			return {};
		if (auto it = impl_->effects.find(name); it != impl_->effects.end())
			return it->second;

		const EffectHandle h = impl_->renderer.createEffect(fsSource, vsSource);
		if (!h.valid())
			return {};

		impl_->effects[std::string(name)] = h;
		return h;
	}

	void SDL3AssetProvider::unloadEffect(std::string_view name)
	{
		if (auto it = impl_->effects.find(name); it != impl_->effects.end())
		{
			impl_->renderer.destroyEffect(it->second);
			impl_->effects.erase(it);
		}
	}
} // namespace ZenitUI