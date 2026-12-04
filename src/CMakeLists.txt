add_executable(day01_part1 day01_part1.c)
add_executable(day01_part2 day01_part2.c)

add_library(farm OBJECT farm.c)
target_include_directories(farm PUBLIC ../include)

add_executable(day02_part1 day02_part1.c)
target_link_libraries(day02_part1 PRIVATE farm)
target_include_directories(day02_part1 PUBLIC ../include)

add_executable(day02_part2 day02_part2.c)
target_link_libraries(day02_part2 PRIVATE farm)
target_include_directories(day02_part2 PUBLIC ../include)

add_library(foggy OBJECT foggy.c)
target_include_directories(foggy PUBLIC ../include)

add_executable(day03_part1 day03_part1.c)
target_link_libraries(day03_part1 PRIVATE foggy)
target_include_directories(day03_part1 PUBLIC ../include)

add_executable(day03_part2 day03_part2.c)
target_link_libraries(day03_part2 PRIVATE foggy)
target_include_directories(day03_part2 PUBLIC ../include)
