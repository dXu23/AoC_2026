find_package(Check REQUIRED)

include(CheckCSourceCompiles)
include(CheckCSourceRuns)
include(CheckFunctionExists)
include(CheckIncludeFile)
include(CheckIncludeFiles)
include(CheckLibraryExists)
include(CheckSymbolExists)
include(CheckTypeSize)

include_directories(${CHECK_INCLUDE_DIRS})
link_directories(${CHECK_LIBRARY_DIRS})

include(CheckSymbolExists)
include(CheckTypeSize)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../include)

add_executable(check_foggy check_foggy.c)
target_include_directories(check_foggy PUBLIC ../include)
target_link_libraries(check_foggy foggy ${CHECK_LIBRARIES})

add_test(NAME check_foggy COMMAND check_foggy WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/Testing)
set_tests_properties(check_foggy PROPERTIES TIMEOUT 30)
