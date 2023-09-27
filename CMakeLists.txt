# Global parameters
cmake_minimum_required(VERSION 3.22)
project(simprod)

# Main executable
add_executable(simprod
    src/simprod.c
    src/network.h
    src/network.c
    src/timeline.h
    src/timeline.c)
