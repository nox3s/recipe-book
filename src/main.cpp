#include <iostream>
#include "models.h"

// Подключаем Windows API только если собираем под Windows
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
    // Включаем UTF-8 в консоли Windows
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::cout << "Recipe Book v0.1 — build OK\n";

    Recipe sample;
    sample.id = 1;
    sample.name = "Тестовый рецепт";
    sample.category = "Тест";
    sample.timeMinutes = 5;
    sample.servings = 1;
    sample.ingredients.push_back({"Соль", 1.0, "г"});
    sample.steps.push_back("Шаг 1");

    std::cout << "Sample: " << sample.name
              << " (" << sample.category << ", "
              << sample.timeMinutes << " мин)\n";

    return 0;
}