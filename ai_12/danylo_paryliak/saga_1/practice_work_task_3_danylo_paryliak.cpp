#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

// [Критерій 4] Цілочисельна константа: задає фіксований коефіцієнт переведення міліметрів у сантиметри.
const int MM_IN_CM = 10;

struct DictionaryData {
    int pages;
    int words_per_page;
    int letters_per_word;
    double letter_width_mm;
};

// [Критерій 13] Параметри та аргументи функції: функція приймає значення в міліметрах і переводить його в метри.
double mm_to_meters_rounded(double mm) {
    return round((mm / 1000.0) * 100.0) / 100.0;
}

int main() {
    
    double r1, r2;

    int pages = 948;

    cout << "Обчислення опору електричного ланцюга\n";
    cout << "при послідовному з'єднанні елементів.\n";
    cout << "Введіть початкові дані:\n";

    cout << "Величина першого опору (Ом) > ";
    cin >> r1;

    cout << "Величина другого опору (Ом) > ";
    cin >> r2;

    double r_total = r1 + r2;

    if (r1 < 0.0 || r2 < 0.0) {
        cout << "Увага: введено від'ємне значення опору.\n";
    }

    cout << fixed << setprecision(2);
    cout << "Опір ланцюга: " << r_total << " Ом\n\n";

    // [Критерій 6] Одновимірний масив: зберігає кількість слів на сторінці та кількість літер у слові.
    int word_params[2] = {30, 5};

    DictionaryData dict = {pages, word_params[0], word_params[1], 2.0};

    int total_words = 0;
    // [Критерій 10] Цикл for: послідовно підсумовує слова по всіх сторінках словника.
    for (int i = 0; i < dict.pages; i++) {
        total_words += dict.words_per_page;
    }

    int total_letters = total_words * dict.letters_per_word;
    double total_length_mm = total_letters * dict.letter_width_mm;

    cout << "Кількість дарнаських слів у словнику: " << total_words << '\n';
    cout << "Довжина відрізка: " << total_length_mm << " мм ("
         << total_length_mm / MM_IN_CM << " см, "
         << mm_to_meters_rounded(total_length_mm) << " м)\n";

    return 0;
}