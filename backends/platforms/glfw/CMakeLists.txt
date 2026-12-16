set(_zenit_glfw_target "")

if(NOT EMSCRIPTEN)
    if(TARGET glfw)
        set(_zenit_glfw_target glfw)
    elseif(TARGET GLFW::GLFW)
        set(_zenit_glfw_target GLFW::GLFW)
    elseif(ZENITUI_FIND_PACKAGES)
        find_package(glfw3 CONFIG QUIET)

        if(TARGET glfw)
            set(_zenit_glfw_target glfw)
        elseif(TARGET GLFW::GLFW)
            set(_zenit_glfw_target GLFW::GLFW)
        endif()
    endif()

    if(NOT _zenit_glfw_target)
        if(NOT ZENITUI_ALLOW_FETCH)
            message(FATAL_ERROR
                "GLFW not found and ZENITUI_ALLOW_FETCH=OFF. "
                "Install glfw3 or provide a glfw / GLFW::GLFW target before adding ZenitUI.")
        endif()

        include(FetchContent)
        set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
        set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
        set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
        set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

        if(UNIX AND NOT APPLE)
            find_package(PkgConfig QUIET)

            if(PkgConfig_FOUND)
                pkg_check_modules(_zenit_wayland QUIET wayland-client wayland-cursor wayland-egl wayland-protocols xkbcommon)
            endif()

            if(NOT _zenit_wayland_FOUND)
                set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)
            endif()
        endif()

        FetchContent_Declare(glfw
            GIT_REPOSITORY https://github.com/glfw/glfw.git
            GIT_TAG 3.4
            GIT_SHALLOW TRUE
        )
        set(_zenit_prev_log_level "${CMAKE_MESSAGE_LOG_LEVEL}")
        set(CMAKE_MESSAGE_LOG_LEVEL WARNING)
        FetchContent_MakeAvailable(glfw)

        if(NOT _zenit_prev_log_level STREQUAL "")
            set(CMAKE_MESSAGE_LOG_LEVEL "${_zenit_prev_log_level}")
        else()
            unset(CMAKE_MESSAGE_LOG_LEVEL)
        endif()

        set(_zenit_glfw_target glfw)
    endif()
endif()

add_library(ZenitPlatform_glfw STATIC
    GLFWPlatform.cpp
)
add_library(ZenitUI::PlatformGLFW ALIAS ZenitPlatform_glfw)

target_compile_features(ZenitPlatform_glfw PUBLIC cxx_std_20)
target_link_libraries(ZenitPlatform_glfw
    PUBLIC
        ZenitUI::ZenitUI
        ${_zenit_glfw_target}
)
if(EMSCRIPTEN)
    target_compile_options(ZenitPlatform_glfw PUBLIC "--use-port=contrib.glfw3")
    target_link_options(ZenitPlatform_glfw PUBLIC "--use-port=contrib.glfw3")
endif()

target_include_directories(ZenitPlatform_glfw
    PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ZenitPlatform_glfw PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
elseif(MSVC)
    target_compile_options(ZenitPlatform_glfw PRIVATE /W4)
endif()