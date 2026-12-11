set(_zenit_vk_headers_target "")
if(TARGET Vulkan::Headers)
    set(_zenit_vk_headers_target Vulkan::Headers)
elseif(ZENITUI_FIND_PACKAGES)
    find_package(Vulkan QUIET)
    if(TARGET Vulkan::Headers)
        set(_zenit_vk_headers_target Vulkan::Headers)
    elseif(Vulkan_INCLUDE_DIRS)
        add_library(_zenit_vulkan_headers INTERFACE)
        target_include_directories(_zenit_vulkan_headers INTERFACE "${Vulkan_INCLUDE_DIRS}")
        set(_zenit_vk_headers_target _zenit_vulkan_headers)
    endif()
endif()

if(NOT _zenit_vk_headers_target)
    if(NOT ZENITUI_ALLOW_FETCH)
        message(FATAL_ERROR
            "Vulkan headers not found and ZENITUI_ALLOW_FETCH=OFF. "
            "Install the Vulkan SDK or provide Vulkan::Headers before adding ZenitUI.")
    endif()

    include(FetchContent)
    set(VULKAN_HEADERS_ENABLE_MODULE  OFF CACHE BOOL "" FORCE)
    set(VULKAN_HEADERS_ENABLE_TESTS   OFF CACHE BOOL "" FORCE)
    set(VULKAN_HEADERS_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(vulkan_headers
        GIT_REPOSITORY https://github.com/KhronosGroup/Vulkan-Headers.git
        GIT_TAG        v1.3.296
        GIT_SHALLOW    TRUE
    )
    set(_zenit_prev_log_level "${CMAKE_MESSAGE_LOG_LEVEL}")
    set(CMAKE_MESSAGE_LOG_LEVEL WARNING)
    FetchContent_MakeAvailable(vulkan_headers)
    if(NOT _zenit_prev_log_level STREQUAL "")
        set(CMAKE_MESSAGE_LOG_LEVEL "${_zenit_prev_log_level}")
    else()
        unset(CMAKE_MESSAGE_LOG_LEVEL)
    endif()
    set(_zenit_vk_headers_target Vulkan::Headers)
endif()

add_library(ZenitRenderer_vulkan STATIC
    VulkanBackend.cpp
)
add_library(ZenitUI::RendererVulkan ALIAS ZenitRenderer_vulkan)

target_compile_features(ZenitRenderer_vulkan PUBLIC cxx_std_20)
target_compile_definitions(ZenitRenderer_vulkan PUBLIC VK_NO_PROTOTYPES)
target_link_libraries(ZenitRenderer_vulkan
    PUBLIC
        ZenitUI::ZenitUI
        ${_zenit_vk_headers_target}
)
target_include_directories(ZenitRenderer_vulkan
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ZenitRenderer_vulkan PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
elseif(MSVC)
    target_compile_options(ZenitRenderer_vulkan PRIVATE /W4)
endif()