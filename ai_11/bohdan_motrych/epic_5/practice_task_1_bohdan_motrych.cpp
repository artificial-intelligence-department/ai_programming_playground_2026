#include <cstdio>
#include <cstring>
#include <cctype>
#include <string>
#include <iostream>
using namespace std;

// Ініціалізація констант
const int MAX_TEXT = 255;
const int TEXT_BUF = MAX_TEXT + 1;
const int MAX_WORD = 31;
const int WORD_BUF = MAX_WORD + 2; // 32 символи для виявлення надто довгого слова + '\0'
const int SYMBOL_BUF = 4;
const int MAX_MENU = 6;
const int STAT_LABEL_WIDTH = 10;
const int TABLE_WORD_WIDTH = 15;

// Відкидання залишку поточного рядка вводу.
void skipLine() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

// Перевірка, чи рядок закінчився (залишок рядка зчитується повністю)
bool restOfLineIsEmpty() {
    bool empty = true;
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (ch != ' ' && ch != '\t' && ch != '\r')
            empty = false;
    }
    return empty;
}

// Зчитування рядка через fgets. Прибирає \n та \r, виявляє надто довгий рядок.
bool readLine(char *buf, int size, bool &tooLong) {
    tooLong = false;
    if (fgets(buf, size, stdin) == nullptr) {
        buf[0] = '\0';
        return false;
    }

    int len = (int)strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[--len] = '\0';
    } else if (len == size - 1) {
        // буфер заповнено: рядок або має рівно таку довжину, або довший
        int next = getchar();
        if (next != '\n' && next != EOF) {
            if (next != '\r')
                tooLong = true;
            skipLine();
        }
    }
    if (len > 0 && buf[len - 1] == '\r')
        buf[--len] = '\0';
    return true;
}

// Кількість символів у UTF-8 рядку (printf рахує байти, а не символи)
int visibleLength(const char *s) {
    int n = 0;
    for (const char *p = s; *p != '\0'; p++)
        if ((*p & 0xC0) != 0x80)
            n++;
    return n;
}

// Виведення рядка, доповненого пробілами праворуч до заданої ширини
void printPadded(const char *s, int width) {
    int pad = width - visibleLength(s);
    if (pad < 0)
        pad = 0;
    printf("%s%*s", s, pad, "");
}

// Слово складається лише з латинських літер і цифр
bool isValidWord(const char *word) {
    if (*word == '\0')
        return false;
    for (const char *p = word; *p != '\0'; p++)
        if (!isalnum((unsigned char)*p))
            return false;
    return true;
}

// Текст коректний: хоча б одне слово, лише літери, цифри й пробіли, в кінці крапка
bool isValidText(const char *text) {
    int length = (int)strlen(text);
    if (length < 2 || text[length - 1] != '.')
        return false;

    bool hasWord = false;
    for (const char *p = text; p < text + length - 1; p++) {
        if (isalnum((unsigned char)*p))
            hasWord = true;
        else if (*p != ' ')
            return false;
    }
    return hasWord;
}

// Підрахунок літер, цифр і пробілів (обхід вказівником)
void countChars(const char *text, int &letters, int &digits, int &spaces) {
    letters = 0;
    digits = 0;
    spaces = 0;
    for (const char *p = text; *p != '\0'; p++) {
        if (isalpha((unsigned char)*p))
            letters++;
        else if (isdigit((unsigned char)*p))
            digits++;
        else if (*p == ' ')
            spaces++;
    }
}

// Розбиття тексту на слова у динамічний масив рядків
char **splitWords(const char *text, int &count) {
    count = 0;
    if (strlen(text) >= TEXT_BUF)
        return nullptr;

    // strtok змінює рядок, тому працюємо з копіями
    char copy[TEXT_BUF];
    char backup[TEXT_BUF];
    strcpy(copy, text);

    char *dot = strchr(copy, '.');
    if (dot != nullptr)
        *dot = '\0';
    strcpy(backup, copy);

    for (char *token = strtok(copy, " "); token != nullptr; token = strtok(nullptr, " "))
        count++;

    char **words = new char *[count];
    int i = 0;
    for (char *token = strtok(backup, " "); token != nullptr; token = strtok(nullptr, " ")) {
        words[i] = new char[strlen(token) + 1];
        strcpy(words[i], token);
        i++;
    }
    return words;
}

// Звільнення пам'яті масиву слів
void freeWords(char **&words, int &count) {
    if (words != nullptr) {
        for (int i = 0; i < count; i++) {
            delete[] words[i];
            words[i] = nullptr;
        }
        delete[] words;
        words = nullptr;
    }
    count = 0;
}

