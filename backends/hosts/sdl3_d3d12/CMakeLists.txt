if(NOT WIN32)
    message(FATAL_ERROR "ZenitUI sdl3_d3d12 host is only supported on Windows.")
endif()

zenitui_add_platform(sdl3)
zenitui_add_renderer(d3d12)

add_library(ZenitHost_sdl3_d3d12 STATIC
    SDL3D3D12Host.cpp
)
add_library(ZenitUI::HostSDL3D3D12 ALIAS ZenitHost_sdl3_d3d12)

target_compile_features(ZenitHost_sdl3_d3d12 PUBLIC cxx_std_20)
target_link_libraries(ZenitHost_sdl3_d3d12
    PUBLIC
        ZenitUI::ZenitUI
        ZenitUI::PlatformSDL3
        ZenitUI::RendererD3D12
    PRIVATE
        d3d12
        dxgi
)
target_include_directories(ZenitHost_sdl3_d3d12
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ZenitHost_sdl3_d3d12 PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
elseif(MSVC)
    target_compile_options(ZenitHost_sdl3_d3d12 PRIVATE /W4)
endif()

zenitui_register_backend(
    NAME   sdl3_d3d12
    TARGET ZenitUI::HostSDL3D3D12
    HEADER SDL3D3D12Host.hpp
    CLASS  ZenitUI::SDL3D3D12Host
)