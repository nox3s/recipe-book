#pragma once

#include <string>
#include <vector>
#include "models.h"
#include <nlohmann/json.hpp>

class Storage {
public:
    // Структура для хранения всего содержимого файла
    struct Data {
        std::vector<Recipe> recipes;
        int nextId = 1;
    };

    // Конструктор принимает путь к файлу
    explicit Storage(std::string filepath);

    // Загрузить данные из файла (если файла нет — вернет пустые данные)
    Data load() const;

    // Сохранить данные в файл
    void save(const Data& data) const;

    // Конвертеры (static, чтобы их можно было тестировать отдельно)
    static nlohmann::json toJson(const Recipe& recipe);
    static Recipe fromJson(const nlohmann::json& j);

private:
    std::string filepath_;
};