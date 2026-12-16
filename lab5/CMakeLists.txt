
cmake_minimum_required(VERSION 3.20)

project(LabWork5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" ON)

add_library(project_options INTERFACE)

target_compile_options(project_options INTERFACE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
)

if(ENABLE_SANITIZERS AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(project_options INTERFACE
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
    )
    target_link_options(project_options INTERFACE
        -fsanitize=address,undefined
    )
endif()

# Общие исходники библиотеки
add_library(lab5_core
    src/BinarySearchTree.cpp
    src/Selection.cpp
)

target_include_directories(lab5_core PUBLIC include)
target_link_libraries(lab5_core PUBLIC project_options)

# Основная программа
add_executable(labwork
    src/main.cpp
)

target_link_libraries(labwork PRIVATE lab5_core)

# Google Test
include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

# Тесты
enable_testing()

add_executable(labwork_tests
    tests/tests.cpp
)

target_link_libraries(labwork_tests PRIVATE
    lab5_core
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(labwork_tests)
