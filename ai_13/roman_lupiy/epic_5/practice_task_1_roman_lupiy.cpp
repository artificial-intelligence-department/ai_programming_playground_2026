/*Редактор текстового повідомлення
Лупій Роман
ШІ-13
*/

#include <cstdio>
#include <cstring>
#include <cctype>
#include <string>
#include <iostream>

const int MAX_TEXT = 255;      // максимальна довжина тексту (без '\0')
const int BUF_TEXT = 256;      // розмір буфера під текст
const int MAX_WORD = 31;       // максимальна довжина слова в пп. 3, 4
const int BUF_WORD = 33;       // 32 символи + '\0' (зайвий символ потрібен, щоб помітити надто довге слово)

// ---------------------------------------------------------------------
// Допоміжні функції введення
// ---------------------------------------------------------------------

// Пропускає залишок поточного рядка у вхідному потоці
void clearLine() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

// Читає одне слово через scanf. Повертає:
//  1 - слово прочитано; 0 - слово задовге (залишок відкинуто); -1 - кінець вводу
int readToken(char *buf) {
    if (scanf("%32s", buf) != 1) return -1;
    if (strlen(buf) > (size_t)MAX_WORD) {
        // відкидаємо решту слова до першого пробільного символу
        int ch;
        while ((ch = getchar()) != EOF && !isspace(ch)) {
        }
        if (ch != EOF) ungetc(ch, stdin);
        return 0;
    }
    return 1;
}

// Перевірка: непорожній рядок складається лише з латинських літер і цифр
bool isAlnumWord(const char *s) {
    if (*s == '\0') return false;
    for (const char *p = s; *p; ++p) {
        unsigned char u = (unsigned char)*p;
        if (u >= 128 || !isalnum(u)) return false;
    }
    return true;
}

// ---------------------------------------------------------------------
// Перевірка тексту та робота з масивом слів
// ---------------------------------------------------------------------

// Текст коректний: хоча б одне слово, лише латинські літери, цифри, пробіли,
// завершується крапкою (крапка лише одна - в кінці)
bool isValidText(const char *s) {
    size_t n = strlen(s);
    if (n == 0 || n > (size_t)MAX_TEXT || s[n - 1] != '.') return false;
    int wordsFound = 0;
    bool inWord = false;
    for (size_t i = 0; i + 1 < n; ++i) {
        unsigned char u = (unsigned char)s[i];
        if (u < 128 && isalnum(u)) {
            if (!inWord) { ++wordsFound; inWord = true; }
        } else if (u == ' ') {
            inWord = false;
        } else {
            return false;
        }
    }
    return wordsFound >= 1;
}

// Розбиває текст на слова; повертає динамічний масив рядків, count - кількість слів
char **splitWords(const char *text, int &count) {
    count = 0;
    char tmp[BUF_TEXT];
    strcpy(tmp, text);                       // strtok псує рядок, тому працюємо з копією
    // перший прохід - рахуємо слова (роздільники: пробіл і крапка)
    for (char *t = strtok(tmp, " ."); t; t = strtok(nullptr, " .")) ++count;
    if (count == 0) return nullptr;

    char **res = new char *[count];
    strcpy(tmp, text);
    int i = 0;
    // другий прохід - копіюємо слова
    for (char *t = strtok(tmp, " ."); t; t = strtok(nullptr, " .")) {
        res[i] = new char[strlen(t) + 1];
        strcpy(res[i], t);
        ++i;
    }
    return res;
}

// Звільняє масив слів і обнуляє вказівник та лічильник
void freeWords(char **&words, int &count) {
    for (int i = 0; i < count; ++i) delete[] words[i];
    delete[] words;
    words = nullptr;
    count = 0;
}

// Перевіряє новий текст; якщо коректний - записує його в text і перебудовує масив слів
bool applyText(char *text, const char *newText, char **&words, int &count) {
    if (!isValidText(newText)) return false;
    freeWords(words, count);
    strcpy(text, newText);                   // довжину вже перевірено (<= 255)
    words = splitWords(text, count);
    return true;
}

// Рахує літери, цифри та пробіли; обхід тексту вказівником
void countChars(const char *text, int &letters, int &digits, int &spaces) {
    letters = digits = spaces = 0;
    for (const char *p = text; *p != '\0'; ++p) {
        unsigned char u = (unsigned char)*p;
        if (isalpha(u)) ++letters;
        else if (isdigit(u)) ++digits;
        else if (isspace(u)) ++spaces;
    }
}

// ---------------------------------------------------------------------
// Пункти меню
// ---------------------------------------------------------------------

