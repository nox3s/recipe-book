#include "storage.h"
#include "utils.h"
#include <fstream>
#include <stdexcept>
#include <filesystem>
#include <cmath>
#include <set>
#include <system_error>

using namespace std;

// Чтение обязательной непустой строки из JSON
static string readRequiredString(
    const nlohmann::json& j,
    const string& key
) {
    string value = utils::trim(j.at(key).get<string>());

    if (value.empty()) {
        throw runtime_error(
            "Поле " + key + " не может быть пустым."
        );
    }

    return value;
}

// Чтение положительного целого числа из JSON
static int readPositiveInt(
    const nlohmann::json& j,
    const string& key,
    int maxValue = recipe_limits::MAX_ID
) {
    const auto& value = j.at(key);

    if (!value.is_number_integer()) {
        throw runtime_error(
            "Поле " + key + " должно быть целым числом."
        );
    }

    double number = value.get<double>();

    if (number < 1 || number > maxValue) {
        throw runtime_error(
            "Некорректное значение поля " + key
        );
    }

    return static_cast<int>(number);
}

Storage::Storage(string filepath) : filepath_(std::move(filepath)) {}

// Превращаем объект Recipe в JSON
nlohmann::json Storage::toJson(const Recipe& r) {
    nlohmann::json j;
    j["id"] = r.id;
    j["name"] = r.name;
    j["category"] = r.category;
    j["time_minutes"] = r.timeMinutes;
    j["servings"] = r.servings;
    j["tags"] = r.tags;

    j["ingredients"] = nlohmann::json::array();
    for (const auto& ing : r.ingredients) {
        j["ingredients"].push_back({
            {"name", ing.name},
            {"quantity", ing.quantity},
            {"unit", ing.unit}
        });
    }
    
    j["steps"] = r.steps;
    return j;
}

// Превращаем JSON обратно в объект Recipe
// Превращаем JSON обратно в объект Recipe
Recipe Storage::fromJson(const nlohmann::json& j) {
    Recipe r;

    // Основные поля рецепта
    r.id = readPositiveInt(j, "id", recipe_limits::MAX_ID);
    r.name = readRequiredString(j, "name");
    r.category = readRequiredString(j, "category");
    r.timeMinutes = readPositiveInt(
        j, "time_minutes", recipe_limits::MAX_TIME
    );
    r.servings = readPositiveInt(
        j, "servings", recipe_limits::MAX_SERVINGS
    );

    // Теги могут отсутствовать
    if (j.contains("tags")) {
        if (!j["tags"].is_array()) {
            throw runtime_error("Теги должны быть массивом.");
        }
        for (const auto& item : j["tags"]) {
            string tag = utils::trim(item.get<string>());
            if (!tag.empty()) {
                r.tags.push_back(tag);
            }
        }
    }

    // Проверяем ингредиенты
    const auto& ingredients = j.at("ingredients");
    if (!ingredients.is_array() || ingredients.empty()) {
        throw runtime_error(
            "Рецепт должен содержать ингредиенты."
        );
    }

    for (const auto& item : ingredients) {
        Ingredient ing;
        ing.name = readRequiredString(item, "name");
        ing.unit = readRequiredString(item, "unit");
        if (!item.at("quantity").is_number()) {
            throw runtime_error(
                "Количество ингредиента должно быть числом."
            );
        }
        ing.quantity = item.at("quantity").get<double>();
        if (!std::isfinite(ing.quantity) || ing.quantity <= 0) {
            throw runtime_error(
                "Количество ингредиента должно быть больше нуля."
            );
        }
        r.ingredients.push_back(ing);
    }

    // Проверяем шаги приготовления
    const auto& steps = j.at("steps");
    if (!steps.is_array() || steps.empty()) {
        throw runtime_error(
            "Рецепт должен содержать шаги приготовления."
        );
    }

    for (const auto& item : steps) {
        string step = utils::trim(item.get<string>());
        if (step.empty()) {
            throw runtime_error(
                "Шаг приготовления не может быть пустым."
            );
        }
        r.steps.push_back(step);
    }
    return r;
}

