#pragma once

#include <string>
#include <algorithm>
#include <cctype>
#include <vector>
#include <sstream>

namespace utils {

    // Удаляет пробелы (и \r, \n) в начале и в конце строки
    inline std::string trim(const std::string& s) {
        if (s.empty()) return s;
        
        size_t first = s.find_first_not_of(" \t\n\r");
        if (first == std::string::npos) return ""; // строка состоит только из пробелов
        
        size_t last = s.find_last_not_of(" \t\n\r");
        return s.substr(first, (last - first + 1));
    }

    // перевод строки в нижний регистр (для регистронезависимого поиска)
    inline std::string toLower(std::string s) {
        for (size_t i = 0; i < s.length(); ++i) {
            unsigned char c = s[i];
            if (c <= 127) {
                // Английские буквы (ASCII)
                s[i] = static_cast<char>(std::tolower(c));
            } else if (c == 0xD0 && i + 1 < s.length()) {
                // Русские буквы (UTF-8 начинается с байта 0xD0)
                unsigned char next = s[i + 1];
                if (next >= 0x90 && next <= 0x9F) {
                    // А-П -> а-п
                    s[i + 1] = next + 0x20;
                    ++i;
                } else if (next >= 0xA0 && next <= 0xAF) {
                    // Р-Я -> р-я
                    s[i] = 0xD1;
                    s[i + 1] = next - 0x20;
                    ++i;
                } else if (next == 0x81) {
                    // Ё -> ё
                    s[i] = 0xD1;
                    s[i + 1] = 0x91;
                    ++i;
                }
            }
        }
        //заменяет все буквы ё на е, чтобы поиск был более удобным
        size_t pos = 0;
        while ((pos = s.find("\xD1\x91", pos)) != std::string::npos) {
            s.replace(pos, 2, "\xD0\xB5"); // Заменяем 2 байта 'ё' на 2 байта 'е'
            pos += 2;
        }
        return s;
    }

    // проверка содержит ли строка haystack подстроку needle без учета регистра
    inline bool containsCaseInsensitive(const std::string& haystack, const std::string& needle) {
        return toLower(haystack).find(toLower(needle)) != std::string::npos;
    }

    // разбитие строки по разделителю (н-р: теги через запятую)
    inline std::vector<std::string> split(const std::string& s, char delim) {
        std::vector<std::string> result;
        std::stringstream ss(s);
        std::string item;
        while (std::getline(ss, item, delim)) {
            std::string cleaned = trim(item);
            if (!cleaned.empty()) {
                result.push_back(cleaned);
            }
        }
        return result;
    }
}