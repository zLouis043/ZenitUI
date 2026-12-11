#include "TestFramework.hpp"
#include "../backends/renderers/vulkan/SpirvReflector.hpp"

#include <cstring>
#include <fstream>
#include <initializer_list>
#include <span>
#include <vector>

using namespace ZenitUI;

TEST(VulkanSpirvReflector, reflects_effect_params_and_extra_samplers)
{
	auto emitOp = [](std::vector<uint32_t> &w, uint16_t op, std::initializer_list<uint32_t> args)
	{
		w.push_back((static_cast<uint32_t>(args.size() + 1u) << 16) | op);
		for (uint32_t a : args)
			w.push_back(a);
	};
	auto emitStrOp = [](std::vector<uint32_t> &w, uint16_t op, std::initializer_list<uint32_t> prefix, const char *str)
	{
		const size_t strBytes = std::strlen(str) + 1;
		const size_t strWords = (strBytes + 3) / 4;
		const size_t totalWords = 1 + prefix.size() + strWords;
		w.push_back((static_cast<uint32_t>(totalWords) << 16) | op);
		for (uint32_t p : prefix)
			w.push_back(p);
		const size_t start = w.size();
		w.resize(start + strWords, 0u);
		std::memcpy(&w[start], str, strBytes);
	};

	// Synthetic SPIR-V module:
	//   layout(set=0, binding=1, std140) uniform EffectParams { vec2 u_TexSize; float radius; vec4 tint; };
	//   layout(set=0, binding=2) uniform sampler2D u_Noise;
	std::vector<uint32_t> spv = {
		VulkanDetail::kSpvMagic, 0x00010300u, 0u, 20u, 0u};

	emitStrOp(spv, VulkanDetail::kSpvOpName, {10}, "u_Noise");
	emitStrOp(spv, VulkanDetail::kSpvOpMemberName, {5, 0}, "u_TexSize");
	emitStrOp(spv, VulkanDetail::kSpvOpMemberName, {5, 1}, "radius");
	emitStrOp(spv, VulkanDetail::kSpvOpMemberName, {5, 2}, "tint");

	emitOp(spv, VulkanDetail::kSpvOpDecorate, {7, VulkanDetail::kSpvDecBinding, 1});
	emitOp(spv, VulkanDetail::kSpvOpDecorate, {10, VulkanDetail::kSpvDecBinding, 2});
	emitOp(spv, VulkanDetail::kSpvOpMemberDecorate, {5, 0, VulkanDetail::kSpvDecOffset, 0});
	emitOp(spv, VulkanDetail::kSpvOpMemberDecorate, {5, 1, VulkanDetail::kSpvDecOffset, 8});
	emitOp(spv, VulkanDetail::kSpvOpMemberDecorate, {5, 2, VulkanDetail::kSpvDecOffset, 16});

	emitOp(spv, VulkanDetail::kSpvOpTypeFloat, {1, 32});
	emitOp(spv, VulkanDetail::kSpvOpTypeVector, {2, 1, 2}); // vec2
	emitOp(spv, VulkanDetail::kSpvOpTypeVector, {3, 1, 4}); // vec4
	emitOp(spv, VulkanDetail::kSpvOpTypeStruct, {5, 2, 1, 3});
	emitOp(spv, VulkanDetail::kSpvOpTypePointer, {6, VulkanDetail::kSpvStorageUniform, 5});
	emitOp(spv, VulkanDetail::kSpvOpVariable, {6, 7, VulkanDetail::kSpvStorageUniform});

	emitOp(spv, VulkanDetail::kSpvOpTypeSampledImage, {8, 1});
	emitOp(spv, VulkanDetail::kSpvOpTypePointer, {9, VulkanDetail::kSpvStorageUniformConstant, 8});
	emitOp(spv, VulkanDetail::kSpvOpVariable, {9, 10, VulkanDetail::kSpvStorageUniformConstant});

	std::span<const uint8_t> bytes(reinterpret_cast<const uint8_t *>(spv.data()), spv.size() * sizeof(uint32_t));
	UniformLayout layout{};
	VulkanDetail::reflectSpirv(bytes, layout);

	CHECK(layout.blockSize == 32u);
	CHECK(layout.fields.size() == 3u);
	CHECK(layout.fields[0].name == "u_TexSize" && layout.fields[0].offset == 0u && layout.fields[0].type == UniformFieldType::Vec2);
	CHECK(layout.fields[1].name == "radius" && layout.fields[1].offset == 8u && layout.fields[1].type == UniformFieldType::Float);
	CHECK(layout.fields[2].name == "tint" && layout.fields[2].offset == 16u && layout.fields[2].type == UniformFieldType::Vec4);
	CHECK(layout.extraTextures.size() == 1u);
	CHECK(layout.extraTextures[0].name == "u_Noise" && layout.extraTextures[0].slot == 0u);

	// Also verify compiled blur.frag.spv if available in working directory
	std::ifstream f("assets/shaders/spv/blur.frag.spv", std::ios::binary);
	if (f)
	{
		std::vector<uint8_t> fileBytes((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
		UniformLayout blurLayout{};
		VulkanDetail::reflectSpirv(fileBytes, blurLayout);
		CHECK(blurLayout.blockSize >= 20u);
		CHECK(blurLayout.fields.size() == 3u);
	}
}