zenitui_add_platform(glfw)
zenitui_add_renderer(webgpu)

set(_glfw_wgpu_sources GLFWWebGPUHost.cpp)
if(APPLE)
    enable_language(OBJCXX)
    list(APPEND _glfw_wgpu_sources GLFWWebGPUMetalLayer.mm)
    set_source_files_properties(GLFWWebGPUMetalLayer.mm PROPERTIES
        COMPILE_OPTIONS "-fobjc-arc"
    )
endif()

add_library(ZenitHost_glfw_webgpu STATIC
    ${_glfw_wgpu_sources}
)
add_library(ZenitUI::HostGLFWWebGPU ALIAS ZenitHost_glfw_webgpu)

target_compile_features(ZenitHost_glfw_webgpu PUBLIC cxx_std_20)
target_link_libraries(ZenitHost_glfw_webgpu
    PUBLIC
        ZenitUI::ZenitUI
        ZenitUI::PlatformGLFW
        ZenitUI::RendererWebGPU
)
if(APPLE)
    target_link_libraries(ZenitHost_glfw_webgpu PRIVATE
        "-framework Cocoa"
        "-framework QuartzCore"
    )
endif()

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    find_package(PkgConfig QUIET)
    if(PkgConfig_FOUND)
        pkg_check_modules(_zenit_wgpu_wayland QUIET wayland-client)
    endif()
    if(_zenit_wgpu_wayland_FOUND AND (NOT DEFINED GLFW_BUILD_WAYLAND OR GLFW_BUILD_WAYLAND))
        target_compile_definitions(ZenitHost_glfw_webgpu PRIVATE ZENITUI_GLFW_HAS_WAYLAND=1)
        target_include_directories(ZenitHost_glfw_webgpu PRIVATE ${_zenit_wgpu_wayland_INCLUDE_DIRS})
    endif()
endif()

target_include_directories(ZenitHost_glfw_webgpu
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ZenitHost_glfw_webgpu PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
elseif(MSVC)
    target_compile_options(ZenitHost_glfw_webgpu PRIVATE /W4)
endif()

zenitui_register_backend(
    NAME   glfw_webgpu
    TARGET ZenitUI::HostGLFWWebGPU
    HEADER GLFWWebGPUHost.hpp
    CLASS  ZenitUI::GLFWWebGPUHost
)