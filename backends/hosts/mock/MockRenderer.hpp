#pragma once

#include "UIContext.hpp"

#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace ZenitUI::Test
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \class MockRenderer
	 * \ingroup grp_backends
	 * \brief Recording `IRenderer` that tracks draw counts, clip stacks,
	 *        render targets, dynamic textures, and shader uniforms without a GPU.
	 */
	class MockRenderer final : public IRenderer
	{
	public:
		template <typename T>
		struct CapturedUniform
		{
			std::string name;
			T value;
		};

		using CapturedFloat = CapturedUniform<float>;
		using CapturedVec2 = CapturedUniform<Vec2>;
		using CapturedVec3 = CapturedUniform<Vec3>;
		using CapturedVec4 = CapturedUniform<Vec4>;
		using CapturedColor = CapturedUniform<Color>;

		struct DynamicTexture
		{
			int width{0};
			int height{0};
			std::vector<uint8_t> pixels;
		};

		/// \name Configuration & Feature Flags
		/// @{
		float charWidth{8.0f};
		bool supportsEffects{false};
		bool supportsNestedTargets{false};
		bool supportsTargetSubRect{false};
		/// @}

		/// \name Recorded Inspection State
		/// @{
		int fillRectCount{0};
		int drawTextCount{0};
		int pushClipCount{0};
		int popClipCount{0};
		int pushEffectCount{0};
		int createTargetCount{0};
		int destroyTargetCount{0};
		int pushTargetCount{0};
		int liveTargets{0};
		int activeTargetDepth{0};
		int lastCreatedTargetW{0};
		int lastCreatedTargetH{0};
		int drawGeometryCalls{0};
		size_t verticesSubmitted{0};
		size_t indicesSubmitted{0};

		int createTextureCount{0};
		int updateTextureCount{0};
		int destroyTextureCount{0};
		int liveTextures{0};

		EffectHandle lastPushedEffect{};
		Rect lastDrawTargetSrc{};
		Rect lastDrawTargetDst{};

		std::vector<std::string> drawnTexts;
		std::vector<Rect> clipStack;
		Rect currentClip{0, 0, 1e9f, 1e9f};
		std::vector<Transform2D> transformHistory;

		std::vector<CapturedFloat> capturedFloat;
		std::vector<CapturedVec2> capturedVec2;
		std::vector<CapturedVec3> capturedVec3;
		std::vector<CapturedVec4> capturedVec4f;
		std::vector<CapturedColor> capturedColor;
		std::unordered_map<uint32_t, DynamicTexture> dynamicTextures;
		/// @}

		void reset();

		/// \name IRenderer Overrides
		/// @{
		void beginFrame() override;
		void endFrame() override;
		void setDpiScale(float scale) override;
		bool supports(Feature f) const override;

		void fillRect(Rect r, Color c) override;
		void fillRoundedRect(Rect r, float radiusPx, Color c) override;
		void fillCircle(Vec2 center, float radius, Color c) override;
		void strokeRect(Rect r, float thickness, Color c) override;
		void strokeRoundedRect(Rect r, float radiusPx, float thickness, Color c) override;
		void drawTexture(TextureHandle t, Rect src, Rect dst, Color tint) override;
		void drawNineSlice(TextureHandle t, NineSlice s, Rect dst, Color tint) override;
		void drawGeometry(std::span<const Vertex2D> vertices,
						  std::span<const uint32_t> indices,
						  TextureHandle tex = {}) override;

		TextureHandle createTexture(int w, int h, const uint8_t *rgbaPixels = nullptr) override;
		void updateTexture(TextureHandle t, Rect region, const uint8_t *rgbaPixels) override;
		void destroyTexture(TextureHandle t) override;

		EffectHandle createEffect(std::string_view fsSource,
								  std::string_view vsSource = {}) override;
		void destroyEffect(EffectHandle e) override;

		void pushTransform(const Transform2D &t) override;
		void popTransform() override;
		void pushEffect(EffectHandle e) override;
		void popEffect() override;
		void pushClip(Rect r) override;
		void popClip() override;
		Rect getClipRect() const override;

		TargetHandle createTarget(int w, int h) override;
		void destroyTarget(TargetHandle t) override;
		void pushTarget(TargetHandle t) override;
		void popTarget() override;
		void drawTarget(TargetHandle t, Rect dst, Color tint) override;
		void drawTarget(TargetHandle t, Rect src, Rect dst, Color tint) override;
		bool inTarget() const override;
		void clearTarget(TargetHandle t, Color c) override;

		void setEffectFloat(EffectHandle e, const char *name, float value) override;
		void setEffectVec2(EffectHandle e, const char *name, Vec2 value) override;
		void setEffectVec3(EffectHandle e, const char *name, Vec3 value) override;
		void setEffectVec4f(EffectHandle e, const char *name, Vec4 value) override;
		void setEffectVec4(EffectHandle e, const char *name, Color value) override;
		/// @}

	private:
		uint32_t nextTargetId_{1000};
		uint32_t nextTextureId_{2000};
		uint32_t nextEffectId_{3000};
	};

	/** @} */
} // namespace ZenitUI::Test