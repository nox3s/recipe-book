#pragma once

#include <string>
#include <vector>

namespace recipe_limits {
    constexpr int MAX_TIME = 10080;
    constexpr int MAX_SERVINGS = 100;
    constexpr int MAX_ID = 999999;
}

/**
 * Один ингредиент в рецепте: название, количество, единица измерения.
 * Пример: {"Мука", 200.0, "г"}.
 */
struct Ingredient {
    std::string name;
    double quantity = 0.0;
    std::string unit;
};

/**
 * Полный рецепт.
 * id присваивается автоматически при добавлении в книгу.
 */
struct Recipe {
    int id = 0;
    std::string name;
    std::string category;
    int timeMinutes = 0;
    int servings = 0;
    std::vector<std::string> tags;
    std::vector<Ingredient> ingredients;
    std::vector<std::string> steps;
};