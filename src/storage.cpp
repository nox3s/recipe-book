#include "storage.h"
#include <fstream>
#include <stdexcept>

using namespace std;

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
Recipe Storage::fromJson(const nlohmann::json& j) {
    Recipe r;
    // Используем .value(), чтобы задать значения по умолчанию, если ключа нет
    r.id = j.value("id", 0);
    r.name = j.value("name", "");
    r.category = j.value("category", "");
    r.timeMinutes = j.value("time_minutes", 0);
    r.servings = j.value("servings", 1);
    r.tags = j.value("tags", vector<string>{});

    if (j.contains("ingredients")) {
        for (const auto& item : j["ingredients"]) {
            Ingredient ing;
            ing.name = item.value("name", "");
            ing.quantity = item.value("quantity", 0.0);
            ing.unit = item.value("unit", "");
            r.ingredients.push_back(ing);
        }
    }

    r.steps = j.value("steps", vector<string>{});
    return r;
}

// Загрузка из файла
Storage::Data Storage::load() const {
    Data data;
    ifstream file(filepath_);
    
    // Если файла нет — это нормально (первый запуск)
    if (!file.is_open()) {
        return data; 
    }

    nlohmann::json j;
    try {
        file >> j;
    } catch (const nlohmann::json::parse_error& e) {
        // Ловим ошибку синтаксиса JSON
        throw runtime_error("Ошибка формата файла JSON: " + string(e.what()));
    }

    data.nextId = j.value("next_id", 1);
    
    if (j.contains("recipes") && j["recipes"].is_array()) {
        for (const auto& item : j["recipes"]) {
            data.recipes.push_back(fromJson(item));
        }
    }

    // Защита: next_id всегда должен быть больше максимального id
    for (const auto& r : data.recipes) {
        if (r.id >= data.nextId) {
            data.nextId = r.id + 1;
        }
    }

    return data;
}

// Сохранение в файл
void Storage::save(const Data& data) const {
    nlohmann::json j;
    j["schema_version"] = 1;
    j["next_id"] = data.nextId;

    j["recipes"] = nlohmann::json::array();
    for (const auto& r : data.recipes) {
        j["recipes"].push_back(toJson(r));
    }

    ofstream file(filepath_);
    if (!file.is_open()) {
        throw runtime_error("Не удалось открыть файл для записи: " + filepath_);
    }

    // dump(2) означает, что JSON будет сохранен с отступами (красивый вид)
    file << j.dump(2);
}