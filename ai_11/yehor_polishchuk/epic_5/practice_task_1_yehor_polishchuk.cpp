#include <cstdio>
#include <cstring>
#include <cctype>
#include <string>
#include <iostream>
using namespace std;

const int MAX_TEXT = 256;   
const int MAX_WORD = 31;    

void flushLine() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

// слово: 1..31 символів, лише латинські літери й цифри
bool validWord(const char *s) {
    size_t len = strlen(s);
    if (len == 0 || len > MAX_WORD) return false;
    for (const char *p = s; *p; p++) {
        unsigned char c = (unsigned char)*p;
        if (!(isalpha(c) || isdigit(c))) return false;
    }
    return true;
}

// текст коректний: хоча б одне слово, лише літери/цифри/пробіли, в кінці крапка
bool validText(const char *t) {
    size_t len = strlen(t);
    if (len == 0 || len > MAX_TEXT - 1) return false;
    if (t[len - 1] != '.') return false;
    bool hasWord = false;
    for (size_t i = 0; i + 1 < len; i++) {
        unsigned char c = (unsigned char)t[i];
        if (isalpha(c) || isdigit(c)) hasWord = true;
        else if (c != ' ') return false;
    }
    return hasWord;
}

int readText(char *text) {
    if (!fgets(text, MAX_TEXT, stdin)) return 1;
    size_t len = strlen(text);
    if (len > 0 && text[len - 1] == '\n') {
        text[--len] = '\0';
    } else {
        int ch = getchar();
        if (ch != '\n' && ch != EOF) {
            flushLine();
            return 2;
        }
    }
    while (len > 0 && text[len - 1] == '\r') text[--len] = '\0';
    return validText(text) ? 0 : 1;
}

char **splitWords(const char *text, int &count) {
    char buf[MAX_TEXT];
    strcpy(buf, text);
    char *dot = strchr(buf, '.');
    if (dot) *dot = '\0';

    count = 0;
    for (char *tok = strtok(buf, " "); tok; tok = strtok(NULL, " ")) count++;
    if (count == 0) return NULL;

    char **words = new char *[count];

    strcpy(buf, text);
    dot = strchr(buf, '.');
    if (dot) *dot = '\0';
    int i = 0;
    for (char *tok = strtok(buf, " "); tok; tok = strtok(NULL, " ")) {
        words[i] = new char[strlen(tok) + 1];
        strcpy(words[i], tok);
        i++;
    }
    return words;
}

void freeWords(char **&words, int &count) {
    for (int i = 0; i < count; i++) delete[] words[i];
    delete[] words;
    words = NULL;
    count = 0;
}

// замінює поточний текст і перебудовує масив слів
void setText(char *text, const char *newText, char **&words, int &count) {
    strcpy(text, newText);
    freeWords(words, count);
    words = splitWords(text, count);
}

void countChars(const char *text, int &letters, int &digits, int &spaces) {
    letters = digits = spaces = 0;
    for (const char *p = text; *p; p++) {
        unsigned char c = (unsigned char)*p;
        if (isalpha(c)) letters++;
        else if (isdigit(c)) digits++;
        else if (c == ' ') spaces++;
    }
}

void showStats(const char *text, int wordCount) {
    int len = (int)strlen(text);
    int l, d, s;
    countChars(text, l, d, s);
    printf("Текст:    \"%s\"\n", text);
    printf("Символів:%6d\n", len);
    printf("Слів:%10d\n", wordCount);
    printf("Літер:%9d (%5.1f%%)\n", l, 100.0 * l / len);
    printf("Цифр:%10d (%5.1f%%)\n", d, 100.0 * d / len);
    printf("Пробілів:%6d (%5.1f%%)\n", s, 100.0 * s / len);
}

