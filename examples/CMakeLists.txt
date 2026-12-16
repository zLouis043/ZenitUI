set(ZENITUI_EXAMPLES_BACKEND "raylib" CACHE STRING
    "Backend used by tutorial examples (must be listed in ZENITUI_BACKENDS).")

function(zenitui_resolve_backend backend_name out_target out_header out_class out_legacy_define)
    get_property(_t GLOBAL PROPERTY ZENITUI_BACKEND_${backend_name}_TARGET)
    get_property(_h GLOBAL PROPERTY ZENITUI_BACKEND_${backend_name}_HEADER)
    get_property(_c GLOBAL PROPERTY ZENITUI_BACKEND_${backend_name}_CLASS)
    if(NOT _t OR NOT _h OR NOT _c)
        message(FATAL_ERROR
            "Backend '${backend_name}' is not registered. "
            "Call zenitui_register_backend() in backends/${backend_name}/CMakeLists.txt.")
    endif()
    string(TOUPPER "${backend_name}" _upper)
    set(${out_target}        "${_t}"                        PARENT_SCOPE)
    set(${out_header}        "${_h}"                        PARENT_SCOPE)
    set(${out_class}         "${_c}"                        PARENT_SCOPE)
    set(${out_legacy_define} "ZENITUI_DEMO_BACKEND_${_upper}" PARENT_SCOPE)
endfunction()

if(NOT ZENITUI_EXAMPLES_BACKEND IN_LIST ZENITUI_BACKENDS)
    message(FATAL_ERROR
        "Examples need backend '${ZENITUI_EXAMPLES_BACKEND}', "
        "but ZENITUI_BACKENDS = '${ZENITUI_BACKENDS}'.")
endif()
if(NOT ZENITUI_DEMO_BACKEND IN_LIST ZENITUI_BACKENDS)
    message(FATAL_ERROR
        "00_demo needs backend '${ZENITUI_DEMO_BACKEND}', "
        "but ZENITUI_BACKENDS = '${ZENITUI_BACKENDS}'.")
endif()

zenitui_resolve_backend("${ZENITUI_EXAMPLES_BACKEND}" _ex_target   _ex_header   _ex_class   _ex_define)
zenitui_resolve_backend("${ZENITUI_DEMO_BACKEND}"     _demo_target _demo_header _demo_class _demo_define)

file(GLOB EXAMPLE_MAINS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*/main.cpp")

foreach(MAIN_SRC IN LISTS EXAMPLE_MAINS)
    get_filename_component(EXAMPLE_DIR  "${MAIN_SRC}" DIRECTORY)
    get_filename_component(EXAMPLE_NAME "${EXAMPLE_DIR}" NAME)

    if(EXAMPLE_NAME STREQUAL "17_inspector" AND NOT TARGET ZenitUI::Inspector)
        continue()
    endif()

    file(GLOB EXAMPLE_SOURCES CONFIGURE_DEPENDS "${EXAMPLE_DIR}/*.cpp")

    add_executable(${EXAMPLE_NAME} ${EXAMPLE_SOURCES})
    target_include_directories(${EXAMPLE_NAME}
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/common")

    if(EXAMPLE_NAME STREQUAL "00_demo")
        target_link_libraries(${EXAMPLE_NAME}
            PRIVATE ZenitUI::ZenitUI ${_demo_target})
        target_compile_definitions(${EXAMPLE_NAME}
            PRIVATE
                ${_demo_define}
                ZENITUI_EXAMPLE_BACKEND_HEADER=${_demo_header}
                ZENITUI_EXAMPLE_BACKEND_CLASS=${_demo_class})
    elseif(EXAMPLE_NAME STREQUAL "18_zenit_app")
        target_link_libraries(${EXAMPLE_NAME} PRIVATE ZenitUI::App)
    else()
        target_link_libraries(${EXAMPLE_NAME}
            PRIVATE ZenitUI::ZenitUI ${_ex_target})

        if(EXAMPLE_NAME STREQUAL "17_inspector")
            target_link_libraries(${EXAMPLE_NAME} PRIVATE ZenitUI::Inspector)
        endif()

        target_compile_definitions(${EXAMPLE_NAME}
            PRIVATE
                ${_ex_define}
                ZENITUI_EXAMPLE_BACKEND_HEADER=${_ex_header}
                ZENITUI_EXAMPLE_BACKEND_CLASS=${_ex_class})
    endif()

    if(EMSCRIPTEN)
        set_target_properties(${EXAMPLE_NAME} PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/${EXAMPLE_NAME}"
            OUTPUT_NAME "index"
            SUFFIX ".html"
        )
        if(EXAMPLE_NAME STREQUAL "18_zenit_app")
            target_link_options(${EXAMPLE_NAME} PRIVATE
                "--shell-file=${CMAKE_CURRENT_SOURCE_DIR}/common/shell.html"
            )
        else()
            target_link_options(${EXAMPLE_NAME} PRIVATE
                "-sMAX_WEBGL_VERSION=2"
                "-sMIN_WEBGL_VERSION=2"
                "-sALLOW_MEMORY_GROWTH=1"
                "-sINITIAL_MEMORY=33554432"
                "--shell-file=${CMAKE_CURRENT_SOURCE_DIR}/common/shell.html"
                "SHELL:--preload-file \"${PROJECT_SOURCE_DIR}/assets/fonts@/assets/fonts\""
                "SHELL:--preload-file \"${PROJECT_SOURCE_DIR}/assets/images@/assets/images\""
                "SHELL:--preload-file \"${PROJECT_SOURCE_DIR}/assets/shaders/glsl@/assets/shaders/glsl\""
            )
            if(EXAMPLE_NAME STREQUAL "00_demo")
                target_link_options(${EXAMPLE_NAME} PRIVATE
                    "SHELL:--preload-file \"${PROJECT_SOURCE_DIR}/examples/00_demo/theme.zstyle@/examples/00_demo/theme.zstyle\""
                )
            endif()
        endif()
    else()
        set_target_properties(${EXAMPLE_NAME} PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/${EXAMPLE_NAME}"
            OUTPUT_NAME "main"
        )
    endif()

    if(WIN32)
        get_property(_zenit_wgpu_dll GLOBAL PROPERTY ZENITUI_WGPU_RUNTIME_DLL)
        if(_zenit_wgpu_dll AND EXISTS "${_zenit_wgpu_dll}")
            add_custom_command(TARGET ${EXAMPLE_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "${_zenit_wgpu_dll}"
                    "$<TARGET_FILE_DIR:${EXAMPLE_NAME}>"
                COMMENT "Copying wgpu_native.dll next to ${EXAMPLE_NAME}"
            )
        endif()
    endif()
endforeach()