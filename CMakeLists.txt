cmake_minimum_required(VERSION 3.20)
project(lab05 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Подключаем Google Test.
find_package(GTest QUIET)

if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.15.2
    )
    FetchContent_MakeAvailable(googletest)
endif()

# Предупреждения и AddressSanitizer для кода лабораторной.
add_compile_options(-Wall -Wextra -Wpedantic -g)
add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
add_link_options(-fsanitize=address)

# Библиотека с дробью и деревом.
add_library(lab05_lib
    src/payload.cpp
    src/tree.cpp
)
target_include_directories(lab05_lib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

# Основная программа.
add_executable(lab05_main src/main.cpp)
target_link_libraries(lab05_main PRIVATE lab05_lib)

# Тесты.
enable_testing()

add_executable(lab05_tests tests/tree_test.cpp)
target_link_libraries(lab05_tests PRIVATE lab05_lib GTest::gtest_main)

add_test(NAME Lab05Tests COMMAND lab05_tests)