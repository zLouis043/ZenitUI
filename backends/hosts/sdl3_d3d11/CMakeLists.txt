if(NOT WIN32)
    message(FATAL_ERROR "ZenitUI::HostSDL3D3D11 is only supported on Windows.")
endif()

zenitui_add_platform(sdl3)
zenitui_add_renderer(d3d11)

add_library(ZenitHost_sdl3_d3d11 STATIC
    SDL3D3D11Host.cpp
)
add_library(ZenitUI::HostSDL3D3D11 ALIAS ZenitHost_sdl3_d3d11)

target_compile_features(ZenitHost_sdl3_d3d11 PUBLIC cxx_std_20)
target_link_libraries(ZenitHost_sdl3_d3d11
    PUBLIC
        ZenitUI::ZenitUI
        ZenitUI::PlatformSDL3
        ZenitUI::RendererD3D11
    PRIVATE
        d3d11
        dxgi
)
target_include_directories(ZenitHost_sdl3_d3d11
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ZenitHost_sdl3_d3d11 PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
elseif(MSVC)
    target_compile_options(ZenitHost_sdl3_d3d11 PRIVATE /W4)
endif()

zenitui_register_backend(
    NAME   sdl3_d3d11
    TARGET ZenitUI::HostSDL3D3D11
    HEADER SDL3D3D11Host.hpp
    CLASS  ZenitUI::SDL3D3D11Host
)