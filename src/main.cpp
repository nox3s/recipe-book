#include <iostream>
#include "models.h"
#include "utils.h"
#include "storage.h"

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

    cout << "--- Testing Storage ---\n";

    // Создаем хранилище (файл появится в папке data/)
    Storage storage("data/recipes.json");

    try {
        // 1. Пробуем загрузить существующие данные
        Storage::Data data = storage.load();
        cout << "Loaded " << data.recipes.size() << " recipes.\n";

        // 2. Если данных нет, создадим тестовый рецепт
        if (data.recipes.empty()) {
            cout << "File empty. Creating a test recipe...\n";
            Recipe r;
            r.id = data.nextId++;
            r.name = "Тестовый суп";
            r.category = "Обед";
            r.timeMinutes = 30;
            r.servings = 2;
            r.ingredients.push_back({"Вода", 1.0, "л"});
            r.ingredients.push_back({"Картошка", 3.0, "шт"});
            r.steps.push_back("Вскипятить воду.");
            r.steps.push_back("Добавить картошку.");
            
            data.recipes.push_back(r);
        }

        // 3. Сохраняем данные обратно в файл
        storage.save(data);
        cout << "Data saved successfully!\n";

    } catch (const exception& e) {
        cerr << "Error: " << e.what() << "\n";
    }

    return 0;
}