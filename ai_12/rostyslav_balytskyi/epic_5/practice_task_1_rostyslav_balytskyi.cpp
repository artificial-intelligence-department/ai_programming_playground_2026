//Редактор текстового повідомлення, "the old cat and the young cat met 2 dogs near the river."
#include <iostream>
#include <cstring>
#include <cctype>
#include <cstdio>
#include <string>

using namespace std;

const int MAX_TEXT_LEN = 256; // 255 символів + '\0'
const int MAX_WORD_LEN = 32;  // 31 символ + '\0'

// Очищення буфера вводу до символу нового рядка
void clearInputBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

// Перевірка, чи складається слово лише з латинських літер та цифр
bool isValidWord(const char *word) {
    if (word == nullptr || word[0] == '\0') {
        return false;
    }
    for (int i = 0; word[i] != '\0'; i++) {
        unsigned char ch = (unsigned char)word[i];
        bool isLatinLetter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool isAsciiDigit = isdigit(ch) != 0;
        if (!isLatinLetter && !isAsciiDigit) {
            return false;
        }
    }
    return true;
}

// Перевірка коректності всього тексту
bool isValidText(const char *text) {
    int len = (int)strlen(text);
    // Текст має містити хоча б 1 слово та крапку в кінці (мінімум 2 символи: "a.")
    if (len < 2 || len > 255) {
        return false;
    }
    if (text[len - 1] != '.') {
        return false;
    }

    bool hasWordChar = false;
    // Перевіряємо всі символи до завершальної крапки
    for (int i = 0; i < len - 1; i++) {
        unsigned char ch = (unsigned char)text[i];
        bool isLatinLetter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool isAsciiDigit = isdigit(ch) != 0;
        bool isSpaceChar = (ch == ' ');

        if (isLatinLetter || isAsciiDigit) {
            hasWordChar = true;
        } else if (!isSpaceChar) {
            // Заборонені табуляції, розділові знаки, кирилиця тощо
            return false;
        }
    }

    return hasWordChar;
}

// Звільнення пам'яті динамічного масиву слів
void freeWords(char **&words, int &count) {
    if (words != nullptr) {
        for (int i = 0; i < count; i++) {
            delete[] words[i];
        }
        delete[] words;
        words = nullptr;
    }
    count = 0;
}

// Розбиття тексту на окремі слова у динамічній пам'яті
char **splitWords(const char *text, int &count) {
    count = 0;
    char buf[MAX_TEXT_LEN];
    strcpy(buf, text);

    int len = (int)strlen(buf);
    if (len > 0 && buf[len - 1] == '.') {
        buf[len - 1] = '\0'; // Відкидаємо завершальну крапку
    }

    // Максимальна кількість слів у рядку з 255 символів — 128
    char **words = new char*[128];

    char *token = strtok(buf, " ");
    while (token != nullptr) {
        words[count] = new char[strlen(token) + 1];
        strcpy(words[count], token);
        count++;
        token = strtok(nullptr, " ");
    }

    return words;
}

// Підрахунок літер, цифр, пробілів
void countChars(const char *text, int &letters, int &digits, int &spaces) {
    letters = 0;
    digits = 0;
    spaces = 0;

    const char *ptr = text;
    while (*ptr != '\0') {
        unsigned char ch = (unsigned char)(*ptr);
        if (isalpha(ch)) {
            letters++;
        } else if (isdigit(ch)) {
            digits++;
        } else if (ch == ' ') {
            spaces++;
        }
        ptr++;
    }
}

// Пункт 1: Показати текст і статистику
void showTextAndStats(const char *text, int wordCount) {
    int totalChars = (int)strlen(text);
    int letters = 0;
    int digits = 0;
    int spaces = 0;

    countChars(text, letters, digits, spaces);

    double lettersPct = 0.0;
    double digitsPct = 0.0;
    double spacesPct = 0.0;

    if (totalChars > 0) {
        lettersPct = letters * 100.0 / totalChars;
        digitsPct = digits * 100.0 / totalChars;
        spacesPct = spaces * 100.0 / totalChars;
    }

    printf("Текст:\t\"%s\"\n", text);
    printf("Символів:\t%d\n", totalChars);
    printf("Слів:\t\t%d\n", wordCount);
    printf("Літер:\t\t%d (%5.1f%%)\n", letters, lettersPct);
    printf("Цифр:\t\t%d (%5.1f%%)\n", digits, digitsPct);
    printf("Пробілів:\t%d (%5.1f%%)\n", spaces, spacesPct);
}

