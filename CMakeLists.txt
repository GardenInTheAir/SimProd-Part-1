# Global parameters
cmake_minimum_required(VERSION 3.22)
project(simprod)

# Main executable
add_executable(simprod
    src/link.h
    src/link.c
    src/simprod.c
    src/timeline.h
    src/timeline.c
    src/zone.h
    src/zone.c)
