#include <iostream>
#include "models.h"
#include "utils.h"
#include "recipe_book.h"

#ifdef _WIN32
#define _HAS_STD_BYTE 0
#include <windows.h>
#endif

using namespace std; 

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    cout << "--- Testing RecipeBook ---\n";

    // Инициализируем книгу
    RecipeBook book("data/recipes.json");
    book.load();

    cout << "Loaded " << book.all().size() << " recipes.\n\n";

    // 1. Создаем рецепт
    Recipe r1;
    r1.name = "Сырники";
    r1.category = "Завтрак";
    r1.timeMinutes = 20;
    r1.servings = 3;
    r1.ingredients = {{"Творог", 500, "г"}, {"Мука", 100, "г"}};
    
    int newId = book.add(r1);
    cout << "Added 'Сырники' with ID " << newId << "\n";

    // 2. Ищем по названию
    cout << "\nSearch 'сыр' by name:\n";
    auto found = book.searchByName("сыр");
    for (const auto& item : found) {
        cout << " - [" << item.id << "] " << item.name << "\n";
    }

    // 3. Ищем по ингредиенту
    cout << "\nSearch 'творог' by ingredient:\n";
    auto found2 = book.searchByIngredient("творог");
    for (const auto& item : found2) {
        cout << " - [" << item.id << "] " << item.name << "\n";
    }

    // 4. Фильтр по времени
    cout << "\nFilter by time <= 15 mins:\n";
    auto quick = book.filterByMaxTime(15);
    if (quick.empty()) cout << " - None (Сырники готовятся 20 мин)\n";

    // 5. Удаляем рецепт
    cout << "\nRemoving ID " << newId << "...\n";
    if (book.remove(newId)) {
        cout << "Successfully removed.\n";
    }

    // Сохраняем изменения
    book.save();
    cout << "Saved to file.\n";

    return 0;
}