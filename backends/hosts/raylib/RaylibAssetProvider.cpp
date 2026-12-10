#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOGDI
#define NOGDI
#endif
#ifndef NOUSER
#define NOUSER
#endif
#endif

#include "RaylibAssetProvider.hpp"
#include "Logger.hpp"

#include <raylib.h>

#include <cstring>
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

		const char *detectImageExtension(const void *data, size_t size) noexcept
		{
			const auto *p = static_cast<const unsigned char *>(data);
			if (size >= 8 && p[0] == 0x89 && p[1] == 'P' && p[2] == 'N' && p[3] == 'G')
				return ".png";
			if (size >= 3 && p[0] == 0xFF && p[1] == 0xD8 && p[2] == 0xFF)
				return ".jpg";
			if (size >= 2 && p[0] == 'B' && p[1] == 'M')
				return ".bmp";
			if (size >= 4 && p[0] == 'G' && p[1] == 'I' && p[2] == 'F' && p[3] == '8')
				return ".gif";
			if (size >= 4 && p[0] == 'q' && p[1] == 'o' && p[2] == 'i' && p[3] == 'f')
				return ".qoi";
			return ".png";
		}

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

	struct RaylibAssetProvider::Impl
	{
		template <typename Handle>
		using HandleMap = std::unordered_map<std::string, Handle, TransparentStringHash, std::equal_to<>>;

		explicit Impl(IRenderer &r) : renderer(r) {}

		IRenderer &renderer;
		HandleMap<TextureHandle> textures;
		HandleMap<EffectHandle> effects;
	};

	RaylibAssetProvider::RaylibAssetProvider(IRenderer &renderer)
		: impl_(std::make_unique<Impl>(renderer))
	{
	}

	RaylibAssetProvider::~RaylibAssetProvider()
	{
		if (!impl_)
			return;
		for (const auto &[k, h] : impl_->textures)
			impl_->renderer.destroyTexture(h);
		for (const auto &[k, h] : impl_->effects)
			impl_->renderer.destroyEffect(h);
	}

	TextureHandle RaylibAssetProvider::getTexture(std::string_view name)
	{
		auto it = impl_->textures.find(name);
		return it != impl_->textures.end() ? it->second : TextureHandle{};
	}

	EffectHandle RaylibAssetProvider::getEffect(std::string_view name)
	{
		auto it = impl_->effects.find(name);
		return it != impl_->effects.end() ? it->second : EffectHandle{};
	}

	TextureHandle RaylibAssetProvider::loadTexture(std::string_view name, std::string_view path)
	{
		if (name.empty() || path.empty())
			return {};
		if (auto it = impl_->textures.find(name); it != impl_->textures.end())
			return it->second;

		::Image img = LoadImage(std::string(path).c_str());
		if (!img.data)
		{
			logError("Assets", "", 0, 0,
					 "failed to load texture '" + std::string(name) + "' from '" + std::string(path) + "'");
			return {};
		}
		ImageFormat(&img, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
		const TextureHandle h = impl_->renderer.createTexture(
			img.width, img.height, static_cast<const uint8_t *>(img.data));
		UnloadImage(img);
		if (!h.valid())
			return {};

		impl_->textures[std::string(name)] = h;
		return h;
	}

	TextureHandle RaylibAssetProvider::loadTextureFromMemory(std::string_view name,
															 const void *data,
															 size_t size)
	{
		if (name.empty() || !data || size == 0)
			return {};
		if (auto it = impl_->textures.find(name); it != impl_->textures.end())
			return it->second;

		const char *ext = detectImageExtension(data, size);
		::Image img = LoadImageFromMemory(
			ext, static_cast<const unsigned char *>(data), static_cast<int>(size));
		if (!img.data)
		{
			logError("Assets", "", 0, 0,
					 "failed to decode in-memory texture '" + std::string(name) + "'");
			return {};
		}
		ImageFormat(&img, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
		const TextureHandle h = impl_->renderer.createTexture(
			img.width, img.height, static_cast<const uint8_t *>(img.data));
		UnloadImage(img);
		if (!h.valid())
			return {};

		impl_->textures[std::string(name)] = h;
		return h;
	}

	void RaylibAssetProvider::unloadTexture(std::string_view name)
	{
		if (auto it = impl_->textures.find(name); it != impl_->textures.end())
		{
			impl_->renderer.destroyTexture(it->second);
			impl_->textures.erase(it);
		}
	}

	EffectHandle RaylibAssetProvider::loadEffect(std::string_view name,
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

	EffectHandle RaylibAssetProvider::loadEffectFromMemory(std::string_view name,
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

	void RaylibAssetProvider::unloadEffect(std::string_view name)
	{
		if (auto it = impl_->effects.find(name); it != impl_->effects.end())
		{
			impl_->renderer.destroyEffect(it->second);
			impl_->effects.erase(it);
		}
	}
} // namespace ZenitUI