// Пункт 1: текст і статистика
void showStats(const char *text, int wordCount) {
    int letters, digits, spaces;
    countChars(text, letters, digits, spaces);
    int len = (int)strlen(text);
    printf("Текст:\t\"%s\"\n", text);
    printf("Символів:\t%4d\n", len);
    printf("Слів:\t\t%4d\n", wordCount);
    printf("Літер:\t\t%4d (%5.1f%%)\n", letters, 100.0 * letters / len);
    printf("Цифр:\t\t%4d (%5.1f%%)\n", digits, 100.0 * digits / len);
    printf("Пробілів:\t%4d (%5.1f%%)\n", spaces, 100.0 * spaces / len);
}

// Пункт 2: таблиця слів, найдовше/найкоротше, середня довжина, сортування, частота
void showWordTable(char **words, int count) {
    // Таблиця (заголовок - літерали, бо кирилиця займає по 2 байти і ламає %-Ns)
    printf("+----+-----------------+-------+\n");
    printf("| N  | Слово           | Довж. |\n");
    printf("+----+-----------------+-------+\n");
    int total = 0, longest = 0, shortest = 0;
    for (int i = 0; i < count; ++i) {
        int len = (int)strlen(words[i]);
        printf("| %2d | %-15s | %5d |\n", i + 1, words[i], len);
        total += len;
        // строге порівняння - у разі рівності лишається перше слово
        if (len > (int)strlen(words[longest])) longest = i;
        if (len < (int)strlen(words[shortest])) shortest = i;
    }
    printf("+----+-----------------+-------+\n");
    printf("Найдовше слово: %s (%d)\n", words[longest], (int)strlen(words[longest]));
    printf("Найкоротше слово: %s (%d)\n", words[shortest], (int)strlen(words[shortest]));
    printf("Середня довжина: %.2f\n", (double)total / count);

    // Копія масиву вказівників: порядок у words не змінюється
    char **sorted = new char *[count];
    for (int i = 0; i < count; ++i) sorted[i] = words[i];

    // Сортування вставками (стабільне), порівняння через strcmp
    for (int i = 1; i < count; ++i) {
        char *key = sorted[i];
        int j = i - 1;
        while (j >= 0 && strcmp(sorted[j], key) > 0) {
            sorted[j + 1] = sorted[j];
            --j;
        }
        sorted[j + 1] = key;
    }

    printf("За абеткою:");
    for (int i = 0; i < count; ++i) printf(" %s", sorted[i]);
    printf("\n");

    // Найчастіше слово: однакові слова стоять поруч. Оновлюємо лише при строго
    // більшій кількості, тому з рівних перемагає перше за абеткою
    int bestIdx = 0, bestCnt = 0;
    int i = 0;
    while (i < count) {
        int j = i;
        while (j < count && strcmp(sorted[j], sorted[i]) == 0) ++j;
        if (j - i > bestCnt) { bestCnt = j - i; bestIdx = i; }
        i = j;
    }
    printf("Найчастіше слово: %s (%d)\n", sorted[bestIdx], bestCnt);

    delete[] sorted;                         // слова не видаляємо - вони належать words
}

// Пункт 3: заміна цілих слів (std::string)
void replaceWord(char *text, char **&words, int &count) {
    char from[BUF_WORD], to[BUF_WORD];
    printf("Замінити слово: ");
    int r = readToken(from);
    if (r < 0) return;
    if (r == 0 || !isAlnumWord(from)) {
        clearLine();
        printf("Помилка: слово має складатися з 1-%d латинських літер і цифр.\n", MAX_WORD);
        return;
    }
    printf("На слово: ");
    r = readToken(to);
    clearLine();
    if (r < 0) return;
    if (r == 0 || !isAlnumWord(to)) {
        printf("Помилка: нове слово має складатися з 1-%d латинських літер і цифр.\n", MAX_WORD);
        return;
    }

    std::string s(text);
    std::string src(from), dst(to);
    int replaced = 0;
    size_t pos = 0;
    while ((pos = s.find(src, pos)) != std::string::npos) {
        // межі слова: перед - початок рядка або пробіл, після - пробіл, крапка чи кінець
        bool leftOk = (pos == 0) || (s[pos - 1] == ' ');
        size_t end = pos + src.length();
        bool rightOk = (end >= s.length()) || (s[end] == ' ') || (s[end] == '.');
        if (leftOk && rightOk) {
            s.replace(pos, src.length(), dst);
            pos += dst.length();             // пропускаємо вставлене слово
            ++replaced;
        } else {
            pos += 1;
        }
    }

    if (s.length() > (size_t)MAX_TEXT) {
        printf("Помилка: результат перевищує %d символів, текст не змінено.\n", MAX_TEXT);
        return;
    }
    printf("Замін виконано: %d\n", replaced);
    printf("Було:  \"%s\"\n", text);
    applyText(text, s.c_str(), words, count);   // результат завжди коректний
    printf("Стало: \"%s\"\n", text);
    printf("Нова довжина: %d\n", (int)strlen(text));
}

