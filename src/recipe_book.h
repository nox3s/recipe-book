#pragma once

#include <string>
#include <vector>
#include "models.h"
#include "storage.h"

class RecipeBook {
public:
    // При создании передаем путь к файлу
    explicit RecipeBook(std::string filepath);

    // Загрузить данные с диска в память
    void load();

    // Сохранить данные из памяти на диск
    void save() const;

    // --- CRUD операции ---
    
    // Добавить рецепт (возвращает присвоенный ID)
    int add(const Recipe& recipe);
    
    // Обновить существующий рецепт (по ID)
    bool update(int id, const Recipe& updatedRecipe);
    
    // Удалить рецепт по ID
    bool remove(int id);
    
    // Найти рецепт по ID (возвращает nullptr, если не найден)
    const Recipe* findById(int id) const;

    // Получить список всех рецептов
    const std::vector<Recipe>& all() const;

    // --- Поиск и фильтрация ---

    // Поиск по названию (регистронезависимый)
    std::vector<Recipe> searchByName(const std::string& query) const;
    
    // Поиск по ингредиенту (регистронезависимый)
    std::vector<Recipe> searchByIngredient(const std::string& query) const;

    // Поиск по тэгу (регистронезависимый)
    std::vector<Recipe> searchByTag(const std::string& query) const;
    
    // Фильтр по категории (точное совпадение без учета регистра)
    std::vector<Recipe> filterByCategory(const std::string& category) const;
    
    // Фильтр по максимальному времени готовки
    std::vector<Recipe> filterByMaxTime(int maxMinutes) const;

private:
    Storage storage_;
    std::vector<Recipe> recipes_;
    int nextId_ = 1;
};