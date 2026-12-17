cmake_minimum_required(VERSION 3.14)
project(sec5)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)
add_executable(sec5 src/main.cpp src/includes.cpp)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/releases/download/v1.18.0/googletest-1.18.0.tar.gz
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(sec5_tests tests/includes_test.cpp src/includes.cpp)
target_link_libraries(sec5_tests GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(sec5_tests)
