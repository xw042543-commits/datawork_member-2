cmake_minimum_required(VERSION 3.20)
project(LedgerKV VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

add_library(ledgerkv src/store.cpp)
target_include_directories(ledgerkv PUBLIC include)
target_link_libraries(ledgerkv PUBLIC Threads::Threads)
target_compile_options(ledgerkv PRIVATE
    $<$<CXX_COMPILER_ID:Clang,GNU>:-Wall -Wextra -Wpedantic -Wconversion>
)

add_executable(ledgerkv_cli src/main.cpp)
target_link_libraries(ledgerkv_cli PRIVATE ledgerkv)

add_executable(ledgerkv_benchmark benchmarks/write_benchmark.cpp)
target_link_libraries(ledgerkv_benchmark PRIVATE ledgerkv)

include(CTest)
if(BUILD_TESTING)
    add_executable(ledgerkv_tests tests/store_tests.cpp)
    target_link_libraries(ledgerkv_tests PRIVATE ledgerkv)
    add_test(NAME ledgerkv_tests COMMAND ledgerkv_tests)
endif()
