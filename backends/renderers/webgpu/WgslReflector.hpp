#pragma once

#include "render/RenderTypes.hpp"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <string_view>

namespace ZenitUI::WebGPUDetail
{
	inline uint32_t alignUpU32(uint32_t v, uint32_t a) noexcept
	{
		const uint32_t align = (a > 1u) ? a : 1u;
		return ((v + align - 1u) / align) * align;
	}

	inline std::string stripWgslComments(std::string_view src)
	{
		std::string out;
		out.reserve(src.size());
		size_t i = 0;
		const size_t n = src.size();
		int blockDepth = 0;

		while (i < n)
		{
			if (blockDepth > 0)
			{
				if (i + 1 < n && src[i] == '/' && src[i + 1] == '*')
				{
					++blockDepth;
					i += 2;
				}
				else if (i + 1 < n && src[i] == '*' && src[i + 1] == '/')
				{
					--blockDepth;
					i += 2;
				}
				else
				{
					if (src[i] == '\n')
						out.push_back('\n');
					++i;
				}
				continue;
			}

			if (i + 1 < n && src[i] == '/' && src[i + 1] == '/')
			{
				i += 2;
				while (i < n && src[i] != '\n')
					++i;
			}
			else if (i + 1 < n && src[i] == '/' && src[i + 1] == '*')
			{
				blockDepth = 1;
				i += 2;
			}
			else
			{
				out.push_back(src[i]);
				++i;
			}
		}
		return out;
	}

	inline std::string_view trimWs(std::string_view sv) noexcept
	{
		while (!sv.empty() && std::isspace(static_cast<unsigned char>(sv.front())))
			sv.remove_prefix(1);
		while (!sv.empty() && std::isspace(static_cast<unsigned char>(sv.back())))
			sv.remove_suffix(1);
		return sv;
	}

	inline bool isIdentChar(char c) noexcept
	{
		return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
	}

	inline bool parseWgslFieldType(std::string_view rawType,
								   UniformFieldType &outType,
								   uint32_t &outSize,
								   uint32_t &outAlign,
								   bool &outSupported)
	{
		std::string t;
		t.reserve(rawType.size());
		for (char c : rawType)
		{
			if (!std::isspace(static_cast<unsigned char>(c)))
				t.push_back(c);
		}

		outSupported = true;
		if (t == "f32")
		{
			outType = UniformFieldType::Float;
			outSize = 4;
			outAlign = 4;
			return true;
		}
		if (t == "i32" || t == "u32")
		{
			outType = UniformFieldType::Int;
			outSize = 4;
			outAlign = 4;
			return true;
		}
		if (t == "vec2<f32>" || t == "vec2f")
		{
			outType = UniformFieldType::Vec2;
			outSize = 8;
			outAlign = 8;
			return true;
		}
		if (t == "vec3<f32>" || t == "vec3f")
		{
			outType = UniformFieldType::Vec3;
			outSize = 12;
			outAlign = 16;
			return true;
		}
		if (t == "vec4<f32>" || t == "vec4f")
		{
			outType = UniformFieldType::Vec4;
			outSize = 16;
			outAlign = 16;
			return true;
		}
		if (t == "mat4x4<f32>" || t == "mat4x4f")
		{
			outType = UniformFieldType::Mat4;
			outSize = 64;
			outAlign = 16;
			return true;
		}

		// Unsupported WGSL numeric vectors still occupy known alignment/size in the struct
		outSupported = false;
		if (t == "vec2<i32>" || t == "vec2<u32>" || t == "vec2i" || t == "vec2u")
		{
			outSize = 8;
			outAlign = 8;
			return true;
		}
		if (t == "vec3<i32>" || t == "vec3<u32>" || t == "vec3i" || t == "vec3u")
		{
			outSize = 12;
			outAlign = 16;
			return true;
		}
		if (t == "vec4<i32>" || t == "vec4<u32>" || t == "vec4i" || t == "vec4u")
		{
			outSize = 16;
			outAlign = 16;
			return true;
		}
		return false;
	}

