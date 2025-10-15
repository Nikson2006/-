#include <iostream>
#include <locale>
#include <limits>
#include <codecvt>
#include <stdexcept>
#include "modeBetaCipher.h"
using namespace std;

// Проверка: строка должна содержать только заглавные русские буквы
bool isValid(const wstring& s) {
    for (auto c : s) {
        if (c < L'А' || c > L'Я')  // при желании можно добавить L'Ё'
            return false;
    }
    return true;
}

// Конвертация std::string → std::wstring
wstring s2ws(const string& str) {
    wstring_convert<codecvt_utf8<wchar_t>> conv;
    return conv.from_bytes(str);
}

int main() {
    locale::global(locale("ru_RU.UTF-8"));
    wcout.imbue(locale());
    wcin.imbue(locale());

    try {
        wcout << L"Шифр маршрутной перестановки\n";
        wcout << L"Введите ключ (количество столбцов, >=2): ";

        unsigned key;
        wcin >> key;

        modeBetaCipher cipher(key);
        wcout << L"Ключ принят\n";

        unsigned op;
        wstring text;

        do {
            wcout << L"\nВыберите операцию (0 - выход, 1 - шифрование, 2 - дешифрование): ";
            wcin >> op;

            if (op == 0)
                break;

            if (op > 2) {
                wcout << L"Ошибка: недопустимая операция\n";
                continue;
            }

            // Очистка буфера
            wcin.ignore(numeric_limits<streamsize>::max(), L'\n');

            wcout << L"Введите текст (ЗАГЛАВНЫМИ русскими буквами без пробелов): ";
            getline(wcin, text);

            try {
                if (!isValid(text))
                    throw invalid_argument("Текст содержит недопустимые символы");

                if (op == 1)
                    wcout << L"Зашифрованный текст: " << cipher.encrypt(text) << endl;
                else
                    wcout << L"Расшифрованный текст: " << cipher.decrypt(text) << endl;

            } catch (const invalid_argument& e) {
                wcerr << L"Ошибка: " << s2ws(e.what()) << endl;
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
