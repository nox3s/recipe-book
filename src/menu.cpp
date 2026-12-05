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
            default: 
                cout << "Неверный пункт меню.\n";
                cout << "\nНажмите Enter, чтобы продолжить...";
                cin.get();
                break;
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
    const vector<Recipe>& allRecipes = book_.all();
    
    if (allRecipes.empty()) {
        cout << "В книге пока нет рецептов.\n";
        return;
    }

    printRecipeList(allRecipes);

    //Цикл просмотра
    while (true) {
        int id = inputInt("\nВведите ID рецепта для просмотра (или 0 для возврата в меню): ", 0);
        
        if (id == 0) {
            break; // Возврат в главное меню
        }

        const Recipe* r = book_.findById(id);
        if (r) {
            printRecipe(*r);
            
            cout << "\nНажмите Enter, чтобы вернуться к списку...";
            cin.get(); 
            
            // Еще раз показывает весь список
            cout << "\n--- Все рецепты ---\n";
            printRecipeList(allRecipes);
        } else {
            cout << "Рецепт с ID " << id << " не найден.\n";
        }
    }
}

void Menu::handleViewById() {
    int id = inputInt("Введите ID рецепта: ");
    const Recipe* r = book_.findById(id);
    if (r) {
        printRecipe(*r);
    } else {
        cout << "Рецепт с ID " << id << " не найден.\n";
    }
    cout << "\nНажмите Enter, чтобы продолжить...";
    cin.get();
}

void Menu::handleAdd() {
    cout << "\n--- Добавление рецепта ---\n";
    Recipe r = inputRecipeData();
    int newId = book_.add(r);
    cout << "Рецепт успешно добавлен! Ему присвоен ID: " << newId << "\n";
    cout << "\nНажмите Enter, чтобы продолжить...";
    cin.get();
}

void Menu::handleEdit() {
    int id = inputInt("Введите ID рецепта для редактирования: ");
    const Recipe* existing = book_.findById(id);
    if (!existing) {
        cout << "Рецепт с таким ID не найден.\n";
        cout << "\nНажмите Enter, чтобы продолжить...";
        cin.get();
        return;
    }
    
    cout << "Текущее название: " << existing->name << "\n";
    cout << "Введите новые данные:\n";
    
    Recipe updated = inputRecipeData();
    if (book_.update(id, updated)) {
        cout << "Рецепт успешно обновлен.\n";
    }
    cout << "\nНажмите Enter, чтобы продолжить...";
    cin.get();
}

void Menu::handleDelete() {
    int id = inputInt("Введите ID рецепта для удаления: ");
    if (book_.remove(id)) {
        cout << "Рецепт удален.\n";
    } else {
        cout << "Рецепт с таким ID не найден.\n";
    }
    cout << "\nНажмите Enter, чтобы продолжить...";
    cin.get();
}

void Menu::handleSearch() {
    while (true) {
        cout << "\n--- Поиск ---\n";
        cout << "1. По названию\n";
        cout << "2. По ингредиенту\n";
        cout << "3. По категории\n";
        cout << "4. По тэгу (например, 'быстро')\n";
        cout << "5. По времени (до N минут)\n";
        cout << "0. Назад в главное меню\n";
        
        int choice = inputInt("Выберите тип поиска: ", 0, 5);

        if (choice == 0) {
            return; // Выходим в главное меню
        }

        string promptText = "";
        if (choice == 1) promptText = "Введите название (или часть)";
        else if (choice == 2) promptText = "Введите ингредиент";
        else if (choice == 3) promptText = "Введите категорию";
        else if (choice == 4) promptText = "Введите тэг";

        // Внутренний цикл: позволяет искать много раз подряд, не выходя из выбранного типа
        while (true) {
            vector<Recipe> results;

            if (choice == 5) {
                // Если выбрано время
                int time = inputInt("Введите максимальное время (мин, или 0 для возврата): ", 0);
                if (time == 0) break; // Возврат к выбору типа поиска
                results = book_.filterByMaxTime(time);
            } else {
                // Для всех остальных типов (название, ингредиент, категория, тэг)
                string q = inputString(promptText + " (или 0 для возврата): ");
                if (q == "0") break; // Возврат к выбору типа поиска

                if (choice == 1) results = book_.searchByName(q);
                else if (choice == 2) results = book_.searchByIngredient(q);
                else if (choice == 3) results = book_.filterByCategory(q);
                else if (choice == 4) results = book_.searchByTag(q);
            }

            if (results.empty()) {
                cout << "Ничего не найдено. Попробуйте изменить запрос.\n";
                continue; // Сразу просим ввести новый запрос (не выходя в меню типов)
            }

            printRecipeList(results);

            // --- Просмотр результатов ---
            while (true) {
                int id = inputInt("\nВведите ID рецепта для просмотра (или 0 для нового запроса): ", 0);
                
                if (id == 0) {
                    break; // Выходим из просмотра, возвращаемся к вводу нового запроса
                }

                const Recipe* r = book_.findById(id);
                if (r) {
                    bool foundInResults = false;
                    for (const auto& res : results) {
                        if (res.id == id) {
                            foundInResults = true;
                            break;
                        }
                    }

                    if (foundInResults) {
                        printRecipe(*r);
                        cout << "\nНажмите Enter, чтобы вернуться к списку результатов...";
                        cin.get(); 
                        cout << "\n--- Результаты поиска ---\n";
                        printRecipeList(results); // Снова показываем список
                    } else {
                        cout << "Рецепт с ID " << id << " не входит в результаты текущего поиска.\n";
                    }
                } else {
                    cout << "Рецепт с ID " << id << " не найден.\n";
                }
            }
        }
    }
}

// Вспомогательные методы ввода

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