// Зчитування початкового тексту (до коректного введення)
bool readText(char *text, char **&words, int &count) {
    while (true) {
        printf("Введіть текст (до 255 символів, крапка в кінці): ");

        bool tooLong = false;
        if (!readLine(text, TEXT_BUF, tooLong))
            return false;

        // пробіли в кінці рядка не вважаються частиною тексту
        int len = (int)strlen(text);
        while (len > 0 && (text[len - 1] == ' ' || text[len - 1] == '\t'))
            text[--len] = '\0';

        if (tooLong) {
            printf("Помилка: текст має містити не більше 255 символів.\n");
            continue;
        }
        if (!isValidText(text)) {
            printf("Помилка: текст має складатися з латинських літер, цифр і пробілів та завершуватися крапкою.\n");
            continue;
        }

        words = splitWords(text, count);
        return true;
    }
}

// Зчитування номера пункту меню
bool readMenuChoice(int &choice) {
    while (true) {
        printf("Ваш вибір: ");
        int result = scanf("%d", &choice);
        if (result == EOF)
            return false;

        bool lineClean = restOfLineIsEmpty();
        if (result != 1 || !lineClean) {
            printf("Помилка: введіть номер пункту меню.\n");
            continue;
        }
        if (choice < 0 || choice > MAX_MENU) {
            printf("Помилка: пункту %d немає в меню.\n", choice);
            continue;
        }
        return true;
    }
}

// Зчитування одного слова (до 31 символу) через scanf
bool readWord(const char *prompt, char *word, bool requireValid) {
    while (true) {
        printf("%s", prompt);

        char buf[WORD_BUF];
        // ширина 32 у форматі відповідає WORD_BUF - 1
        int result = scanf("%32s", buf);
        if (result != 1)
            return false;

        if ((int)strlen(buf) > MAX_WORD) {
            skipLine();
            printf("Помилка: слово має містити не більше 31 символу.\n");
            continue;
        }
        if (!restOfLineIsEmpty()) {
            printf("Помилка: введіть рівно одне слово.\n");
            continue;
        }
        if (requireValid && !isValidWord(buf)) {
            printf("Помилка: слово має складатися лише з латинських літер і цифр.\n");
            continue;
        }

        strcpy(word, buf);
        return true;
    }
}

// Зчитування одного символу ASCII
bool readSymbol(char &symbol) {
    while (true) {
        printf("Введіть символ: ");

        char line[SYMBOL_BUF];
        bool tooLong = false;
        if (!readLine(line, SYMBOL_BUF, tooLong))
            return false;

        if (!tooLong && strlen(line) == 1 && (unsigned char)line[0] < 128) {
            symbol = line[0];
            return true;
        }
        printf("Помилка: введіть рівно один символ ASCII.\n");
    }
}

// Виведення рядка статистики: підпис, число і (за потреби) частка у відсотках
void printStat(const char *label, int value, int total, bool withPercent) {
    printPadded(label, STAT_LABEL_WIDTH);
    printf("%5d", value);
    if (withPercent)
        printf(" (%5.1f%%)", 100.0 * value / total);
    printf("\n");
}

// 1. Показати текст і статистику
void showTextInfo(const char *text, int wordCount) {
    int length = (int)strlen(text);
    int letters, digits, spaces;
    countChars(text, letters, digits, spaces);

    printf("Текст:\t\"%s\"\n", text);
    printStat("Символів:", length, length, false);
    printStat("Слів:", wordCount, length, false);
    printStat("Літер:", letters, length, true);
    printStat("Цифр:", digits, length, true);
    printStat("Пробілів:", spaces, length, true);
}

// Сортування вставками: впорядковує вказівники на слова за strcmp
void sortWords(char **sorted, int count) {
    for (int i = 1; i < count; i++) {
        char *current = sorted[i];
        int j = i - 1;
        while (j >= 0 && strcmp(sorted[j], current) > 0) {
            sorted[j + 1] = sorted[j];
            j--;
        }
        sorted[j + 1] = current;
    }
}