// Загрузка из файла
// Загрузка данных из файла
Storage::Data Storage::load() const {
    Data data;
    // Если файла нет — начинаем с пустой книги
    if (!filesystem::exists(filepath_)) {
        return data;
    }
    // Проверяем, что путь указывает на обычный файл
    if (!filesystem::is_regular_file(filepath_)) {
        throw runtime_error(
            "Некорректный путь к файлу: " + filepath_
        );
    }
    ifstream file(filepath_);
    if (!file.is_open()) {
        throw runtime_error(
            "Не удалось открыть файл: " + filepath_
        );
    }
    // Пропускаем пробельные символы
    file >> ws;
    if (file.bad()) {
        throw runtime_error("Ошибка чтения файла.");
    }
    // Пустой файл — пустая книга рецептов
    if (file.eof()) {
        return data;
    }
    try {
        nlohmann::json j = nlohmann::json::parse(file);
        // Проверяем структуру JSON
        if (!j.is_object() ||
            !j.contains("recipes") ||
            !j["recipes"].is_array()) {
            throw runtime_error(
                "Некорректная структура файла JSON."
            );
        }
        // Проверяем версию формата, если она указана
        if (j.contains("schema_version") &&
            readPositiveInt(j, "schema_version") != 1) {

            throw runtime_error(
                "Неподдерживаемая версия файла."
            );
        }
        // Загружаем счётчик ID, если он указан
        if (j.contains("next_id")) {
            data.nextId = readPositiveInt(
                j, "next_id", recipe_limits::MAX_ID + 1
            );
        }
        // Множество для проверки уникальности ID
        set<int> usedIds;
        for (const auto& item : j["recipes"]) {
            Recipe r = fromJson(item);
            // Проверяем повторяющиеся ID
            if (!usedIds.insert(r.id).second) {
                throw runtime_error(
                    "Обнаружен повторяющийся ID: "
                    + to_string(r.id)
                );
            }
            data.recipes.push_back(r);
            // Корректируем счётчик ID
            if (r.id >= data.nextId) {
                data.nextId = r.id + 1;
            }
        }
    } catch (const nlohmann::json::exception& e) {
        throw runtime_error(
            "Ошибка формата файла JSON: "
            + string(e.what())
        );
    }
    return data;
}

// Сохранение данных в файл
void Storage::save(const Data& data) const {
    nlohmann::json j;

    j["schema_version"] = 1;
    j["next_id"] = data.nextId;
    j["recipes"] = nlohmann::json::array();

    for (const auto& r : data.recipes) {
        j["recipes"].push_back(toJson(r));
    }

    // Преобразуем данные в текст JSON
    string content = j.dump(2);

    filesystem::path targetPath(filepath_);

    // Создаём папку, если она отсутствует
    if (!targetPath.parent_path().empty()) {
        filesystem::create_directories(
            targetPath.parent_path()
        );
    }

    // Создаём путь к временному файлу
    filesystem::path tempPath = targetPath;
    tempPath += ".tmp";

    if (filesystem::exists(tempPath)) {
        throw runtime_error(
            "Временный файл уже существует."
        );
    }

    try {
        ofstream file(tempPath, ios::binary);

        if (!file.is_open()) {
            throw runtime_error(
                "Не удалось открыть временный файл."
            );
        }

        // Записываем данные
        file << content;
        file.close();

        // Проверяем успешность записи
        if (!file) {
            throw runtime_error(
                "Ошибка записи данных в файл."
            );
        }

        // Заменяем основной файл временным
        std::error_code error;
        filesystem::rename(tempPath, targetPath, error);

        if (error) {
            throw runtime_error(
                "Не удалось сохранить базу рецептов: "
                + error.message()
            );
        }

    } catch (...) {
        // Удаляем временный файл при ошибке
        std::error_code error;
        filesystem::remove(tempPath, error);

        throw;
    }
}