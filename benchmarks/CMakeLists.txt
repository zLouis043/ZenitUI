set(ZENITUI_BENCH_HEADERS
    bench_framework.hpp
)

add_executable(ZenitBenchmarks
    main.cpp
    benches.cpp
    ${ZENITUI_BENCH_HEADERS}
)

target_link_libraries(ZenitBenchmarks
    PRIVATE
        ZenitUI::ZenitUI
        ZenitUI::MockBackend
)
target_compile_features(ZenitBenchmarks PUBLIC cxx_std_20)

target_include_directories(ZenitBenchmarks PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/tests
)

if(EXISTS "${PROJECT_SOURCE_DIR}/src")
    target_include_directories(ZenitBenchmarks PRIVATE
        ${PROJECT_SOURCE_DIR}/include)
endif()
if(EXISTS "${PROJECT_SOURCE_DIR}/src/ui")
    target_include_directories(ZenitBenchmarks PRIVATE
        ${PROJECT_SOURCE_DIR}/include/components)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ZenitBenchmarks PRIVATE
        -O2 -Wall -Wextra -Wno-missing-field-initializers)
elseif(MSVC)
    target_compile_options(ZenitBenchmarks PRIVATE /O2 /W4)
endif()

set_target_properties(ZenitBenchmarks PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin"
    OUTPUT_NAME              "bench"
)
if(NOT ZENITUI_BENCH_BACKEND STREQUAL "")
    get_property(_bench_backend_target GLOBAL PROPERTY ZENITUI_BACKEND_${ZENITUI_BENCH_BACKEND}_TARGET)
    get_property(_bench_backend_header GLOBAL PROPERTY ZENITUI_BACKEND_${ZENITUI_BENCH_BACKEND}_HEADER)
    get_property(_bench_backend_class  GLOBAL PROPERTY ZENITUI_BACKEND_${ZENITUI_BENCH_BACKEND}_CLASS)
    if(NOT _bench_backend_target OR NOT _bench_backend_header OR NOT _bench_backend_class)
        message(FATAL_ERROR
            "Unsupported or unregistered ZENITUI_BENCH_BACKEND='${ZENITUI_BENCH_BACKEND}'. "
            "Ensure backends/hosts/${ZENITUI_BENCH_BACKEND}/CMakeLists.txt calls zenitui_register_backend().")
    endif()

    add_executable(ZenitBenchmarksBackend
        backend_bench.cpp
        ${ZENITUI_BENCH_HEADERS}
    )

    target_link_libraries(ZenitBenchmarksBackend
        PRIVATE
            ZenitUI::ZenitUI
            ${_bench_backend_target}
    )
    target_compile_definitions(ZenitBenchmarksBackend
        PRIVATE
            ZENITUI_BENCH_BACKEND_HEADER=${_bench_backend_header}
            ZENITUI_BENCH_BACKEND_CLASS=${_bench_backend_class}
            ZENITUI_BENCH_BACKEND_TAG=${ZENITUI_BENCH_BACKEND}
    )
    target_compile_features(ZenitBenchmarksBackend PUBLIC cxx_std_20)
    target_include_directories(ZenitBenchmarksBackend PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
    )

    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(ZenitBenchmarksBackend PRIVATE
            -O2 -Wall -Wextra -Wno-missing-field-initializers)
    elseif(MSVC)
        target_compile_options(ZenitBenchmarksBackend PRIVATE /O2 /W4)
    endif()

    set_target_properties(ZenitBenchmarksBackend PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin"
        OUTPUT_NAME              "bench_${ZENITUI_BENCH_BACKEND}"
    )
endif()