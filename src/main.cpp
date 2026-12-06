#include <iostream>
#include <cstdlib>
#include "recipe_book.h"
#include "menu.h"

#ifdef _WIN32
#define _HAS_STD_BYTE 0
#include <windows.h>
#endif

using namespace std;

int main() {
#ifdef _WIN32
    system("chcp 65001 > nul"); // принудительно включает кодировку UTF-8 в консоли Windows
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    try {
        // 1. Создаем книгу (файл будет создан в папке data)
        RecipeBook book("data/recipes.json");
        
        // 2. Загружаем данные с диска
        book.load();

        // 3. Запускаем меню
        Menu menu(book);
        menu.run();
        cout << "До свидания!\n";

    } catch (const exception& e) {
        cerr << "Критическая ошибка: " << e.what() << "\n";
        return 1;
    }

    return 0;
}