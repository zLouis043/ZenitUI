#pragma once

#include "UIContext.hpp"

#include <memory>

struct SDL_Window;

namespace ZenitUI
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \class SDL3Renderer
	 * \ingroup grp_backends
	 * \brief Reference `IRenderer` backed by a batched OpenGL 3.3 Core 2D pipeline.
	 */
	class SDL3Renderer final : public IRenderer
	{
	public:
		explicit SDL3Renderer(SDL_Window *window);
		~SDL3Renderer() override;

		SDL3Renderer(const SDL3Renderer &) = delete;
		SDL3Renderer &operator=(const SDL3Renderer &) = delete;

		void beginFrame() override;
		void endFrame() override;
		void setDpiScale(float scale) override;

		bool supports(Feature f) const override
		{
			return f == Feature::Effects ||
				   f == Feature::NestedTargets ||
				   f == Feature::TargetSubRect;
		}

		ShaderLanguage shaderLanguage() const override;

		void drawGeometry(std::span<const Vertex2D> vertices,
						  std::span<const uint32_t> indices,
						  TextureHandle tex = {}) override;
		void setGeometryMode(GeometryMode mode) override;
		GeometryMode geometryMode() const override;

		void fillRect(Rect r, Color c) override;
		void fillRoundedRect(Rect r, float radiusPx, Color c) override;
		void fillCircle(Vec2 center, float radius, Color c) override;
		void strokeRect(Rect r, float thickness, Color c) override;
		void strokeRoundedRect(Rect r, float radiusPx, float thickness, Color c) override;
		void fillBorder(Rect r, EdgeInsets sides, Color c) override;
		void drawBoxShadow(Rect r, float radiusPx, Vec2 offset, float blurPx, Color c) override;
		
		TextureHandle createTexture(int w, int h, const uint8_t *rgbaPixels = nullptr) override;
		void updateTexture(TextureHandle t, Rect region, const uint8_t *rgbaPixels) override;
		void destroyTexture(TextureHandle h) override;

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
		struct Impl;
		std::unique_ptr<Impl> impl_;
	};

	/** @} */
} // namespace ZenitUI