// 2. Таблиця слів
void showWordTable(char **words, int count) {
    printf("+----+-----------------+-------+\n");
    printf("│ N  │ ");
    printPadded("Слово", TABLE_WORD_WIDTH);
    printf(" │ Довж. │\n");
    printf("+----+-----------------+-------+\n");
    for (int i = 0; i < count; i++)
        printf("│ %2d │ %-*s │ %5d │\n", i + 1, TABLE_WORD_WIDTH, words[i], (int)strlen(words[i]));
    printf("+----+-----------------+-------+\n");

    // Найдовше і найкоротше слово (перше серед однакових), середня довжина
    int longest = 0;
    int shortest = 0;
    int totalLength = 0;
    for (int i = 0; i < count; i++) {
        int len = (int)strlen(words[i]);
        totalLength += len;
        if (len > (int)strlen(words[longest]))
            longest = i;
        if (len < (int)strlen(words[shortest]))
            shortest = i;
    }
    printf("Найдовше слово: %s (%d)\n", words[longest], (int)strlen(words[longest]));
    printf("Найкоротше слово: %s (%d)\n", words[shortest], (int)strlen(words[shortest]));
    printf("Середня довжина: %.2f\n", (double)totalLength / count);

    // Слова за абеткою: сортується копія масиву вказівників, words не змінюється
    char **sorted = new char *[count];
    for (int i = 0; i < count; i++)
        sorted[i] = words[i];
    sortWords(sorted, count);

    printf("За абеткою:");
    for (int i = 0; i < count; i++)
        printf(" %s", sorted[i]);
    printf("\n");

    // Найчастіше слово: найдовша серія однакових слів (перша за абеткою)
    const char *bestWord = sorted[0];
    int bestCount = 0;
    int i = 0;
    while (i < count) {
        int j = i;
        while (j < count && strcmp(sorted[j], sorted[i]) == 0)
            j++;
        if (j - i > bestCount) {
            bestCount = j - i;
            bestWord = sorted[i];
        }
        i = j;
    }
    printf("Найчастіше слово: %s (%d)\n", bestWord, bestCount);

    // самі рядки належать масиву words, звільняється лише масив вказівників
    delete[] sorted;
    sorted = nullptr;
}

// 3. Замінити слово
void replaceWord(char *text, char **&words, int &count) {
    char from[WORD_BUF];
    char to[WORD_BUF];

    if (!readWord("Замінити слово: ", from, true))
        return;
    if (!readWord("На слово: ", to, false))
        return;

    if (!isValidWord(to)) {
        printf("Помилка: нове слово має складатися лише з латинських літер і цифр. Текст не змінено.\n");
        return;
    }

    string result = text;
    string fromStr = from;
    string toStr = to;
    int replaced = 0;

    // Замінюються лише цілі слова: межі слова - початок рядка, пробіл або крапка
    size_t pos = result.find(fromStr);
    while (pos != string::npos) {
        size_t end = pos + fromStr.length();
        bool leftOk = pos == 0 || !isalnum((unsigned char)result[pos - 1]);
        bool rightOk = end >= result.length() || !isalnum((unsigned char)result[end]);

        if (leftOk && rightOk) {
            result.replace(pos, fromStr.length(), toStr);
            replaced++;
            pos = result.find(fromStr, pos + toStr.length());
        } else {
            pos = result.find(fromStr, pos + 1);
        }
    }

    if ((int)result.length() > MAX_TEXT) {
        printf("Помилка: після заміни текст перевищить 255 символів. Текст не змінено.\n");
        return;
    }

    printf("Замін виконано: %d\n", replaced);
    printf("Було:  \"%s\"\n", text);
    strcpy(text, result.c_str());
    printf("Стало: \"%s\"\n", text);
    printf("Нова довжина: %d\n", (int)strlen(text));

    // масив слів має відповідати новому тексту
    if (replaced > 0) {
        freeWords(words, count);
        words = splitWords(text, count);
    }
}

// Порівняння двох слів без урахування регістру
bool equalIgnoreCase(const string &x, const string &y) {
    if (x.length() != y.length())
        return false;
    for (size_t i = 0; i < x.length(); i++)
        if (tolower((unsigned char)x[i]) != tolower((unsigned char)y[i]))
            return false;
    return true;
}

// 4. Порівняти два слова
void compareWords() {
    char a[WORD_BUF];
    char b[WORD_BUF];

    if (!readWord("Перше слово: ", a, true))
        return;
    if (!readWord("Друге слово: ", b, true))
        return;

    // strcmp може повертати довільні числа, тому результат зводиться до -1, 0, 1
    int cmp = strcmp(a, b);
    int sign = (cmp > 0) - (cmp < 0);
    const char *explanation = "слова однакові";
    if (sign < 0)
        explanation = "перше слово менше";
    else if (sign > 0)
        explanation = "перше слово більше";

    string first = a;
    string second = b;
    string joined = first + " & " + second;

    printf("strcmp: %d -> %s\n", sign, explanation);
    printf("Рівні (==): %s\n", first == second ? "так" : "ні");
    printf("Рівні без урахування регістру: %s\n", equalIgnoreCase(first, second) ? "так" : "ні");
    printf("Довжини: %d і %d\n", (int)first.length(), (int)second.length());
    printf("Конкатенація: \"%s\" (%d)\n", joined.c_str(), (int)joined.length());
}

