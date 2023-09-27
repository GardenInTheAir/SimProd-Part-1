# Global parameters
cmake_minimum_required(VERSION 3.22)
project(simprod)

# Main executable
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
