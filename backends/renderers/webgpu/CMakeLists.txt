set(ZENITUI_WEBGPU_DIR "" CACHE PATH
    "Optional pre-extracted wgpu-native root directory containing include/ and lib/.")

set(_wgpu_version "v29.0.1.1")
set(_wgpu_root "${ZENITUI_WEBGPU_DIR}")

if(NOT TARGET wgpu_native)
    if(WIN32)
        if(MSVC)
            set(_wgpu_archive "wgpu-windows-x86_64-msvc-release.zip")
            set(_wgpu_implib_rel "lib/wgpu_native.dll.lib")
        else()
            set(_wgpu_archive "wgpu-windows-x86_64-gnu-release.zip")
            set(_wgpu_implib_rel "lib/libwgpu_native.dll.a")
        endif()
        set(_wgpu_lib_rel "lib/wgpu_native.dll")
    elseif(APPLE)
        if(CMAKE_SYSTEM_PROCESSOR MATCHES "arm64|aarch64|ARM64")
            set(_wgpu_archive "wgpu-macos-aarch64-release.zip")
        else()
            set(_wgpu_archive "wgpu-macos-x86_64-release.zip")
        endif()
        set(_wgpu_lib_rel "lib/libwgpu_native.dylib")
    elseif(UNIX)
        if(CMAKE_SYSTEM_PROCESSOR MATCHES "arm64|aarch64|ARM64")
            set(_wgpu_archive "wgpu-linux-aarch64-release.zip")
        else()
            set(_wgpu_archive "wgpu-linux-x86_64-release.zip")
        endif()
        set(_wgpu_lib_rel "lib/libwgpu_native.so")
    else()
        message(FATAL_ERROR "Unsupported platform for prebuilt wgpu-native. Provide a wgpu_native target or ZENITUI_WEBGPU_DIR.")
    endif()

    if(_wgpu_root STREQUAL "")
        if(NOT ZENITUI_ALLOW_FETCH AND (NOT DEFINED FETCHCONTENT_SOURCE_DIR_WGPU_NATIVE OR FETCHCONTENT_SOURCE_DIR_WGPU_NATIVE STREQUAL ""))
            message(FATAL_ERROR
                "wgpu-native not found and ZENITUI_ALLOW_FETCH=OFF. "
                "Set ZENITUI_WEBGPU_DIR to an extracted wgpu-native directory.")
        endif()

        include(FetchContent)
        FetchContent_Declare(
            wgpu_native
            URL "https://github.com/gfx-rs/wgpu-native/releases/download/${_wgpu_version}/${_wgpu_archive}"
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        )
        FetchContent_MakeAvailable(wgpu_native)
        set(_wgpu_root "${wgpu_native_SOURCE_DIR}")
    endif()

    add_library(wgpu_native SHARED IMPORTED GLOBAL)
    set_target_properties(wgpu_native PROPERTIES
        IMPORTED_LOCATION "${_wgpu_root}/${_wgpu_lib_rel}"
        INTERFACE_INCLUDE_DIRECTORIES "${_wgpu_root}/include"
    )
    if(WIN32)
        set_target_properties(wgpu_native PROPERTIES
            IMPORTED_IMPLIB "${_wgpu_root}/${_wgpu_implib_rel}"
        )
        set_property(GLOBAL PROPERTY ZENITUI_WGPU_RUNTIME_DLL "${_wgpu_root}/${_wgpu_lib_rel}")
    endif()
endif()

add_library(ZenitRenderer_webgpu STATIC
    WebGPUBackend.cpp
)
add_library(ZenitUI::RendererWebGPU ALIAS ZenitRenderer_webgpu)

target_compile_features(ZenitRenderer_webgpu PUBLIC cxx_std_20)
target_link_libraries(ZenitRenderer_webgpu
    PUBLIC
        ZenitUI::ZenitUI
        wgpu_native
)
target_include_directories(ZenitRenderer_webgpu
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ZenitRenderer_webgpu PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
elseif(MSVC)
    target_compile_options(ZenitRenderer_webgpu PRIVATE /W4)
endif()