cmake_minimum_required(VERSION 3.16)

project(recipe_book LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Статическая библиотека времени выполнения MSVC
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY
        "MultiThreaded$<$<CONFIG:Debug>:Debug>"
    )
endif()

# Основная программа
add_executable(recipe_book
    src/main.cpp
    src/storage.cpp
    src/recipe_book.cpp
    src/menu.cpp
)

target_include_directories(recipe_book PRIVATE
    include
    src
)

# Модульные тесты
add_executable(recipe_book_tests
    tests/test_main.cpp
    src/storage.cpp
    src/recipe_book.cpp
)

target_include_directories(recipe_book_tests PRIVATE
    include
    src
)

# Настройка кодировки для Windows
if(MSVC)
    target_compile_options(recipe_book PRIVATE /utf-8)
    target_compile_options(recipe_book_tests PRIVATE /utf-8)
endif()

# Регистрация модульных тестов
enable_testing()

add_test(
    NAME RecipeBookTests
    COMMAND recipe_book_tests
)