void showWordTable(char **words, int count) {
    printf("+----+-----------------+-------+\n");
    printf("| N  | Слово           | Довж. |\n");
    printf("+----+-----------------+-------+\n");
    int longest = 0, shortest = 0;
    long total = 0;
    for (int i = 0; i < count; i++) {
        int len = (int)strlen(words[i]);
        printf("| %2d | %-15s | %5d |\n", i + 1, words[i], len);
        total += len;
        if (len > (int)strlen(words[longest])) longest = i;     
        if (len < (int)strlen(words[shortest])) shortest = i;
    }
    printf("+----+-----------------+-------+\n");
    printf("Найдовше слово: %s (%d)\n", words[longest], (int)strlen(words[longest]));
    printf("Найкоротше слово: %s (%d)\n", words[shortest], (int)strlen(words[shortest]));
    printf("Середня довжина: %.2f\n", (double)total / count);

    char **sorted = new char *[count];
    for (int i = 0; i < count; i++) sorted[i] = words[i];
    for (int i = 1; i < count; i++) {          
        char *key = sorted[i];
        int j = i - 1;
        while (j >= 0 && strcmp(sorted[j], key) > 0) {
            sorted[j + 1] = sorted[j];
            j--;
        }
        sorted[j + 1] = key;
    }

    printf("За абеткою:");
    for (int i = 0; i < count; i++) printf(" %s", sorted[i]);
    printf("\n");

    int bestCount = 0, bestIdx = 0;
    int i = 0;
    while (i < count) {
        int j = i;
        while (j < count && strcmp(sorted[j], sorted[i]) == 0) j++;
        if (j - i > bestCount) {               
            bestCount = j - i;
            bestIdx = i;
        }
        i = j;
    }
    printf("Найчастіше слово: %s (%d)\n", sorted[bestIdx], bestCount);
    delete[] sorted;
}

void replaceWord(char *text, char **&words, int &count) {
    char fromBuf[MAX_TEXT], toBuf[MAX_TEXT];
    printf("Замінити слово: ");
    if (scanf("%255s", fromBuf) != 1) return;
    printf("На слово: ");
    if (scanf("%255s", toBuf) != 1) return;
    flushLine();

    if (!validWord(fromBuf)) {
        printf("Помилка: слово для заміни має складатися з 1-%d латинських літер і цифр.\n", MAX_WORD);
        return;
    }
    if (!validWord(toBuf)) {
        printf("Помилка: нове слово має складатися з 1-%d латинських літер і цифр.\n", MAX_WORD);
        return;
    }

    string s(text), from(fromBuf), to(toBuf);
    int n = 0;
    size_t pos = 0;
    while ((pos = s.find(from, pos)) != string::npos) {
        size_t end = pos + from.length();
        bool leftOk = (pos == 0) || !isalnum((unsigned char)s[pos - 1]);
        bool rightOk = (end >= s.length()) || !isalnum((unsigned char)s[end]);
        if (leftOk && rightOk) {
            s.replace(pos, from.length(), to);
            pos += to.length();
            n++;
        } else {
            pos++;
        }
    }

    if (s.length() > MAX_TEXT - 1) {
        printf("Помилка: результат перевищує 255 символів, текст не змінено.\n");
        return;
    }

    printf("Замін виконано: %d\n", n);
    printf("Було:  \"%s\"\n", text);
    printf("Стало: \"%s\"\n", s.c_str());
    printf("Нова довжина: %d\n", (int)s.length());
    setText(text, s.c_str(), words, count);
}

void compareWords() {
    char aBuf[MAX_TEXT], bBuf[MAX_TEXT];
    printf("Перше слово: ");
    if (scanf("%255s", aBuf) != 1) return;
    printf("Друге слово: ");
    if (scanf("%255s", bBuf) != 1) return;
    flushLine();

    if (!validWord(aBuf) || !validWord(bBuf)) {
        printf("Помилка: слова мають складатися з 1-%d латинських літер і цифр.\n", MAX_WORD);
        return;
    }

    string a(aBuf), b(bBuf);
    int cmp = strcmp(aBuf, bBuf);
    int sign = (cmp > 0) - (cmp < 0);
    printf("strcmp: %d -> %s\n", sign,
           sign < 0 ? "перше слово менше" : (sign > 0 ? "перше слово більше" : "слова рівні"));
    printf("Рівні (==): %s\n", a == b ? "так" : "ні");

    bool eqIgnoreCase = (a.length() == b.length());
    for (size_t i = 0; eqIgnoreCase && i < a.length(); i++)
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) eqIgnoreCase = false;
    printf("Рівні без урахування регістру: %s\n", eqIgnoreCase ? "так" : "ні");

    printf("Довжини: %d і %d\n", (int)a.length(), (int)b.length());
    string joined = a + " & " + b;
    printf("Конкатенація: \"%s\" (%d)\n", joined.c_str(), (int)joined.length());
}

