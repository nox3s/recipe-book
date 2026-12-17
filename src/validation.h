#pragma once

#include "models.h"
#include "utils.h"
#include <stdexcept>
#include <cmath>

inline void validateRecipe(const Recipe& r) {
    if (utils::trim(r.name).empty()) {
        throw std::runtime_error("Название рецепта не может быть пустым.");
    }
    if (utils::trim(r.category).empty()) {
        throw std::runtime_error("Категория не может быть пустой.");
    }
    if (r.timeMinutes < 1 ||
        r.timeMinutes > recipe_limits::MAX_TIME) {
        throw std::runtime_error("Некорректное время приготовления.");
    }
    if (r.servings < 1 ||
        r.servings > recipe_limits::MAX_SERVINGS) {
        throw std::runtime_error("Некорректное количество порций.");
    }
    if (r.ingredients.empty()) {
        throw std::runtime_error("Рецепт должен содержать ингредиенты.");
    }
    for (const auto& ing : r.ingredients) {
        if (utils::trim(ing.name).empty()) {
            throw std::runtime_error("Название ингредиента не может быть пустым.");
        }
        if (!std::isfinite(ing.quantity) || ing.quantity <= 0) {
            throw std::runtime_error("Некорректное количество ингредиента.");
        }
        if (utils::trim(ing.unit).empty()) {
            throw std::runtime_error("Единица измерения не может быть пустой.");
        }
    }
    if (r.steps.empty()) {
        throw std::runtime_error("Рецепт должен содержать шаги приготовления.");
    }
    for (const auto& step : r.steps) {
        if (utils::trim(step).empty()) {
            throw std::runtime_error("Шаг приготовления не может быть пустым.");
        }
    }
}