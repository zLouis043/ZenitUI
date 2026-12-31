# Bundled CMake wrapper for ThorVG (upstream uses Meson).
# Provides static target `thorvg` and alias `thorvg::thorvg` with CPU engine + SVG loader.

include_guard(GLOBAL)

if(NOT TARGET thorvg)
    include(FetchContent)

    set(_zenit_tvg_version "1.2.0")

    FetchContent_Declare(
        thorvg
        GIT_REPOSITORY https://github.com/thorvg/thorvg.git
        GIT_TAG        "v${_zenit_tvg_version}"
        GIT_SHALLOW    TRUE
    )

    # ThorVG has no upstream CMakeLists.txt; MakeAvailable populates sources only.
    FetchContent_MakeAvailable(thorvg)

    set(_tvg_config_dir "${CMAKE_CURRENT_BINARY_DIR}/_thorvg_config")
    file(MAKE_DIRECTORY "${_tvg_config_dir}")

    file(WRITE "${_tvg_config_dir}/config.h"
"#pragma once
#define THORVG_VERSION_STRING \"${_zenit_tvg_version}\"
#define THORVG_CPU_ENGINE_SUPPORT 1
#define THORVG_SVG_LOADER_SUPPORT 1
#define THORVG_FILE_IO_SUPPORT 1
#if defined(_WIN32) && !defined(WIN32_LEAN_AND_MEAN)
#define WIN32_LEAN_AND_MEAN 1
#endif
")

    set(_tvg_src "${thorvg_SOURCE_DIR}/src")

    set(_tvg_sources
        # common
        "${_tvg_src}/common/tvgAllocator.cpp"
        "${_tvg_src}/common/tvgArray.cpp"
        "${_tvg_src}/common/tvgCompressor.cpp"
        "${_tvg_src}/common/tvgMath.cpp"
        "${_tvg_src}/common/tvgStr.cpp"
        # renderer core
        "${_tvg_src}/renderer/tvgAccessor.cpp"
        "${_tvg_src}/renderer/tvgAnimation.cpp"
        "${_tvg_src}/renderer/tvgCanvas.cpp"
        "${_tvg_src}/renderer/tvgFill.cpp"
        "${_tvg_src}/renderer/tvgInitializer.cpp"
        "${_tvg_src}/renderer/tvgLoaderMgr.cpp"
        "${_tvg_src}/renderer/tvgPaint.cpp"
        "${_tvg_src}/renderer/tvgPicture.cpp"
        "${_tvg_src}/renderer/tvgRender.cpp"
        "${_tvg_src}/renderer/tvgSaver.cpp"
        "${_tvg_src}/renderer/tvgScene.cpp"
        "${_tvg_src}/renderer/tvgShape.cpp"
        "${_tvg_src}/renderer/tvgTaskScheduler.cpp"
        "${_tvg_src}/renderer/tvgText.cpp"
        # cpu_engine (software rasterizer)
        "${_tvg_src}/renderer/cpu_engine/tvgSwBlendOp.cpp"
        "${_tvg_src}/renderer/cpu_engine/tvgSwFill.cpp"
        "${_tvg_src}/renderer/cpu_engine/tvgSwImage.cpp"
        "${_tvg_src}/renderer/cpu_engine/tvgSwMemPool.cpp"
        "${_tvg_src}/renderer/cpu_engine/tvgSwPostEffect.cpp"
        "${_tvg_src}/renderer/cpu_engine/tvgSwRaster.cpp"
        "${_tvg_src}/renderer/cpu_engine/tvgSwRasterCore.cpp"
        "${_tvg_src}/renderer/cpu_engine/tvgSwRenderer.cpp"
        "${_tvg_src}/renderer/cpu_engine/tvgSwRle.cpp"
        "${_tvg_src}/renderer/cpu_engine/tvgSwShape.cpp"
        "${_tvg_src}/renderer/cpu_engine/tvgSwStroke.cpp"
        "${_tvg_src}/renderer/cpu_engine/tvgSwUtil.cpp"
        # modules: raw + svg
        "${_tvg_src}/modules/raw/tvgRawLoader.cpp"
        "${_tvg_src}/modules/svg/tvgSvgBuilder.cpp"
        "${_tvg_src}/modules/svg/tvgSvgCssStyle.cpp"
        "${_tvg_src}/modules/svg/tvgSvgLoader.cpp"
        "${_tvg_src}/modules/svg/tvgSvgParser.cpp"
        "${_tvg_src}/modules/svg/tvgSvgPath.cpp"
        "${_tvg_src}/modules/svg/tvgSvgUtil.cpp"
        "${_tvg_src}/modules/svg/tvgXmlParser.cpp"
    )

    add_library(thorvg STATIC ${_tvg_sources})
    add_library(thorvg::thorvg ALIAS thorvg)

    target_compile_features(thorvg PRIVATE cxx_std_14)
    target_compile_definitions(thorvg
        PUBLIC
            TVG_STATIC
        PRIVATE
            $<$<BOOL:${WIN32}>:NOMINMAX>
            $<$<BOOL:${MSVC}>:_CRT_SECURE_NO_WARNINGS>
    )

    target_include_directories(thorvg
        PUBLIC
            $<BUILD_INTERFACE:${thorvg_SOURCE_DIR}/inc>
        PRIVATE
            "${_tvg_config_dir}"
            "${_tvg_src}/common"
            "${_tvg_src}/renderer"
            "${_tvg_src}/renderer/cpu_engine"
            "${_tvg_src}/modules"
            "${_tvg_src}/modules/raw"
            "${_tvg_src}/modules/svg"
    )

    if(MSVC)
        target_compile_options(thorvg PRIVATE /W0)
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(thorvg PRIVATE -w)
    endif()
endif()