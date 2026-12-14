find_package(OpenGL REQUIRED)

if(NOT EMSCRIPTEN)
    find_package(OpenGL REQUIRED)
endif()

add_library(ZenitRenderer_opengl STATIC
    OpenGLBackend.cpp
)
add_library(ZenitUI::RendererOpenGL ALIAS ZenitRenderer_opengl)

target_compile_features(ZenitRenderer_opengl PUBLIC cxx_std_20)
target_link_libraries(ZenitRenderer_opengl
    PUBLIC
        ZenitUI::ZenitUI
)
if(NOT EMSCRIPTEN)
    target_link_libraries(ZenitRenderer_opengl PRIVATE OpenGL::GL)
endif()
target_include_directories(ZenitRenderer_opengl
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ZenitRenderer_opengl PRIVATE
        -Wall -Wextra -Wno-missing-field-initializers)
elseif(MSVC)
    target_compile_options(ZenitRenderer_opengl PRIVATE /W4)
endif()