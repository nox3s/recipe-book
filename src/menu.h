#pragma once

#include <optional>
#include "recipe_book.h"

class Menu {
public:
    // Конструктор принимает ссылку на книгу рецептов
    explicit Menu(CookBook& book);

    // Главный цикл программы
    void run();

private:
    CookBook& book_;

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
    int inputInt(const std::string& prompt, int minVal = 0, int maxVal = recipe_limits::MAX_ID) const;
    double inputDouble(const std::string& prompt) const;
    std::string inputString(const std::string& prompt) const;
    std::string inputRequiredString(
        const std::string& prompt
    ) const;
    bool inputYesNo(const std::string& prompt) const;
    std::optional<Recipe> inputRecipeData() const;  
    // Ввод строки с возможностью оставить старое значение (Enter = пропустить)
    std::string inputStringOptional(const std::string& prompt, const std::string& currentValue) const;
    // Ввод числа с возможностью оставить старое значение
    int inputIntOptional(const std::string& prompt, int currentValue, int maxVal) const;

    // функция выбора рецепта из списка с пагинацией
    // Возвращает ID выбранного рецепта или 0, если пользователь отменил выбор
    int selectRecipeFromList(const std::vector<Recipe>& list, const std::string& actionName) const;
};