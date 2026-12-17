#pragma once

#include <string>
#include <algorithm>
#include <cctype>
#include <vector>
#include <sstream>
#include <cstdlib>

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
                    s[i + 1] = static_cast<char>(next + 0x20);
                    ++i;
                } else if (next >= 0xA0 && next <= 0xAF) {
                    // Р-Я -> р-я
                    s[i] = static_cast<char>(0xD1);
                    s[i + 1] = static_cast<char>(next - 0x20);
                    ++i;
                } else if (next == 0x81) {
                    // Ё -> ё
                    s[i] = static_cast<char>(0xD1);
                    s[i + 1] = static_cast<char>(0x91);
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

    // Делает первую букву строки заглавной
    inline std::string capitalize(std::string s) {
        if (s.empty()) return s;
        unsigned char c = s[0];
        if (c >= 'a' && c <= 'z') {
            // Английские буквы
            s[0] = static_cast<char>(c - 32);
        } else if (c == 0xD0 && s.length() >= 2) {
            // Русские строчные а-п
            unsigned char next = s[1];
            if (next >= 0xB0 && next <= 0xBF) {
                s[1] = static_cast<char>(next - 0x20);
            }
        } else if (c == 0xD1 && s.length() >= 2) {
            // Русские строчные р-я
            unsigned char next = s[1];
            if (next >= 0x80 && next <= 0x8F) {
                s[0] = static_cast<char>(0xD0);
                s[1] = static_cast<char>(next + 0x20);
            } else if (next == 0x91) { // Буква 'ё'
                s[0] = static_cast<char>(0xD0);
                s[1] = static_cast<char>(0x81); // Превращаем в 'Ё'
            }
        }
        return s;
    }

    // Очистка консоли (работает на Windows и Linux/Mac)
    inline void clearScreen() {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

    // Считает реальное количество букв в строке UTF-8 (а не байт)
    inline size_t utf8_length(const std::string& s) {
        size_t len = 0;
        for (size_t i = 0; i < s.length(); ++i) {
            // Считаем только первый байт символа UTF-8
            if ((s[i] & 0xC0) != 0x80) {
                len++;
            }
        }
        return len;
    }

    // Добавляет пробелы справа, чтобы строка стала нужной длины (в буквах)
    inline std::string padRight(const std::string& s, size_t width) {
        size_t len = utf8_length(s);
        if (len >= width) return s;
        return s + std::string(width - len, ' ');
    }
}