if(NOT TARGET raylib AND ZENITUI_FIND_PACKAGES)
    find_package(raylib QUIET)
endif()

if(NOT TARGET raylib)
    if(NOT ZENITUI_ALLOW_FETCH)
        message(FATAL_ERROR
            "raylib not found and ZENITUI_ALLOW_FETCH=OFF. "
            "Install raylib or provide a 'raylib' target before adding ZenitUI.")
    endif()
    include(FetchContent)
    set(BUILD_EXAMPLES    OFF CACHE BOOL "" FORCE)
    set(BUILD_GAMES       OFF CACHE BOOL "" FORCE)
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
    set(CUSTOMIZE_BUILD   OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG        5.5
        GIT_SHALLOW    TRUE
    )
    set(_zenit_prev_log_level "${CMAKE_MESSAGE_LOG_LEVEL}")
    set(CMAKE_MESSAGE_LOG_LEVEL WARNING)
    FetchContent_MakeAvailable(raylib)
    if(NOT _zenit_prev_log_level STREQUAL "")
        set(CMAKE_MESSAGE_LOG_LEVEL "${_zenit_prev_log_level}")
    else()
        unset(CMAKE_MESSAGE_LOG_LEVEL)
    endif()
endif()

add_library(ZenitRaylibBackend STATIC
    RaylibPlatform.cpp
    RaylibRenderer.cpp
    RaylibAssetProvider.cpp
    RaylibBackend.cpp
)
add_library(ZenitUI::RaylibBackend ALIAS ZenitRaylibBackend)

target_compile_features(ZenitRaylibBackend PUBLIC cxx_std_20)
target_link_libraries(ZenitRaylibBackend PUBLIC ZenitUI::ZenitUI raylib)
target_include_directories(ZenitRaylibBackend
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ZenitRaylibBackend PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
elseif(MSVC)
    target_compile_options(ZenitRaylibBackend PRIVATE /W4)
endif()

zenitui_register_backend(
    NAME   raylib
    TARGET ZenitUI::RaylibBackend
    HEADER RaylibBackend.hpp
    CLASS  ZenitUI::RaylibBackend
)