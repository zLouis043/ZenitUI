if(NOT WIN32)
    message(FATAL_ERROR "ZenitUI::RendererD3D12 is only supported on Windows.")
endif()

add_library(ZenitRenderer_d3d12 STATIC
    D3D12Backend.cpp
)
add_library(ZenitUI::RendererD3D12 ALIAS ZenitRenderer_d3d12)

target_compile_features(ZenitRenderer_d3d12 PUBLIC cxx_std_20)
target_compile_definitions(ZenitRenderer_d3d12
    PUBLIC
        WIN32_LEAN_AND_MEAN
        NOMINMAX
)
target_link_libraries(ZenitRenderer_d3d12
    PUBLIC
        ZenitUI::ZenitUI
    PRIVATE
        d3d12
        dxgi
        d3dcompiler
)
target_include_directories(ZenitRenderer_d3d12
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ZenitRenderer_d3d12 PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
elseif(MSVC)
    target_compile_options(ZenitRenderer_d3d12 PRIVATE /W4)
endif()