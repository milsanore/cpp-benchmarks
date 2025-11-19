cmake_minimum_required(VERSION 4.0)
project(cpp-benchmarks)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED YES)


# === App Source Files ==========================

# Collect source files
file(GLOB_RECURSE ALL_SOURCES "benchmarks/*.cpp")
# Create a single executable
add_executable(benchmarks ${ALL_SOURCES})


# === Conan Setup ===============================

find_package(absl REQUIRED)
find_package(benchmark REQUIRED)
find_package(concurrentqueue REQUIRED)
find_package(gperftools REQUIRED)
find_package(Microsoft.GSL REQUIRED)
find_package(GTest REQUIRED)
find_package(spdlog REQUIRED)

target_link_libraries(benchmarks PUBLIC
    abseil::abseil
    benchmark::benchmark_main
    concurrentqueue::concurrentqueue
    gperftools::gperftools
    Microsoft.GSL::GSL
    spdlog::spdlog
)
