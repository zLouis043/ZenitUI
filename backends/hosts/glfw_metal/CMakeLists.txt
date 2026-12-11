if(NOT APPLE)
    message(FATAL_ERROR "ZenitUI glfw_metal host requires Apple (macOS/iOS).")
endif()

enable_language(OBJCXX)

zenitui_add_platform(glfw)
zenitui_add_renderer(metal)

add_library(ZenitHost_glfw_metal STATIC
    GLFWMetalHost.mm
)
add_library(ZenitUI::HostGLFWMetal ALIAS ZenitHost_glfw_metal)

target_compile_features(ZenitHost_glfw_metal PUBLIC cxx_std_20)
set_source_files_properties(GLFWMetalHost.mm PROPERTIES
    COMPILE_OPTIONS "-fobjc-arc"
)

target_link_libraries(ZenitHost_glfw_metal
    PUBLIC
        ZenitUI::ZenitUI
        ZenitUI::PlatformGLFW
        ZenitUI::RendererMetal
    PRIVATE
        "-framework Metal"
        "-framework QuartzCore"
        "-framework Foundation"
        "-framework Cocoa"
)
target_include_directories(ZenitHost_glfw_metal
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(ZenitHost_glfw_metal PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
endif()

zenitui_register_backend(
    NAME   glfw_metal
    TARGET ZenitUI::HostGLFWMetal
    HEADER GLFWMetalHost.hpp
    CLASS  ZenitUI::GLFWMetalHost
)