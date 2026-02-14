cmake_minimum_required(VERSION 3.14)

project(Lab3 LANGUAGES CXX)

# -------------------------
# Стандарт C++
# -------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# -------------------------
# GoogleTest (через FetchContent)
# -------------------------
include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

# ВАЖНО для Windows + Visual Studio
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

# -------------------------
# Включаем тестирование
# -------------------------
enable_testing()

# -------------------------
# Тестовый исполняемый файл
# -------------------------
add_executable(Lab3_tests
    tests.cpp
    QuickSort.h
)

target_link_libraries(Lab3_tests
    PRIVATE GTest::gtest_main
)

# -------------------------
# Регистрация тестов
# -------------------------
include(GoogleTest)
gtest_discover_tests(Lab3_tests)