// Порівняння без урахування регістру
bool equalIgnoreCase(const std::string &a, const std::string &b) {
    if (a.length() != b.length()) return false;
    for (size_t i = 0; i < a.length(); ++i)
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) return false;
    return true;
}

// Пункт 4: порівняння двох слів
void compareWords() {
    char a[BUF_WORD], b[BUF_WORD];
    printf("Перше слово: ");
    int r = readToken(a);
    if (r < 0) return;
    if (r == 0 || !isAlnumWord(a)) {
        clearLine();
        printf("Помилка: слово має складатися з 1-%d латинських літер і цифр.\n", MAX_WORD);
        return;
    }
    printf("Друге слово: ");
    r = readToken(b);
    clearLine();
    if (r < 0) return;
    if (r == 0 || !isAlnumWord(b)) {
        printf("Помилка: слово має складатися з 1-%d латинських літер і цифр.\n", MAX_WORD);
        return;
    }

    int c = strcmp(a, b);
    int sign = (c < 0) ? -1 : (c > 0 ? 1 : 0);     // нормалізуємо до -1, 0, 1
    const char *expl = (sign < 0) ? "перше слово менше"
                     : (sign > 0) ? "перше слово більше" : "слова рівні";
    printf("strcmp: %d -> %s\n", sign, expl);

    std::string sa(a), sb(b);
    printf("Рівні (==): %s\n", (sa == sb) ? "так" : "ні");
    printf("Рівні без урахування регістру: %s\n", equalIgnoreCase(sa, sb) ? "так" : "ні");
    printf("Довжини: %d і %d\n", (int)sa.length(), (int)sb.length());
    std::string cat = sa + " & " + sb;
    printf("Конкатенація: \"%s\" (%d)\n", cat.c_str(), (int)cat.length());
}

// Пункт 5: інформація про символ
void charInfo(const char *text) {
    char line[8];
    printf("Введіть символ: ");
    if (fgets(line, sizeof(line), stdin) == nullptr) return;
    size_t n = strlen(line);
    if (n > 0 && line[n - 1] == '\n') {
        line[--n] = '\0';
    } else {
        clearLine();                          // рядок задовгий - відкидаємо залишок
        n = 2;                                // позначаємо як "більше одного символу"
    }
    if (n == 0) { printf("Помилка: символ не введено.\n"); return; }
    if (n > 1)  { printf("Помилка: потрібен рівно один символ.\n"); return; }
    unsigned char c = (unsigned char)line[0];
    if (c >= 128 || !isprint(c)) {
        printf("Помилка: потрібен друкований ASCII-символ.\n");
        return;
    }

    printf("Символ: '%c'\n", c);
    printf("Код: %d (hex 0x%02x, oct 0%o, bin ", c, c, c);
    for (int bit = 7; bit >= 0; --bit)        // двійковий код побітовими операціями
        printf("%d", (c >> bit) & 1);
    printf(")\n");

    // Тип символу
    const char *type;
    if (isupper(c)) type = "велика літера";
    else if (islower(c)) type = "мала літера";
    else if (isdigit(c)) type = "цифра";
    else if (isspace(c)) type = "пробільний символ";
    else type = "інший символ";
    printf("Тип: %s\n", type);

    // Інший регістр - арифметикою над кодами (різниця 'a' - 'A' = 32)
    if (isupper(c)) printf("Інший регістр: '%c'\n", c - 'A' + 'a');
    else if (islower(c)) printf("Інший регістр: '%c'\n", c - 'a' + 'A');

    // Наступний за кодом символ
    int next = c + 1;
    if (isprint(next)) printf("Наступний символ: '%c'\n", next);
    else printf("Наступний символ: (недрукований, код %d)\n", next);

    // Кількість входжень і перша позиція (strchr)
    int cnt = 0;
    const char *first = strchr(text, c);
    for (const char *p = first; p != nullptr; p = strchr(p + 1, c)) ++cnt;
    if (cnt == 0) printf("У тексті цей символ не зустрічається.\n");
    else printf("Входжень у тексті: %d, перше на позиції %d\n", cnt, (int)(first - text) + 1);
}

