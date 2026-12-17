#ifdef NDEBUG
#undef NDEBUG
#endif

#include <iostream>
#include <cassert>
#include <cstdio> // для std::remove
#include "models.h"
#include "storage.h"
#include "recipe_book.h"
#include <fstream>
#include <filesystem>
#include <stdexcept>
#include <chrono>

#ifdef _WIN32
#define _HAS_STD_BYTE 0
#include <windows.h>
#endif

using namespace std;

// Тест 1: Проверка, что данные не теряются при превращении в JSON и обратно
void test_serialization() {
    Recipe r;
    r.id = 1;
    r.name = "Тестовый рецепт";
    r.category = "Тест";
    r.timeMinutes = 15;
    r.servings = 2;
    r.tags = {"тег1", "тег2"};
    r.ingredients = {{"Соль", 1.0, "г"}, {"Вода", 500.0, "мл"}};
    r.steps = {"Шаг 1", "Шаг 2"};

    auto j = Storage::toJson(r);
    auto r2 = Storage::fromJson(j);

    assert(r2.id == r.id);
    assert(r2.name == r.name);
    assert(r2.ingredients.size() == 2);
    assert(r2.ingredients[1].name == "Вода");
    assert(r2.tags.size() == 2);
    assert(r2.tags[0] == "тег1");
}

// Тест 2: Проверка CRUD операций и поиска
void test_crud_and_search() {
    string test_file = "test_db.json";
    std::remove(test_file.c_str()); // Удаляем старый файл перед тестом

    CookBook book(test_file);
    book.load();

    // Добавление
    Recipe r1;
    r1.name = "Омлет";
    r1.category = "Завтрак";
    r1.timeMinutes = 10;
    r1.servings = 2;
    r1.ingredients = {{"Яйца", 3.0, "шт"}};
    r1.steps = {"Взбить яйца", "Обжарить на сковороде"};
    int id1 = book.add(r1);
    assert(id1 == 1);
    assert(book.all().size() == 1);

    Recipe r2;
    r2.name = "Борщ";
    r2.category = "Обед";
    r2.timeMinutes = 60;
    r2.servings = 4;
    r2.ingredients = {{"Свёкла", 300.0, "г"}};
    r2.steps = {"Подготовить овощи", "Сварить суп"};
    int id2 = book.add(r2);
    assert(id2 == 2);

    // Поиск
    auto res1 = book.searchByName("омл");
    assert(res1.size() == 1 && res1[0].id == 1);

    // Фильтрация
    auto res2 = book.filterByMaxTime(15);
    assert(res2.size() == 1 && res2[0].id == 1);

    // Обновление
    Recipe upd = r1;
    upd.name = "Омлет с сыром";
    bool updated = book.update(id1, upd);
    assert(updated);
    const Recipe* found = book.findById(id1);
    assert(found != nullptr);
    assert(found->name == "Омлет с сыром");

    // Сохранение и загрузка
    book.save();
    CookBook book2(test_file);
    book2.load();
    assert(book2.all().size() == 2);

    // Удаление
    bool removed = book2.remove(id1);
    assert(removed);
    assert(book2.all().size() == 1);
    assert(book2.findById(id1) == nullptr);

    // Проверка повторного использования свободного ID
    int id3 = book2.add(r1);
    assert(id3 == 1);

    // Проверка присвоения следующего свободного ID
    int id4 = book2.add(r2);
    assert(id4 == 3);

    // Проверка генерации ID после загрузки
    book2.save();

    CookBook book3(test_file);
    book3.load();

    int id5 = book3.add(r1);
    assert(id5 == 4);

    // Очистка
    std::remove(test_file.c_str());
}

template <typename Func>
void expectRuntimeError(Func action) {
    bool exceptionCaught = false;

    try {
        action();
    } catch (const std::runtime_error&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);
}

