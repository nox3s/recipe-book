#include "menu.h"
#include "models.h"
#include <iostream>
#include <limits>
#include <iomanip>
#include <sstream> 
#include <string> 
#include <stdexcept>
#include <cmath>
#include <algorithm>
#include <locale>
#include "utils.h"

using namespace std;

Menu::Menu(CookBook& book) : book_(book) {}

void Menu::run() {
    int choice = -1;
    while (choice != 0) {
        utils::clearScreen(); // <-- ОЧИЩАЕМ ЭКРАН ПЕРЕД ВЫВОДОМ МЕНЮ
        printMainMenu();
        choice = inputInt("Выберите действие: ", 0, 6);

        switch (choice) {
            case 1: handleListAll(); break;
            case 2: handleViewById(); break;
            case 3: handleAdd(); break;
            case 4: handleEdit(); break;
            case 5: handleDelete(); break;
            case 6: handleSearch(); break;
            case 0: 
                utils::clearScreen();
                cout << "Выход из программы...\n"; 
                break;
            default: 
                cout << "Неверный пункт меню.\n";
                cout << "\nНажмите Enter, чтобы продолжить...";
                inputString("");
                break;
        }
    }
}

void Menu::printMainMenu() const {
    cout << "\n==================================\n";
    cout << "          КНИГА РЕЦЕПТОВ\n";
    cout << "==================================\n";
    cout << "1. Показать все рецепты\n";
    cout << "2. Показать рецепт по номеру\n";
    cout << "3. Добавить новый рецепт\n";
    cout << "4. Редактировать рецепт\n";
    cout << "5. Удалить рецепт\n";
    cout << "6. Поиск рецептов\n";
    cout << "0. Выход\n";
    cout << "==================================\n";
}

void Menu::printRecipe(const Recipe& r) const {
    cout << "----------------------------------\n";
    cout << "№ " << r.id << " | " << r.name << "\n";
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
        string idStr = (r.id < 10) ? " " + to_string(r.id) : to_string(r.id);
        cout << " № " << idStr << ".  " 
             << utils::padRight(r.name, 24) 
             << " (" << r.category << ", " << r.timeMinutes << " мин)\n";
    }
}

int Menu::selectRecipeFromList(const vector<Recipe>& list, const string& actionName) const {
    if (list.empty()) {
        cout << "В книге пока нет рецептов.\n";
        inputString("\nНажмите Enter, чтобы вернуться в меню...");
        return 0;
    }

    int page = 0;
    int pageSize = 10;
    int totalPages = (list.size() + pageSize - 1) / pageSize;

    while (true) {
        utils::clearScreen(); // Очищаем экран перед каждым выводом
        cout << "--- Выбор рецепта для " << actionName << " ---\n";
        cout << "Страница " << (page + 1) << " из " << totalPages << "\n\n";
        // Выводим только рецепты для текущей страницы
        int startIdx = page * pageSize;
        int endIdx = min(startIdx + pageSize, (int)list.size());
        for (int i = startIdx; i < endIdx; ++i) {
            string idStr = (list[i].id < 10) ? " " + to_string(list[i].id) : to_string(list[i].id);
            cout << " № " << idStr << ".  " 
                 << utils::padRight(list[i].name, 24) 
                 << " (" << list[i].category << ", " << list[i].timeMinutes << " мин)\n";
        }

        cout << "\n==================================\n";
        cout << "Команды навигации:\n";
        if (page > 0) cout << "  'p' (prev) - Предыдущая страница\n";
        if (page < totalPages - 1) cout << "  'n' (next) - Следующая страница\n";
        cout << "  [Номер]    - Выбрать рецепт\n";
        cout << "  '0'        - Отмена и выход в меню\n";
        cout << "==================================\n";

        string input = inputString("Ваш выбор: ");

        if (input == "0") {
            return 0; // Отмена
        }
        if ((input == "n" || input == "N") && page < totalPages - 1) {
            page++;
            continue;
        }
        if ((input == "p" || input == "P") && page > 0) {
            page--;
            continue;
        }

        // Проверяем корректность введенного ID
        istringstream stream(input);
        int id;
        if (stream >> id) {
            stream >> ws;
            if (stream.eof() && id > 0) {
                for (const auto& r : list) {
                    if (r.id == id) {
                        return id;
                    }
                }
                cout << "Рецепта с таким ID нет в списке. Нажмите Enter...";
                inputString("");
                continue;
            }
        }
        cout << "Неверный ввод. Нажмите Enter...";
        inputString("");
    }
}

