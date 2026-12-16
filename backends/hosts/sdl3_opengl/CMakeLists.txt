zenitui_add_platform(sdl3)
zenitui_add_renderer(opengl)

find_package(OpenGL REQUIRED)

add_library(ZenitHost_sdl3_opengl STATIC
    SDL3OpenGLHost.cpp
)
add_library(ZenitUI::HostSDL3OpenGL ALIAS ZenitHost_sdl3_opengl)

target_compile_features(ZenitHost_sdl3_opengl PUBLIC cxx_std_20)
target_link_libraries(ZenitHost_sdl3_opengl
    PUBLIC
        ZenitUI::ZenitUI
        ZenitUI::PlatformSDL3
        ZenitUI::RendererOpenGL
    PRIVATE
        OpenGL::GL
)
target_include_directories(ZenitHost_sdl3_opengl
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ZenitHost_sdl3_opengl PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
elseif(MSVC)
    target_compile_options(ZenitHost_sdl3_opengl PRIVATE /W4)
endif()

zenitui_register_backend(
    NAME   sdl3_opengl
    TARGET ZenitUI::HostSDL3OpenGL
    HEADER SDL3OpenGLHost.hpp
    CLASS  ZenitUI::SDL3OpenGLHost
)