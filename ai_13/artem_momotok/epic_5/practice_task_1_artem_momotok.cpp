/*
    Class Practice Work, Момоток Артем, ШІ-13
*/
#include <iostream> 
#include <cstdio>   
#include <cctype> 
#include <cstring>  

using namespace std;

// Перевіряє, чи складається непорожній рядок лише з латинських літер і цифр
bool isAlnumWord(const char *s) {
    if (*s == '\0') {
        return false;
    }

    for (; *s != '\0'; s++) {
        if (!isalnum((unsigned char)*s)) {
            return false;
        }
    }

    return true;
}

// Перевіряє коректність тексту (латинські літери, цифри, пробіли, хоча б одне слово і крапка в кінці)
bool isValidText(const char *text) {
    int length = (int)strlen(text);
    bool hasWord = false;

    if (length < 2 || text[length - 1] != '.') {
        return false;
    }

    for (int i = 0; i < length - 1; i++) {
        if (isalnum((unsigned char)text[i])) {
            hasWord = true;
        }
        else if (text[i] != ' ') {
            return false;
        }
    }

    return hasWord;
}

int readLine(char *buffer, int size) {
    if (fgets(buffer, size, stdin) == nullptr) {
        return 0;
    }

    char *newline = strchr(buffer, '\n');

    if (newline != nullptr) {
        *newline = '\0';
        return 1;
    }

    char c;                          

    if (scanf("%c", &c) != 1 || c == '\n') {
        return 1;                    
    }

    scanf("%*[^\n]%*c");             
    return 2;
}

// Зчитує одне слово довжиною до 31 символу в буфер word[32]
bool readWord(char *word) {
    char line[256];
    char *token = nullptr;

    if (readLine(line, sizeof(line)) == 1) {
        token = strtok(line, " \t");
    }

    if (token == nullptr || strtok(nullptr, " \t") != nullptr ||
        strlen(token) > 31) {
        printf("Помилка: потрібно ввести одне слово до 31 символу.\n");
        return false;
    }

    strcpy(word, token);
    return true;
}

// Повертає копію рядка, приведену до нижнього регістру
string toLower(string s) {
    for (size_t i = 0; i < s.length(); i++) {
        s[i] = (char)tolower((unsigned char)s[i]);
    }

    return s;
}

// Розбиває текст на динамічний масив слів
char **splitWords(const char *text, int &count) {
    char temp[256];

    strcpy(temp, text);
    temp[strlen(temp) - 1] = '\0'; 

    char **words = new char *[128]; 
    count = 0;

    for (char *t = strtok(temp, " "); t != nullptr; t = strtok(nullptr, " ")) {
        words[count] = new char[strlen(t) + 1];
        strcpy(words[count], t);
        count++;
    }

    if (count == 0) {
        delete[] words;
        words = nullptr;
    }

    return words;
}

// Звільняє динамічну пам'ять, виділену під масив слів, і обнуляє вказівник та лічильник
void freeWords(char **&words, int &count) {
    if (words != nullptr) {
        for (int i = 0; i < count; i++) {
            delete[] words[i];
        }

        delete[] words;
    }

    words = nullptr;
    count = 0;
}

// Підраховує кількість літер, цифр та пробілів у тексті
void countChars(const char *text, int &letters, int &digits, int &spaces) {
    letters = digits = spaces = 0;

    for (const char *p = text; *p != '\0'; p++) {
        if (isalpha((unsigned char)*p)) {
            letters++;
        }
        else if (isdigit((unsigned char)*p)) {
            digits++;
        }
        else if (*p == ' ') {
            spaces++;
        }
    }
}

