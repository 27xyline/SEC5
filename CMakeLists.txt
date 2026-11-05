cmake_minimum_required(VERSION 3.24)
project(sec5)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)
add_executable(sec5 src/main.cpp src/includes.cpp)

include(CTest)
if(BUILD_TESTING)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://codeload.github.com/google/googletest/tar.gz/refs/tags/v1.15.2
        URL_HASH SHA256=7b42b4d6ed48810c5362c265a17faebe90dc2373c885e5216439d37927f02926
    )
    FetchContent_MakeAvailable(googletest)

    add_executable(sec5_tests tests/includes_test.cpp src/includes.cpp)
    target_link_libraries(sec5_tests PRIVATE GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(sec5_tests)
endif()
