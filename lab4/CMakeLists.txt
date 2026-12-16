cmake_minimum_required(VERSION 3.20)
project(lab_04 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(component_lib
    src/Component.cpp
    src/Resistor.cpp
    src/Capacitor.cpp
    src/Inductor.cpp
    src/ComponentArray.cpp
)
target_include_directories(component_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(component_lib PUBLIC -Wall -Wextra -Wpedantic)

add_executable(lab_04 src/main.cpp)
target_link_libraries(lab_04 PRIVATE component_lib)

# Google Test
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(lab_04_tests tests/tests.cpp)
target_link_libraries(lab_04_tests PRIVATE component_lib GTest::gtest_main)   # ← было student_lib

include(GoogleTest)
gtest_discover_tests(lab_04_tests)