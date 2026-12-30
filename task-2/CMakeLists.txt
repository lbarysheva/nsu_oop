cmake_minimum_required(VERSION 3.14)
project(life LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(life_core
        src/rule.cpp
        src/field.cpp
        src/universe.cpp
        src/life_file.cpp
        src/game.cpp
        src/options.cpp
        src/parse_number.cpp
        src/view.cpp
        src/commands.cpp
        src/controller.cpp)

target_compile_options(life_core PRIVATE -Wall -Wextra)

add_executable(life src/main.cpp)

target_link_libraries(life PRIVATE life_core)


