if(NOT WIN32)
    message(FATAL_ERROR "ZenitUI::RendererD3D11 is only supported on Windows.")
endif()

add_library(ZenitRenderer_d3d11 STATIC
    D3D11Backend.cpp
)
add_library(ZenitUI::RendererD3D11 ALIAS ZenitRenderer_d3d11)

target_compile_features(ZenitRenderer_d3d11 PUBLIC cxx_std_20)
target_link_libraries(ZenitRenderer_d3d11
    PUBLIC
        ZenitUI::ZenitUI
    PRIVATE
        d3d11
        dxgi
        d3dcompiler
)
target_include_directories(ZenitRenderer_d3d11
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ZenitRenderer_d3d11 PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
elseif(MSVC)
    target_compile_options(ZenitRenderer_d3d11 PRIVATE /W4)
endif()