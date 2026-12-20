// Лабораторна робота № 6.
#include <iostream>
#include <string>
#include <cctype>

using namespace std;

const size_t MAX_LEN = 255;   // максимальна довжина тексту

// Типи слів
const int BAD = 0;            // у слові є недопустимий символ
const int ONLY_DIGITS = 1;    // слово складається лише з цифр
const int ONLY_LETTERS = 2;   // слово складається лише з букв
const int MIXED = 3;          // слово містить і букви, і цифри

// Визначає тип слова w
int wordType(const string &w) {
    bool hasDigit = false, hasLetter = false;
    for (size_t i = 0; i < w.length(); i++) {
        unsigned char u = (unsigned char)w[i];
        if (isdigit(u))
            hasDigit = true;
        else if (isalpha(u))
            hasLetter = true;
        else
            return BAD;                  // недопустимий символ
    }
    if (hasDigit && !hasLetter) return ONLY_DIGITS;
    if (hasLetter && !hasDigit) return ONLY_LETTERS;
    return MIXED;
}

// Виділяє з рядка s наступне слово, починаючи з позиції pos.
// Пропускає пробіли; повертає false, якщо слів більше немає.
bool nextWord(const string &s, size_t &pos, string &word) {
    while (pos < s.length() && s[pos] == ' ')
        pos++;
    if (pos >= s.length())
        return false;
    size_t start = pos;
    while (pos < s.length() && s[pos] != ' ')
        pos++;
    word = s.substr(start, pos - start);
    return true;
}

// Перевіряє, що всі слова рядка s допустимі і що слово є хоча б одне.
// Повертає кількість слів або 0, якщо рядок некоректний.
int checkWords(const string &s) {
    size_t pos = 0;
    string word;
    int count = 0;
    while (nextWord(s, pos, word)) {
        if (wordType(word) == BAD)
            return 0;
        count++;
    }
    return count;
}

// Дописує до result усі слова s заданого типу type (через пробіл)
void appendWords(const string &s, int type, string &result) {
    size_t pos = 0;
    string word;
    while (nextWord(s, pos, word)) {
        if (wordType(word) == type) {
            if (!result.empty())
                result += ' ';           // роздільник між словами
            result += word;
        }
    }
}

// Перетворює рядок s: спочатку цифрові слова, потім буквені, потім змішані
string transform(const string &s) {
    string result;
    appendWords(s, ONLY_DIGITS, result);
    appendWords(s, ONLY_LETTERS, result);
    appendWords(s, MIXED, result);
    return result;
}

int main() {
    string s;

    cout << "Введіть текст (до 255 символів, крапка в кінці):" << endl;
    if (!getline(cin, s)) {
        cout << "Помилка: текст не введено." << endl;
        return 1;
    }

    if (!s.empty() && s[s.length() - 1] == '\r')   // символ '\r' з Windows-рядків
        s.erase(s.length() - 1);

    if (s.length() > MAX_LEN) {
        cout << "Помилка: текст довший за 255 символів." << endl;
        return 1;
    }

    if (s.empty() || s[s.length() - 1] != '.') {
        cout << "Помилка: текст має закінчуватися крапкою." << endl;
        return 1;
    }
    s.erase(s.length() - 1);             // відкидаємо крапку на час обробки

    if (checkWords(s) == 0) {
        cout << "Помилка: текст має містити хоча б одне слово лише з букв і цифр." << endl;
        return 1;
    }

    string result = transform(s);

    cout << "Вхідний текст:  " << s << "." << endl;
    cout << "Вихідний текст: " << result << "." << endl;
    return 0;
}