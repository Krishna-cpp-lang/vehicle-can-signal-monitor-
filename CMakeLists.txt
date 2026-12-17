
cmake_minimum_required(VERSION 3.20)

project(canmon VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(canmon
    src/app/main.cpp
)

target_include_directories(canmon PRIVATE include)

target_compile_options(canmon PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Werror
)

