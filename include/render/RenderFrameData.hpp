#pragma once

#include "../CoreTypes.hpp"
#include "RenderTypes.hpp"

#include <array>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	inline constexpr size_t kMaxExtraEffectTextures = 2;

	enum class UberMode : uint8_t
	{
		Textured      = 0, ///< Sample `u_Texture` at `uvOrLocal` and multiply by `color`.
		RoundedFill   = 1, ///< Analytical SDF rounded rect fill (`rectParams = hw, hh, r, 0`).
		RoundedStroke = 2, ///< Inward CSS border-box rounded stroke (`rectParams = hw, hh, r, thickness`).
		CircleFill    = 3, ///< Analytical SDF circle fill (`rectParams.x = radius`).
		BoxShadow     = 4, ///< Analytical Gaussian rounded box shadow (`rectParams = hw, hh, r, sigma`).
		PerSideBorder = 5, ///< Sharp per-edge border (`rectParams = hw, hh, top, right`; `extra = mode, bot, left, 0`).
		Solid         = 6, ///< Untextured solid geometry (zero texture dependency).
	};

	struct UberVertex
	{
		Vec2 pos{};
		Vec2 uvOrLocal{};
		Color color{};
		Vec4 rectParams{};
		Vec4 extraParams{};
	};

	static_assert(std::is_trivially_copyable_v<UberVertex>,
				  "UberVertex must be trivially copyable for direct GPU upload");
	static_assert(sizeof(UberVertex) == 52,
				  "UberVertex layout must remain tightly packed (52 bytes)");

	enum class UniformFieldType : uint8_t
	{
		Float,
		Vec2,
		Vec3,
		Vec4,
		Int,
		Mat4,
	};

	struct UniformFieldDesc
	{
		std::string name;
		uint32_t offset{0};
		uint32_t size{0};
		UniformFieldType type{UniformFieldType::Float};
	};

	struct TextureSlotDesc
	{
		std::string name;
		uint32_t slot{0};
	};

	struct UniformLayout
	{
		uint32_t blockSize{0};
		std::vector<UniformFieldDesc> fields;
		std::vector<TextureSlotDesc> extraTextures;

		const UniformFieldDesc *findField(std::string_view name) const noexcept
		{
			for (const auto &f : fields)
				if (f.name == name)
					return &f;
			return nullptr;
		}

		int findTextureSlot(std::string_view name) const noexcept
		{
			for (const auto &t : extraTextures)
				if (t.name == name)
					return static_cast<int>(t.slot);
			return -1;
		}
	};

	struct EffectDesc
	{
		ShaderLanguage language{ShaderLanguage::None};

		std::string_view fragmentSource;
		std::string_view vertexSource;

		std::span<const uint8_t> fragmentBytecode;
		std::span<const uint8_t> vertexBytecode;

		std::string_view entryPoint{"main"};
		UniformLayout layout;

		bool isBinary() const noexcept { return !fragmentBytecode.empty(); }
		bool valid() const noexcept { return !fragmentSource.empty() || !fragmentBytecode.empty(); }
	};

	/**
	 * \class IEffectDevice
	 * \brief Optional extension interface for renderers supporting binary `EffectDesc`,
	 *        raw std140 uniform blocks, and extra texture slots without polluting `IRenderer`.
	 */
	class IEffectDevice
	{
	public:
		virtual ~IEffectDevice() = default;

		virtual EffectHandle createEffect(const EffectDesc &desc) = 0;
		virtual void setEffectBlock(EffectHandle e, std::span<const uint8_t> bytes) = 0;
		virtual void setEffectTexture(EffectHandle e, uint32_t slot, TextureHandle tex) = 0;
		virtual void setEffectTexture(EffectHandle e, std::string_view name, TextureHandle tex) = 0;

		template <typename T>
		void setEffectBlock(EffectHandle e, const T &block)
		{
			static_assert(std::is_trivially_copyable_v<T>, "Effect uniform block must be trivially copyable");
			setEffectBlock(e, std::span<const uint8_t>(reinterpret_cast<const uint8_t *>(&block), sizeof(T)));
		}
	};

	struct TextureUploadCmd
	{
		TextureHandle texture{};
		Rect region{};
		uint32_t dataOffset{0};
		uint32_t dataSize{0};
	};

	struct DrawCmd
	{
		uint32_t firstIndex{0};
		uint32_t indexCount{0};

		bool scissorEnabled{false};
		Rect scissorPx{}; ///< Top-down physical pixels `(x, y, w, h)`.

		TextureHandle texture{};
		std::array<TextureHandle, kMaxExtraEffectTextures> extraTextures{};

		EffectHandle effect{};
		BlendMode blendMode{BlendMode::Alpha};

		uint32_t uniformOffset{0};
		uint32_t uniformSize{0};
	};

	struct RenderPassCmd
	{
		TargetHandle target{};
		int viewportW{0};
		int viewportH{0};
		float projectionW{1.0f};
		float projectionH{1.0f};

		bool clear{false};
		Color clearColor{0, 0, 0, 0};

		uint32_t firstDraw{0};
		uint32_t drawCount{0};
	};

	struct RenderFrameData
	{
		Vec2 framebufferSize{1.0f, 1.0f};
		float dpiScale{1.0f};
		double time{0.0};

		std::vector<uint8_t> uploadPixels;
		std::vector<TextureUploadCmd> uploads;

		std::vector<UberVertex> vertices;
		std::vector<uint32_t> indices;
		std::vector<uint8_t> uniformData;

		std::vector<DrawCmd> draws;
		std::vector<RenderPassCmd> passes;

		void clear() noexcept
		{
			uploadPixels.clear();
			uploads.clear();
			vertices.clear();
			indices.clear();
			uniformData.clear();
			draws.clear();
			passes.clear();
		}

		bool empty() const noexcept
		{
			return uploads.empty() && passes.empty();
		}
	};

	/** @} */
} // namespace ZenitUI