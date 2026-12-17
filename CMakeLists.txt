
cmake_minimum_required(VERSION 3.20)

project(canmon VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# External dependencies
include(FetchContent)

FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(nlohmann_json)

# Core static library
add_library(canmon_core STATIC
    src/core/LogFileSource.cpp
    src/core/ConfigLoader.cpp
    src/core/Decoder.cpp
    src/core/RuleEngine.cpp
)

target_include_directories(canmon_core PUBLIC include)

target_link_libraries(canmon_core PRIVATE
    nlohmann_json::nlohmann_json
)

target_compile_options(canmon_core PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Werror
)

# Main application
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
