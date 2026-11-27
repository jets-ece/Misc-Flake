cmake_minimum_required(VERSION 3.10)
project(hello-tui C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra")

find_package(NCurses REQUIRED)

add_executable(hello-tui src/main.c)
target_link_libraries(hello-tui PRIVATE ${NCURSES_LIBRARIES})
target_include_directories(hello-tui PRIVATE ${NCURSES_INCLUDE_DIRS})

install(TARGETS hello-tui DESTINATION bin)

