#include "assets/DefaultAssetProvider.hpp"
#include "Logger.hpp"

#define STB_IMAGE_STATIC
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <fstream>
#include <limits>
#include <vector>

namespace ZenitUI
{
	namespace
	{
		bool readFileBytes(std::string_view path, std::vector<uint8_t> &out)
		{
			std::ifstream file(std::string(path), std::ios::binary | std::ios::ate);
			if (!file)
				return false;
			const std::streamsize size = file.tellg();
			if (size <= 0)
				return false;
			out.resize(static_cast<size_t>(size));
			file.seekg(0, std::ios::beg);
			return static_cast<bool>(file.read(reinterpret_cast<char *>(out.data()), size));
		}

		bool endsWith(std::string_view s, std::string_view suffix) noexcept
		{
			return s.size() >= suffix.size() &&
				   s.substr(s.size() - suffix.size()) == suffix;
		}

		bool isBinaryShaderPath(std::string_view path, ShaderLanguage lang) noexcept
		{
			if (lang == ShaderLanguage::SPIRV)
				return true;
			return endsWith(path, ".spv") || endsWith(path, ".dxil") || endsWith(path, ".metallib");
		}
	} // namespace

	DefaultAssetProvider::DefaultAssetProvider(IRenderer &renderer) : renderer_(renderer) {}

	DefaultAssetProvider::~DefaultAssetProvider()
	{
		clear();
	}

	TextureHandle DefaultAssetProvider::getTexture(std::string_view name)
	{
		if (auto it = textures_.find(name); it != textures_.end())
			return it->second;
		return {};
	}

	EffectHandle DefaultAssetProvider::getEffect(std::string_view name)
	{
		if (auto it = effects_.find(name); it != effects_.end())
			return it->second;
		return {};
	}

	TextureHandle DefaultAssetProvider::loadTexture(std::string_view name, std::string_view path)
	{
		if (name.empty() || path.empty())
			return {};

		std::vector<uint8_t> encoded;
		if (!readFileBytes(path, encoded))
		{
			logError("DefaultAssetProvider", std::string(path), 0, 0, "Failed to read texture file");
			return {};
		}
		return loadTextureFromMemory(name, encoded.data(), encoded.size());
	}

	TextureHandle DefaultAssetProvider::loadTextureFromMemory(std::string_view name,
															  const void *data,
															  size_t size)
	{
		if (name.empty() || !data || size == 0 ||
			size > static_cast<size_t>(std::numeric_limits<int>::max()))
			return {};

		int w = 0, h = 0, channels = 0;
		stbi_uc *pixels = stbi_load_from_memory(
			static_cast<const stbi_uc *>(data),
			static_cast<int>(size),
			&w, &h, &channels, 4);
		if (!pixels || w <= 0 || h <= 0)
		{
			if (pixels)
				stbi_image_free(pixels);
			logError("DefaultAssetProvider", std::string(name), 0, 0, "stbi_load_from_memory failed");
			return {};
		}

		TextureHandle handle = renderer_.createTexture(w, h, pixels);
		stbi_image_free(pixels);
		if (!handle.valid())
			return {};

		unloadTexture(name);
		textures_.emplace(std::string(name), handle);
		return handle;
	}

	void DefaultAssetProvider::unloadTexture(std::string_view name)
	{
		if (auto it = textures_.find(name); it != textures_.end())
		{
			renderer_.destroyTexture(it->second);
			textures_.erase(it);
		}
	}

	EffectHandle DefaultAssetProvider::loadEffect(std::string_view name,
												  std::string_view fsPath,
												  std::string_view vsPath)
	{
		if (name.empty() || fsPath.empty())
			return {};

		std::vector<uint8_t> fsBytes;
		if (!readFileBytes(fsPath, fsBytes))
		{
			logError("DefaultAssetProvider", std::string(fsPath), 0, 0, "Failed to read fragment shader");
			return {};
		}

		std::vector<uint8_t> vsBytes;
		if (!vsPath.empty() && !readFileBytes(vsPath, vsBytes))
		{
			logError("DefaultAssetProvider", std::string(vsPath), 0, 0, "Failed to read vertex shader");
			return {};
		}

		EffectDesc desc{};
		desc.language = renderer_.shaderLanguage();
		if (isBinaryShaderPath(fsPath, desc.language))
		{
			desc.fragmentBytecode = fsBytes;
			if (!vsBytes.empty())
				desc.vertexBytecode = vsBytes;
		}
		else
		{
			desc.fragmentSource = std::string_view(reinterpret_cast<const char *>(fsBytes.data()), fsBytes.size());
			if (!vsBytes.empty())
				desc.vertexSource = std::string_view(reinterpret_cast<const char *>(vsBytes.data()), vsBytes.size());
		}

		return loadEffectFromDesc(name, desc);
	}

	EffectHandle DefaultAssetProvider::loadEffectFromMemory(std::string_view name,
															std::string_view fsSource,
															std::string_view vsSource)
	{
		if (name.empty() || fsSource.empty())
			return {};

		EffectDesc desc{};
		desc.language = renderer_.shaderLanguage();
		desc.fragmentSource = fsSource;
		desc.vertexSource = vsSource;
		return loadEffectFromDesc(name, desc);
	}

	EffectHandle DefaultAssetProvider::loadEffectFromDesc(std::string_view name,
														  const EffectDesc &desc)
	{
		if (name.empty() || !desc.valid())
			return {};

		EffectHandle handle{};
		if (auto *fxDev = dynamic_cast<IEffectDevice *>(&renderer_))
			handle = fxDev->createEffect(desc);
		else if (!desc.isBinary())
			handle = renderer_.createEffect(desc.fragmentSource, desc.vertexSource);

		if (!handle.valid())
			return {};

		unloadEffect(name);
		effects_.emplace(std::string(name), handle);
		return handle;
	}

	void DefaultAssetProvider::unloadEffect(std::string_view name)
	{
		if (auto it = effects_.find(name); it != effects_.end())
		{
			renderer_.destroyEffect(it->second);
			effects_.erase(it);
		}
	}

	void DefaultAssetProvider::clear()
	{
		for (auto &[k, h] : textures_)
			renderer_.destroyTexture(h);
		textures_.clear();
		for (auto &[k, h] : effects_)
			renderer_.destroyEffect(h);
		effects_.clear();
	}
} // namespace ZenitUI