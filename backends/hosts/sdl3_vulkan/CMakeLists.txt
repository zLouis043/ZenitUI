zenitui_add_platform(sdl3)
zenitui_add_renderer(vulkan)

add_library(ZenitHost_sdl3_vulkan STATIC
    SDL3VulkanHost.cpp
)
add_library(ZenitUI::HostSDL3Vulkan ALIAS ZenitHost_sdl3_vulkan)

target_compile_features(ZenitHost_sdl3_vulkan PUBLIC cxx_std_20)
target_compile_definitions(ZenitHost_sdl3_vulkan PUBLIC VK_NO_PROTOTYPES)
target_link_libraries(ZenitHost_sdl3_vulkan
    PUBLIC
        ZenitUI::ZenitUI
        ZenitUI::PlatformSDL3
        ZenitUI::RendererVulkan
)
target_include_directories(ZenitHost_sdl3_vulkan
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ZenitHost_sdl3_vulkan PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
elseif(MSVC)
    target_compile_options(ZenitHost_sdl3_vulkan PRIVATE /W4)
endif()

zenitui_register_backend(
    NAME   sdl3_vulkan
    TARGET ZenitUI::HostSDL3Vulkan
    HEADER SDL3VulkanHost.hpp
    CLASS  ZenitUI::SDL3VulkanHost
)