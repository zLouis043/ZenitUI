if(NOT APPLE)
    message(FATAL_ERROR "ZenitUI Metal renderer requires Apple (macOS/iOS).")
endif()

enable_language(OBJCXX)

add_library(ZenitRenderer_metal STATIC
    MetalBackend.mm
)
add_library(ZenitUI::RendererMetal ALIAS ZenitRenderer_metal)

target_compile_features(ZenitRenderer_metal PUBLIC cxx_std_20)
set_source_files_properties(MetalBackend.mm PROPERTIES
    COMPILE_OPTIONS "-fobjc-arc"
)

target_link_libraries(ZenitRenderer_metal
    PUBLIC
        ZenitUI::ZenitUI
    PRIVATE
        "-framework Metal"
        "-framework QuartzCore"
        "-framework Foundation"
)
target_include_directories(ZenitRenderer_metal
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(ZenitRenderer_metal PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
endif()