#include "recipe_book.h"
#include "utils.h"
#include <algorithm>
#include <unordered_set>
#include <stdexcept>
#include "validation.h"

using namespace std;

CookBook::CookBook(string filepath) 
    : storage_(std::move(filepath)) {}

void CookBook::load() {
    Storage::Data data = storage_.load();
    recipes_ = data.recipes;
}

void CookBook::save() const {
    Storage::Data data;
    data.recipes = recipes_;
    storage_.save(data);
}

int CookBook::add(const Recipe& recipe) {
    validateRecipe(recipe);
    // Собираем все занятые ID
    unordered_set<int> usedIds;
    for (const auto& r : recipes_) {
        usedIds.insert(r.id);
    }
    // Ищем наименьший свободный ID
    int newId = 1;
    while (newId <= recipe_limits::MAX_ID &&
           usedIds.count(newId) > 0) {
        newId++;
    }

    // Проверяем наличие свободного ID
    if (newId > recipe_limits::MAX_ID) {
        throw runtime_error("Нет свободных ID для добавления рецепта.");
    }

    Recipe newRecipe = recipe;
    newRecipe.id = newId;

    recipes_.push_back(newRecipe);

    return newId;
}

bool CookBook::update(int id, const Recipe& updatedRecipe) {
    for (auto& r : recipes_) {
        if (r.id == id) {
            // Проверяем данные перед изменением рецепта
            validateRecipe(updatedRecipe);
            int originalId = r.id;
            r = updatedRecipe;
            r.id = originalId;
            return true;
        }
    }
    return false;
}

bool CookBook::remove(int id) {
    auto it = remove_if(recipes_.begin(), recipes_.end(), 
        [id](const Recipe& r) { return r.id == id; });
        
    if (it != recipes_.end()) {
        recipes_.erase(it, recipes_.end());
        return true;
    }
    return false;
}

const Recipe* CookBook::findById(int id) const {
    for (const auto& r : recipes_) {
        if (r.id == id) {
            return &r;
        }
    }
    return nullptr;
}

const vector<Recipe>& CookBook::all() const {
    return recipes_;
}

// --- Поиск и фильтрация ---

vector<Recipe> CookBook::searchByName(const string& query) const {
    vector<Recipe> result;
    for (const auto& r : recipes_) {
        if (utils::containsCaseInsensitive(r.name, query)) {
            result.push_back(r);
        }
    }
    return result;
}

vector<Recipe> CookBook::searchByIngredient(const string& query) const {
    vector<Recipe> result;
    for (const auto& r : recipes_) {
        for (const auto& ing : r.ingredients) {
            if (utils::containsCaseInsensitive(ing.name, query)) {
                result.push_back(r);
                break; // Достаточно найти один ингредиент, чтобы добавить рецепт
            }
        }
    }
    return result;
}

vector<Recipe> CookBook::searchByTag(const string& query) const {
    vector<Recipe> result;
    for (const auto& r : recipes_) {
        for (const auto& tag : r.tags) {
            // Если находим совпадение хотя бы в одном тэге — добавляем рецепт
            if (utils::containsCaseInsensitive(tag, query)) {
                result.push_back(r);
                break; 
            }
        }
    }
    return result;
}

vector<Recipe> CookBook::filterByCategory(const string& category) const {
    vector<Recipe> result;
    string lowerCategory = utils::toLower(category);
    for (const auto& r : recipes_) {
        if (utils::toLower(r.category) == lowerCategory) {
            result.push_back(r);
        }
    }
    return result;
}

vector<Recipe> CookBook::filterByMaxTime(int maxMinutes) const {
    vector<Recipe> result;
    for (const auto& r : recipes_) {
        if (r.timeMinutes <= maxMinutes) {
            result.push_back(r);
        }
    }
    return result;
}