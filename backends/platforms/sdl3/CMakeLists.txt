set(_zenit_sdl3_target "")
if(TARGET SDL3::SDL3)
    set(_zenit_sdl3_target SDL3::SDL3)
elseif(TARGET SDL3::SDL3-static)
    set(_zenit_sdl3_target SDL3::SDL3-static)
elseif(TARGET SDL3::SDL3-shared)
    set(_zenit_sdl3_target SDL3::SDL3-shared)
elseif(ZENITUI_FIND_PACKAGES)
    find_package(SDL3 CONFIG QUIET)
    if(TARGET SDL3::SDL3)
        set(_zenit_sdl3_target SDL3::SDL3)
    elseif(TARGET SDL3::SDL3-static)
        set(_zenit_sdl3_target SDL3::SDL3-static)
    elseif(TARGET SDL3::SDL3-shared)
        set(_zenit_sdl3_target SDL3::SDL3-shared)
    endif()
endif()

if(NOT _zenit_sdl3_target)
    if(NOT ZENITUI_ALLOW_FETCH)
        message(FATAL_ERROR
            "SDL3 not found and ZENITUI_ALLOW_FETCH=OFF. "
            "Install SDL3 or provide an SDL3::SDL3 target before adding ZenitUI.")
    endif()
    include(FetchContent)
    set(SDL_SHARED          OFF CACHE BOOL "" FORCE)
    set(SDL_STATIC          ON  CACHE BOOL "" FORCE)
    set(SDL_TEST_LIBRARY    OFF CACHE BOOL "" FORCE)
    set(SDL_TESTS           OFF CACHE BOOL "" FORCE)
    set(SDL_EXAMPLES        OFF CACHE BOOL "" FORCE)
    set(SDL_DISABLE_INSTALL ON  CACHE BOOL "" FORCE)

    FetchContent_Declare(SDL3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG        release-3.2.8
        GIT_SHALLOW    TRUE
    )
    set(_zenit_prev_log_level "${CMAKE_MESSAGE_LOG_LEVEL}")
    set(CMAKE_MESSAGE_LOG_LEVEL WARNING)
    FetchContent_MakeAvailable(SDL3)
    if(NOT _zenit_prev_log_level STREQUAL "")
        set(CMAKE_MESSAGE_LOG_LEVEL "${_zenit_prev_log_level}")
    else()
        unset(CMAKE_MESSAGE_LOG_LEVEL)
    endif()
    set(_zenit_sdl3_target SDL3::SDL3-static)
endif()

add_library(ZenitPlatform_sdl3 STATIC
    SDL3Platform.cpp
)
add_library(ZenitUI::PlatformSDL3 ALIAS ZenitPlatform_sdl3)

target_compile_features(ZenitPlatform_sdl3 PUBLIC cxx_std_20)
target_link_libraries(ZenitPlatform_sdl3
    PUBLIC
        ZenitUI::ZenitUI
        ${_zenit_sdl3_target}
)
target_include_directories(ZenitPlatform_sdl3
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ZenitPlatform_sdl3 PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
elseif(MSVC)
    target_compile_options(ZenitPlatform_sdl3 PRIVATE /W4)
endif()