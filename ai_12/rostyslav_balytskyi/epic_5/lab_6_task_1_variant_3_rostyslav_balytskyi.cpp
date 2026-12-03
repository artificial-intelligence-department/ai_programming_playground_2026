//lab_6_v_3_ вивід слів, які містять рівно одну цифру,, hello world1 test22 code9 Cpp2026 a1b.
#include <iostream>
#include <cstring>
#include <cctype>
#include <cstdio>

using namespace std;

// Функція розбиття рядка на масив слів у динамічній пам'яті (за матеріалами лекції)
char** splitWords(char* buf, int& count) {
    char** words = new char*[128];
    count = 0;

    // Роздільники: пробіл та крапка (щоб відкинути крапку в кінці речення)
    char* t = strtok(buf, " .");
    while (t != NULL) {
        words[count] = new char[strlen(t) + 1];
        strcpy(words[count], t);
        count++;
        t = strtok(NULL, " .");
    }
    return words;
}

// Функція перевірки, чи містить слово рівно одну цифру
bool hasOneDigit(const char* word) {
    int digitCount = 0;
    for (int i = 0; word[i] != '\0'; i++) {
        // Приводимо до unsigned char, щоб isdigit не зламався на кирилиці
        if (isdigit((unsigned char)word[i])) {
            digitCount++;
        }
    }
    return digitCount == 1;
}

int main() {
    char text[256]; // 255 символів + 1 байт для '\0'

    cout << "Введіть текст (до 255 символів, в кінці крапка):" << endl;

    // Зчитуємо рядок разом із пробілами
    if (fgets(text, sizeof(text), stdin) == NULL) {
        return 1;
    }

    // Видаляємо символ переходу на новий рядок '\n', який додає fgets
    text[strcspn(text, "\n")] = '\0';

    int wordCount = 0;
    char** words = splitWords(text, wordCount);

    cout << endl << "Слова, які містять по одній цифрі:" << endl;
    bool found = false;

    for (int i = 0; i < wordCount; i++) {
        if (hasOneDigit(words[i])) {
            cout << words[i] << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "Таких слів не знайдено." << endl;
    }

    // Звільняємо виділену динамічну пам'ять у зворотному порядку
    for (int i = 0; i < wordCount; i++) {
        delete[] words[i];
    }
    delete[] words;

    return 0;
}