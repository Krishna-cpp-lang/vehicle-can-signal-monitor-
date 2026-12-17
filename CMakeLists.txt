
cmake_minimum_required(VERSION 3.20)

project(canmon VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(canmon_core STATIC
    src/core/LogFileSource.cpp
)

target_include_directories(canmon_core PUBLIC include)

target_compile_options(canmon_core PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Werror
)

add_executable(canmon
    src/app/main.cpp
)

target_link_libraries(canmon PRIVATE canmon_core)

target_compile_options(canmon PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Werror
)