# Global parameters
# -----------------

cmake_minimum_required(VERSION 3.22)
project(simprod)
enable_testing()
set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

# Main executable
# ---------------

add_executable(simprod
    src/component/link.h
    src/component/link.c
    src/component/zone.h
    src/component/zone.c
    src/scenario.c
    src/scenario.h
    src/simprod.c
    src/timeline.h
    src/timeline.c)
target_include_directories(simprod
    PRIVATE src)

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

# Tests
# -----

macro(add_test_executable name)
    add_executable(test_${name}
        src/component/link.c
        src/component/link.h
        src/component/test_link.c
        src/component/zone.c
        src/component/zone.h
        src/timeline.c
        src/timeline.h)
    target_include_directories(test_${name}
        PRIVATE src)
    target_link_libraries(test_${name}
        ${CHECK_LIBRARY}
        ${CHECK_LIBRARIES}
        m
        subunit)
    add_test(NAME test_${name} COMMAND test_${name})
endmacro(add_test_executable)

add_test_executable(link)
add_test_executable(scenario)
add_test_executable(timeline)
add_test_executable(zone)
