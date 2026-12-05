#include "menu.h"
#include <iostream>
#include <limits>
#include <iomanip>
#include <sstream> 
#include <string> 

using namespace std;

Menu::Menu(RecipeBook& book) : book_(book) {}

void Menu::run() {
    int choice = -1;
    while (choice != 0) {
        printMainMenu();
        choice = inputInt("Выберите действие: ", 0, 6);

        switch (choice) {
            case 1: handleListAll(); break;
            case 2: handleViewById(); break;
            case 3: handleAdd(); break;
            case 4: handleEdit(); break;
            case 5: handleDelete(); break;
            case 6: handleSearch(); break;
            case 0: cout << "Сохранение данных и выход...\n"; break;
            default: cout << "Неверный пункт меню.\n";
        }
        
        if (choice != 0) {
            cout << "\nНажмите Enter, чтобы продолжить...";
            cin.get(); // Ждем нажатия Enter
        }
    }
}

void Menu::printMainMenu() const {
    cout << "\n==================================\n";
    cout << "          КНИГА РЕЦЕПТОВ\n";
    cout << "==================================\n";
    cout << "1. Показать все рецепты\n";
    cout << "2. Показать рецепт по ID\n";
    cout << "3. Добавить новый рецепт\n";
    cout << "4. Редактировать рецепт\n";
    cout << "5. Удалить рецепт\n";
    cout << "6. Поиск рецептов\n";
    cout << "0. Выход\n";
    cout << "==================================\n";
}

void Menu::printRecipe(const Recipe& r) const {
    cout << "----------------------------------\n";
    cout << "ID: " << r.id << " | " << r.name << "\n";
    cout << "Категория: " << r.category << " | Время: " << r.timeMinutes << " мин | Порции: " << r.servings << "\n";
    
    if (!r.tags.empty()) {
        cout << "Теги: ";
        for (const auto& t : r.tags) cout << t << " ";
        cout << "\n";
    }
    
    cout << "\nИнгредиенты:\n";
    for (const auto& ing : r.ingredients) {
        cout << " - " << ing.name << ": " << ing.quantity << " " << ing.unit << "\n";
    }
    
    cout << "\nШаги приготовления:\n";
    for (size_t i = 0; i < r.steps.size(); ++i) {
        cout << " " << i + 1 << ". " << r.steps[i] << "\n";
    }
    cout << "----------------------------------\n";
}

void Menu::printRecipeList(const vector<Recipe>& list) const {
    if (list.empty()) {
        cout << "Ничего не найдено.\n";
        return;
    }
    cout << "\nНайдено рецептов: " << list.size() << "\n";
    for (const auto& r : list) {
        cout << " [" << r.id << "] " << left << setw(25) << r.name 
             << " (" << r.category << ", " << r.timeMinutes << " мин)\n";
    }
}

void Menu::handleListAll() {
    printRecipeList(book_.all());
}

void Menu::handleViewById() {
    int id = inputInt("Введите ID рецепта: ");
    const Recipe* r = book_.findById(id);
    if (r) {
        printRecipe(*r);
    } else {
        cout << "Рецепт с ID " << id << " не найден.\n";
    }
}

void Menu::handleAdd() {
    cout << "\n--- Добавление рецепта ---\n";
    Recipe r = inputRecipeData();
    int newId = book_.add(r);
    cout << "Рецепт успешно добавлен! Ему присвоен ID: " << newId << "\n";
}

void Menu::handleEdit() {
    int id = inputInt("Введите ID рецепта для редактирования: ");
    const Recipe* existing = book_.findById(id);
    if (!existing) {
        cout << "Рецепт с таким ID не найден.\n";
        return;
    }
    
    cout << "Текущее название: " << existing->name << "\n";
    cout << "Введите новые данные (оставьте пустым, чтобы не менять, кроме ингредиентов и шагов):\n";
    
    // Для простоты мы будем перезаписывать поля целиком.
    Recipe updated = inputRecipeData();
    if (book_.update(id, updated)) {
        cout << "Рецепт успешно обновлен.\n";
    }
}

void Menu::handleDelete() {
    int id = inputInt("Введите ID рецепта для удаления: ");
    if (book_.remove(id)) {
        cout << "Рецепт удален.\n";
    } else {
        cout << "Рецепт с таким ID не найден.\n";
    }
}

void Menu::handleSearch() {
    cout << "\n--- Поиск ---\n";
    cout << "1. По названию\n";
    cout << "2. По ингредиенту\n";
    cout << "3. По категории\n";
    cout << "4. По времени (до N минут)\n";
    int choice = inputInt("Выберите тип поиска: ", 1, 4);
    
    if (choice == 1) {
        string q = inputString("Введите название (или часть): ");
        printRecipeList(book_.searchByName(q));
    } else if (choice == 2) {
        string q = inputString("Введите ингредиент: ");
        printRecipeList(book_.searchByIngredient(q));
    } else if (choice == 3) {
        string q = inputString("Введите категорию: ");
        printRecipeList(book_.filterByCategory(q));
    } else if (choice == 4) {
        int time = inputInt("Введите максимальное время (мин): ");
        printRecipeList(book_.filterByMaxTime(time));
    }
}

// --- Вспомогательные методы ввода ---

int Menu::inputInt(const string& prompt, int minVal, int maxVal) const {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Очищаем буфер
            return value;
        }
        cout << "Ошибка ввода. Введите число от " << minVal << " до " << maxVal << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string Menu::inputString(const string& prompt) const {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

Recipe Menu::inputRecipeData() const {
    Recipe r;
    r.name = inputString("Название: ");
    r.category = inputString("Категория (например, Завтрак): ");
    r.timeMinutes = inputInt("Время готовки (мин): ", 1);
    r.servings = inputInt("Количество порций: ", 1);
    
    string tagsInput = inputString("Теги (через запятую, можно пропустить): ");
    if (!tagsInput.empty()) {
        // Просто разбиваем по запятой
        stringstream ss(tagsInput);
        string tag;
        while (getline(ss, tag, ',')) {
            r.tags.push_back(tag);
        }
    }

    cout << "Ввод ингредиентов (введите пустую строку для завершения):\n";
    while (true) {
        string name = inputString("  Название ингредиента: ");
        if (name.empty()) break;
        double qty;
        cout << "  Количество: ";
        cin >> qty;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string unit = inputString("  Единица измерения (г, шт, мл): ");
        r.ingredients.push_back({name, qty, unit});
    }

    cout << "Ввод шагов приготовления (введите пустую строку для завершения):\n";
    int stepNum = 1;
    while (true) {
        cout << "  Шаг " << stepNum << ": ";
        string step = inputString("");
        if (step.empty()) break;
        r.steps.push_back(step);
        stepNum++;
    }

    return r;
}