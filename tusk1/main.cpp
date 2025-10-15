#include <iostream>
#include <locale>
#include <codecvt>      // для конвертации string → wstring
#include <stdexcept>
#include "modeAlphaCipher.h"
using namespace std;

// Проверка, чтобы строка состояла только из русских прописных букв
bool isValid(const wstring& s) {
    for (auto c : s) {
        if (c < L'А' || c > L'Я')
            return false;
    }
    return true;
}

// Конвертер из std::string (UTF-8) → std::wstring
wstring s2ws(const string& str) {
    wstring_convert<codecvt_utf8<wchar_t>> conv;
    return conv.from_bytes(str);
}

int main(int argc, char **argv) {
    locale::global(locale("ru_RU.UTF-8"));
    wcout.imbue(locale("ru_RU.UTF-8"));
    wcin.imbue(locale("ru_RU.UTF-8"));

    try {
        wstring key;
        wstring text;
        unsigned op;

        wcout << L"Шифр готов. Введите ключ: ";
        wcin >> key;

        if (!isValid(key)) {
            throw invalid_argument("Ключ содержит недопустимые символы");
        }

        modAlphaCipher cipher(key);
        wcout << L"Ключ принят\n";

        do {
            wcout << L"\nВыберите действие (0 - выход, 1 - зашифровать, 2 - расшифровать): ";
            wcin >> op;

            if (op == 0)
                break;

            if (op > 2) {
                wcout << L"Ошибка: недопустимая операция\n";
                continue;
            }

            wcout << L"Введите текст: ";
            wcin >> text;

            try {
                if (op == 1) {
                    wcout << L"Зашифрованный текст: " << cipher.encrypt(text) << endl;
                } else {
                    wcout << L"Расшифрованный текст: " << cipher.decrypt(text) << endl;
                }
            } catch (const invalid_argument& e) {
                wcerr << L"Ошибка при обработке текста: " << s2ws(e.what()) << endl;
            }

        } while (true);

    } catch (const invalid_argument& e) {
        wcerr << L"Ошибка: " << s2ws(e.what()) << endl;
        return 1;
    } catch (...) {
        wcerr << L"Неизвестная ошибка\n";
        return 2;
    }

    return 0;
}