// 5. Інформація про символ
void showCharInfo(const char *text) {
    char symbol;
    if (!readSymbol(symbol))
        return;

    int code = (unsigned char)symbol;

    // Двійковий код: 8 біт, старший біт першим
    char binary[9];
    for (int bit = 7; bit >= 0; bit--)
        binary[7 - bit] = ((code >> bit) & 1) ? '1' : '0';
    binary[8] = '\0';

    const char *type = "інший символ";
    if (isupper(code))
        type = "велика літера";
    else if (islower(code))
        type = "мала літера";
    else if (isdigit(code))
        type = "цифра";
    else if (isspace(code))
        type = "пробільний символ";

    printf("Символ: '%c'\n", symbol);
    printf("Код: %d (hex 0x%02x, oct %#o, bin %s)\n", code, code, code, binary);
    printf("Тип: %s\n", type);

    if (isalpha(code)) {
        // різниця між великою і малою літерою дорівнює 'a' - 'A'
        int other = isupper(code) ? code + ('a' - 'A') : code - ('a' - 'A');
        printf("Інший регістр: '%c'\n", other);
        printf("Наступний символ: '%c'\n", code + 1);
    }

    int occurrences = 0;
    for (const char *p = text; *p != '\0'; p++)
        if (*p == symbol)
            occurrences++;

    const char *first = strchr(text, symbol);
    if (first == nullptr)
        printf("Символ у тексті не зустрічається.\n");
    else
        printf("Входжень у тексті: %d, перше на позиції %d\n", occurrences, (int)(first - text) + 1);
}

// 6. Ввести нове речення
void enterSentence(char *text, char **&words, int &count) {
    printf("Введіть речення (крапка після останнього слова): ");

    string sentence;
    string word;
    bool finished = false;

    // читаємо по словах, доки слово не закінчиться крапкою
    while (!finished && cin >> word) {
        // після перевищення ліміту рядок більше не росте, але ввід дочитується
        if ((int)sentence.length() <= MAX_TEXT) {
            if (!sentence.empty())
                sentence += " ";
            sentence += word;
        }
        finished = word[word.length() - 1] == '.';
    }

    // решта рядка після крапки відкидається
    if (finished)
        skipLine();

    if ((int)sentence.length() > MAX_TEXT) {
        printf("Помилка: речення має містити не більше 255 символів. Поточний текст не змінено.\n");
        return;
    }
    if (!isValidText(sentence.c_str())) {
        printf("Помилка: речення має складатися з латинських літер, цифр і пробілів та завершуватися крапкою. "
               "Поточний текст не змінено.\n");
        return;
    }

    strcpy(text, sentence.c_str());
    freeWords(words, count);
    words = splitWords(text, count);

    printf("Прочитано слів: %d\n", count);
    printf("Новий текст: \"%s\"\n", text);
    printf("Довжина: %d\n", (int)strlen(text));
}

// Виведення меню
void printMenu() {
    printf("\n========================== Меню ==========================\n");
    printf("1. Показати текст і статистику\n");
    printf("2. Таблиця слів\n");
    printf("3. Замінити слово\n");
    printf("4. Порівняти два слова\n");
    printf("5. Інформація про символ\n");
    printf("6. Ввести нове речення\n");
    printf("0. Вийти\n");
}

int main() {
    printf("\n============ Редактор текстового повідомлення ============\n");
    char text[TEXT_BUF];
    char **words = nullptr;
    int wordCount = 0;

    if (!readText(text, words, wordCount)) {
        printf("\nВвід завершено завчасно. Роботу програми припинено.\n");
        return 1;
    }

    int choice = 0;
    do {
        printMenu();

        if (!readMenuChoice(choice)) {
            printf("\nВвід завершено. Вихід з програми.\n");
            choice = 0;
        } else {
            printf("\n");
            switch (choice) {
                case 1:
                    showTextInfo(text, wordCount);
                    break;
                case 2:
                    showWordTable(words, wordCount);
                    break;
                case 3:
                    replaceWord(text, words, wordCount);
                    break;
                case 4:
                    compareWords();
                    break;
                case 5:
                    showCharInfo(text);
                    break;
                case 6:
                    enterSentence(text, words, wordCount);
                    break;
                default:
                    break;
            }
        }
    } while (choice != 0);

    freeWords(words, wordCount);
    return 0;
}