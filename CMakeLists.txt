# БЛОК 1 НАЗВАНИЕ ПРОЕКТА И СТАНДАРТЫ ЯЗЫКА
cmake_minimum_required(VERSION 3.20) # Требует версию CMake не ниже 3.20
project(lab04 LANGUAGES CXX)         # Называет проект lab04 и указывает язык C++
set(CMAKE_CXX_STANDARD 20)          # Включает стандарт C++20
set(CMAKE_CXX_STANDARD_REQUIRED ON) # Требует поддержку C++20
set(CMAKE_CXX_EXTENSIONS OFF)       # Запрещает нестандартные расширения

# БЛОК 2 ПРЕДУПРЕЖДЕНИЯ И ПРОВЕРКА ПАМЯТИ
add_compile_options(-Wall -Wextra -Wpedantic -g)

add_compile_options(-fsanitize=address,leak -fno-omit-frame-pointer)
add_link_options(-fsanitize=address,leak)

# БЛОК 3 УСТАНОВКА ЕСЛИ НЕТ GTEST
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

# БЛОК 4 БИБЛИОТЕКА С ЛОГИКОЙ
add_library(lab04_lib
    src/figures.cpp
    src/collection.cpp
)

target_include_directories(lab04_lib PUBLIC include)

# БЛОК 5 СБОРКА ОСНОВНОЙ ПРОГРАММЫ
add_executable(lab04_main src/main.cpp)
target_link_libraries(lab04_main PRIVATE lab04_lib)

# БЛОК 6 СБОРКА ТЕСТОВ
enable_testing()

add_executable(lab04_tests
    tests/figures_test.cpp
)

target_link_libraries(lab04_tests PRIVATE lab04_lib GTest::gtest_main)

add_test(NAME Lab04Tests COMMAND lab04_tests)