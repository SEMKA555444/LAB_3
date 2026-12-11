cmake_minimum_required(VERSION 3.16)
project(Lab3Variant15 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(GTest REQUIRED)
include(GoogleTest)

set(COMMON_SOURCES
    array.cpp
    linkedList.cpp
    doublyList.cpp
    stack.cpp
    Queue.cpp
    CompleteBinaryTree.cpp
    LinearTable.cpp
    DoubleHashTable.cpp
)

add_executable(lab3 main.cpp ${COMMON_SOURCES})
add_executable(tests_main tests/tests_main.cpp ${COMMON_SOURCES})
add_executable(benchmark_app benchmark.cpp ${COMMON_SOURCES})

target_link_libraries(tests_main PRIVATE GTest::gtest_main)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    set(STRICT_FLAGS -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion)
    target_compile_options(lab3 PRIVATE ${STRICT_FLAGS})
    target_compile_options(tests_main PRIVATE ${STRICT_FLAGS})
    target_compile_options(benchmark_app PRIVATE ${STRICT_FLAGS})
endif()

enable_testing()
gtest_discover_tests(tests_main)