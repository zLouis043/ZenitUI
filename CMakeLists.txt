cmake_minimum_required(VERSION 3.20)
project(ZenitUI VERSION 1.1.0 LANGUAGES C CXX)

if(APPLE)
    enable_language(OBJC)
    enable_language(OBJCXX)
endif()

set(_zenit_top_level OFF)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(_zenit_top_level ON)
endif()

option(ZENITUI_BUILD_TESTS "Build ZenitUI unit tests" ${_zenit_top_level})
option(ZENITUI_BUILD_BACKEND "Legacy alias to enable the Raylib backend" OFF)
option(ZENITUI_BUILD_EXAMPLES "Build ZenitUI examples" OFF)
option(ZENITUI_BUILD_BENCHMARKS "Build ZenitUI benchmarks" OFF)
option(ZENITUI_BUILD_INSPECTOR "Build ZenitUI runtime visual inspector (ZenitUI::Inspector)" ${_zenit_top_level})
option(ZENITUI_BUILD_APP "Build high-level plug-and-play application runner (ZenitUI::App)" OFF)
set(ZENITUI_APP_BACKEND "auto" CACHE STRING
    "Host backend used by ZenitUI::App ('auto' selects glfw_opengl, or any registered host).")
option(ZENITUI_APP_EMBED_DEFAULT_FONT "Embed Inter Regular as the default fallback font in ZenitUI::App" ON)
option(ZENITUI_INSTALL "Generate install rules" ${_zenit_top_level})
option(ZENITUI_FIND_PACKAGES "Try find_package() for deps before FetchContent" OFF)
option(ZENITUI_ALLOW_FETCH "Allow FetchContent fallback for missing deps" ON)
option(ZENITUI_PIC "Build static libraries with position-independent code (-fPIC)" ON)

set(ZENITUI_TEXT_BACKEND "full" CACHE STRING
    "Text shaping & rasterization profile: 'full' (FreeType+HarfBuzz+SheenBidi) or 'lite' (stb_truetype, zero external deps).")
set_property(CACHE ZENITUI_TEXT_BACKEND PROPERTY STRINGS full lite)
string(TOLOWER "${ZENITUI_TEXT_BACKEND}" _zenit_text_backend)

if(NOT _zenit_text_backend STREQUAL "full" AND NOT _zenit_text_backend STREQUAL "lite")
    message(FATAL_ERROR
        "Invalid ZENITUI_TEXT_BACKEND='${ZENITUI_TEXT_BACKEND}'. Expected 'full' or 'lite'.")
endif()

set(ZENITUI_ENABLE_SVG "AUTO" CACHE STRING
    "SVG vector support via LunaSVG: 'AUTO' (ON on full builds when available/fetchable, OFF on lite), 'ON' (require), or 'OFF'.")
set_property(CACHE ZENITUI_ENABLE_SVG PROPERTY STRINGS AUTO ON OFF)
string(TOUPPER "${ZENITUI_ENABLE_SVG}" _zenit_svg_mode)
if(_zenit_svg_mode STREQUAL "TRUE" OR _zenit_svg_mode STREQUAL "1" OR _zenit_svg_mode STREQUAL "YES")
    set(_zenit_svg_mode "ON")
elseif(_zenit_svg_mode STREQUAL "FALSE" OR _zenit_svg_mode STREQUAL "0" OR _zenit_svg_mode STREQUAL "NO")
    set(_zenit_svg_mode "OFF")
elseif(NOT _zenit_svg_mode STREQUAL "AUTO" AND NOT _zenit_svg_mode STREQUAL "ON" AND NOT _zenit_svg_mode STREQUAL "OFF")
    message(FATAL_ERROR
        "Invalid ZENITUI_ENABLE_SVG='${ZENITUI_ENABLE_SVG}'. Expected 'AUTO', 'ON', or 'OFF'.")
endif()

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

if(ZENITUI_PIC)
    set(CMAKE_POSITION_INDEPENDENT_CODE ON)
endif()