string Menu::inputStringOptional(const string& prompt, const string& currentValue) const {
    cout << prompt << " [" << currentValue << "]: ";
    string input;
    if (!getline(cin, input)) {
        throw runtime_error("Ввод завершён.");
    }
    input = utils::trim(input);
    if (input.empty()) {
        return currentValue; // Если пусто, возвращаем старое
    }
    return input;
}

int Menu::inputIntOptional(const string& prompt, int currentValue, int maxVal) const {
    while (true) {
        cout << prompt << " [" << currentValue << "]: ";
        string input;
        if (!getline(cin, input)) {
            throw std::runtime_error("Ввод завершён.");
        }
        // Enter оставляет текущее значение
        if (input.empty()) {
            return currentValue;
        }
        istringstream stream(input);
        int value;
        if (stream >> value) {
            stream >> ws;
            if (stream.eof() && value >= 1 && value <= maxVal) {
                return value;
            }
        }
        cout << "Ошибка: введите целое число от 1 до "
             << maxVal << " или оставьте поле пустым.\n";
    }
}

void Menu::handleListAll() {
    while (true) {
        int id = selectRecipeFromList(book_.all(), "просмотра");
        if (id == 0) break;

        const Recipe* r = book_.findById(id);
        if (r) {
            utils::clearScreen(); // Очищаем экран перед показом рецепта
            printRecipe(*r);
            cout << "\nНажмите Enter, чтобы вернуться к списку...";
            inputString("");
        }
    }
}

void Menu::handleViewById() {
    utils::clearScreen();
    int id = inputInt("Введите номер рецепта (или 0 для возврата): ", 0); 
    if (id == 0) return; // выход если отмена

    const Recipe* r = book_.findById(id);
    
    utils::clearScreen(); 
    if (r) {
        printRecipe(*r);
    } else {
        cout << "Рецепт с ID " << id << " не найден.\n";
    }
    cout << "\nНажмите Enter, чтобы вернуться в меню...";
    inputString("");
}

void Menu::handleAdd() {
    utils::clearScreen();
    cout << "--- Добавление рецепта ---\n";
    
    auto r = inputRecipeData();
    
    utils::clearScreen();
    if (!r.has_value()) {
        cout << "Добавление рецепта отменено.\n";
    } else {
        int newId = book_.add(r.value());
        book_.save();
        cout << "Рецепт успешно добавлен! Ему присвоен ID: " << newId << "\n";
    }
    cout << "\nНажмите Enter, чтобы вернуться в меню...";
    inputString("");
}

