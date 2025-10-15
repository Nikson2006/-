#pragma once
#include <string>
#include <vector>
#include <stdexcept> // для invalid_argument

class modeBetaCipher {
private:
    unsigned cols; // количество столбцов таблицы

public:
    modeBetaCipher(unsigned key);                   // конструктор
    std::wstring encrypt(const std::wstring& text); // шифрование
    std::wstring decrypt(const std::wstring& text); // расшифровка
};
