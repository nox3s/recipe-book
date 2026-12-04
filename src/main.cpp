#include <iostream>
#include "models.h"
#include "utils.h" 

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std; 

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    cout << "--- Testing utils ---\n";

    // 1. Тест trim
    string text = "   Привет, мир!   ";
    cout << "Before trim: [" << text << "]\n";
    cout << "After trim:  [" << utils::trim(text) << "]\n\n";

    // 2. Тест toLower
    string upper = "Омлет С Сыром";
    cout << "To lower: " << utils::toLower(upper) << "\n\n";

    // 3. Тест containsCaseInsensitive
    string recipeName = "Борщ с пампушками";
    string query = "борщ";
    if (utils::containsCaseInsensitive(recipeName, query)) {
        cout << "Found '" << query << "' in '" << recipeName << "'\n\n";
    }

    // 4. Тест split (разделение тегов)
    string tagsStr = "быстро, сытно , обед";
    vector<string> tags = utils::split(tagsStr, ',');
    cout << "Tags (" << tags.size() << "):\n";
    for (const auto& t : tags) {
        cout << " - [" << t << "]\n";
    }

    return 0;
}