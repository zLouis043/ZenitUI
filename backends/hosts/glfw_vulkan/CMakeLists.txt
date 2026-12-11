zenitui_add_platform(glfw)
zenitui_add_renderer(vulkan)

add_library(ZenitHost_glfw_vulkan STATIC
    GLFWVulkanHost.cpp
)
add_library(ZenitUI::HostGLFWVulkan ALIAS ZenitHost_glfw_vulkan)

target_compile_features(ZenitHost_glfw_vulkan PUBLIC cxx_std_20)
target_compile_definitions(ZenitHost_glfw_vulkan PUBLIC VK_NO_PROTOTYPES)
target_link_libraries(ZenitHost_glfw_vulkan
    PUBLIC
        ZenitUI::ZenitUI
        ZenitUI::PlatformGLFW
        ZenitUI::RendererVulkan
)
target_include_directories(ZenitHost_glfw_vulkan
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ZenitHost_glfw_vulkan PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
elseif(MSVC)
    target_compile_options(ZenitHost_glfw_vulkan PRIVATE /W4)
endif()

zenitui_register_backend(
    NAME   glfw_vulkan
    TARGET ZenitUI::HostGLFWVulkan
    HEADER GLFWVulkanHost.hpp
    CLASS  ZenitUI::GLFWVulkanHost
)