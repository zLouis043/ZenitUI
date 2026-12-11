#pragma once

#include "render/IGpuBackend.hpp"

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <span>
#include <string>
#include <unordered_map>
#include <vector>

namespace ZenitUI::VulkanDetail
{
	inline constexpr uint32_t kSpvMagic = 0x07230203u;
	inline constexpr uint16_t kSpvOpName = 5u;
	inline constexpr uint16_t kSpvOpMemberName = 6u;
	inline constexpr uint16_t kSpvOpTypeInt = 21u;
	inline constexpr uint16_t kSpvOpTypeFloat = 22u;
	inline constexpr uint16_t kSpvOpTypeVector = 23u;
	inline constexpr uint16_t kSpvOpTypeMatrix = 24u;
	inline constexpr uint16_t kSpvOpTypeSampledImage = 27u;
	inline constexpr uint16_t kSpvOpTypeStruct = 30u;
	inline constexpr uint16_t kSpvOpTypePointer = 32u;
	inline constexpr uint16_t kSpvOpVariable = 59u;
	inline constexpr uint16_t kSpvOpDecorate = 71u;
	inline constexpr uint16_t kSpvOpMemberDecorate = 72u;

	inline constexpr uint32_t kSpvDecBinding = 33u;
	inline constexpr uint32_t kSpvDecOffset = 35u;
	inline constexpr uint32_t kSpvStorageUniformConstant = 0u;
	inline constexpr uint32_t kSpvStorageUniform = 2u;

	inline uint32_t alignUpU32(uint32_t v, uint32_t a) noexcept
	{
		const uint32_t align = (a > 1u) ? a : 1u;
		return ((v + align - 1u) / align) * align;
	}

	inline std::string readSpvString(const uint32_t *words, uint32_t maxWords)
	{
		std::string out;
		const char *chars = reinterpret_cast<const char *>(words);
		const size_t maxBytes = static_cast<size_t>(maxWords) * 4u;
		for (size_t i = 0; i < maxBytes && chars[i] != '\0'; ++i)
			out.push_back(chars[i]);
		return out;
	}