	inline bool parseAttrUint(std::string_view text, std::string_view attrName, uint32_t &outVal)
	{
		size_t pos = text.find(attrName);
		while (pos != std::string_view::npos)
		{
			size_t p = pos + attrName.size();
			while (p < text.size() && std::isspace(static_cast<unsigned char>(text[p])))
				++p;
			if (p < text.size() && text[p] == '(')
			{
				++p;
				while (p < text.size() && std::isspace(static_cast<unsigned char>(text[p])))
					++p;
				size_t start = p;
				while (p < text.size() && std::isdigit(static_cast<unsigned char>(text[p])))
					++p;
				if (p > start)
				{
					outVal = static_cast<uint32_t>(std::strtoul(std::string(text.substr(start, p - start)).c_str(), nullptr, 10));
					return true;
				}
			}
			pos = text.find(attrName, pos + attrName.size());
		}
		return false;
	}

	inline bool reflectWgsl(std::string_view wgslSource, UniformLayout &out)
	{
		out.fields.clear();
		out.extraTextures.clear();
		out.blockSize = 0;

		if (wgslSource.empty())
			return true;

		const std::string clean = stripWgslComments(wgslSource);
		const std::string_view sv(clean);

		std::string uniformStructName;
		bool hasUniformBinding = false;

		// 1. Scan @binding(N) declarations for uniform block (@binding(3)) and extra textures (@binding(4..5))
		size_t searchPos = 0;
		while (true)
		{
			const size_t bPos = sv.find("@binding", searchPos);
			if (bPos == std::string_view::npos)
				break;

			const size_t semi = sv.find(';', bPos);
			if (semi == std::string_view::npos)
				break;

			const std::string_view decl = sv.substr(bPos, semi - bPos);
			searchPos = semi + 1;

			uint32_t bindingIdx = UINT32_MAX;
			if (!parseAttrUint(decl, "@binding", bindingIdx))
				continue;

			const size_t varPos = decl.find("var");
			if (varPos == std::string_view::npos)
				continue;

			size_t p = varPos + 3;
			while (p < decl.size() && std::isspace(static_cast<unsigned char>(decl[p])))
				++p;

			bool isUniformVar = false;
			if (p < decl.size() && decl[p] == '<')
			{
				const size_t closeAngle = decl.find('>', p);
				if (closeAngle == std::string_view::npos)
					continue;
				const std::string_view addrSpace = decl.substr(p + 1, closeAngle - p - 1);
				if (addrSpace.find("uniform") != std::string_view::npos)
					isUniformVar = true;
				p = closeAngle + 1;
			}

			while (p < decl.size() && std::isspace(static_cast<unsigned char>(decl[p])))
				++p;
			const size_t nameStart = p;
			while (p < decl.size() && isIdentChar(decl[p]))
				++p;
			const std::string_view varName = decl.substr(nameStart, p - nameStart);

			const size_t colonPos = decl.find(':', p);
			if (colonPos == std::string_view::npos)
				continue;
			const std::string_view typeName = trimWs(decl.substr(colonPos + 1));

			if (isUniformVar && bindingIdx == 3u && !typeName.empty())
			{
				uniformStructName = std::string(typeName);
				hasUniformBinding = true;
			}
			else if (!isUniformVar &&
					 bindingIdx >= 4u &&
					 bindingIdx < 4u + kMaxExtraEffectTextures &&
					 typeName.find("texture_") != std::string_view::npos &&
					 !varName.empty())
			{
				out.extraTextures.push_back(TextureSlotDesc{
					std::string(varName),
					bindingIdx - 4u});
			}
		}

		if (uniformStructName.empty())
			uniformStructName = "EffectParams";

		// 2. Locate `struct <uniformStructName> { ... }`
		size_t sPos = 0;
		std::string_view structBody;
		while (true)
		{
			sPos = sv.find("struct", sPos);
			if (sPos == std::string_view::npos)
				break;

			if (sPos > 0 && isIdentChar(sv[sPos - 1]))
			{
				sPos += 6;
				continue;
			}
			size_t p = sPos + 6;
			if (p < sv.size() && isIdentChar(sv[p]))
			{
				sPos += 6;
				continue;
			}
			while (p < sv.size() && std::isspace(static_cast<unsigned char>(sv[p])))
				++p;
			const size_t nameStart = p;
			while (p < sv.size() && isIdentChar(sv[p]))
				++p;
			const std::string_view sName = sv.substr(nameStart, p - nameStart);

			while (p < sv.size() && std::isspace(static_cast<unsigned char>(sv[p])))
				++p;
			if (p < sv.size() && sv[p] == '{')
			{
				const size_t bodyStart = p + 1;
				const size_t bodyEnd = sv.find('}', bodyStart);
				if (bodyEnd == std::string_view::npos)
					break;
				if (sName == uniformStructName)
				{
					structBody = sv.substr(bodyStart, bodyEnd - bodyStart);
					break;
				}
				sPos = bodyEnd + 1;
			}
			else
			{
				sPos = p;
			}
		}

		if (structBody.empty())
			return !hasUniformBinding;

		// 3. Parse top-level comma-separated struct members with WGSL alignment rules.
		// Fail closed on malformed members or unsupported field types so subsequent
		// field offsets can never be silently corrupted.
		uint32_t cursor = 0;
		uint32_t maxAlign = 16u;

		size_t start = 0;
		while (start < structBody.size())
		{
			size_t comma = start;
			int angleDepth = 0;
			int parenDepth = 0;
			while (comma < structBody.size())
			{
				const char c = structBody[comma];
				if (c == '<')
					++angleDepth;
				else if (c == '>' && angleDepth > 0)
					--angleDepth;
				else if (c == '(')
					++parenDepth;
				else if (c == ')' && parenDepth > 0)
					--parenDepth;
				else if (c == ',' && angleDepth == 0 && parenDepth == 0)
					break;
				++comma;
			}

			std::string_view member = trimWs(structBody.substr(start, comma - start));
			start = (comma < structBody.size()) ? (comma + 1) : structBody.size();
			if (member.empty())
				continue;

			uint32_t attrAlign = 1u;
			uint32_t attrSize = 0u;
			parseAttrUint(member, "@align", attrAlign);
			parseAttrUint(member, "@size", attrSize);

			// Strip leading @attributes(...) before member name
			size_t p = 0;
			while (p < member.size())
			{
				while (p < member.size() && std::isspace(static_cast<unsigned char>(member[p])))
					++p;
				if (p < member.size() && member[p] == '@')
				{
					++p;
					while (p < member.size() && isIdentChar(member[p]))
						++p;
					while (p < member.size() && std::isspace(static_cast<unsigned char>(member[p])))
						++p;
					if (p < member.size() && member[p] == '(')
					{
						int depth = 1;
						++p;
						while (p < member.size() && depth > 0)
						{
							if (member[p] == '(')
								++depth;
							else if (member[p] == ')')
								--depth;
							++p;
						}
					}
				}
				else
				{
					break;
				}
			}

			member = trimWs(member.substr(p));
			const size_t colon = member.find(':');
			if (colon == std::string_view::npos)
			{
				out.fields.clear();
				out.blockSize = 0;
				return false;
			}

			const std::string_view fieldName = trimWs(member.substr(0, colon));
			const std::string_view fieldTypeStr = trimWs(member.substr(colon + 1));

			UniformFieldType ftype = UniformFieldType::Float;
			uint32_t fsize = 0;
			uint32_t falign = 4;
			bool supported = false;
			if (!parseWgslFieldType(fieldTypeStr, ftype, fsize, falign, supported))
			{
				out.fields.clear();
				out.blockSize = 0;
				return false;
			}

			const uint32_t effectiveAlign = std::max(falign, attrAlign);
			const uint32_t effectiveSize = std::max(fsize, attrSize);
			const uint32_t offset = alignUpU32(cursor, effectiveAlign);

			if (supported && !fieldName.empty())
			{
				out.fields.push_back(UniformFieldDesc{
					std::string(fieldName),
					offset,
					fsize,
					ftype});
			}

			cursor = offset + effectiveSize;
			maxAlign = std::max(maxAlign, effectiveAlign);
		}

		if (cursor > 0)
			out.blockSize = alignUpU32(cursor, maxAlign);
		return true;
	}
} // namespace ZenitUI::WebGPUDetail