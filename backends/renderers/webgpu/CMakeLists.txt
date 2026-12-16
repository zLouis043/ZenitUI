set(ZENITUI_WEBGPU_DIR "" CACHE PATH
    "Optional pre-extracted wgpu-native root directory containing include/ and lib/.")

set(_wgpu_version "v29.0.1.1")
set(_wgpu_root "${ZENITUI_WEBGPU_DIR}")

if(NOT TARGET wgpu_native)
    if(WIN32)
        if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(arm64|aarch64|ARM64)$")
            if(MSVC)
                set(_wgpu_archive "wgpu-windows-aarch64-msvc-release.zip")
                set(_wgpu_sha256  "4a876421a8c1e5fe72f849b3722214280fe485cb1c56f77f8b0c82414be5b29f")
                set(_wgpu_implib_rel "lib/wgpu_native.dll.lib")
            else()
                message(FATAL_ERROR "No prebuilt MinGW wgpu-native archive for Windows ARM64. Provide ZENITUI_WEBGPU_DIR.")
            endif()
        elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
            if(MSVC)
                set(_wgpu_archive "wgpu-windows-x86_64-msvc-release.zip")
                set(_wgpu_sha256  "7e67d7445c42aeb85e30f88930fd8d7d83ee769e3390aeb1ada75ebf3cf78132")
                set(_wgpu_implib_rel "lib/wgpu_native.dll.lib")
            else()
                set(_wgpu_archive "wgpu-windows-x86_64-gnu-release.zip")
                set(_wgpu_sha256  "d471e3614733c1d4ddd61bfd19868356477d0d37bf531bf8c6cb64a7f579bd2a")
                set(_wgpu_implib_rel "lib/libwgpu_native.dll.a")
            endif()
        else()
            message(FATAL_ERROR "Unsupported Windows architecture '${CMAKE_SYSTEM_PROCESSOR}' for prebuilt wgpu-native. Provide ZENITUI_WEBGPU_DIR.")
        endif()
        set(_wgpu_lib_rel "lib/wgpu_native.dll")
    elseif(APPLE)
        if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(arm64|aarch64|ARM64)$")
            set(_wgpu_archive "wgpu-macos-aarch64-release.zip")
            set(_wgpu_sha256  "a5797a37b1adf720bcd5dcffb291edbbd5b7b14be0a3874c28e6393a655a7a3e")
        elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
            set(_wgpu_archive "wgpu-macos-x86_64-release.zip")
            set(_wgpu_sha256  "8e2f7378548ddd0e2cf21e7d864dda46e953f0af724855a33778b85ead206d41")
        else()
            message(FATAL_ERROR "Unsupported macOS architecture '${CMAKE_SYSTEM_PROCESSOR}' for prebuilt wgpu-native. Provide ZENITUI_WEBGPU_DIR.")
        endif()
        set(_wgpu_lib_rel "lib/libwgpu_native.dylib")
    elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(arm64|aarch64|ARM64)$")
            set(_wgpu_archive "wgpu-linux-aarch64-release.zip")
            set(_wgpu_sha256  "015fcdf1dbae82e614a783cc38017e5399ae0927a889fe9b69c9b664bc61b47a")
        elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
            set(_wgpu_archive "wgpu-linux-x86_64-release.zip")
            set(_wgpu_sha256  "95a4d90c071005a98d03eab348beaa6b07e16eb00d1dcdb9f8348f75eb97ec5a")
        else()
            message(FATAL_ERROR "Unsupported Linux architecture '${CMAKE_SYSTEM_PROCESSOR}' for prebuilt wgpu-native. Provide ZENITUI_WEBGPU_DIR.")
        endif()
        set(_wgpu_lib_rel "lib/libwgpu_native.so")
    else()
        message(FATAL_ERROR "Unsupported platform '${CMAKE_SYSTEM_NAME}' for prebuilt wgpu-native. Provide a wgpu_native target or ZENITUI_WEBGPU_DIR.")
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
            URL_HASH "SHA256=${_wgpu_sha256}"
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