// Пункт 2: Таблиця слів та аналіз
void showWordsTable(char **words, int count) {
    if (count == 0) {
        printf("Слів немає.\n");
        return;
    }

    printf("+----+-----------------+-------+\n");
    printf("| %-2s | %-15s | %5s |\n", "N", "Слово", "Довж.");
    printf("+----+-----------------+-------+\n");

    int longestIdx = 0;
    int shortestIdx = 0;
    int totalWordLen = 0;

    for (int i = 0; i < count; i++) {
        int len = (int)strlen(words[i]);
        printf("| %2d | %-15s | %5d |\n", i + 1, words[i], len);

        if (len > (int)strlen(words[longestIdx])) {
            longestIdx = i;
        }
        if (len < (int)strlen(words[shortestIdx])) {
            shortestIdx = i;
        }
        totalWordLen += len;
    }

    printf("+----+-----------------+-------+\n");

    double avgLen = (double)totalWordLen / count;
    printf("Найдовше слово: %s (%d)\n", words[longestIdx], (int)strlen(words[longestIdx]));
    printf("Найкоротше слово: %s (%d)\n", words[shortestIdx], (int)strlen(words[shortestIdx]));
    printf("Середня довжина: %.2f\n", avgLen);

    // Копіює лише масив вказівників для сортування, щоб не змінити оригінальний порядок у words
    char **sorted = new char*[count];
    for (int i = 0; i < count; i++) {
        sorted[i] = words[i];
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (strcmp(sorted[j], sorted[j + 1]) > 0) {
                char *temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    printf("За абеткою:");
    for (int i = 0; i < count; i++) {
        printf(" %s", sorted[i]);
    }
    printf("\n");

    // Пошук найчастішого слова у відсортованому масиві (однакові слова стоять поруч)
    char *mostFrequentWord = sorted[0];
    int maxFreq = 1;
    int currentFreq = 1;

    for (int i = 1; i < count; i++) {
        if (strcmp(sorted[i], sorted[i - 1]) == 0) {
            currentFreq++;
            if (currentFreq > maxFreq) {
                maxFreq = currentFreq;
                mostFrequentWord = sorted[i];
            }
        } else {
            currentFreq = 1;
        }
    }

    printf("Найчастіше слово: %s (%d)\n", mostFrequentWord, maxFreq);

    delete[] sorted;
}

// Безпечне зчитування одного слова через scanf з перевіркою переповнення
bool readSingleWord(const char *prompt, char *buffer) {
    printf("%s", prompt);
    if (scanf("%31s", buffer) != 1) {
        clearInputBuffer();
        return false;
    }

    // Перевіряє, чи не ввів користувач слово довше 31 символа або ще щось у цьому рядку
    int nextCh = getchar();
    if (nextCh != '\n' && nextCh != EOF) {
        // Якщо одразу йде непробільний символ — слово було довшим за 31 символ
        if (nextCh != ' ' && nextCh != '\t') {
            clearInputBuffer();
            printf("Помилка: слово не може перевищувати 31 символ.\n");
            return false;
        }
        clearInputBuffer();
    }
    return true;
}

// Пункт 3: Замінити слово
void replaceWordInText(char *text, char **&words, int &count) {
    char fromBuf[MAX_WORD_LEN];
    char toBuf[MAX_WORD_LEN];

    if (!readSingleWord("Замінити слово: ", fromBuf)) {
        return;
    }
    if (!isValidWord(fromBuf)) {
        printf("Помилка: шукане слово має складатися лише з латинських літер і цифр.\n");
        return;
    }

    if (!readSingleWord("На слово: ", toBuf)) {
        return;
    }
    if (!isValidWord(toBuf)) {
        printf("Помилка: нове слово має складатися лише з латинських літер і цифр.\n");
        return;
    }

    string strText = text;
    string strFrom = fromBuf;
    string strTo = toBuf;

    int replacements = 0;
    size_t pos = 0;

    while ((pos = strText.find(strFrom, pos)) != string::npos) {
        // Перевіряє межі цілого слова (зліва початок або пробіл, справа пробіл або завершальна крапка)
        bool leftOk = (pos == 0) || (strText[pos - 1] == ' ');
        size_t afterPos = pos + strFrom.length();
        bool rightOk = (afterPos < strText.length()) && (strText[afterPos] == ' ' || strText[afterPos] == '.');

        if (leftOk && rightOk) {
            strText.replace(pos, strFrom.length(), strTo);
            replacements++;
            pos += strTo.length();
        } else {
            pos += 1;
        }
    }

    if (strText.length() > 255) {
        printf("Помилка: після заміни довжина тексту перевищить 255 символів. Текст не змінено.\n");
        return;
    }

    printf("Замін виконано: %d\n", replacements);
    printf("Було:  \"%s\"\n", text);

    strcpy(text, strText.c_str());

    printf("Стало: \"%s\"\n", text);
    printf("Нова довжина: %d\n", (int)strlen(text));

    // Оновлює динамічний масив слів відповідно до нового тексту
    freeWords(words, count);
    words = splitWords(text, count);
}

// Пункт 4: Порівняти два слова
void compareTwoWords() {
    char aBuf[MAX_WORD_LEN];
    char bBuf[MAX_WORD_LEN];

    if (!readSingleWord("Перше слово: ", aBuf)) {
        return;
    }
    if (!isValidWord(aBuf)) {
        printf("Помилка: слово має складатися лише з латинських літер і цифр.\n");
        return;
    }

    if (!readSingleWord("Друге слово: ", bBuf)) {
        return;
    }
    if (!isValidWord(bBuf)) {
        printf("Помилка: слово має складатися лише з латинських літер і цифр.\n");
        return;
    }

    int cmp = strcmp(aBuf, bBuf);
    if (cmp < 0) {
        printf("strcmp: -1 -> перше слово менше\n");
    } else if (cmp > 0) {
        printf("strcmp: 1 -> перше слово більше\n");
    } else {
        printf("strcmp: 0 -> слова однакові\n");
    }

    string s1 = aBuf;
    string s2 = bBuf;

    if (s1 == s2) {
        printf("Рівні (==): так\n");
    } else {
        printf("Рівні (==): ні\n");
    }

    // Порівняння без урахування регістру
    bool equalIgnoreCase = (s1.length() == s2.length());
    if (equalIgnoreCase) {
        for (size_t i = 0; i < s1.length(); i++) {
            if (tolower((unsigned char)s1[i]) != tolower((unsigned char)s2[i])) {
                equalIgnoreCase = false;
                break;
            }
        }
    }

    if (equalIgnoreCase) {
        printf("Рівні без урахування регістру: так\n");
    } else {
        printf("Рівні без урахування регістру: ні\n");
    }

    printf("Довжини: %d і %d\n", (int)s1.length(), (int)s2.length());

    string joined = s1 + " & " + s2;
    printf("Конкатенація: \"%s\" (%d)\n", joined.c_str(), (int)joined.length());
}

// Пункт 5: Інформація про символ
void analyzeCharacter(const char *text) {
    char c;
    printf("Введіть символ: ");
    if (scanf(" %c", &c) != 1) {
        clearInputBuffer();
        printf("Помилка введення символу.\n");
        return;
    }
    clearInputBuffer();

    unsigned char uc = (unsigned char)c;

    printf("Символ: '%c'\n", c);
    printf("Код: %d (hex 0x%02x, oct 0%o, bin ", (int)uc, (int)uc, (int)uc);

    // Порозрядне виведення 8 бітів за допомогою побітового зсуву
    for (int bit = 7; bit >= 0; bit--) {
        printf("%d", (uc >> bit) & 1);
    }
    printf(")\n");

    if (isupper(uc)) {
        printf("Тип: велика літера\n");
        char otherCase = (char)(uc + 32);
        printf("Інший регістр: '%c'\n", otherCase);
    } else if (islower(uc)) {
        printf("Тип: мала літера\n");
        char otherCase = (char)(uc - 32);
        printf("Інший регістр: '%c'\n", otherCase);
    } else if (isdigit(uc)) {
        printf("Тип: цифра\n");
    } else if (isspace(uc)) {
        printf("Тип: пробільний символ\n");
    } else {
        printf("Тип: інший символ\n");
    }

    char nextChar = (char)(uc + 1);
    if (isprint((unsigned char)nextChar)) {
        printf("Наступний символ: '%c'\n", nextChar);
    } else {
        printf("Наступний символ: недрукований (код %d)\n", (int)(unsigned char)nextChar);
    }

    int occurrences = 0;
    int firstPos = -1;
    const char *found = strchr(text, c);

    if (found != nullptr) {
        firstPos = (int)(found - text) + 1; // Нумерація з одиниці
        while (found != nullptr) {
            occurrences++;
            found = strchr(found + 1, c);
        }
        printf("Входжень у тексті: %d, перше на позиції %d\n", occurrences, firstPos);
    } else {
        printf("У тексті не зустрічається.\n");
    }
}

// Пункт 6: Ввести нове речення по словах через cin >>
void inputNewSentence(char *text, char **&words, int &count) {
    printf("Введіть речення (крапка після останнього слова):\n");

    string word;
    string newSentence = "";
    int readWords = 0;
    bool hasError = false;
    bool endsWithDot = false;

    while (cin >> word) {
        if (word.back() == '.') {
            endsWithDot = true;
            word.pop_back(); // Забирає крапку для перевірки самого слова

            // Якщо користувач ввів лише "." як окреме слово (наприклад: "hello .")
            if (word.empty()) {
                if (readWords == 0) {
                    hasError = true;
                }
                break;
            }
        }

        // Перевіряє слово на допустимість символів (латинські літери та цифри)
        if (!isValidWord(word.c_str())) {
            hasError = true;
        }

        if (!hasError) {
            if (readWords > 0) {
                newSentence += " ";
            }
            newSentence += word;
            readWords++;
        }

        if (endsWithDot) {
            break;
        }
    }

    // Очищає залишок рядка після крапки у буфері, щоб не зламати наступний scanf
    clearInputBuffer();

    if (hasError || !endsWithDot || readWords == 0) {
        printf("Помилка: речення має складатися з латинських літер, цифр і пробілів та завершуватися крапкою.\n");
        return;
    }

    newSentence += ".";

    if (newSentence.length() > 255 || !isValidText(newSentence.c_str())) {
        printf("Помилка: речення перевищує 255 символів або має некоректний формат. Текст не змінено.\n");
        return;
    }

    strcpy(text, newSentence.c_str());

    freeWords(words, count);
    words = splitWords(text, count);

    printf("Прочитано слів: %d\n", readWords);
    printf("Новий текст: \"%s\"\n", text);
    printf("Довжина: %d\n", (int)strlen(text));
}

// Виведення меню
void printMenu() {
    printf("\n--- Меню ---\n");
    printf("1. Показати текст і статистику\n");
    printf("2. Таблиця слів\n");
    printf("3. Замінити слово\n");
    printf("4. Порівняти два слова\n");
    printf("5. Інформація про символ\n");
    printf("6. Ввести нове речення\n");
    printf("0. Вийти\n");
}

int main() {
    char text[MAX_TEXT_LEN];

    printf("Введіть текст (до 255 символів, крапка в кінці):\n");
    if (fgets(text, sizeof(text), stdin) == nullptr) {
        printf("Помилка зчитування тексту.\n");
        return 1;
    }

    // Перевіряє, чи не ввів користувач рядок довший за 255 символів (тоді '\n' не потрапив у буфер)
    if (strchr(text, '\n') == nullptr) {
        clearInputBuffer();
        printf("Помилка: текст перевищує 255 символів.\n");
        return 1;
    }

    // Прибирає символ нового рядка '\n'
    text[strcspn(text, "\n")] = '\0';

    if (!isValidText(text)) {
        printf("Помилка: текст має складатися з латинських літер, цифр і пробілів та завершуватися крапкою.\n");
        return 1;
    }

    int wordCount = 0;
    char **words = splitWords(text, wordCount);

    int choice = -1;
    while (true) {
        printMenu();
        printf("Ваш вибір: ");

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Помилка: введіть номер пункту меню.\n");
            continue;
        }
        clearInputBuffer();

        if (choice == 0) {
            break;
        }

        switch (choice) {
            case 1:
                showTextAndStats(text, wordCount);
                break;
            case 2:
                showWordsTable(words, wordCount);
                break;
            case 3:
                replaceWordInText(text, words, wordCount);
                break;
            case 4:
                compareTwoWords();
                break;
            case 5:
                analyzeCharacter(text);
                break;
            case 6:
                inputNewSentence(text, words, wordCount);
                break;
            default:
                printf("Помилка: пункту %d немає в меню.\n", choice);
                break;
        }
    }

    freeWords(words, wordCount);
    printf("Роботу завершено.\n");
    return 0;
}