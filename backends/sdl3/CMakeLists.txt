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
    set(SDL_SHARED           OFF CACHE BOOL "" FORCE)
    set(SDL_STATIC           ON  CACHE BOOL "" FORCE)
    set(SDL_TEST_LIBRARY     OFF CACHE BOOL "" FORCE)
    set(SDL_TESTS            OFF CACHE BOOL "" FORCE)
    set(SDL_EXAMPLES         OFF CACHE BOOL "" FORCE)
    set(SDL_DISABLE_INSTALL  ON  CACHE BOOL "" FORCE)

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

set(ZENITUI_STB_INCLUDE_DIR "" CACHE PATH
    "Optional include directory containing stb_image.h (skips fetching stb).")

set(_zenit_stb_inc "")
if(NOT ZENITUI_STB_INCLUDE_DIR STREQUAL "" AND EXISTS "${ZENITUI_STB_INCLUDE_DIR}/stb_image.h")
    set(_zenit_stb_inc "${ZENITUI_STB_INCLUDE_DIR}")
elseif(DEFINED stb_SOURCE_DIR AND EXISTS "${stb_SOURCE_DIR}/stb_image.h")
    set(_zenit_stb_inc "${stb_SOURCE_DIR}")
elseif(ZENITUI_FIND_PACKAGES)
    find_path(_zenit_found_stb_dir stb_image.h)
    if(_zenit_found_stb_dir)
        set(_zenit_stb_inc "${_zenit_found_stb_dir}")
    endif()
endif()

if(_zenit_stb_inc STREQUAL "")
    if(NOT ZENITUI_ALLOW_FETCH)
        message(FATAL_ERROR
            "stb_image.h not found and ZENITUI_ALLOW_FETCH=OFF. "
            "Set ZENITUI_STB_INCLUDE_DIR or enable ZENITUI_ALLOW_FETCH.")
    endif()
    include(FetchContent)
    FetchContent_Declare(stb
        GIT_REPOSITORY https://github.com/nothings/stb.git
        GIT_TAG        master
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(stb)
    set(_zenit_stb_inc "${stb_SOURCE_DIR}")
endif()

find_package(OpenGL REQUIRED)

add_library(ZenitSDL3Backend STATIC
    SDL3Platform.cpp
    SDL3Renderer.cpp
    SDL3AssetProvider.cpp
    SDL3Backend.cpp
)
add_library(ZenitUI::SDL3Backend ALIAS ZenitSDL3Backend)

target_compile_features(ZenitSDL3Backend PUBLIC cxx_std_20)
target_link_libraries(ZenitSDL3Backend
    PUBLIC
        ZenitUI::ZenitUI
        ${_zenit_sdl3_target}
    PRIVATE
        OpenGL::GL
)
target_include_directories(ZenitSDL3Backend
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)
target_include_directories(ZenitSDL3Backend SYSTEM
    PRIVATE
        "${_zenit_stb_inc}"
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ZenitSDL3Backend PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
elseif(MSVC)
    target_compile_options(ZenitSDL3Backend PRIVATE /W4)
endif()

zenitui_register_backend(
    NAME   sdl3
    TARGET ZenitUI::SDL3Backend
    HEADER SDL3Backend.hpp
    CLASS  ZenitUI::SDL3Backend
)