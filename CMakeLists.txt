cmake_minimum_required(VERSION 3.16)

project(ads_forward_list LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

if(MSVC)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
endif()

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(ads_tests
    tests/forward_list_tests.cpp
)

target_include_directories(ads_tests PRIVATE include)

target_link_libraries(ads_tests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(ads_tests)

if(MSVC)
    target_compile_options(ads_tests PRIVATE /W4)
else()
    target_compile_options(ads_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()
