cmake_minimum_required(VERSION 3.20)

project(rwfuzz LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

FetchContent_Declare(
    CLI11
    GIT_REPOSITORY https://github.com/CLIUtils/CLI11.git
    GIT_TAG v2.6.2
)

FetchContent_MakeAvailable(CLI11)

add_executable(rwfuzz
    src/rwfuzz.cpp
    src/options.cpp
    src/rwfuzz-coveragemap.cpp
    src/rwfuzz-config.cpp
    src/rwfuzz-corpus.cpp
    src/rwfuzz-scheduler.cpp
    src/rwfuzz-mutator.cpp
)

target_include_directories(rwfuzz
    PRIVATE
        src
)

target_link_libraries(rwfuzz
    PRIVATE
        CLI11::CLI11
)
