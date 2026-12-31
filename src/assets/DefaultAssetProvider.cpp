#include "assets/DefaultAssetProvider.hpp"
#include "Logger.hpp"

#define STB_IMAGE_STATIC
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#if defined(ZENITUI_HAS_SVG) && ZENITUI_HAS_SVG
#include <thorvg.h>
#endif

#include <cstring>
#include <fstream>
#include <limits>
#include <vector>
#include <algorithm>
#include <cmath>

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

#if defined(ZENITUI_HAS_SVG) && ZENITUI_HAS_SVG
	struct TvgPictureDeleter
	{
		void operator()(tvg::Picture *pic) const noexcept
		{
			if (pic)
				pic->unref(true);
		}
	};

	struct TvgSvgDoc
	{
		std::unique_ptr<tvg::Picture, TvgPictureDeleter> picture;
		float naturalWidth{0.0f};
		float naturalHeight{0.0f};
	};
#endif

	struct DefaultAssetProvider::SvgStore
	{
		uint32_t nextId{1};
		std::unordered_map<std::string, SvgHandle, TransparentHash, std::equal_to<>> byName;
#if defined(ZENITUI_HAS_SVG) && ZENITUI_HAS_SVG
		bool tvgInitialized{false};
		std::unique_ptr<tvg::SwCanvas> canvas;
		std::vector<uint32_t> scratch;
		std::unordered_map<uint32_t, TvgSvgDoc> docs;

		SvgStore()
		{
			if (tvg::Initializer::init(0) == tvg::Result::Success)
			{
				tvgInitialized = true;
				canvas.reset(tvg::SwCanvas::gen());
			}
		}

		~SvgStore()
		{
			if (canvas)
				canvas->remove();
			docs.clear();
			canvas.reset();
			if (tvgInitialized)
			{
				tvg::Initializer::term();
				tvgInitialized = false;
			}
		}
#endif
	};

	DefaultAssetProvider::DefaultAssetProvider(Renderer &renderer)
		: renderer_(renderer), svgStore_(std::make_unique<SvgStore>()) {}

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

		EffectHandle handle = renderer_.createEffect(desc);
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

	SvgHandle DefaultAssetProvider::getSvg(std::string_view name)
	{
		if (!svgStore_)
			return {};
		if (auto it = svgStore_->byName.find(name); it != svgStore_->byName.end())
			return it->second;
		return {};
	}

	SvgHandle DefaultAssetProvider::loadSvg(std::string_view name, std::string_view path)
	{
		if (name.empty() || path.empty())
			return {};

		std::vector<uint8_t> bytes;
		if (!readFileBytes(path, bytes))
		{
			logError("DefaultAssetProvider", std::string(path), 0, 0, "Failed to read SVG file");
			return {};
		}
		return loadSvgFromMemory(name, bytes.data(), bytes.size());
	}

	SvgHandle DefaultAssetProvider::loadSvgFromMemory(std::string_view name,
													  const void *data,
													  size_t size)
	{
		if (!svgStore_ || name.empty() || !data || size == 0)
			return {};

#if defined(ZENITUI_HAS_SVG) && ZENITUI_HAS_SVG
		if (!svgStore_->tvgInitialized || size > static_cast<size_t>(std::numeric_limits<uint32_t>::max()))
			return {};

		tvg::Picture *rawPic = tvg::Picture::gen();
		if (!rawPic)
			return {};

		const auto res = rawPic->load(static_cast<const char *>(data),
									  static_cast<uint32_t>(size),
									  "svg",
									  nullptr,
									  /*copy=*/true);
		if (res != tvg::Result::Success)
		{
			tvg::Paint::rel(rawPic);
			logError("DefaultAssetProvider", std::string(name), 0, 0, "Failed to parse SVG document");
			return {};
		}

		float w = 0.0f;
		float h = 0.0f;
		rawPic->size(&w, &h);
		if (w <= 0.0f || h <= 0.0f)
		{
			tvg::Paint::rel(rawPic);
			logError("DefaultAssetProvider", std::string(name), 0, 0, "SVG document has invalid dimensions");
			return {};
		}

		rawPic->ref();
		TvgSvgDoc doc;
		doc.picture.reset(rawPic);
		doc.naturalWidth = w;
		doc.naturalHeight = h;

		unloadSvg(name);
		const uint32_t id = svgStore_->nextId++;
		const SvgHandle handle{id, w, h};
		svgStore_->byName.emplace(std::string(name), handle);
		svgStore_->docs.emplace(id, std::move(doc));
		return handle;
#else
		logWarn("DefaultAssetProvider", std::string(name), 0, 0, "SVG support disabled (built with ZENITUI_HAS_SVG=0)");
		return {};
#endif
	}

	void DefaultAssetProvider::unloadSvg(std::string_view name)
	{
		if (!svgStore_)
			return;
		if (auto it = svgStore_->byName.find(name); it != svgStore_->byName.end())
		{
#if defined(ZENITUI_HAS_SVG) && ZENITUI_HAS_SVG
			svgStore_->docs.erase(it->second.id);
#endif
			svgStore_->byName.erase(it);
		}
	}

	bool DefaultAssetProvider::rasterizeSvg(SvgHandle svg,
											int widthPx,
											int heightPx,
											std::vector<uint8_t> &outRgba)
	{
		if (!svgStore_ || !svg.valid() || widthPx <= 0 || heightPx <= 0)
			return false;

#if defined(ZENITUI_HAS_SVG) && ZENITUI_HAS_SVG
		if (!svgStore_->tvgInitialized || !svgStore_->canvas)
			return false;

		auto it = svgStore_->docs.find(svg.id);
		if (it == svgStore_->docs.end() || !it->second.picture)
			return false;

		const TvgSvgDoc &doc = it->second;
		const bool supersample = (widthPx <= 512 && heightPx <= 512);
		const int renderW = supersample ? (widthPx * 2) : widthPx;
		const int renderH = supersample ? (heightPx * 2) : heightPx;

		const size_t pixelCount = static_cast<size_t>(renderW) * static_cast<size_t>(renderH);
		svgStore_->scratch.resize(pixelCount);

		tvg::SwCanvas *canvas = svgStore_->canvas.get();
		canvas->remove();

		if (canvas->target(svgStore_->scratch.data(),
						   static_cast<uint32_t>(renderW),
						   static_cast<uint32_t>(renderW),
						   static_cast<uint32_t>(renderH),
						   tvg::ColorSpace::ABGR8888) != tvg::Result::Success)
		{
			return false;
		}

		tvg::Picture *pic = doc.picture.get();
		const tvg::Matrix scaleMatrix{
			static_cast<float>(renderW) / doc.naturalWidth, 0.0f, 0.0f,
			0.0f, static_cast<float>(renderH) / doc.naturalHeight, 0.0f,
			0.0f, 0.0f, 1.0f};
		pic->transform(scaleMatrix);

		if (canvas->add(pic) != tvg::Result::Success)
			return false;

		const bool drawn = (canvas->draw(true) == tvg::Result::Success) &&
						   (canvas->sync() == tvg::Result::Success);
		canvas->remove();
		if (!drawn)
			return false;

		const size_t rowBytes = static_cast<size_t>(widthPx) * 4u;
		outRgba.resize(rowBytes * static_cast<size_t>(heightPx));

		if (supersample)
		{
			auto srgbToLinear = [](float s) noexcept -> float
			{
				return (s <= 0.04045f) ? (s / 12.92f) : std::pow((s + 0.055f) / 1.055f, 2.4f);
			};
			auto linearToSrgb = [](float x) noexcept -> float
			{
				const float c = std::clamp(x, 0.0f, 1.0f);
				return (c <= 0.0031308f) ? (c * 12.92f) : (1.055f * std::pow(c, 1.0f / 2.4f) - 0.055f);
			};

			const uint32_t *src = svgStore_->scratch.data();
			for (int y = 0; y < heightPx; ++y)
			{
				const uint32_t *r0 = src + static_cast<size_t>(y * 2) * static_cast<size_t>(renderW);
				const uint32_t *r1 = src + static_cast<size_t>(y * 2 + 1) * static_cast<size_t>(renderW);
				uint8_t *dstRow = outRgba.data() + static_cast<size_t>(y) * rowBytes;

				for (int x = 0; x < widthPx; ++x)
				{
					const uint32_t samples[4] = {
						r0[x * 2], r0[x * 2 + 1],
						r1[x * 2], r1[x * 2 + 1]};

					float linR = 0.0f, linG = 0.0f, linB = 0.0f, sumA = 0.0f;
					for (uint32_t px : samples)
					{
						// ABGR8888 (0xAABBGGRR) -> premultiplied RGBA8 in little-endian memory.
						const uint32_t a = (px >> 24) & 0xFFu;
						if (a == 0u)
							continue;
						const float af = static_cast<float>(a) * (1.0f / 255.0f);
						const float invA = 1.0f / af;
						const float sr = std::min(1.0f, static_cast<float>(px & 0xFFu) * (1.0f / 255.0f) * invA);
						const float sg = std::min(1.0f, static_cast<float>((px >> 8) & 0xFFu) * (1.0f / 255.0f) * invA);
						const float sb = std::min(1.0f, static_cast<float>((px >> 16) & 0xFFu) * (1.0f / 255.0f) * invA);
						linR += srgbToLinear(sr) * af;
						linG += srgbToLinear(sg) * af;
						linB += srgbToLinear(sb) * af;
						sumA += af;
					}

					if (sumA <= 0.0f)
					{
						dstRow[x * 4 + 0] = 0;
						dstRow[x * 4 + 1] = 0;
						dstRow[x * 4 + 2] = 0;
						dstRow[x * 4 + 3] = 0;
					}
					else
					{
						const float avgA = sumA * 0.25f;
						const float invSumA = 1.0f / sumA;
						const float outR = linearToSrgb(linR * invSumA) * avgA;
						const float outG = linearToSrgb(linG * invSumA) * avgA;
						const float outB = linearToSrgb(linB * invSumA) * avgA;
						dstRow[x * 4 + 0] = static_cast<uint8_t>(std::lround(std::clamp(outR, 0.0f, 1.0f) * 255.0f));
						dstRow[x * 4 + 1] = static_cast<uint8_t>(std::lround(std::clamp(outG, 0.0f, 1.0f) * 255.0f));
						dstRow[x * 4 + 2] = static_cast<uint8_t>(std::lround(std::clamp(outB, 0.0f, 1.0f) * 255.0f));
						dstRow[x * 4 + 3] = static_cast<uint8_t>(std::lround(std::clamp(avgA, 0.0f, 1.0f) * 255.0f));
					}
				}
			}
		}
		else
		{
			std::memcpy(outRgba.data(), svgStore_->scratch.data(), outRgba.size());
		}

		return true;
#else
		(void)outRgba;
		return false;
#endif
	}

	void DefaultAssetProvider::clear()
	{
		for (auto &[k, h] : textures_)
			renderer_.destroyTexture(h);
		textures_.clear();
		for (auto &[k, h] : effects_)
			renderer_.destroyEffect(h);
		effects_.clear();
		if (svgStore_)
		{
			svgStore_->byName.clear();
#if defined(ZENITUI_HAS_SVG) && ZENITUI_HAS_SVG
			if (svgStore_->canvas)
				svgStore_->canvas->remove();
			svgStore_->docs.clear();
#endif
		}
	}
} // namespace ZenitUI