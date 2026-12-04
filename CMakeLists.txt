cmake_minimum_required(VERSION 3.26.0)
project("AoC 2026" C)

list(APPEND CMAKE_MODULE_PATH
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

add_subdirectory(src)

include(Doxygen)
Doxygen(include docs)

include(CTest)
add_subdirectory(tests)