void Menu::handleEdit() {
    int id = selectRecipeFromList(book_.all(), "редактирования");
    if (id == 0) return; 

    const Recipe* existing = book_.findById(id);
    if (!existing) return;

    // Делаем копию, чтобы менять её
    Recipe updated = *existing;

    utils::clearScreen();
    cout << "--- Редактирование рецепта ---\n";
    cout << "Нажмите Enter, чтобы оставить текущее значение без изменений.\n\n";

    // 1. Основные поля
    updated.name = utils::capitalize(inputStringOptional("Название", updated.name));
    updated.category = utils::capitalize(inputStringOptional("Категория", updated.category));
    updated.timeMinutes = inputIntOptional(
        "Время готовки (мин)",
        updated.timeMinutes,
        recipe_limits::MAX_TIME
    );
    updated.servings = inputIntOptional(
        "Количество порций",
        updated.servings,
        recipe_limits::MAX_SERVINGS
    );
    // 2. Тэги
    string currentTags = "";
    for (size_t i = 0; i < updated.tags.size(); ++i) {
        currentTags += updated.tags[i] + (i + 1 < updated.tags.size() ? "," : "");
    }
    string newTags = inputStringOptional("Тэги (через запятую)", currentTags);
    if (newTags != currentTags) { //если изменились, обновляем
        updated.tags = utils::split(utils::toLower(newTags), ',');
    }

    // 3. Ингредиенты (перезаписываем только если пользователь согласен)
    cout << "\nТекущих ингредиентов: " << updated.ingredients.size() << ".\n";
    if (inputYesNo("Перезаписать список ингредиентов? (y/n): ")) {
        updated.ingredients.clear();
        cout << "Ввод ингредиентов (пустая строка - завершить):\n";
        while (true) {
            string ingName = inputString("  Название ингредиента: ");
            if (ingName.empty()) {
                if (updated.ingredients.empty()) {
                    cout << "Ошибка: добавьте хотя бы один ингредиент.\n";
                    continue;
                }
                break;
            }
            ingName = utils::capitalize(ingName);
            double qty = inputDouble("  Количество: "); //безопасный ввод
            string unit = utils::toLower(inputRequiredString("  Единица измерения: "));
            updated.ingredients.push_back({ingName, qty, unit});
        }
    }

    // 4. Шаги (аналогично)
    cout << "\nТекущих шагов: " << updated.steps.size() << ".\n";
    if (inputYesNo("Перезаписать шаги приготовления? (y/n): ")) {
        updated.steps.clear();
        cout << "Ввод шагов (пустая строка - завершить):\n";
        int stepNum = 1;
        while (true) {
            cout << "  Шаг " << stepNum << ": ";
            string step = inputString("");
            if (step.empty()) {
                if (updated.steps.empty()) {
                    cout << "Ошибка: добавьте хотя бы один шаг приготовления.\n";
                    continue;
                }
                break;
            }
            updated.steps.push_back(utils::capitalize(step));
            stepNum++;
        }
    }

    // Сохраняем изменения
    utils::clearScreen();
    if (book_.update(id, updated)) {
        book_.save();
        cout << "Рецепт успешно обновлен.\n";
    } else {
        cout << "Ошибка при обновлении.\n";
    }
    cout << "\nНажмите Enter, чтобы вернуться в меню...";
    inputString("");
}

void Menu::handleDelete() {
    int id = selectRecipeFromList(book_.all(), "удаления");
    if (id == 0) return;
    const Recipe* r = book_.findById(id);
    if (r == nullptr) {
        cout << "Ошибка: рецепт не найден.\n";
        inputString("\nНажмите Enter, чтобы вернуться в меню...");
        return;
    }
    // Запрашиваем подтверждение удаления
    cout << "\nВыбран рецепт: " << r->name << "\n";
    if (!inputYesNo("Вы уверены, что хотите удалить рецепт? (y/n): ")) {
        cout << "Удаление отменено.\n";
        inputString("\nНажмите Enter, чтобы вернуться в меню...");
        return;
    }
    bool success = book_.remove(id);
    if (success) {
        book_.save();
    }
    utils::clearScreen();
    if (success) {
        cout << "Рецепт успешно удален.\n";
    } else {
        cout << "Ошибка: рецепт не найден.\n";
    }
    inputString("\nНажмите Enter, чтобы вернуться в меню...");
}

