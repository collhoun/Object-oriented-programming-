cmake_minimum_required(VERSION 3.20)
project(lab06 LANGUAGES CXX)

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

# Библиотека с реализацией университета.
add_library(lab06_lib
    src/entities/student.cpp
    src/entities/contract_student.cpp
    src/entities/course.cpp
    src/entities/enrollment.cpp
    src/repositories/university_repository.cpp
    src/services/university_command_service.cpp
    src/services/university_query_service.cpp
    src/factories/registry.cpp
    src/ui/console_menu.cpp
)

target_include_directories(lab06_lib PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/lab06"
)

# Основная программа.
add_executable(lab06_main src/main.cpp)
target_link_libraries(lab06_main PRIVATE lab06_lib)

# Тесты.
enable_testing()

add_executable(lab06_tests tests/university_test.cpp)
target_link_libraries(lab06_tests PRIVATE lab06_lib GTest::gtest_main)

add_test(NAME Lab06Tests COMMAND lab06_tests)