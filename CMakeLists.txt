# Global parameters
# -----------------

cmake_minimum_required(VERSION 3.22)
project(simprod)
enable_testing()
set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

# Jansson
# -------

option(JANSSON_BUILD_DOCS "Build documentation (uses python-sphinx)." OFF)
option(JANSSON_WITHOUT_TESTS "Don't build tests ('make test' to execute tests)" ON)
add_subdirectory(external/jansson)

# Main executable
# ---------------

add_executable(simprod
    src/component/link.h
    src/component/link.c
    src/component/plant.h
    src/component/plant.c
    src/component/zone.h
    src/component/zone.c
    src/scenario.c
    src/scenario.h
    src/simprod.c
    src/timeline.h
    src/timeline.c)
target_include_directories(simprod
    PRIVATE src
            ${CMAKE_CURRENT_BINARY_DIR}/external/jansson/include)
target_link_libraries(simprod jansson)

# Check library
# -------------

# Generate "config.h" from "cmake/config.h.cmake"
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/cmake/config.h.in
  ${CMAKE_CURRENT_BINARY_DIR}/config.h)
include_directories(BEFORE ${CMAKE_CURRENT_BINARY_DIR})
add_definitions(-DHAVE_CONFIG_H)
set(CONFIG_HEADER ${CMAKE_CURRENT_BINARY_DIR}/config.h)
# Find library
include(cmake/FindCheck.cmake)
include_directories(${CHECK_INCLUDE_DIRS})
link_directories(${CHECK_LIBRARY_DIRS})

# Libtap
# ------

add_subdirectory(external/libtap)

# Tests
# -----

macro(add_test_executable name path)
    add_executable(test_${name}
        ${path}
        src/component/link.c
        src/component/link.h
        src/component/plant.c
        src/component/plant.h
        src/component/zone.c
        src/component/zone.h
        src/scenario.c
        src/scenario.h
        src/timeline.c
        src/timeline.h)
    target_include_directories(test_${name}
        PRIVATE src
                ${CMAKE_CURRENT_BINARY_DIR}/external/jansson/include
                ${CMAKE_CURRENT_BINARY_DIR}/external/libtap)
    target_link_libraries(test_${name}
        jansson
        ${CHECK_LIBRARY}
        ${CHECK_LIBRARIES}
        m
        subunit
        tap)
    add_test(NAME test_${name} COMMAND test_${name})
endmacro(add_test_executable)

add_test_executable(link src/component/test_link.c)
add_test_executable(plant src/component/test_plant.c)
add_test_executable(scenario src/test_scenario.c)
add_test_executable(timeline src/test_timeline.c)
add_test_executable(zone src/component/test_zone.c)
