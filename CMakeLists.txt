cmake_minimum_required(VERSION 3.16)

project(ads_lab3_stack_queue LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(ads_lab3
    src/main.cpp
)

target_include_directories(ads_lab3 PRIVATE include)

if(MSVC)
    target_compile_options(ads_lab3 PRIVATE /W4)
else()
    target_compile_options(ads_lab3 PRIVATE -Wall -Wextra -Wpedantic)
endif()
