#pragma once

#include "UIContext.hpp"

#include <memory>
#include <vector>

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \class RaylibRenderer
	 * \ingroup grp_backends
	 * \brief Reference `IRenderer` backed by Raylib / `rlgl`.
	 */
	class RaylibRenderer final : public IRenderer
	{
	public:
		RaylibRenderer();
		~RaylibRenderer() override;

		RaylibRenderer(const RaylibRenderer &) = delete;
		RaylibRenderer &operator=(const RaylibRenderer &) = delete;

		void beginFrame() override;
		void endFrame() override;
		void setDpiScale(float scale) override;

		bool supports(Feature f) const override
		{
			return f == Feature::Effects ||
				   f == Feature::NestedTargets ||
				   f == Feature::TargetSubRect;
		}

		ShaderLanguage shaderLanguage() const override { return ShaderLanguage::GLSL330; }

		void fillRect(Rect r, Color c) override;
		void fillRoundedRect(Rect r, float radiusPx, Color c) override;
		void fillCircle(Vec2 center, float radius, Color c) override;
		void strokeRect(Rect r, float thickness, Color c) override;
		void drawGeometry(std::span<const Vertex2D> vertices,
						  std::span<const uint32_t> indices,
						  TextureHandle tex = {}) override;

		void drawTexture(TextureHandle t, Rect src, Rect dst, Color tint) override;
		void drawNineSlice(TextureHandle t, NineSlice s, Rect dst, Color tint) override;
		TextureHandle createTexture(int w, int h, const uint8_t *rgbaPixels = nullptr) override;
		void updateTexture(TextureHandle t, Rect region, const uint8_t *rgbaPixels) override;
		void destroyTexture(TextureHandle t) override;

		EffectHandle createEffect(std::string_view fsSource,
								  std::string_view vsSource = {}) override;
		void destroyEffect(EffectHandle e) override;

		void pushTransform(const Transform2D &t) override;
		void popTransform() override;
		void pushClip(Rect r) override;
		void popClip() override;
		Rect getClipRect() const override;
		void pushEffect(EffectHandle e) override;
		void popEffect() override;
		void setBlendMode(BlendMode mode) override;

		void setEffectFloat(EffectHandle e, const char *name, float value) override;
		void setEffectVec2(EffectHandle e, const char *name, Vec2 value) override;
		void setEffectVec3(EffectHandle e, const char *name, Vec3 value) override;
		void setEffectVec4f(EffectHandle e, const char *name, Vec4 value) override;
		void setEffectVec4(EffectHandle e, const char *name, Color value) override;

		TargetHandle createTarget(int w, int h) override;
		void destroyTarget(TargetHandle t) override;
		void pushTarget(TargetHandle t) override;
		void popTarget() override;
		void drawTarget(TargetHandle t, Rect dst, Color tint) override;
		void drawTarget(TargetHandle t, Rect src, Rect dst, Color tint) override;
		bool inTarget() const override;
		void clearTarget(TargetHandle t, Color c) override;

	private:
		struct Resources;
		struct TargetState
		{
			TargetHandle target{};
			bool clipActive{false};
			Rect currentClip{0, 0, 0, 0};
			std::vector<Rect> clipStack;
			std::vector<Transform2D> transformStack;
			int targetW{0};
			int targetH{0};
		};

		Rect transformClipToScreen(const Rect &local) const;
		void applyScissor(const Rect &clip);
		void suspendRenderState();
		void restoreRenderState();

		std::unique_ptr<Resources> res_;

		std::vector<TargetState> targetStates_;
		std::vector<Rect> clipStack_;
		std::vector<Transform2D> transformStack_;
		std::vector<EffectHandle> effectStack_;

		bool clipActive_{false};
		Rect currentClip_{0, 0, 0, 0};
		float dpiScale_{1.0f};
		BlendMode blendMode_{BlendMode::Alpha};

		bool insideTarget_{false};
		TargetHandle currentTarget_{};
		int currentTargetW_{0};
		int currentTargetH_{0};
	};

	/** @} */
} // namespace ZenitUI