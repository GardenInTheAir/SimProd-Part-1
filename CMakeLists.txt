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

# Add test executables
add_executable(test_timeline
    src/timeline.c
    src/timeline.h
    src/test_timeline.c)
target_link_libraries(test_timeline
    ${CHECK_LIBRARY}
    ${CHECK_LIBRARIES}
    m
    subunit)
add_executable(test_link
    src/component/link.c
    src/component/link.h
    src/component/test_link.c
    src/component/zone.c
    src/component/zone.h
    src/timeline.c
    src/timeline.h)
target_include_directories(test_link
    PRIVATE src)
target_link_libraries(test_link
    ${CHECK_LIBRARY}
    ${CHECK_LIBRARIES}
    m
    subunit)
add_executable(test_zone
    src/component/test_zone.c
    src/component/zone.c
    src/component/zone.h
    src/timeline.c
    src/timeline.h)
target_include_directories(test_zone
    PRIVATE src)
target_link_libraries(test_zone
    ${CHECK_LIBRARY}
    ${CHECK_LIBRARIES}
    m
    subunit)

add_test(NAME test_link COMMAND test_link)
add_test(NAME test_timeline COMMAND test_timeline)
add_test(NAME test_zone COMMAND test_zone)
