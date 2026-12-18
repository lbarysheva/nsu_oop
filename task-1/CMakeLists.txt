cmake_minimum_required(VERSION 3.14)
project(bit_array)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(bit_array
        src/BitArray.cpp
        src/BitArray.h
        src/main.cpp
)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/release-1.12.1.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

add_executable(tests test/tests.cpp src/BitArray.cpp)
target_include_directories(tests PRIVATE src)
target_link_libraries(tests gtest_main)

enable_testing()

include(GoogleTest)