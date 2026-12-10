#pragma once

#include "RenderFrameData.hpp"

#include <cstdint>
#include <string_view>

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	struct GpuCapabilities
	{
		ShaderLanguage shaderLanguage{ShaderLanguage::None};
		bool supportsEffects{false};
		bool supportsNestedTargets{false};
		bool supportsTargetSubRect{false};
		bool supportsNativeReflection{false};
		bool supportsGpuSdf{true};

		uint32_t maxTextureSize{4096};
		uint32_t maxUniformBlockSize{4096};
		uint32_t uniformAlignment{256};
	};

	class IGpuBackend
	{
	public:
		virtual ~IGpuBackend() = default;

		virtual std::string_view name() const = 0;
		virtual GpuCapabilities capabilities() const = 0;

		virtual TextureHandle createTexture(int w, int h, const uint8_t *rgbaPixels = nullptr) = 0;
		virtual void destroyTexture(TextureHandle t) = 0;

		virtual TargetHandle createTarget(int w, int h) = 0;
		virtual void destroyTarget(TargetHandle t) = 0;
		virtual TextureHandle targetTexture(TargetHandle t) const = 0;
		virtual bool targetsOriginBottomLeft() const noexcept { return false; }

		virtual EffectHandle createEffect(const EffectDesc &desc,
										  UniformLayout *outReflectedLayout = nullptr) = 0;
		virtual void destroyEffect(EffectHandle e) = 0;

		virtual void submit(const RenderFrameData &frame,
							void *nativeFrameContext = nullptr) = 0;
	};

	/** @} */
} // namespace ZenitUI