void showStatistics(const char *text, int wordCount) {
// Пункт 1: виводить поточний текст і детальну статистику символів
    int letters, digits, spaces;
    int length = (int)strlen(text);

    countChars(text, letters, digits, spaces);

    printf("\nТекст:\t\"%s\"\n", text);
    printf("Символів:\t%3d\n", length);
    printf("Слів:\t\t%3d\n", wordCount);
    printf("Літер:\t\t%3d (%5.1f%%)\n", letters, letters * 100.0 / length);
    printf("Цифр:\t\t%3d (%5.1f%%)\n", digits, digits * 100.0 / length);
    printf("Пробілів:\t%3d (%5.1f%%)\n", spaces, spaces * 100.0 / length);
}

void tableLine(int width) {
    printf("+----+%s+-------+\n", string(width + 2, '-').c_str());
}

// Пункт 2: виводить таблицю слів, статистику довжин, сортування за абеткою та найчастіше слово
void showWordTable(char **words, int wordCount) {
    int width = 15;
    int maxIndex = 0, minIndex = 0, total = 0;

    // Пошук найдовшого, найкоротшого слова та сумарної довжини
    for (int i = 0; i < wordCount; i++) {
        int len = (int)strlen(words[i]);

        if (len > width) {
            width = len;
        }

        if (len > (int)strlen(words[maxIndex])) {
            maxIndex = i;
        }

        if (len < (int)strlen(words[minIndex])) {
            minIndex = i;
        }

        total += len;
    }

    // Виведення таблиці
    printf("\n");
    tableLine(width);
    printf("| N  | Слово%*s | Довж. |\n", width - 5, "");
    tableLine(width);

    for (int i = 0; i < wordCount; i++) {
        printf("| %2d | %-*s | %5d |\n",
            i + 1, width, words[i], (int)strlen(words[i]));
    }

    tableLine(width);

    printf("Найдовше слово: %s (%d)\n", words[maxIndex], (int)strlen(words[maxIndex]));
    printf("Найкоротше слово: %s (%d)\n", words[minIndex], (int)strlen(words[minIndex]));
    printf("Середня довжина: %.2f\n", (double)total / wordCount);

    char **sorted = new char *[wordCount];

    for (int i = 0; i < wordCount; i++) {
        sorted[i] = words[i];
    }

    // Сортування бульбашкою 
    for (int i = 0; i < wordCount - 1; i++) {
        for (int j = 0; j < wordCount - i - 1; j++) {
            if (strcmp(sorted[j], sorted[j + 1]) > 0) {
                char *temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    printf("За абеткою:");

    for (int i = 0; i < wordCount; i++) {
        printf(" %s", sorted[i]);
    }

    // Пошук найчастішого слова 
    int best = 0, bestIndex = 0;

    for (int i = 0, j; i < wordCount; i = j) {
        for (j = i + 1; j < wordCount && strcmp(sorted[i], sorted[j]) == 0; j++) {
        }

        if (j - i > best) {
            best = j - i;
            bestIndex = i;
        }
    }

    printf("\nНайчастіше слово: %s (%d)\n", sorted[bestIndex], best);

    delete[] sorted;
}

// Пункт 3: замінює всі входження цілого слова в тексті на нове слово
void replaceWord(char *text, char **&words, int &wordCount) {
    char from[32], to[32];

    printf("Замінити слово: ");

    if (!readWord(from)) {
        return;
    }

    printf("На слово: ");

    if (!readWord(to)) {
        return;
    }

    if (!isAlnumWord(from) || !isAlnumWord(to)) {
        printf("Помилка: слова мають складатися лише з латинських літер і цифр. "
               "Текст не змінено.\n");
        return;
    }

    string current(text), fromWord(from), toWord(to);
    int replacements = 0;
    size_t position = 0;

    // Пошук і заміна лише цілих слів 
    while ((position = current.find(fromWord, position)) != string::npos) {
        size_t end = position + fromWord.length();

        if ((position == 0 || current[position - 1] == ' ') &&
            (end == current.length() - 1 || current[end] == ' ')) {
            current.replace(position, fromWord.length(), toWord);
            position += toWord.length();
            replacements++;
        }
        else {
            position = end;
        }
    }

    if (replacements == 0) {
        printf("Слова \"%s\" у тексті немає. Текст не змінено.\n", from);
        return;
    }

    if (current.length() > 255) {
        printf("Помилка: після заміни текст перевищив би 255 символів. "
               "Текст не змінено.\n");
        return;
    }

    printf("Замін виконано: %d\nБуло:  \"%s\"\n", replacements, text);

    // Оновлюємо текст 
    int newCount;
    char **newWords = splitWords(current.c_str(), newCount);

    freeWords(words, wordCount);
    strcpy(text, current.c_str());
    words = newWords;
    wordCount = newCount;

    printf("Стало: \"%s\"\nНова довжина: %d\n", text, (int)current.length());
}

// Пункт 4: порівнює два введені слова (з урахуванням і без урахування регістру)
void compareWords() {
    char first[32], second[32];

    printf("Перше слово: ");

    if (!readWord(first)) {
        return;
    }

    printf("Друге слово: ");

    if (!readWord(second)) {
        return;
    }

    if (!isAlnumWord(first) || !isAlnumWord(second)) {
        printf("Помилка: слова мають складатися лише з латинських літер і цифр.\n");
        return;
    }

    int result = strcmp(first, second);
    int sign = (result > 0) - (result < 0);

    printf("strcmp: %d -> %s\n", sign,
        sign == 0 ? "слова однакові" :
        sign < 0 ? "перше слово менше" : "перше слово більше");

    string a(first), b(second);
    string combined = a + " & " + b;

    printf("Рівні (==): %s\n", a == b ? "так" : "ні");
    printf("Рівні без урахування регістру: %s\n",
        toLower(a) == toLower(b) ? "так" : "ні");
    printf("Довжини: %d і %d\n", (int)a.length(), (int)b.length());
    printf("Конкатенація: \"%s\" (%d)\n", combined.c_str(), (int)combined.length());
}

// Пункт 5: виводить ASCII-коди, тип, інший регістр, наступний символ і входження в текст
void analyzeCharacter(const char *text) {
    char line[256];

    printf("Введіть символ: ");

    if (readLine(line, sizeof(line)) != 1 || strlen(line) != 1) {
        printf("Помилка: потрібно ввести рівно один символ.\n");
        return;
    }

    unsigned char code = (unsigned char)line[0];

    printf("Символ: '%c'\nКод: %u (hex 0x%02x, oct 0%o, bin ",
        code, (unsigned)code, (unsigned)code, (unsigned)code);

    // Побітове виведення 8-бітного двійкового подання коду символу
    for (int bit = 7; bit >= 0; bit--) {
        printf("%d", (code >> bit) & 1);
    }

    printf(")\nТип: %s\n",
        isupper(code) ? "велика літера" :
        islower(code) ? "мала літера" :
        isdigit(code) ? "цифра" :
        isspace(code) ? "пробільний символ" : "інший символ");

    // Перетворення регістру через зсув у таблиці ASCII ('a' - 'A' = 32)
    if (isalpha(code)) {
        printf("Інший регістр: '%c'\n",
            isupper(code) ? code + ('a' - 'A') : code - ('a' - 'A'));
    }

    if (code < 255 && isprint(code + 1)) {
        printf("Наступний символ: '%c'\n", code + 1);
    }
    else {
        printf("Наступний символ: непечатний або поза діапазоном\n");
    }

    // Підрахунок кількості входжень і позиції першого входження 
    int occurrences = 0, first = 0;

    for (int i = 0; text[i] != '\0'; i++) {
        if ((unsigned char)text[i] == code) {
            occurrences++;

            if (first == 0) {
                first = i + 1;
            }
        }
    }

    if (occurrences > 0) {
        printf("Входжень у тексті: %d, перше на позиції %d\n", occurrences, first);
    }
    else {
        printf("Символ у тексті не зустрічається.\n");
    }
}

// Пункт 6: послове зчитування нового речення через cin до крапки з валідацією та оновленням тексту
void enterNewText(char *text, char **&words, int &wordCount) {
    string newText, token;
    bool valid = true, finished = false;
    int n = 0;

    printf("Введіть речення (крапка після останнього слова): ");

    while (!finished && cin >> token) {
        if (token[token.length() - 1] == '.') {
            finished = true;
            token.erase(token.length() - 1);
        }

        // Якщо введено окрему крапку без слів перед нею — речення некоректне
        if (token.empty()) {
            if (n == 0) {
                valid = false;
            }

            continue;
        }

        n++;

        for (size_t i = 0; i < token.length(); i++) {
            if (!isalnum((unsigned char)token[i])) {
                valid = false;
            }
        }

        newText += (newText.empty() ? "" : " ") + token;
    }

    // Перевіряємо, чи немає зайвих непробільних символів
    if (finished) {
        string rest;
        getline(cin, rest);

        for (size_t i = 0; i < rest.length(); i++) {
            if (!isspace((unsigned char)rest[i])) {
                valid = false;
            }
        }
    }
    else {
        cin.clear();
        valid = false;
    }

    newText += ".";

    if (!valid || newText.length() > 255) {
        printf("Помилка: речення некоректне (латинські літери, цифри, пробіли, "
               "крапка після останнього слова, не більше 255 символів). "
               "Текст не змінено.\n");
        return;
    }

    int newCount;
    char **newWords = splitWords(newText.c_str(), newCount);

    freeWords(words, wordCount);
    strcpy(text, newText.c_str());
    words = newWords;
    wordCount = newCount;

    printf("Прочитано слів: %d\nНовий текст: \"%s\"\nДовжина: %d\n",
        wordCount, text, (int)newText.length());
}

int main() {
    char text[256];
    char **words = nullptr;
    int wordCount = 0;

    // Початкове введення та валідація тексту
    printf("Введіть текст (до 255 символів, крапка в кінці): ");

    int status = readLine(text, sizeof(text));

    if (status == 2) {
        printf("Помилка: текст перевищує 255 символів.\n");
        return 1;
    }

    if (status == 0 || !isValidText(text)) {
        printf("Помилка: текст має складатися з латинських літер, цифр і "
               "пробілів та завершуватися крапкою.\n");
        return 1;
    }

    words = splitWords(text, wordCount);

    // Меню
    while (true) {
        printf("\n========== МЕНЮ ==========\n"
               "1. Показати текст і статистику\n"
               "2. Таблиця слів\n"
               "3. Замінити слово\n"
               "4. Порівняти два слова\n"
               "5. Інформація про символ\n"
               "6. Ввести нове речення\n"
               "0. Вийти\n"
               "==========================\n"
               "Ваш вибір: ");

        int choice = 0;
        int result = scanf("%d", &choice);

        if (result == EOF) {
            break;
        }

        // Очищаємо залишок рядка 
        char rest[256] = "";
        bool extraInput = readLine(rest, sizeof(rest)) == 2 ||
                          rest[strspn(rest, " \t")] != '\0';

        if (result != 1 || extraInput) {
            printf("Помилка: введіть номер пункту меню.\n");
            continue;
        }

        if (choice == 0) {
            printf("Завершення програми.\n");
            break;
        }

        // Виклик відповідної функції за вибором користувача
        switch (choice) {
            case 1: showStatistics(text, wordCount); break;
            case 2: showWordTable(words, wordCount); break;
            case 3: replaceWord(text, words, wordCount); break;
            case 4: compareWords(); break;
            case 5: analyzeCharacter(text); break;
            case 6: enterNewText(text, words, wordCount); break;
            default: printf("Помилка: пункту %d немає в меню.\n", choice);
        }
    }

    // Звільнення динамічної пам'яті 
    freeWords(words, wordCount);

    return 0;
}