void Menu::handleSearch() {
    while (true) {
        utils::clearScreen();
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
                int time = inputInt("Введите максимальное время (мин, или 0 для возврата): ", 0, recipe_limits::MAX_TIME);
                if (time == 0) break; // Возврат к выбору типа поиска
                results = book_.filterByMaxTime(time);
            } else {
                // Для всех остальных типов (название, ингредиент, категория, тэг)
                string q = inputRequiredString(promptText + " (или 0 для возврата): ");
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
                int id = inputInt("\nВведите номер рецепта для просмотра (или 0 для нового поиска): ", 0);
                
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
                        utils::clearScreen();
                        printRecipe(*r);
                        cout << "\nНажмите Enter, чтобы вернуться к списку результатов...";
                        inputString("");
                        utils::clearScreen();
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
    while (true) {
        cout << prompt;
        string input;
        if (!getline(cin, input)) {
            throw std::runtime_error("Ввод завершён.");
        }
        istringstream stream(input);
        int value;
        if (stream >> value) {
            stream >> ws;
            if (stream.eof() && value >= minVal && value <= maxVal) {
                return value;
            }
        }
        cout << "Ошибка ввода. Введите целое число от "
             << minVal << " до " << maxVal << ".\n";
    }
}

double Menu::inputDouble(const string& prompt) const {
    while (true) {
        cout << prompt;
        string input;
        if (!getline(cin, input)) {
            throw std::runtime_error("Ввод завершён.");
        }
        // Заменяем запятую на точку
        std::replace(input.begin(), input.end(), ',', '.');
        istringstream stream(input);
        stream.imbue(std::locale::classic());
        double value;
        if (stream >> value) {
            stream >> ws;
            if (stream.eof() && std::isfinite(value) && value > 0) {
                return value;
            }
        }
        cout << "Ошибка: введите положительное число.\n";
    }
}

string Menu::inputString(const string& prompt) const {
    string value;
    cout << prompt;
    if (!getline(cin, value)) {
        throw runtime_error("Ввод завершён.");
    }
    return utils::trim(value);
}

// Ввод обязательной непустой строки
string Menu::inputRequiredString(const string& prompt) const {
    while (true) {
        string value = inputString(prompt);
        if (!value.empty()) {
            return value;
        }
        cout << "Ошибка: поле не может быть пустым.\n";
    }
}

// Ввод ответа с подтверждением
bool Menu::inputYesNo(const string& prompt) const {
    while (true) {
        string answer = utils::toLower(inputString(prompt));

        if (answer == "y" || answer == "да" || answer == "д") {
            return true;
        }

        if (answer == "n" || answer == "нет" || answer == "н") {
            return false;
        }

        cout << "Ошибка: введите y/n или да/нет.\n";
    }
}

std::optional<Recipe> Menu::inputRecipeData() const {
    Recipe r;
    string name = inputRequiredString(
        "Название (или 0 для отмены): "
    );
    if (name == "0") {
        return std::nullopt;
    }
    r.name = utils::capitalize(name);
    r.category = utils::capitalize(
        inputRequiredString("Категория (например, Завтрак): ")
    );
    r.timeMinutes = inputInt(
        "Время готовки (мин): ", 1, recipe_limits::MAX_TIME
    );
    r.servings = inputInt(
        "Количество порций: ", 1, recipe_limits::MAX_SERVINGS
    );
    string tagsInput = inputString("Теги (через запятую, можно пропустить): ");
    r.tags = utils::split(utils::toLower(tagsInput), ',');

    cout << "Ввод ингредиентов (пустая строка - завершить, 0 - отменить всё):\n";
    while (true) {
        string ingName = inputString("  Название ингредиента: ");
        if (ingName.empty()) {
            if (r.ingredients.empty()) {
                cout << "Ошибка: добавьте хотя бы один ингредиент.\n";
                continue;
            }
            break;
        }
        if (ingName == "0") return std::nullopt;
        ingName = utils::capitalize(ingName);
        //безопасный ввод
        double qty = inputDouble("  Количество: ");        
        string unit = utils::toLower(inputRequiredString("  Единица измерения (г, шт, мл): "));
        r.ingredients.push_back({ingName, qty, unit});
    }

    cout << "Ввод шагов приготовления (пустая строка - завершить, 0 - отменить):\n";
    int stepNum = 1;
    while (true) {
        cout << "  Шаг " << stepNum << ": ";
        string step = inputString("");
        if (step.empty()) {
            if (r.steps.empty()) {
                cout << "Ошибка: добавьте хотя бы один шаг приготовления.\n";
                continue;
            }
            break;
        }
        if (step == "0") return std::nullopt;
        r.steps.push_back(utils::capitalize(step));
        stepNum++;
    }

    return r; // Возвращаем готовый рецепт
}