	/**
	 * \brief Reflect ZenitUI's `EffectParams` (set 0, binding 1) uniform block
	 *        and optional extra sampled-image bindings (bindings 2..3 -> slots 0..1)
	 *        from a SPIR-V binary preserving `OpName` / `OpMemberName`.
	 */
	inline void reflectSpirv(std::span<const uint8_t> bytecode, UniformLayout &out)
	{
		if (bytecode.size() < 20 || (bytecode.size() % 4) != 0)
			return;

		const size_t wordCount = bytecode.size() / 4;
		std::vector<uint32_t> words(wordCount);
		std::memcpy(words.data(), bytecode.data(), bytecode.size());
		if (words[0] != kSpvMagic)
			return;

		struct TypeInfo
		{
			enum class Kind
			{
				Unknown,
				Float,
				Int,
				Vector,
				Matrix,
				Struct,
				Pointer,
				SampledImage
			} kind{Kind::Unknown};
			uint32_t elemType{0};
			uint32_t count{0};
			std::vector<uint32_t> members;
		};

		struct VarInfo
		{
			uint32_t ptrType{0};
			uint32_t storageClass{0};
		};

		std::unordered_map<uint32_t, std::string> names;
		std::unordered_map<uint64_t, std::string> memberNames;
		std::unordered_map<uint32_t, uint32_t> bindings;
		std::unordered_map<uint64_t, uint32_t> memberOffsets;
		std::unordered_map<uint32_t, TypeInfo> types;
		std::unordered_map<uint32_t, VarInfo> vars;

		auto packKey = [](uint32_t id, uint32_t member) -> uint64_t
		{
			return (static_cast<uint64_t>(id) << 32) | static_cast<uint64_t>(member);
		};

		size_t i = 5;
		while (i < wordCount)
		{
			const uint32_t header = words[i];
			const uint16_t op = static_cast<uint16_t>(header & 0xFFFFu);
			const uint16_t len = static_cast<uint16_t>(header >> 16);
			if (len == 0 || i + len > wordCount)
				break;

			switch (op)
			{
			case kSpvOpName:
				if (len >= 3)
					names[words[i + 1]] = readSpvString(&words[i + 2], len - 2u);
				break;
			case kSpvOpMemberName:
				if (len >= 4)
					memberNames[packKey(words[i + 1], words[i + 2])] = readSpvString(&words[i + 3], len - 3u);
				break;
			case kSpvOpDecorate:
				if (len >= 4 && words[i + 2] == kSpvDecBinding)
					bindings[words[i + 1]] = words[i + 3];
				break;
			case kSpvOpMemberDecorate:
				if (len >= 5 && words[i + 3] == kSpvDecOffset)
					memberOffsets[packKey(words[i + 1], words[i + 2])] = words[i + 4];
				break;
			case kSpvOpTypeInt:
				if (len >= 4)
					types[words[i + 1]] = {TypeInfo::Kind::Int, 0, words[i + 2], {}};
				break;
			case kSpvOpTypeFloat:
				if (len >= 3)
					types[words[i + 1]] = {TypeInfo::Kind::Float, 0, words[i + 2], {}};
				break;
			case kSpvOpTypeVector:
				if (len >= 4)
					types[words[i + 1]] = {TypeInfo::Kind::Vector, words[i + 2], words[i + 3], {}};
				break;
			case kSpvOpTypeMatrix:
				if (len >= 4)
					types[words[i + 1]] = {TypeInfo::Kind::Matrix, words[i + 2], words[i + 3], {}};
				break;
			case kSpvOpTypeSampledImage:
				if (len >= 3)
					types[words[i + 1]] = {TypeInfo::Kind::SampledImage, words[i + 2], 0, {}};
				break;
			case kSpvOpTypeStruct:
				if (len >= 2)
				{
					TypeInfo ti{};
					ti.kind = TypeInfo::Kind::Struct;
					for (uint16_t m = 2; m < len; ++m)
						ti.members.push_back(words[i + m]);
					types[words[i + 1]] = std::move(ti);
				}
				break;
			case kSpvOpTypePointer:
				if (len >= 4)
					types[words[i + 1]] = {TypeInfo::Kind::Pointer, words[i + 3], words[i + 2], {}};
				break;
			case kSpvOpVariable:
				if (len >= 4)
					vars[words[i + 2]] = {words[i + 1], words[i + 3]};
				break;
			default:
				break;
			}
			i += len;
		}

		for (const auto &[varId, var] : vars)
		{
			auto bit = bindings.find(varId);
			if (bit == bindings.end())
				continue;
			const uint32_t binding = bit->second;

			auto ptit = types.find(var.ptrType);
			if (ptit == types.end() || ptit->second.kind != TypeInfo::Kind::Pointer)
				continue;
			const uint32_t pointeeId = ptit->second.elemType;
			auto tit = types.find(pointeeId);
			if (tit == types.end())
				continue;

			if (var.storageClass == kSpvStorageUniform && binding == 1u &&
				tit->second.kind == TypeInfo::Kind::Struct)
			{
				uint32_t maxEnd = 0;
				for (uint32_t m = 0; m < tit->second.members.size(); ++m)
				{
					const uint64_t mk = packKey(pointeeId, m);
					auto nit = memberNames.find(mk);
					auto oit = memberOffsets.find(mk);
					if (nit == memberNames.end() || oit == memberOffsets.end())
						continue;

					const uint32_t offset = oit->second;
					const auto &mt = types[tit->second.members[m]];
					UniformFieldType ftype = UniformFieldType::Float;
					uint32_t fsize = 4;

					if (mt.kind == TypeInfo::Kind::Float)
					{
						ftype = UniformFieldType::Float;
						fsize = 4;
					}
					else if (mt.kind == TypeInfo::Kind::Int)
					{
						ftype = UniformFieldType::Int;
						fsize = 4;
					}
					else if (mt.kind == TypeInfo::Kind::Vector)
					{
						if (mt.count == 2)
						{
							ftype = UniformFieldType::Vec2;
							fsize = 8;
						}
						else if (mt.count == 3)
						{
							ftype = UniformFieldType::Vec3;
							fsize = 12;
						}
						else if (mt.count == 4)
						{
							ftype = UniformFieldType::Vec4;
							fsize = 16;
						}
					}
					else if (mt.kind == TypeInfo::Kind::Matrix)
					{
						ftype = UniformFieldType::Mat4;
						fsize = 64;
					}

					out.fields.push_back(UniformFieldDesc{nit->second, offset, fsize, ftype});
					maxEnd = std::max(maxEnd, offset + fsize);
				}
				if (maxEnd > 0)
					out.blockSize = alignUpU32(maxEnd, 16u);
			}
			else if (var.storageClass == kSpvStorageUniformConstant &&
					 tit->second.kind == TypeInfo::Kind::SampledImage &&
					 binding >= 2u && binding < 2u + kMaxExtraEffectTextures)
			{
				auto nit = names.find(varId);
				if (nit != names.end() && !nit->second.empty())
					out.extraTextures.push_back(TextureSlotDesc{nit->second, binding - 2u});
			}
		}
	}
} // namespace ZenitUI::VulkanDetail