// Пункт 6: нове речення (cin >> у циклі while)
void newSentence(char *text, char **&words, int &count) {
    printf("Введіть речення (крапка після останнього слова):\n");
    std::string w, sentence;
    int read = 0;
    bool tooLong = false, ok = true;
    bool finished = false;
    while (!finished) {
        if (!(std::cin >> w)) { ok = false; std::cin.clear(); break; }   // кінець вводу
        if (w[w.length() - 1] == '.') {       // слово з крапкою - останнє
            w.erase(w.length() - 1);          // крапку додамо самі в кінці
            finished = true;
        }
        if (w.empty()) continue;              // окрема крапка слова не дає
        ++read;
        // збираємо речення з контролем довжини (резерв 1 символ під крапку)
        if (!sentence.empty()) sentence += ' ';
        sentence += w;
        if (sentence.length() > (size_t)MAX_TEXT - 1) {
            tooLong = true;
            sentence.erase(MAX_TEXT - 1);     // не даємо рядку необмежено рости
        }
    }
    if (std::cin.good()) std::cin.ignore(10000, '\n');   // решта рядка після крапки

    if (!ok || tooLong) {
        printf("Помилка: речення некоректне або довше за %d символів. Текст не змінено.\n", MAX_TEXT);
        return;
    }
    sentence += '.';
    if (!applyText(text, sentence.c_str(), words, count)) {
        printf("Помилка: текст має складатися з латинських літер, цифр\n"
               "і пробілів та завершуватися крапкою.\n");
        return;
    }
    printf("Прочитано слів: %d\n", read);
    printf("Новий текст: \"%s\"\n", text);
    printf("Довжина: %d\n", (int)strlen(text));
}

// ---------------------------------------------------------------------
// Головна функція
// ---------------------------------------------------------------------
int main() {
    char text[BUF_TEXT];
    char **words = nullptr;
    int wordCount = 0;

    // Зчитування початкового тексту рядком цілком
    printf("Введіть текст (до %d символів, крапка в кінці):\n", MAX_TEXT);
    if (fgets(text, sizeof(text), stdin) == nullptr) {
        printf("Помилка: текст не введено.\n");
        return 1;
    }
    size_t n = strlen(text);
    if (n > 0 && text[n - 1] == '\n') {
        text[--n] = '\0';
        if (n > 0 && text[n - 1] == '\r') text[--n] = '\0';
    } else if (n == (size_t)MAX_TEXT) {
        printf("Помилка: текст довший за %d символів.\n", MAX_TEXT);
        return 1;
    }
    if (!isValidText(text)) {
        printf("Помилка: текст має складатися з латинських літер, цифр\n"
               "і пробілів та завершуватися крапкою.\n");
        return 1;
    }
    words = splitWords(text, wordCount);

    bool running = true;
    while (running) {
        printf("\n===== Меню =====\n"
               "1 - Показати текст і статистику\n"
               "2 - Таблиця слів\n"
               "3 - Замінити слово\n"
               "4 - Порівняти два слова\n"
               "5 - Інформація про символ\n"
               "6 - Ввести нове речення\n"
               "0 - Вийти\n"
               "Ваш вибір: ");
        char choiceBuf[BUF_WORD];
        int r = readToken(choiceBuf);
        if (r < 0) break;                     // кінець вводу
        clearLine();
        if (r == 0) {
            printf("Помилка: введіть номер пункту меню.\n");
            continue;
        }
        // перевірка, що введено лише цифри
        bool digitsOnly = true;
        for (const char *p = choiceBuf; *p; ++p)
            if (!isdigit((unsigned char)*p)) digitsOnly = false;
        if (!digitsOnly) {
            printf("Помилка: введіть номер пункту меню.\n");
            continue;
        }
        // переводимо в число вручну; довгі рядки цифр - точно поза меню
        int choice = -1;
        if (strlen(choiceBuf) <= 2) {
            choice = 0;
            for (const char *p = choiceBuf; *p; ++p) choice = choice * 10 + (*p - '0');
        }
        switch (choice) {
            case 0: running = false; break;
            case 1: showStats(text, wordCount); break;
            case 2: showWordTable(words, wordCount); break;
            case 3: replaceWord(text, words, wordCount); break;
            case 4: compareWords(); break;
            case 5: charInfo(text); break;
            case 6: newSentence(text, words, wordCount); break;
            default: printf("Помилка: пункту %s немає в меню.\n", choiceBuf);
        }
    }

    freeWords(words, wordCount);
    return 0;
}