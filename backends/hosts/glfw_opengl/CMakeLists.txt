zenitui_add_platform(glfw)
zenitui_add_renderer(opengl)

if(NOT EMSCRIPTEN)
    find_package(OpenGL REQUIRED)
endif()

add_library(ZenitHost_glfw_opengl STATIC
    GLFWOpenGLHost.cpp
)
add_library(ZenitUI::HostGLFWOpenGL ALIAS ZenitHost_glfw_opengl)

target_compile_features(ZenitHost_glfw_opengl PUBLIC cxx_std_20)
target_link_libraries(ZenitHost_glfw_opengl
    PUBLIC
        ZenitUI::ZenitUI
        ZenitUI::PlatformGLFW
        ZenitUI::RendererOpenGL
)
if(NOT EMSCRIPTEN)
    target_link_libraries(ZenitHost_glfw_opengl PRIVATE OpenGL::GL)
endif()
target_include_directories(ZenitHost_glfw_opengl
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ZenitHost_glfw_opengl PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
elseif(MSVC)
    target_compile_options(ZenitHost_glfw_opengl PRIVATE /W4)
endif()

zenitui_register_backend(
    NAME   glfw_opengl
    TARGET ZenitUI::HostGLFWOpenGL
    HEADER GLFWOpenGLHost.hpp
    CLASS  ZenitUI::GLFWOpenGLHost
)