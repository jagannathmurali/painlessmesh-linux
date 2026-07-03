set(PLATFORM_DIR ${CMAKE_SOURCE_DIR}/platform/linux)
set(STUBS_DIR ${CMAKE_SOURCE_DIR}/platform/stubs)
set(UPSTREAM_SRC_DIR ${CMAKE_SOURCE_DIR}/src/painlessMesh/src)
set(UPSTREAM_TEST_DIR ${CMAKE_SOURCE_DIR}/src/painlessMesh/test)

# Arduino/C++ platform implementation
set(PLATFORM_SOURCES
    ${PLATFORM_DIR}/src/platform.cpp
    ${PLATFORM_DIR}/src/WiFi.cpp
    ${PLATFORM_DIR}/src/wifi_mock.cpp
)

add_library(painlessmesh_platform STATIC ${PLATFORM_SOURCES})

target_include_directories(painlessmesh_platform
    BEFORE PUBLIC
        ${PLATFORM_DIR}/include
        ${STUBS_DIR}/include
)

target_include_directories(painlessmesh_platform
    PUBLIC
        ${UPSTREAM_SRC_DIR}
        ${UPSTREAM_TEST_DIR}/ArduinoJson/src
        ${UPSTREAM_TEST_DIR}/TaskScheduler/src
)

target_compile_definitions(painlessmesh_platform PRIVATE
    FIXTURE_DIR="${CMAKE_SOURCE_DIR}/platform/linux/fixtures"
)

# Phase 0A — Arduino.h compiles
add_executable(phase_0a ${PLATFORM_DIR}/tests/phase_0a.cpp)
target_link_libraries(phase_0a PRIVATE painlessmesh_platform)
add_test(NAME phase_0a COMMAND phase_0a)

# Phase 0B — painlessMesh.h compiles (no linking)
add_library(phase_0b OBJECT ${PLATFORM_DIR}/tests/phase_0b.cpp)
target_link_libraries(phase_0b PRIVATE painlessmesh_platform)

# Upstream painlessMesh source files
set(UPSTREAM_SOURCES
    ${UPSTREAM_SRC_DIR}/scheduler.cpp
    ${UPSTREAM_SRC_DIR}/wifi.cpp
    ${UPSTREAM_SRC_DIR}/painlessMeshSTA.cpp
)

# Phase 0C — painlessMesh links
add_executable(phase_0c
    ${PLATFORM_DIR}/tests/phase_0c.cpp
    ${UPSTREAM_SOURCES}
)
target_link_libraries(phase_0c PRIVATE painlessmesh_platform)
add_test(NAME phase_0c COMMAND phase_0c)

# Phase 0.8 — Header Completeness
add_executable(phase_0d ${PLATFORM_DIR}/tests/phase_0d.cpp)
target_link_libraries(phase_0d PRIVATE painlessmesh_platform)
add_test(NAME phase_0d COMMAND phase_0d)

# Phase 1A — WiFi Scan Mock Backend
add_executable(phase_1a
    ${PLATFORM_DIR}/tests/main.cpp
    ${PLATFORM_DIR}/tests/phase_1a.cpp
    ${PLATFORM_DIR}/tests/wifi_test.cpp
)
target_link_libraries(phase_1a PRIVATE painlessmesh_platform)
target_include_directories(phase_1a PRIVATE ${UPSTREAM_TEST_DIR}/include)
target_compile_definitions(phase_1a PRIVATE PMESH_TESTING)
add_test(NAME phase_1a COMMAND phase_1a)