void test_invalid_recipe() {
    CookBook book("unused_test_db.json");

    Recipe r;
    r.name = "Омлет";
    r.category = "Завтрак";
    r.timeMinutes = 10;
    r.servings = 2;
    r.ingredients = {{"Яйца", 3.0, "шт"}};
    r.steps = {"Взбить яйца", "Обжарить"};

    // Пустое название
    Recipe invalid = r;
    invalid.name = "";

    expectRuntimeError([&]() {
        book.add(invalid);
    });

    // Некорректное время
    invalid = r;
    invalid.timeMinutes = recipe_limits::MAX_TIME + 1;

    expectRuntimeError([&]() {
        book.add(invalid);
    });

    // Некорректное количество порций
    invalid = r;
    invalid.servings = 0;

    expectRuntimeError([&]() {
        book.add(invalid);
    });

    // Отсутствие ингредиентов
    invalid = r;
    invalid.ingredients.clear();

    expectRuntimeError([&]() {
        book.add(invalid);
    });

    // Отсутствие шагов
    invalid = r;
    invalid.steps.clear();

    expectRuntimeError([&]() {
        book.add(invalid);
    });

    // Некорректное количество ингредиента
    invalid = r;
    invalid.ingredients[0].quantity = -1;

    expectRuntimeError([&]() {
        book.add(invalid);
    });

    // Ни один некорректный рецепт не добавлен
    assert(book.all().empty());

    // Проверяем корректный рецепт
    int id = book.add(r);

    // Проверяем некорректное обновление
    invalid = r;
    invalid.name = "   ";

    expectRuntimeError([&]() {
        book.update(id, invalid);
    });

    // Исходный рецепт не должен измениться
    assert(book.findById(id) != nullptr);
    assert(book.findById(id)->name == "Омлет");
}

void test_search_and_filters() {
    CookBook book("unused_test_db.json");

    Recipe r;
    r.name = "Омлет с сыром";
    r.category = "Завтрак";
    r.timeMinutes = 15;
    r.servings = 2;
    r.tags = {"быстро", "горячее"};
    r.ingredients = {
        {"Яйца", 3.0, "шт"},
        {"Сыр", 50.0, "г"}
    };
    r.steps = {"Взбить яйца", "Добавить сыр"};

    book.add(r);

    // Поиск по названию
    assert(book.searchByName("ОМЛЕТ").size() == 1);

    // Поиск по ингредиенту
    assert(book.searchByIngredient("сыр").size() == 1);

    // Поиск по тегу
    assert(book.searchByTag("БЫСТРО").size() == 1);

    // Поиск по категории
    assert(book.filterByCategory("завтрак").size() == 1);

    // Граничные значения времени
    assert(book.filterByMaxTime(14).empty());
    assert(book.filterByMaxTime(15).size() == 1);
    assert(book.filterByMaxTime(16).size() == 1);

    // Отсутствие результатов
    assert(book.searchByName("Борщ").empty());
    assert(book.searchByIngredient("Картофель").empty());

    // Несуществующий ID
    assert(book.findById(999) == nullptr);
    assert(!book.remove(999));
    assert(!book.update(999, r));
}

void writeTestFile(
    const std::filesystem::path& path,
    const std::string& content
) {
    std::ofstream file(path);

    file << content;
    file.close();

    if (!file) {
        throw std::runtime_error("Не удалось создать тестовый файл.");
    }
}

void test_file_errors() {
    namespace fs = std::filesystem;

    auto stamp = std::chrono::steady_clock::now()
        .time_since_epoch().count();

    fs::path dir = fs::temp_directory_path() /
        ("recipe_book_test_" + std::to_string(stamp));

    fs::create_directory(dir);

    fs::path path = dir / "test_db.json";
    Storage storage(path.string());

    // Отсутствующий файл
    assert(storage.load().recipes.empty());

    // Пустой файл
    writeTestFile(path, "");
    assert(storage.load().recipes.empty());

    // Повреждённый JSON
    writeTestFile(path, "{broken");

    expectRuntimeError([&]() {
        storage.load();
    });

    // Некорректная структура JSON
    writeTestFile(path, R"({"recipes": "text"})");

    expectRuntimeError([&]() {
        storage.load();
    });

    // Отсутствие обязательных полей
    writeTestFile(path, R"({"recipes": [{"id": 1}]})");

    expectRuntimeError([&]() {
        storage.load();
    });

    // Корректная пустая база
    writeTestFile(path, R"({"recipes": []})");
    assert(storage.load().recipes.empty());

    // Удаляем временную тестовую папку
    fs::remove_all(dir);
}

int main() {
    //для русского языка в консоли Windows
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    cout << "Запуск тестов...\n";
    
    test_serialization();
    cout << "[OK] Тест сериализации JSON пройден.\n";
    
    test_crud_and_search();
    cout << "[OK] Тест CRUD и поиска пройден.\n";

    test_invalid_recipe();
    cout << "[OK] Тест некорректных рецептов пройден.\n";

    test_search_and_filters();
    cout << "[OK] Тест поиска и фильтрации пройден.\n";

    test_file_errors();
    cout << "[OK] Тест обработки ошибок файлов пройден.\n";

    cout << "\nВсе тесты успешно пройдены!\n";
    return 0;
}