void charInfo(const char *text) {
    printf("Введіть символ: ");
    char c;
    if (scanf("%c", &c) != 1) return;
    if (c == '\n') {
        printf("Помилка: потрібно ввести один символ.\n");
        return;
    }
    int nx = getchar();
    if (nx != '\n' && nx != EOF) {
        flushLine();
        printf("Помилка: потрібно ввести один символ.\n");
        return;
    }
    unsigned char uc = (unsigned char)c;
    if (uc > 127) {
        printf("Помилка: потрібен ASCII-символ.\n");
        return;
    }

    printf("Символ: '%c'\n", c);
    printf("Код: %d (hex 0x%x, oct 0%o, bin ", uc, uc, uc);
    for (int b = 7; b >= 0; b--) putchar(((uc >> b) & 1) ? '1' : '0');
    printf(")\n");

    const char *type;
    if (isupper(uc)) type = "велика літера";
    else if (islower(uc)) type = "мала літера";
    else if (isdigit(uc)) type = "цифра";
    else if (isspace(uc)) type = "пробільний символ";
    else type = "інший символ";
    printf("Тип: %s\n", type);

    if (isalpha(uc)) {
        printf("Інший регістр: '%c'\n", uc ^ 32);   // біт 5 перемикає регістр
        printf("Наступний символ: '%c'\n", uc + 1);
    }

    int cnt = 0;
    for (const char *p = text; *p; p++)
        if (*p == c) cnt++;
    if (cnt == 0) {
        printf("У тексті не зустрічається\n");
    } else {
        printf("Входжень у тексті: %d, перше на позиції %d\n", cnt, (int)(strchr(text, c) - text) + 1);
    }
}

void newSentence(char *text, char **&words, int &count) {
    printf("Введіть речення (крапка після останнього слова):\n");
    string w, joined;
    int n = 0;
    bool ended = false;
    while (cin >> w) {
        bool last = (w[w.length() - 1] == '.');
        string body = last ? w.substr(0, w.length() - 1) : w;
        if (!body.empty()) {
            if (!joined.empty()) joined += " ";
            joined += body;
            n++;
        }
        if (last) {
            ended = true;
            break;
        }
    }
    if (ended) {
        char ch;
        while (cin.get(ch) && ch != '\n') {}   
    } else {
        cin.clear();
    }
    joined += ".";

    if (!ended || !validText(joined.c_str())) {
        printf("Помилка: речення некоректне або довше за 255 символів. Текст не змінено.\n");
        return;
    }
    printf("Прочитано слів: %d\n", n);
    printf("Новий текст: \"%s\"\n", joined.c_str());
    printf("Довжина: %d\n", (int)joined.length());
    setText(text, joined.c_str(), words, count);
}

void printMenu() {
    printf("\nМеню:\n");
    printf("1. Показати текст і статистику\n");
    printf("2. Таблиця слів\n");
    printf("3. Замінити слово\n");
    printf("4. Порівняти два слова\n");
    printf("5. Інформація про символ\n");
    printf("6. Ввести нове речення\n");
    printf("0. Вийти\n");
}

int readChoice() {
    char line[64];
    printf("Ваш вибір: ");
    if (!fgets(line, sizeof(line), stdin)) return 0;
    size_t len = strlen(line);
    if (len > 0 && line[len - 1] == '\n') line[--len] = '\0';
    else if (len == sizeof(line) - 1) flushLine();
    while (len > 0 && isspace((unsigned char)line[len - 1])) line[--len] = '\0';

    const char *s = line;
    while (isspace((unsigned char)*s)) s++;
    if (*s == '\0') {
        printf("Помилка: введіть номер пункту меню.\n");
        return -1;
    }
    long value = 0;
    for (const char *p = s; *p; p++) {
        if (!isdigit((unsigned char)*p)) {
            printf("Помилка: введіть номер пункту меню.\n");
            return -1;
        }
        if (value < 1000) value = value * 10 + (*p - '0');
    }
    if (value > 6) {
        printf("Помилка: пункту %s немає в меню.\n", s);
        return -1;
    }
    return (int)value;
}

int main() {
    char text[MAX_TEXT];
    char **words = NULL;
    int count = 0;

    printf("Введіть текст (до 255 символів, крапка в кінці):\n");
    int r = readText(text);
    if (r == 2) {
        printf("Помилка: текст довший за 255 символів.\n");
        return 0;
    }
    if (r != 0) {
        printf("Помилка: текст має складатися з латинських літер, цифр\n"
               "і пробілів та завершуватися крапкою.\n");
        return 0;
    }
    words = splitWords(text, count);

    while (true) {
        printMenu();
        int choice = readChoice();
        if (choice == 0) break;
        switch (choice) {
            case 1: showStats(text, count); break;
            case 2: showWordTable(words, count); break;
            case 3: replaceWord(text, words, count); break;
            case 4: compareWords(); break;
            case 5: charInfo(text); break;
            case 6: newSentence(text, words, count); break;
            default: break;   
        }
    }

    freeWords(words, count);
    return 0;
}