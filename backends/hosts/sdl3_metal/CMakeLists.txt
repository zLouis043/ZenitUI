if(NOT APPLE)
    message(FATAL_ERROR "ZenitUI sdl3_metal host requires Apple (macOS/iOS).")
endif()

enable_language(OBJCXX)

zenitui_add_platform(sdl3)
zenitui_add_renderer(metal)

add_library(ZenitHost_sdl3_metal STATIC
    SDL3MetalHost.mm
)
add_library(ZenitUI::HostSDL3Metal ALIAS ZenitHost_sdl3_metal)

target_compile_features(ZenitHost_sdl3_metal PUBLIC cxx_std_20)
set_source_files_properties(SDL3MetalHost.mm PROPERTIES
    COMPILE_OPTIONS "-fobjc-arc"
)

target_link_libraries(ZenitHost_sdl3_metal
    PUBLIC
        ZenitUI::ZenitUI
        ZenitUI::PlatformSDL3
        ZenitUI::RendererMetal
    PRIVATE
        "-framework Metal"
        "-framework QuartzCore"
        "-framework Foundation"
)
target_include_directories(ZenitHost_sdl3_metal
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(ZenitHost_sdl3_metal PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
endif()

zenitui_register_backend(
    NAME   sdl3_metal
    TARGET ZenitUI::HostSDL3Metal
    HEADER SDL3MetalHost.hpp
    CLASS  ZenitUI::SDL3MetalHost
)