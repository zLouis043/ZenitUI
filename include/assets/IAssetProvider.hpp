#pragma once

#include "../CoreTypes.hpp"
#include "../render/RenderTypes.hpp"

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace ZenitUI
{
	/** \addtogroup grp_core
	 *  @{
	 */

	class IAssetProvider
	{
	public:
		virtual ~IAssetProvider() = default;

		virtual TextureHandle getTexture(std::string_view name) = 0;
		virtual EffectHandle getEffect(std::string_view name) = 0;

		virtual TextureHandle loadTexture(std::string_view /*name*/, std::string_view /*path*/) { return {}; }
		virtual TextureHandle loadTextureFromMemory(std::string_view /*name*/, const void * /*data*/, size_t /*size*/) { return {}; }
		virtual void unloadTexture(std::string_view /*name*/) {}

		virtual SvgHandle getSvg(std::string_view /*name*/) { return {}; }
		virtual SvgHandle loadSvg(std::string_view /*name*/, std::string_view /*path*/) { return {}; }
		virtual SvgHandle loadSvgFromMemory(std::string_view /*name*/, const void * /*data*/, size_t /*size*/) { return {}; }
		virtual void unloadSvg(std::string_view /*name*/) {}

		/**
		 * \brief Rasterize a loaded SVG document into straight-alpha RGBA8 pixels.
		 * \param svg Handle returned by `loadSvg` / `loadSvgFromMemory`.
		 * \param widthPx Target raster width in physical pixels (`> 0`).
		 * \param heightPx Target raster height in physical pixels (`> 0`).
		 * \param outRgba Destination buffer resized to `widthPx * heightPx * 4` on success.
		 * \return `true` on success, `false` if SVG support is disabled or the handle is invalid.
		 */
		virtual bool rasterizeSvg(SvgHandle svg, int widthPx, int heightPx, std::vector<uint8_t> &outRgba)
		{
			(void)svg;
			(void)widthPx;
			(void)heightPx;
			(void)outRgba;
			return false;
		}

		virtual EffectHandle loadEffect(std::string_view /*name*/, std::string_view /*fsPath*/, std::string_view /*vsPath*/ = {}) { return {}; }
		virtual EffectHandle loadEffectFromMemory(std::string_view /*name*/, std::string_view /*fsSource*/, std::string_view /*vsSource*/ = {}) { return {}; }

		EffectHandle loadEffectAsset(std::string_view name,
									 std::string_view baseDir,
									 std::string_view fileStem,
									 ShaderLanguage lang)
		{
			std::string dir(baseDir);
			if (!dir.empty() && dir.back() != '/' && dir.back() != '\\')
				dir.push_back('/');

			std::string path;
			switch (lang)
			{
			case ShaderLanguage::GLSL330:
				path = dir + "glsl/" + std::string(fileStem) + ".fs";
				break;
			case ShaderLanguage::GLSL300ES:
				path = dir + "es300/" + std::string(fileStem) + ".fs";
				break;
			case ShaderLanguage::SPIRV:
				path = dir + "spv/" + std::string(fileStem) + ".frag.spv";
				break;
			case ShaderLanguage::HLSL:
				path = dir + "hlsl/" + std::string(fileStem) + ".hlsl";
				break;
			case ShaderLanguage::MSL:
				path = dir + "msl/" + std::string(fileStem) + ".metal";
				break;
			case ShaderLanguage::WGSL:
				path = dir + "wgsl/" + std::string(fileStem) + ".wgsl";
				break;
			case ShaderLanguage::None:
			default:
				return {};
			}
			return loadEffect(name, path);
		}

		virtual void unloadEffect(std::string_view /*name*/) {}
	};

	/** @} */
} // namespace ZenitUI