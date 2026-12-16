#pragma once

#include <cstdint>

namespace ZenitUI
{
	/** \addtogroup grp_core
	 *  @{
	 */

	enum class Feature
	{
		Effects,       ///< Supports fragment shaders (`pushEffect`, `popEffect`, `setEffect*`).
		NestedTargets, ///< Supports off-screen render targets (`createTarget`, `pushTarget`, `popTarget`, `drawTarget`).
		TargetSubRect, ///< Supports sub-rectangle blitting via `drawTarget(t, src, dst, tint)` for pooled targets.
	};

	enum class ShaderLanguage
	{
		None,      ///< Backend does not execute custom shaders.
		GLSL330,   ///< OpenGL 3.3 Core GLSL (`.fs` / `.vs`).
		GLSL300ES, ///< OpenGL ES 3.0 / WebGL 2 GLSL.
		SPIRV,     ///< Precompiled Vulkan / SDL_GPU SPIR-V binaries (`.frag.spv`).
		HLSL,      ///< Direct3D HLSL (`.hlsl`).
		MSL,       ///< Apple Metal Shading Language (`.metal`).
		WGSL       ///< WebGPU Shading Language (`.wgsl`).
	};

	enum class BlendMode
	{
		Alpha,         ///< Standard straight-alpha compositing (default).
		Premultiplied, ///< Premultiplied-alpha compositing for multi-draw cached FBO layers.
		Replace,       ///< Overwrite destination RGBA directly without blending (single-quad filter passes).
	};

	enum class GeometryMode
	{
		CpuTessellated, ///< Emit CPU-tessellated triangles via `Geometry2D` (`drawGeometry()`).
		GpuSdf,         ///< Render rounded rects, borders, circles, and box-shadows analytically via GPU SDF Uber-Shader.
	};

	struct RenderStats
	{
		uint32_t targetsCreated{0};
		uint32_t targetsDestroyed{0};
		uint32_t liveTargets{0};
		uint32_t pushTargetCalls{0};
		uint32_t filterPasses{0};

		void beginFrame()
		{
			targetsCreated = 0;
			targetsDestroyed = 0;
			pushTargetCalls = 0;
			filterPasses = 0;
		}

		void resetAll()
		{
			beginFrame();
			liveTargets = 0;
		}
	};

	/** @} */
} // namespace ZenitUI