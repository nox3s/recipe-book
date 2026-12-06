#include "recipe_book.h"
#include "utils.h"
#include <algorithm>

using namespace std;

RecipeBook::RecipeBook(string filepath) 
    : storage_(std::move(filepath)) {}

void RecipeBook::load() {
    Storage::Data data = storage_.load();
    recipes_ = data.recipes;
    nextId_ = data.nextId;
}

void RecipeBook::save() const {
    Storage::Data data;
    data.recipes = recipes_;
    data.nextId = nextId_;
    storage_.save(data);
}

int RecipeBook::add(const Recipe& recipe) {
    Recipe newRecipe = recipe;
    // Ищем наименьший свободный ID, начиная с 1
    int newId = 1;
    while (true) {
        bool idExists = false;
        for (const auto& r : recipes_) {
            if (r.id == newId) {
                idExists = true;
                break;
            }
        }
        if (!idExists) {
            break; // когда нашли свободный айди
        }
        newId++;
    }
    
    newRecipe.id = newId;
    recipes_.push_back(newRecipe);
    return newId;
}

bool RecipeBook::update(int id, const Recipe& updatedRecipe) {
    for (auto& r : recipes_) {
        if (r.id == id) {
            // Сохраняем оригинальный ID, даже если в updatedRecipe он другой
            int originalId = r.id; 
            r = updatedRecipe;
            r.id = originalId;
            return true;
        }
    }
    return false;
}

bool RecipeBook::remove(int id) {
    auto it = remove_if(recipes_.begin(), recipes_.end(), 
        [id](const Recipe& r) { return r.id == id; });
        
    if (it != recipes_.end()) {
        recipes_.erase(it, recipes_.end());
        return true;
    }
    return false;
}

const Recipe* RecipeBook::findById(int id) const {
    for (const auto& r : recipes_) {
        if (r.id == id) {
            return &r;
        }
    }
    return nullptr;
}

const vector<Recipe>& RecipeBook::all() const {
    return recipes_;
}

// --- Поиск и фильтрация ---

vector<Recipe> RecipeBook::searchByName(const string& query) const {
    vector<Recipe> result;
    for (const auto& r : recipes_) {
        if (utils::containsCaseInsensitive(r.name, query)) {
            result.push_back(r);
        }
    }
    return result;
}

vector<Recipe> RecipeBook::searchByIngredient(const string& query) const {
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

vector<Recipe> RecipeBook::searchByTag(const string& query) const {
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

vector<Recipe> RecipeBook::filterByCategory(const string& category) const {
    vector<Recipe> result;
    string lowerCategory = utils::toLower(category);
    for (const auto& r : recipes_) {
        if (utils::toLower(r.category) == lowerCategory) {
            result.push_back(r);
        }
    }
    return result;
}

vector<Recipe> RecipeBook::filterByMaxTime(int maxMinutes) const {
    vector<Recipe> result;
    for (const auto& r : recipes_) {
        if (r.timeMinutes <= maxMinutes) {
            result.push_back(r);
        }
    }
    return result;
}