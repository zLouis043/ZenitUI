#pragma once

// Shared ZenitUI canonical effect contract for offline Slang compilation.
// Users writing native shaders do not need Slang; this header is used by
// tools/compile_shaders.cmake to keep built-in effects in sync across all 6 GPU backends.

#if defined(ZENIT_TARGET_HLSL)
    #define ZENIT_FS_ENTRY main
    Texture2D    u_Texture : register(t0);
    SamplerState u_Sampler : register(s0);
    #define ZENIT_EXTRA_TEXTURE(idx, name) Texture2D name : register(t##idx)
    #define ZENIT_EFFECT_PARAMS_BEGIN cbuffer EffectParams : register(b1) {
    #define ZENIT_EFFECT_PARAMS_END   };
    float4 zenitSampleMain(float2 uv) { return u_Texture.Sample(u_Sampler, uv); }
    float4 zenitSampleExtra(Texture2D tex, float2 uv) { return tex.Sample(u_Sampler, uv); }

#elif defined(ZENIT_TARGET_METAL)
    #define ZENIT_FS_ENTRY fs_main
    Texture2D    u_Texture : register(t0);
    SamplerState u_Sampler : register(s0);
    #define ZENIT_EXTRA_TEXTURE(idx, name) Texture2D name : register(t##idx)
    #define ZENIT_EFFECT_PARAMS_BEGIN cbuffer EffectParams : register(b1) {
    #define ZENIT_EFFECT_PARAMS_END   };
    float4 zenitSampleMain(float2 uv) { return u_Texture.Sample(u_Sampler, uv); }
    float4 zenitSampleExtra(Texture2D tex, float2 uv) { return tex.Sample(u_Sampler, uv); }

#elif defined(ZENIT_TARGET_WGSL)
    #define ZENIT_FS_ENTRY fs_main
    [[vk::binding(1, 0)]] SamplerState u_Sampler;
    [[vk::binding(2, 0)]] Texture2D    u_Texture;
    #define ZENIT_EXTRA_TEXTURE(slotBinding, name) [[vk::binding(slotBinding, 0)]] Texture2D name
    #define ZENIT_EFFECT_PARAMS_BEGIN [[vk::binding(3, 0)]] cbuffer EffectParams {
    #define ZENIT_EFFECT_PARAMS_END   };
    float4 zenitSampleMain(float2 uv) { return u_Texture.Sample(u_Sampler, uv); }
    float4 zenitSampleExtra(Texture2D tex, float2 uv) { return tex.Sample(u_Sampler, uv); }

#else
    // Vulkan (SPIR-V) and OpenGL (GLSL 330) use combined image samplers
    #define ZENIT_FS_ENTRY fs_main
    [[vk::binding(0, 0)]] Sampler2D u_Texture;
    #define ZENIT_EXTRA_TEXTURE(vkBinding, name) [[vk::binding(vkBinding, 0)]] Sampler2D name
    #define ZENIT_EFFECT_PARAMS_BEGIN [[vk::binding(1, 0)]] cbuffer EffectParams {
    #define ZENIT_EFFECT_PARAMS_END   };
    float4 zenitSampleMain(float2 uv) { return u_Texture.Sample(uv); }
    float4 zenitSampleExtra(Sampler2D tex, float2 uv) { return tex.Sample(uv); }
#endif

struct ZenitEffectIn
{
    float4 pos     : SV_Position;
    float2 v_UV    : TEXCOORD0;
    float4 v_Color : COLOR0;
};