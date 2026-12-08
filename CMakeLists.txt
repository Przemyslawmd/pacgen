cmake_minimum_required(VERSION 4.0)
project(PacketGenerator)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(src)

option(PACGEN_TESTS "Build Tests" ON)
if (PACGEN_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