file(GLOB_RECURSE ZENITUI_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
list(FILTER ZENITUI_SOURCES EXCLUDE REGEX "/src/inspector/")
list(FILTER ZENITUI_SOURCES EXCLUDE REGEX "/src/app/")
list(FILTER ZENITUI_SOURCES EXCLUDE REGEX "/src/text/TextBackend(Full|Lite)\\.cpp$")

if(_zenit_text_backend STREQUAL "full")
    list(APPEND ZENITUI_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/text/TextBackendFull.cpp")
else()
    list(APPEND ZENITUI_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/text/TextBackendLite.cpp")
endif()

add_library(ZenitUI STATIC ${ZENITUI_SOURCES})
add_library(ZenitUI::ZenitUI ALIAS ZenitUI)

# ---- Text backend dependencies (full: FreeType + HarfBuzz + SheenBidi | lite: vendored stb_truetype) ----
set(_zenit_ft_target "")
set(_zenit_ft_fetched OFF)
set(_zenit_hb_target "")
set(_zenit_hb_fetched OFF)
set(_zenit_sb_target "")
set(_zenit_sb_fetched OFF)

if(_zenit_text_backend STREQUAL "full")
    # ---- FreeType (existing target -> find_package -> FetchContent) ----
    if(TARGET Freetype::Freetype)
        set(_zenit_ft_target Freetype::Freetype)
    elseif(TARGET freetype)
        set(_zenit_ft_target freetype)
    elseif(ZENITUI_FIND_PACKAGES)
        find_package(Freetype QUIET)

        if(TARGET Freetype::Freetype)
            set(_zenit_ft_target Freetype::Freetype)
        elseif(TARGET freetype)
            set(_zenit_ft_target freetype)
        endif()
    endif()

    if(NOT _zenit_ft_target)
        if(NOT ZENITUI_ALLOW_FETCH AND(NOT DEFINED FETCHCONTENT_SOURCE_DIR_FREETYPE OR FETCHCONTENT_SOURCE_DIR_FREETYPE STREQUAL ""))
            message(FATAL_ERROR
                "FreeType not found and ZENITUI_ALLOW_FETCH=OFF. "
                "Install FreeType or provide a Freetype::Freetype / freetype target.")
        endif()

        include(FetchContent)
        set(FT_DISABLE_ZLIB ON CACHE BOOL "" FORCE)
        set(FT_DISABLE_BZIP2 ON CACHE BOOL "" FORCE)
        set(FT_DISABLE_PNG ON CACHE BOOL "" FORCE)
        set(FT_DISABLE_HARFBUZZ ON CACHE BOOL "" FORCE)
        set(FT_DISABLE_BROTLI ON CACHE BOOL "" FORCE)
        set(SKIP_INSTALL_ALL ON CACHE BOOL "" FORCE)

        FetchContent_Declare(
            freetype
            GIT_REPOSITORY https://github.com/freetype/freetype.git
            GIT_TAG VER-2-13-3
            GIT_SHALLOW TRUE
        )
        set(_zenit_prev_log_level "${CMAKE_MESSAGE_LOG_LEVEL}")
        set(CMAKE_MESSAGE_LOG_LEVEL WARNING)
        FetchContent_MakeAvailable(freetype)

        if(NOT _zenit_prev_log_level STREQUAL "")
            set(CMAKE_MESSAGE_LOG_LEVEL "${_zenit_prev_log_level}")
        else()
            unset(CMAKE_MESSAGE_LOG_LEVEL)
        endif()

        set(_zenit_ft_target freetype)
        set(_zenit_ft_fetched ON)
    endif()

    # ---- HarfBuzz (existing target -> find_package -> FetchContent) ----
    if(TARGET harfbuzz::harfbuzz)
        set(_zenit_hb_target harfbuzz::harfbuzz)
    elseif(TARGET harfbuzz)
        set(_zenit_hb_target harfbuzz)
    elseif(ZENITUI_FIND_PACKAGES)
        find_package(harfbuzz CONFIG QUIET)

        if(TARGET harfbuzz::harfbuzz)
            set(_zenit_hb_target harfbuzz::harfbuzz)
        elseif(TARGET harfbuzz)
            set(_zenit_hb_target harfbuzz)
        endif()
    endif()

    if(NOT _zenit_hb_target)
        if(NOT ZENITUI_ALLOW_FETCH AND(NOT DEFINED FETCHCONTENT_SOURCE_DIR_HARFBUZZ OR FETCHCONTENT_SOURCE_DIR_HARFBUZZ STREQUAL ""))
            message(FATAL_ERROR
                "HarfBuzz not found and ZENITUI_ALLOW_FETCH=OFF. "
                "Install HarfBuzz or provide a harfbuzz::harfbuzz / harfbuzz target.")
        endif()

        include(FetchContent)
        set(HB_HAVE_FREETYPE OFF CACHE BOOL "" FORCE)
        set(HB_HAVE_GLIB OFF CACHE BOOL "" FORCE)
        set(HB_HAVE_ICU OFF CACHE BOOL "" FORCE)
        set(HB_HAVE_GOBJECT OFF CACHE BOOL "" FORCE)
        set(HB_HAVE_GRAPHITE2 OFF CACHE BOOL "" FORCE)
        set(HB_HAVE_CORETEXT OFF CACHE BOOL "" FORCE)
        set(HB_HAVE_DIRECTWRITE OFF CACHE BOOL "" FORCE)
        set(HB_HAVE_GDI OFF CACHE BOOL "" FORCE)
        set(HB_BUILD_SUBSET OFF CACHE BOOL "" FORCE)
        set(HB_BUILD_UTILS OFF CACHE BOOL "" FORCE)
        set(HB_BUILD_TESTS OFF CACHE BOOL "" FORCE)
        set(HB_BUILD_BENCHMARK OFF CACHE BOOL "" FORCE)

        FetchContent_Declare(
            harfbuzz
            GIT_REPOSITORY https://github.com/harfbuzz/harfbuzz.git
            GIT_TAG 10.4.0
            GIT_SHALLOW TRUE
        )
        set(_zenit_prev_log_level "${CMAKE_MESSAGE_LOG_LEVEL}")
        set(CMAKE_MESSAGE_LOG_LEVEL WARNING)
        FetchContent_MakeAvailable(harfbuzz)

        if(NOT _zenit_prev_log_level STREQUAL "")
            set(CMAKE_MESSAGE_LOG_LEVEL "${_zenit_prev_log_level}")
        else()
            unset(CMAKE_MESSAGE_LOG_LEVEL)
        endif()

        set(_zenit_hb_target harfbuzz)
        set(_zenit_hb_fetched ON)
    endif()

    # ---- SheenBidi (existing target -> find_package -> FetchContent) ----
    if(TARGET SheenBidi::SheenBidi)
        set(_zenit_sb_target SheenBidi::SheenBidi)
    elseif(TARGET SheenBidi)
        set(_zenit_sb_target SheenBidi)
    elseif(ZENITUI_FIND_PACKAGES)
        find_package(SheenBidi CONFIG QUIET)

        if(NOT TARGET SheenBidi::SheenBidi AND NOT TARGET SheenBidi)
            find_package(sheenbidi CONFIG QUIET)
        endif()

        if(TARGET SheenBidi::SheenBidi)
            set(_zenit_sb_target SheenBidi::SheenBidi)
        elseif(TARGET SheenBidi)
            set(_zenit_sb_target SheenBidi)
        elseif(TARGET sheenbidi::sheenbidi)
            set(_zenit_sb_target sheenbidi::sheenbidi)
        elseif(TARGET sheenbidi)
            set(_zenit_sb_target sheenbidi)
        endif()
    endif()

    if(NOT _zenit_sb_target)
        if(NOT ZENITUI_ALLOW_FETCH AND(NOT DEFINED FETCHCONTENT_SOURCE_DIR_SHEENBIDI OR FETCHCONTENT_SOURCE_DIR_SHEENBIDI STREQUAL ""))
            message(FATAL_ERROR
                "SheenBidi not found and ZENITUI_ALLOW_FETCH=OFF. "
                "Install SheenBidi or provide a SheenBidi::SheenBidi / SheenBidi target.")
        endif()

        include(FetchContent)

        FetchContent_Declare(
            sheenbidi
            GIT_REPOSITORY https://github.com/Tehreer/SheenBidi.git
            GIT_TAG v2.7
            GIT_SHALLOW TRUE
        )
        set(_zenit_prev_log_level "${CMAKE_MESSAGE_LOG_LEVEL}")
        set(CMAKE_MESSAGE_LOG_LEVEL WARNING)
        FetchContent_MakeAvailable(sheenbidi)

        if(NOT _zenit_prev_log_level STREQUAL "")
            set(CMAKE_MESSAGE_LOG_LEVEL "${_zenit_prev_log_level}")
        else()
            unset(CMAKE_MESSAGE_LOG_LEVEL)
        endif()

        if(TARGET SheenBidi::SheenBidi)
            set(_zenit_sb_target SheenBidi::SheenBidi)
        elseif(TARGET SheenBidi)
            set(_zenit_sb_target SheenBidi)
        elseif(TARGET sheenbidi)
            set(_zenit_sb_target sheenbidi)
        else()
            add_library(SheenBidi STATIC "${sheenbidi_SOURCE_DIR}/Source/SheenBidi.c")
            target_compile_definitions(SheenBidi PRIVATE SB_CONFIG_UNITY)
            target_include_directories(SheenBidi
                PUBLIC
                $<BUILD_INTERFACE:${sheenbidi_SOURCE_DIR}/Headers>
                PRIVATE
                "${sheenbidi_SOURCE_DIR}/Source"
            )

            if(CMAKE_C_COMPILER_ID STREQUAL "GNU")
                target_compile_options(SheenBidi PRIVATE -Wno-stringop-overflow)
            endif()

            set(_zenit_sb_target SheenBidi)
        endif()

        set(_zenit_sb_fetched ON)
    endif()

    target_link_libraries(ZenitUI PRIVATE ${_zenit_ft_target} ${_zenit_hb_target} ${_zenit_sb_target})
    target_compile_definitions(ZenitUI INTERFACE ZENITUI_TEXT_BACKEND_FULL=1)
else()
    target_compile_definitions(ZenitUI INTERFACE ZENITUI_TEXT_BACKEND_LITE=1)
endif()

# ---- Optional SVG vector backend (LunaSVG + PlutoVG) ----
set(_zenit_use_svg OFF)
set(_zenit_lunasvg_target "")
set(_zenit_lunasvg_fetched OFF)

if(_zenit_svg_mode STREQUAL "ON" OR (_zenit_svg_mode STREQUAL "AUTO" AND _zenit_text_backend STREQUAL "full"))
    if(TARGET lunasvg::lunasvg)
        set(_zenit_lunasvg_target lunasvg::lunasvg)
    elseif(TARGET lunasvg)
        set(_zenit_lunasvg_target lunasvg)
    elseif(ZENITUI_FIND_PACKAGES)
        find_package(lunasvg QUIET CONFIG)
        if(TARGET lunasvg::lunasvg)
            set(_zenit_lunasvg_target lunasvg::lunasvg)
        elseif(TARGET lunasvg)
            set(_zenit_lunasvg_target lunasvg)
        endif()
    endif()

    if(NOT _zenit_lunasvg_target)
        set(_zenit_can_fetch_svg OFF)
        if(ZENITUI_ALLOW_FETCH OR (DEFINED FETCHCONTENT_SOURCE_DIR_LUNASVG AND NOT FETCHCONTENT_SOURCE_DIR_LUNASVG STREQUAL ""))
            set(_zenit_can_fetch_svg ON)
        endif()

        if(_zenit_can_fetch_svg)
            include(FetchContent)
            set(LUNASVG_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
            set(PLUTOVG_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

            FetchContent_Declare(
                lunasvg
                GIT_REPOSITORY https://github.com/sammycage/lunasvg.git
                GIT_TAG v3.5.0
                GIT_SHALLOW TRUE
            )
            set(_zenit_prev_log_level "${CMAKE_MESSAGE_LOG_LEVEL}")
            set(CMAKE_MESSAGE_LOG_LEVEL WARNING)
            FetchContent_MakeAvailable(lunasvg)

            if(NOT _zenit_prev_log_level STREQUAL "")
                set(CMAKE_MESSAGE_LOG_LEVEL "${_zenit_prev_log_level}")
            else()
                unset(CMAKE_MESSAGE_LOG_LEVEL)
            endif()

            if(TARGET lunasvg::lunasvg)
                set(_zenit_lunasvg_target lunasvg::lunasvg)
            else()
                set(_zenit_lunasvg_target lunasvg)
            endif()
            set(_zenit_lunasvg_fetched ON)
        elseif(_zenit_svg_mode STREQUAL "ON")
            message(FATAL_ERROR
                "LunaSVG not found and ZENITUI_ALLOW_FETCH=OFF. "
                "Install LunaSVG, provide a lunasvg::lunasvg / lunasvg target, or set ZENITUI_ENABLE_SVG=OFF.")
        else()
            message(STATUS "ZenitUI: LunaSVG not found and ZENITUI_ALLOW_FETCH=OFF — building without SVG support (ZENITUI_HAS_SVG=0).")
        endif()
    endif()

    if(_zenit_lunasvg_target)
        set(_zenit_use_svg ON)
    endif()
endif()

if(_zenit_use_svg)
    target_link_libraries(ZenitUI PRIVATE ${_zenit_lunasvg_target})
    target_compile_definitions(ZenitUI PUBLIC ZENITUI_HAS_SVG=1)
else()
    target_compile_definitions(ZenitUI PUBLIC ZENITUI_HAS_SVG=0)
endif()

target_include_directories(ZenitUI SYSTEM PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/third_party/stb")
target_compile_features(ZenitUI PUBLIC cxx_std_20)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ZenitUI PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
elseif(MSVC)
    target_compile_options(ZenitUI PRIVATE /W4)
endif()

target_include_directories(ZenitUI
    PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/components>
    $<INSTALL_INTERFACE:include>
)

if(ZENITUI_BUILD_INSPECTOR)
    file(GLOB ZENITUI_INSPECTOR_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/inspector/*.cpp"
    )
    add_library(ZenitInspector STATIC ${ZENITUI_INSPECTOR_SOURCES})
    add_library(ZenitUI::Inspector ALIAS ZenitInspector)
    set_target_properties(ZenitInspector PROPERTIES EXPORT_NAME Inspector)
    target_link_libraries(ZenitInspector PUBLIC ZenitUI::ZenitUI)
    target_include_directories(ZenitInspector
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/inspector>
        $<INSTALL_INTERFACE:include/inspector>
    )

    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(ZenitInspector PRIVATE
            -Wall -Wextra -Wno-missing-field-initializers)
    elseif(MSVC)
        target_compile_options(ZenitInspector PRIVATE /W4)
    endif()
endif()

# ---- Reference generator (ZStyle / ZMarkup metadata -> Doxygen pages) ----
add_executable(zenit_docgen EXCLUDE_FROM_ALL tools/docgen/docgen.cpp)
target_link_libraries(zenit_docgen PRIVATE ZenitUI::ZenitUI)

set(_zenit_default_backend "raylib")

if(EMSCRIPTEN)
    set(_zenit_default_backend "sdl3_opengl")
endif()

# ---- Modular Platforms, GPU Renderers & Composite Hosts ----
set(ZENITUI_PLATFORMS "" CACHE STRING
    "Semicolon-separated standalone platforms to build (e.g. sdl3, glfw).")
set(ZENITUI_RENDERERS "" CACHE STRING
    "Semicolon-separated standalone GPU renderers to build (e.g. opengl, d3d11, d3d12, vulkan, metal, webgpu).")
set(ZENITUI_BACKENDS "" CACHE STRING
    "Semicolon-separated host backends to build (sdl3_opengl, sdl3_d3d11, sdl3_d3d12, sdl3_vulkan, sdl3_metal, sdl3_webgpu, glfw_opengl, glfw_d3d11, glfw_d3d12, glfw_vulkan, glfw_metal, glfw_webgpu, raylib, mock).")
set(ZENITUI_EXAMPLES_BACKEND ${_zenit_default_backend} CACHE STRING
    "Host backend used by tutorial examples (sdl3_opengl, sdl3_d3d11, sdl3_d3d12, sdl3_vulkan, sdl3_metal, sdl3_webgpu, glfw_opengl, glfw_d3d11, glfw_d3d12, glfw_vulkan, glfw_metal, glfw_webgpu, raylib, mock).")
set(ZENITUI_DEMO_BACKEND ${_zenit_default_backend} CACHE STRING
    "Host backend used by 00_demo (sdl3_opengl, sdl3_d3d11, sdl3_d3d12, sdl3_vulkan, sdl3_metal, sdl3_webgpu, glfw_opengl, glfw_d3d11, glfw_d3d12, glfw_vulkan, glfw_metal, glfw_webgpu, raylib, mock).")
set(ZENITUI_BENCH_BACKEND "" CACHE STRING
    "Optional real host backend for GPU/rendering benchmarks (sdl3_opengl, sdl3_d3d11, sdl3_d3d12, sdl3_vulkan, sdl3_metal, sdl3_webgpu, glfw_opengl, glfw_d3d11, glfw_d3d12, glfw_vulkan, glfw_metal, glfw_webgpu, raylib, mock).")

function(zenitui_add_platform name)
    if(NOT TARGET ZenitPlatform_${name})
        if(NOT EXISTS "${PROJECT_SOURCE_DIR}/backends/platforms/${name}/CMakeLists.txt")
            message(FATAL_ERROR
                "Unknown ZenitUI platform '${name}'. "
                "Expected backends/platforms/${name}/CMakeLists.txt.")
        endif()

        add_subdirectory("${PROJECT_SOURCE_DIR}/backends/platforms/${name}"
            "${PROJECT_BINARY_DIR}/backends/platforms/${name}")
    endif()
endfunction()

function(zenitui_add_renderer name)
    if(NOT TARGET ZenitRenderer_${name})
        if(NOT EXISTS "${PROJECT_SOURCE_DIR}/backends/renderers/${name}/CMakeLists.txt")
            message(FATAL_ERROR
                "Unknown ZenitUI renderer '${name}'. "
                "Expected backends/renderers/${name}/CMakeLists.txt.")
        endif()

        add_subdirectory("${PROJECT_SOURCE_DIR}/backends/renderers/${name}"
            "${PROJECT_BINARY_DIR}/backends/renderers/${name}")
    endif()
endfunction()

function(zenitui_register_backend)
    cmake_parse_arguments(ARG "" "NAME;TARGET;HEADER;CLASS" "" ${ARGN})
    set_property(GLOBAL PROPERTY ZENITUI_BACKEND_${ARG_NAME}_TARGET "${ARG_TARGET}")
    set_property(GLOBAL PROPERTY ZENITUI_BACKEND_${ARG_NAME}_HEADER "${ARG_HEADER}")
    set_property(GLOBAL PROPERTY ZENITUI_BACKEND_${ARG_NAME}_CLASS "${ARG_CLASS}")
endfunction()

# 1. Build standalone platforms/renderers if requested directly by an embedding project
foreach(_plat IN LISTS ZENITUI_PLATFORMS)
    zenitui_add_platform("${_plat}")
endforeach()

foreach(_rend IN LISTS ZENITUI_RENDERERS)
    zenitui_add_renderer("${_rend}")
endforeach()

# 2. Compute active composite hosts (examples, tests, benchmarks) without mutating CMakeCache.txt
set(_zenit_active_backends ${ZENITUI_BACKENDS})

if(ZENITUI_BUILD_BACKEND AND _zenit_active_backends STREQUAL "")
    list(APPEND _zenit_active_backends "raylib")
endif()

if(ZENITUI_BUILD_TESTS OR ZENITUI_BUILD_BENCHMARKS)
    list(APPEND _zenit_active_backends "mock")
endif()

if(ZENITUI_BUILD_EXAMPLES)
    list(APPEND _zenit_active_backends "${ZENITUI_EXAMPLES_BACKEND}" "${ZENITUI_DEMO_BACKEND}")
endif()

if(ZENITUI_BUILD_BENCHMARKS AND NOT ZENITUI_BENCH_BACKEND STREQUAL "")
    list(APPEND _zenit_active_backends "${ZENITUI_BENCH_BACKEND}")
endif()

set(_zenit_build_app_effective ${ZENITUI_BUILD_APP})

if(ZENITUI_BUILD_EXAMPLES)
    set(_zenit_build_app_effective ON)
endif()

set(_zenit_app_backend "${ZENITUI_APP_BACKEND}")

if(_zenit_app_backend STREQUAL "" OR _zenit_app_backend STREQUAL "auto")
    if(ZENITUI_BUILD_EXAMPLES AND NOT ZENITUI_BUILD_APP)
        set(_zenit_app_backend "${ZENITUI_EXAMPLES_BACKEND}")
    else()
        set(_zenit_app_backend "glfw_opengl")
    endif()
endif()

if(_zenit_build_app_effective)
    list(APPEND _zenit_active_backends "${_zenit_app_backend}")
endif()

list(REMOVE_DUPLICATES _zenit_active_backends)

# Shadow cache variable locally for subdirectories without making it sticky in CMakeCache.txt.
set(ZENITUI_BACKENDS "${_zenit_active_backends}")

foreach(_backend IN LISTS ZENITUI_BACKENDS)
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/backends/hosts/${_backend}/CMakeLists.txt")
        message(FATAL_ERROR
            "Unknown host backend '${_backend}'. "
            "Available in backends/hosts/: sdl3_opengl, sdl3_d3d11, sdl3_d3d12, sdl3_vulkan, sdl3_metal, sdl3_webgpu, glfw_opengl, glfw_d3d11, glfw_d3d12, glfw_vulkan, glfw_metal, glfw_webgpu, raylib, mock.")
    endif()

    add_subdirectory("backends/hosts/${_backend}")
endforeach()

if(_zenit_build_app_effective)
    get_property(_app_target GLOBAL PROPERTY ZENITUI_BACKEND_${_zenit_app_backend}_TARGET)
    get_property(_app_header GLOBAL PROPERTY ZENITUI_BACKEND_${_zenit_app_backend}_HEADER)
    get_property(_app_class GLOBAL PROPERTY ZENITUI_BACKEND_${_zenit_app_backend}_CLASS)

    if(NOT _app_target OR NOT _app_header OR NOT _app_class)
        message(FATAL_ERROR
            "ZENITUI_APP_BACKEND='${_zenit_app_backend}' is not registered.")
    endif()

    set(_zenit_app_sources "${CMAKE_CURRENT_SOURCE_DIR}/src/app/ZenitApp.cpp")
    set(_zenit_app_has_font OFF)

    if(ZENITUI_APP_EMBED_DEFAULT_FONT)
        set(_zenit_default_font_ttf "${CMAKE_CURRENT_SOURCE_DIR}/assets/fonts/Inter/Inter_18pt-Regular.ttf")

        if(EXISTS "${_zenit_default_font_ttf}")
            set(_zenit_default_font_cpp "${CMAKE_CURRENT_BINARY_DIR}/generated/ZenitAppDefaultFont.cpp")
            add_custom_command(
                OUTPUT "${_zenit_default_font_cpp}"
                COMMAND ${CMAKE_COMMAND}
                -DINPUT_FILE=${_zenit_default_font_ttf}
                -DOUTPUT_FILE=${_zenit_default_font_cpp}
                -DSYMBOL_NAME=kDefaultFont
                -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/EmbedBinary.cmake"
                DEPENDS "${_zenit_default_font_ttf}" "${CMAKE_CURRENT_SOURCE_DIR}/cmake/EmbedBinary.cmake"
                COMMENT "Embedding default Inter Regular font into ZenitUI::App"
                VERBATIM
            )
            list(APPEND _zenit_app_sources "${_zenit_default_font_cpp}")
            set(_zenit_app_has_font ON)
        endif()
    endif()

    add_library(ZenitApp STATIC ${_zenit_app_sources})
    add_library(ZenitUI::App ALIAS ZenitApp)
    set_target_properties(ZenitApp PROPERTIES EXPORT_NAME App)

    target_link_libraries(ZenitApp
        PUBLIC ZenitUI::ZenitUI
        PRIVATE ${_app_target}
    )
    target_include_directories(ZenitApp
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/app>
    )
    target_compile_definitions(ZenitApp
        PRIVATE
        ZENITUI_APP_BACKEND_HEADER=${_app_header}
        ZENITUI_APP_BACKEND_CLASS=${_app_class}
    )

    if(_zenit_app_has_font)
        target_compile_definitions(ZenitApp PRIVATE ZENITUI_APP_HAS_DEFAULT_FONT=1)
    endif()

    if(ZENITUI_BUILD_INSPECTOR)
        target_link_libraries(ZenitApp PUBLIC ZenitUI::Inspector)
        target_compile_definitions(ZenitApp PRIVATE ZENITUI_APP_HAS_INSPECTOR=1)
    endif()

    if(EMSCRIPTEN)
        target_link_options(ZenitApp INTERFACE
            "-sMAX_WEBGL_VERSION=2"
            "-sMIN_WEBGL_VERSION=2"
            "-sALLOW_MEMORY_GROWTH=1"
            "-sINITIAL_MEMORY=33554432"
        )
    endif()

    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(ZenitApp PRIVATE
            -Wall -Wextra -Wno-missing-field-initializers)
    elseif(MSVC)
        target_compile_options(ZenitApp PRIVATE /W4)
    endif()
endif()

if(ZENITUI_BUILD_TESTS)
    file(GLOB ZENITUI_TEST_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp")

    add_executable(ZenitTests
        ${ZENITUI_TEST_SOURCES}
        "${CMAKE_CURRENT_SOURCE_DIR}/src/app/ZenitApp.cpp")
    target_link_libraries(ZenitTests
        PRIVATE ZenitUI::ZenitUI ZenitUI::MockBackend)
    target_compile_definitions(ZenitTests PRIVATE ZENITUI_DEBUG)
    target_include_directories(ZenitTests PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/tests"
        "${CMAKE_CURRENT_SOURCE_DIR}/include/app")

    if(ZENITUI_BUILD_INSPECTOR)
        target_link_libraries(ZenitTests PRIVATE ZenitUI::Inspector)
        target_compile_definitions(ZenitTests PRIVATE
            ZENITUI_HAS_INSPECTOR
            ZENITUI_APP_HAS_INSPECTOR=1)
    endif()

    enable_testing()

    set(_zenit_tests_file "${CMAKE_CURRENT_BINARY_DIR}/ZenitTests_tests.cmake")

    if(NOT EXISTS "${_zenit_tests_file}")
        file(WRITE "${_zenit_tests_file}" "# placeholder\n")
    endif()

    set_property(DIRECTORY APPEND PROPERTY TEST_INCLUDE_FILES
        "${_zenit_tests_file}")

    add_custom_command(TARGET ZenitTests POST_BUILD
        COMMAND ${CMAKE_COMMAND}
        -D "TEST_EXECUTABLE=$<TARGET_FILE:ZenitTests>"
        -D "TEST_OUTPUT_FILE=${_zenit_tests_file}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/GenerateZenitTests.cmake"
        VERBATIM
    )
endif()

if(ZENITUI_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

if(ZENITUI_BUILD_BENCHMARKS AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/benchmarks/CMakeLists.txt")
    add_subdirectory(benchmarks)
endif()

if(ZENITUI_INSTALL)
    include(GNUInstallDirs)
    include(CMakePackageConfigHelpers)

    install(TARGETS ZenitUI
        EXPORT ZenitUITargets
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    )

    set(_zenit_install_deps "")

    if(_zenit_ft_fetched)
        list(APPEND _zenit_install_deps freetype)
    endif()

    if(_zenit_hb_fetched)
        list(APPEND _zenit_install_deps harfbuzz)
    endif()

    if(_zenit_sb_fetched)
        list(APPEND _zenit_install_deps ${_zenit_sb_target})
    endif()

    if(_zenit_install_deps)
        install(TARGETS ${_zenit_install_deps}
            EXPORT ZenitUITargets
            ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
            LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        )
    endif()

    if(ZENITUI_BUILD_INSPECTOR)
        install(TARGETS ZenitInspector
            EXPORT ZenitUITargets
            ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
            LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
            RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
            INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/inspector
        )
    endif()

    install(DIRECTORY include/
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
        PATTERN "app" EXCLUDE
    )

    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
        install(FILES LICENSE
            DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/ZenitUI)
    endif()

    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/THIRD_PARTY_NOTICES.md")
        install(FILES THIRD_PARTY_NOTICES.md
            DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/ZenitUI)
    endif()

    install(EXPORT ZenitUITargets
        FILE ZenitUITargets.cmake
        NAMESPACE ZenitUI::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/ZenitUI
    )

    set(ZENITUI_TEXT_BACKEND_CONFIG "${_zenit_text_backend}")

    if(_zenit_text_backend STREQUAL "full")
        set(ZENITUI_EXTERNAL_FREETYPE ON)

        if(_zenit_ft_fetched)
            set(ZENITUI_EXTERNAL_FREETYPE OFF)
        endif()

        set(ZENITUI_EXTERNAL_HARFBUZZ ON)

        if(_zenit_hb_fetched)
            set(ZENITUI_EXTERNAL_HARFBUZZ OFF)
        endif()

        set(ZENITUI_EXTERNAL_SHEENBIDI ON)

        if(_zenit_sb_fetched)
            set(ZENITUI_EXTERNAL_SHEENBIDI OFF)
        endif()
    else()
        set(ZENITUI_EXTERNAL_FREETYPE OFF)
        set(ZENITUI_EXTERNAL_HARFBUZZ OFF)
        set(ZENITUI_EXTERNAL_SHEENBIDI OFF)
    endif()

   if(_zenit_use_svg)
        set(ZENITUI_HAS_SVG_CONFIG ON)
    else()
        set(ZENITUI_HAS_SVG_CONFIG OFF)
    endif()

    configure_package_config_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/ZenitUIConfig.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/ZenitUIConfig.cmake"
        INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/ZenitUI
    )

    write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/ZenitUIConfigVersion.cmake"
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMajorVersion
    )
    install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/ZenitUIConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/ZenitUIConfigVersion.cmake"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/ZenitUI
    )

    # ---- Relocatable pkg-config files ----
    file(RELATIVE_PATH _zenit_pc_prefix_rel
        "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_INSTALL_LIBDIR}/pkgconfig"
        "${CMAKE_CURRENT_BINARY_DIR}")
    string(REGEX REPLACE "/$" "" _zenit_pc_prefix_rel "${_zenit_pc_prefix_rel}")

    set(_zenit_pc_libs_private "")
    set(_zenit_pc_requires_private "")

    if(_zenit_text_backend STREQUAL "full")
        set(ZENITUI_PC_CFLAGS "-DZENITUI_TEXT_BACKEND_FULL=1")

        if(_zenit_ft_fetched)
            list(APPEND _zenit_pc_libs_private "-lfreetype")
        else()
            list(APPEND _zenit_pc_requires_private "freetype2")
        endif()

        if(_zenit_hb_fetched)
            list(APPEND _zenit_pc_libs_private "-lharfbuzz")

            if(UNIX AND NOT APPLE)
                list(APPEND _zenit_pc_libs_private "-lpthread")
            endif()
        else()
            list(APPEND _zenit_pc_requires_private "harfbuzz")
        endif()

        if(_zenit_sb_fetched)
            if(TARGET SheenBidi)
                list(APPEND _zenit_pc_libs_private "-lSheenBidi")
            else()
                list(APPEND _zenit_pc_libs_private "-lsheenbidi")
            endif()
        else()
            list(APPEND _zenit_pc_requires_private "sheenbidi")
        endif()
    else()
        set(ZENITUI_PC_CFLAGS "-DZENITUI_TEXT_BACKEND_LITE=1")
    endif()

    if(_zenit_use_svg)
        string(APPEND ZENITUI_PC_CFLAGS " -DZENITUI_HAS_SVG=1")
        if(_zenit_lunasvg_fetched)
            list(APPEND _zenit_pc_libs_private "-llunasvg")
            if(TARGET plutovg)
                list(APPEND _zenit_pc_libs_private "-lplutovg")
            endif()
        else()
            list(APPEND _zenit_pc_requires_private "lunasvg")
        endif()
    else()
        string(APPEND ZENITUI_PC_CFLAGS " -DZENITUI_HAS_SVG=0")
    endif()

    string(JOIN " " ZENITUI_PC_LIBS_PRIVATE ${_zenit_pc_libs_private})
    string(JOIN " " ZENITUI_PC_REQUIRES_PRIVATE ${_zenit_pc_requires_private})

    configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/ZenitUI.pc.in"
        "${CMAKE_CURRENT_BINARY_DIR}/ZenitUI.pc"
        @ONLY
    )
    install(FILES "${CMAKE_CURRENT_BINARY_DIR}/ZenitUI.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
    )

    if(ZENITUI_BUILD_INSPECTOR)
        configure_file(
            "${CMAKE_CURRENT_SOURCE_DIR}/cmake/ZenitUI-Inspector.pc.in"
            "${CMAKE_CURRENT_BINARY_DIR}/ZenitUI-Inspector.pc"
            @ONLY
        )
        install(FILES "${CMAKE_CURRENT_BINARY_DIR}/ZenitUI-Inspector.pc"
            DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
        )
    endif()
endif()