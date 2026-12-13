zenitui_add_platform(sdl3)
zenitui_add_renderer(webgpu)

add_library(ZenitHost_sdl3_webgpu STATIC
    SDL3WebGPUHost.cpp
)
add_library(ZenitUI::HostSDL3WebGPU ALIAS ZenitHost_sdl3_webgpu)

target_compile_features(ZenitHost_sdl3_webgpu PUBLIC cxx_std_20)
target_link_libraries(ZenitHost_sdl3_webgpu
    PUBLIC
        ZenitUI::ZenitUI
        ZenitUI::PlatformSDL3
        ZenitUI::RendererWebGPU
)
target_include_directories(ZenitHost_sdl3_webgpu
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ZenitHost_sdl3_webgpu PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
elseif(MSVC)
    target_compile_options(ZenitHost_sdl3_webgpu PRIVATE /W4)
endif()

zenitui_register_backend(
    NAME   sdl3_webgpu
    TARGET ZenitUI::HostSDL3WebGPU
    HEADER SDL3WebGPUHost.hpp
    CLASS  ZenitUI::SDL3WebGPUHost
)