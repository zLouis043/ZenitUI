# backends/hosts/mock/CMakeLists.txt
#
# Headless mock backend for deterministic unit testing. Implements IPlatform,
# IGpuBackend (via MockGpuBackend + Renderer), IAssetProvider, and IBackend
# without touching a GPU or a window.

add_library(ZenitMockBackend STATIC
    MockPlatform.cpp
    MockRenderer.cpp
    MockAssetProvider.cpp
    MockBackend.cpp
)
add_library(ZenitUI::MockBackend ALIAS ZenitMockBackend)

target_compile_features(ZenitMockBackend PUBLIC cxx_std_20)
target_link_libraries(ZenitMockBackend PUBLIC ZenitUI::ZenitUI)

target_include_directories(ZenitMockBackend
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ZenitMockBackend PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
elseif(MSVC)
    target_compile_options(ZenitMockBackend PRIVATE /W4)
endif()

zenitui_register_backend(
    NAME   mock
    TARGET ZenitUI::MockBackend
    HEADER MockBackend.hpp
    CLASS  ZenitUI::Test::MockBackend
)