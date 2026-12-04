cmake_minimum_required(VERSION 3.16)
project(recipe_book CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(recipe_book
    src/main.cpp
    src/storage.cpp
    src/recipe_book.cpp    # <-- ДОБАВЛЕНА ЭТА СТРОКА
)

target_include_directories(recipe_book PRIVATE
    include
    src
)

if (MSVC)
    target_compile_options(recipe_book PRIVATE /utf-8)
endif()