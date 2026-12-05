#pragma once

#include "recipe_book.h"

class Menu {
public:
    // Конструктор принимает ссылку на книгу рецептов
    explicit Menu(RecipeBook& book);

    // Главный цикл программы
    void run();

private:
    RecipeBook& book_;

    // Отрисовка меню
    void printMainMenu() const;
    void printRecipe(const Recipe& r) const;
    void printRecipeList(const std::vector<Recipe>& list) const;

    // Обработчики команд
    void handleAdd();
    void handleListAll();
    void handleViewById();
    void handleSearch();
    void handleEdit();
    void handleDelete();

    // Вспомогательные методы для ввода (с защитой от дурака)
    int inputInt(const std::string& prompt, int minVal = 0, int maxVal = 999999) const;
    std::string inputString(const std::string& prompt) const;
    Recipe inputRecipeData() const; 
};