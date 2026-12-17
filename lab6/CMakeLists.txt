cmake_minimum_required(VERSION 3.20)

project(lab6 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(project_options INTERFACE)

target_compile_options(project_options INTERFACE
    $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wall -Wextra -Wpedantic -Werror -g -fsanitize=address,undefined -fno-omit-frame-pointer>
    $<$<CXX_COMPILER_ID:MSVC>:/W4 /WX>
)

target_link_options(project_options INTERFACE
    $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-fsanitize=address,undefined>
)

add_library(lab6_core
    src/Attributes.cpp
    src/Author.cpp
    src/AuthorCommandService.cpp
    src/AuthorQueryService.cpp
    src/AuthorRepository.cpp
    src/AuthorCountryCriteria.cpp
    src/AuthorsMenu.cpp
    src/Book.cpp
    src/BookCommandService.cpp
    src/BookInfoEnricher.cpp
    src/BookMetrics.cpp
    src/BookQueryService.cpp
    src/BookRegistry.cpp
    src/BookRepository.cpp
    src/BooksMenu.cpp
    src/CompositeCriteria.cpp
    src/ConsoleBookPrinter.cpp
    src/ConsoleInput.cpp
    src/ConsoleMenu.cpp
    src/CriteriaComposerRegistry.cpp
    src/CriteriaComposers.cpp
    src/CriteriaConfiguration.cpp
    src/CriteriaPrompter.cpp
    src/CriteriaRegistry.cpp
    src/ElectronicBook.cpp
    src/IsbnCriteria.cpp
    src/MenuErrorHandler.cpp
    src/Order.cpp
    src/OrderCommandService.cpp
    src/OrderQueryService.cpp
    src/OrderRepository.cpp
    src/OrdersMenu.cpp
    src/PaperBook.cpp
    src/PriceRangeCriteria.cpp
    src/TitleCriteria.cpp
)

target_include_directories(lab6_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(lab6_core PUBLIC project_options)

add_executable(lab6_main src/main.cpp)
target_link_libraries(lab6_main PRIVATE lab6_core)

file(GLOB TEST_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp)

if(TEST_SOURCES)
    find_package(GTest QUIET)

    if(NOT GTest_FOUND)
        include(FetchContent)
        FetchContent_Declare(
            googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        )
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(googletest)

        foreach(gtest_target gtest gtest_main gmock gmock_main)
            if(TARGET ${gtest_target})
                get_target_property(gtest_includes ${gtest_target} INTERFACE_INCLUDE_DIRECTORIES)
                if(gtest_includes)
                    set_target_properties(${gtest_target} PROPERTIES
                        INTERFACE_SYSTEM_INCLUDE_DIRECTORIES "${gtest_includes}"
                    )
                endif()
                target_compile_options(${gtest_target} PRIVATE
                    $<$<CXX_COMPILER_ID:Clang,AppleClang>:-Wno-character-conversion>
                )
            endif()
        endforeach()
    endif()

    enable_testing()

    add_executable(lab6_tests ${TEST_SOURCES})
    target_link_libraries(lab6_tests PRIVATE lab6_core GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(lab6_tests)
endif()
