# БЛОК 1 НАЗВАНИЕ ПРОЕКТА И СТАНДАРТЫ ЯЗЫКА
cmake_minimum_required(VERSION 3.20) # Требует версию CMake не ниже 3.20
project(lab03 LANGUAGES CXX)         # Называет проект lab01 и указывает язык C++ (CXX)
set(CMAKE_CXX_STANDARD 20)           # Строго включает стандарт C++20 (как просили в методичке)
set(CMAKE_CXX_STANDARD_REQUIRED ON)  # Если компилятор не поддерживает C++20, сборка упадет
set(CMAKE_CXX_EXTENSIONS OFF)        # Запрещает нестандартные расширения компилятора (чистый C++)


if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    message(FATAL_ERROR "Use GNU GCC: configure with -DCMAKE_CXX_COMPILER=g++")
endif()

add_compile_options(-Wall -Wextra -Wpedantic -g)

include(CheckCXXSourceCompiles)
set(CMAKE_REQUIRED_FLAGS "-fsanitize=address")
set(CMAKE_REQUIRED_LINK_OPTIONS "-fsanitize=address")
check_cxx_source_compiles("int main() { return 0; }" ASAN_SUPPORTED)
unset(CMAKE_REQUIRED_FLAGS)
unset(CMAKE_REQUIRED_LINK_OPTIONS)

if(ASAN_SUPPORTED)
    message(STATUS "AddressSanitizer поддерживается, включаю")
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
else()
    message(WARNING "AddressSanitizer недоступен в этом тулчейне (MinGW-сборки GCC часто не включают libasan). Продолжаю сборку без него — проверяй утечки вручную (каждый new[] должен иметь парный delete[]).")
endif()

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
add_library(lab03_lib
    src/fraction.cpp
    src/fraction_set.cpp
)
target_include_directories(lab03_lib PUBLIC include)

# БЛОК 5 СБОРКА ОСНОВНОЙ ПРОГРАММЫ
add_executable(lab03_main src/main.cpp)
target_link_libraries(lab03_main PRIVATE lab03_lib)

# БЛОК 6 СБОРКА ТЕСТОВ
enable_testing()
add_executable(lab_03_tests
    tests/fraction_test.cpp
    tests/fractionset_test.cpp
)
target_link_libraries(lab_03_tests PRIVATE lab03_lib GTest::gtest_main)
add_test(NAME Lab03Tests COMMAND lab_03_tests)