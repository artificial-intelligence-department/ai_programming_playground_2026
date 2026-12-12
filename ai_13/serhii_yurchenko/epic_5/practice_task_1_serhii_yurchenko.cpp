// Редактор текстового повідомлення. Сергій Юрченко, ШІ-13.
#include <cstdio>
#include <cstring>
#include <cctype>
#include <string>
#include <iostream>
using namespace std;
constexpr int TEXT_CAPACITY = 256;
constexpr int WORD_CAPACITY = 32;

enum class Input { ok, invalid, end };

// Зчитує один рядок і відкидає хвіст, якщо рядок не вмістився.
Input readLine(char *buffer, int capacity) {
    if (!fgets(buffer, capacity, stdin)) return Input::end;
    char *newline = strchr(buffer, '\n');
    if (newline) {
        *newline = '\0';
        return Input::ok;
    }
    // Окремо перевіряємо, чи рядок закінчився точно на межі буфера.
    int next = getchar();
    if (next == '\n' || next == EOF) return Input::ok;
    while (next != '\n' && next != EOF) next = getchar();
    return Input::invalid;
}

bool isWordChar(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9');
}

bool validText(const char *text) {
    size_t length = strlen(text);
    if (length < 2 || text[length - 1] != '.') return false;
    // Перевіряємо текст до крапки й шукаємо хоча б один символ слова.
    bool hasWord = false;
    for (size_t i = 0; i + 1 < length; ++i) {
        if (isWordChar(text[i])) {
            hasWord = true;
        } else if (text[i] != ' ') {
            return false;
        }
    }
    return hasWord;
}

char **splitWords(const char *text, int &count) {
    char copy[TEXT_CAPACITY];
    strcpy(copy, text);
    *strchr(copy, '.') = '\0';
    // Токени спочатку вказують усередину локальної копії.
    // У рядку до 255 символів може бути щонайбільше 127 слів.
    char *tokens[TEXT_CAPACITY / 2];
    count = 0;
    for (char *word = strtok(copy, " "); word; word = strtok(nullptr, " ")) {
        tokens[count++] = word;
    }
    // Кожному слову даємо власний буфер, який переживе вихід із функції.
    char **words = new char *[count];
    for (int i = 0; i < count; ++i) {
        words[i] = new char[strlen(tokens[i]) + 1];
        strcpy(words[i], tokens[i]);
    }
    return words;
}

void freeWords(char **&words, int &count) {
    for (int i = 0; i < count; ++i) delete[] words[i]; // Спочатку звільняємо рядки, потім масив їхніх адрес.
    delete[] words;
    words = nullptr;
    count = 0;
}

void updateText(char *text, char **&words, int &count, const string &next) {
    int nextCount = 0; // Спочатку готуємо новий список слів.
    char **nextWords = splitWords(next.c_str(), nextCount);
    freeWords(words, count);
    strcpy(text, next.c_str());
    words = nextWords;
    count = nextCount;
}

void countChars(const char *text, int &letters, int &digits, int &spaces) {
    letters = digits = spaces = 0;
    for (const char *p = text; *p; ++p) {
        unsigned char c = static_cast<unsigned char>(*p);
        if (isalpha(c)) ++letters;
        if (isdigit(c)) ++digits;
        if (c == ' ') ++spaces;
    }
}

void showStats(const char *text, int count) {
    int letters, digits, spaces;
    countChars(text, letters, digits, spaces);
    size_t length = strlen(text);
    printf("Текст:\t\"%s\"\n", text);
    printf("Символів: %5zu\nСлів:     %5d\n", length, count);
    printf("Літер:    %5d (%5.1f%%)\n", letters, 100.0 * letters / length);
    printf("Цифр:     %5d (%5.1f%%)\n", digits, 100.0 * digits / length);
    printf("Пробілів: %5d (%5.1f%%)\n", spaces, 100.0 * spaces / length);
}

void tableRule(int width) {
    printf("+-----+");
    for (int i = 0; i < width + 2; ++i) putchar('-');
    puts("+------+");
}

void showWords(char *const *words, int count) {
    int shortest = 0, longest = 0;
    size_t total = 0;
    for (int i = 0; i < count; ++i) {
        size_t length = strlen(words[i]);
        if (length < strlen(words[shortest])) shortest = i;
        if (length > strlen(words[longest])) longest = i;
        total += length;
    }
    // Ширина стовпця вміщує найдовше слово й заголовок.
    int width = static_cast<int>(strlen(words[longest]));
    if (width < 12) width = 12;
    tableRule(width);
    printf("| %3s | %-*s | %4s |\n", "N", width, "Word", "Len");
    tableRule(width);
    for (int i = 0; i < count; ++i) {
        printf("| %3d | %-*s | %4zu |\n", i + 1, width, words[i],
                    strlen(words[i]));
    }
    tableRule(width);
    printf("Найдовше слово: %s (%zu)\n", words[longest],
                strlen(words[longest]));
    printf("Найкоротше слово: %s (%zu)\n", words[shortest],
                strlen(words[shortest]));
    printf("Середня довжина: %.2f\n", static_cast<double>(total) / count);

    // Сортуємо копію вказівників. Рядки та їх початковий порядок зберігаються.
    const char *sorted[TEXT_CAPACITY / 2];
    for (int i = 0; i < count; ++i) sorted[i] = words[i];
    for (int end = count - 1; end > 0; --end) {
        for (int i = 0; i < end; ++i) {
            if (strcmp(sorted[i], sorted[i + 1]) > 0) {
                const char *temp = sorted[i];
                sorted[i] = sorted[i + 1];
                sorted[i + 1] = temp;
            }
        }
    }

    printf("За абеткою:");
    for (int i = 0; i < count; ++i) printf(" %s", sorted[i]);
    putchar('\n');
    // Після сортування однакові слова стоять поруч.
    const char *mostFrequent = sorted[0];
    int best = 0;
    for (int i = 0; i < count;) {
        int next = i + 1;
        while (next < count && strcmp(sorted[i], sorted[next]) == 0) ++next;
        if (next - i > best) {
            best = next - i;
            mostFrequent = sorted[i];
        }
        i = next;
    }
    printf("Найчастіше слово: %s (%d)\n", mostFrequent, best);
}

Input readWord(const char *prompt, char *word) {
    printf("%s", prompt);
    char line[TEXT_CAPACITY];
    char token[WORD_CAPACITY + 1], extra;
    Input status = readLine(line, sizeof line);
    if (status == Input::end) return status;
    // Друге присвоєння в sscanf означає, що після слова є зайвий символ.
    if (status == Input::ok && sscanf(line, "%32s %c", token, &extra) == 1 &&
        strlen(token) < WORD_CAPACITY) {
        for (const char *p = token; *p; ++p) {
            if (!isWordChar(*p)) {
                puts("Помилка: слово має складатися з латинських літер і цифр.");
                return Input::invalid;
            }
        }
        strcpy(word, token);
        return Input::ok;
    }
    puts("Помилка: введіть одне слово до 31 символу.");
    return Input::invalid;
}

void replaceWord(char *text, char **&words, int &count) {
    char from[WORD_CAPACITY], to[WORD_CAPACITY];
    if (readWord("Замінити слово: ", from) != Input::ok ||
        readWord("На слово: ", to) != Input::ok) return;
    // Працюємо з копією до перевірки довжини результату.
    string changed = text;
    size_t fromLength = strlen(from);
    size_t pos = 0;
    int replacements = 0;
    while ((pos = changed.find(from, pos)) != string::npos) {
        size_t after = pos + fromLength; // Позиція одразу після знайденого фрагмента.
        if ((pos == 0 || changed[pos - 1] == ' ') && // Перевіряємо ліву межу цілого слова.
            (changed[after] == ' ' || changed[after] == '.')) {
            changed.replace(pos, fromLength, to);
            ++replacements;
            pos += strlen(to); // Пропускаємо щойно вставлене слово.
        } else {
            pos = after;
        }
    }
    if (changed.length() >= TEXT_CAPACITY) {
        puts("Помилка: після заміни текст перевищив би 255 символів.");
        return;
    }
    // Оновлюємо текст і масив слів тільки після перевірки.
    printf("Замін виконано: %d\nБуло:  \"%s\"\n", replacements, text);
    updateText(text, words, count, changed);
    printf("Стало: \"%s\"\nНова довжина: %zu\n", text, changed.length());
}

void compareWords() {
    char first[WORD_CAPACITY], second[WORD_CAPACITY];
    if (readWord("Перше слово: ", first) != Input::ok ||
        readWord("Друге слово: ", second) != Input::ok) return;
    // strcmp визначає порядок, а == перевіряє рівність рядків.
    string a = first, b = second;
    int result = strcmp(first, second);
    int order = (result > 0) - (result < 0); // Перетворюємо знак strcmp на −1, 0 або 1.
    const char *description;
    if (order < 0) {
        description = "перше слово менше";
    } else if (order > 0) {
        description = "перше слово більше";
    } else {
        description = "слова рівні";
    }
    printf("strcmp: %d -> %s\n", order, description);
    if (a == b) {
        puts("Рівні (==): так");
    } else {
        puts("Рівні (==): ні");
    }
    printf("Довжини: %zu і %zu\n", a.length(), b.length());

    string combined = a + " & " + b;
    printf("Конкатенація: \"%s\" (%zu)\n", combined.c_str(), combined.length());
    for (char &c : a) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    for (char &c : b) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    if (a == b) {
        puts("Рівні без урахування регістру: так");
    } else {
        puts("Рівні без урахування регістру: ні");
    }
}

void showChar(const char *text) {
    printf("Введіть символ: ");
    char input;
    if (scanf("%c", &input) != 1) return;
    if (input == '\n') {
        puts("Помилка: введіть один символ.");
        return;
    }
    int tail = getchar();
    if (tail != '\n' && tail != EOF) {
        while (tail != '\n' && tail != EOF) tail = getchar();
        puts("Помилка: введіть один символ.");
        return;
    }
    // Друкуємо код, а біти читаємо від старшого до молодшого.
    unsigned int code = static_cast<unsigned char>(input);
    printf("Символ: '%c'\nКод: %u (hex 0x%02x, oct 0%03o, bin ",
                input, code, code, code);
    for (int bit = 7; bit >= 0; --bit) putchar('0' + ((code >> bit) & 1));
    puts(")");

    if (isupper(code)) {
        printf("Тип: велика літера\nІнший регістр: '%c'\n", tolower(code));
    } else if (islower(code)) {
        printf("Тип: мала літера\nІнший регістр: '%c'\n", toupper(code));
    } else if (isdigit(code)) {
        puts("Тип: цифра");
    } else if (isspace(code)) {
        puts("Тип: пробільний символ");
    } else {
        puts("Тип: інший символ");
    }
    if (code < 255 && isprint(code + 1)) {
        printf("Наступний символ: '%c'\n", static_cast<int>(code + 1));
    } else if (code < 255) {
        printf("Наступний код: %u (недрукований символ)\n", code + 1);
    } else {
        puts("Наступний код виходить за межі байта.");
    }
    // Різниця адрес дає індекс першого входження.
    const char *first = strchr(text, input);
    if (!first) {
        puts("Символ у тексті відсутній.");
        return;
    }
    int occurrences = 0;
    for (const char *p = first; *p; ++p) {
        if (*p == input) ++occurrences;
    }
    printf("Входжень у тексті: %d, перше на позиції %td\n",
                occurrences, first - text + 1);
}

void readSentence(char *text, char **&words, int &count) {
    puts("Введіть речення (крапка після останнього слова):");
    string next, word;
    bool tooLong = false;
    while (cin >> word) {
        if (!tooLong) {
            size_t separator;
            if (next.empty()) {
                separator = 0;
            } else {
                separator = 1;
            }
            tooLong = word.size() >= TEXT_CAPACITY ||
                      next.size() + separator + word.size() >= TEXT_CAPACITY; // Враховуємо пробіл між словами.
            if (!tooLong) {
                if (separator) next += ' ';
                next += word;
            }
        }
        if (word.back() == '.') {
            // Залишок рядка відкидаємо перед наступним запитом меню.
            int c;
            do { c = cin.get(); } while (c != '\n' && c != EOF);
            if (tooLong || !validText(next.c_str()) ||
                next.length() != strlen(next.c_str())) { // Перевіряємо, чи немає нуля всередині рядка.
                puts("Помилка: некоректне або надто довге речення.");
                return;
            }
            updateText(text, words, count, next);
            printf("Прочитано слів: %d\nНовий текст: \"%s\"\nДовжина: %zu\n",
                        count, text, next.length());
            return;
        }
    }
    puts("Помилка: введення закінчилось до завершальної крапки.");
}

int main() {
    char text[TEXT_CAPACITY];
    puts("Введіть текст (до 255 символів, крапка в кінці):");
    if (readLine(text, sizeof text) != Input::ok || !validText(text)) {
        puts("Помилка: текст має складатися з латинських літер, "
                  "цифр і пробілів та завершуватися крапкою.");
        return 1;
    }
    // Початковий масив слів створюємо після перевірки тексту.
    int count = 0;
    char **words = splitWords(text, count);
    while (true) {
        puts("\n1. Показати текст і статистику\n2. Таблиця слів\n3. Замінити слово"
                  "\n4. Порівняти два слова\n5. Інформація про символ"
                  "\n6. Ввести нове речення\n0. Вийти");
        printf("Ваш вибір: ");
        char line[TEXT_CAPACITY], extra;
        int choice;
        Input status = readLine(line, sizeof line);
        if (status == Input::end) break;
        if (status != Input::ok || sscanf(line, "%9d %c", &choice, &extra) != 1) { // Приймаємо рівно одне число.
            puts("Помилка: введіть номер пункту меню.");
            continue;
        }
        if (choice == 0) break; // Вихід із циклу меню, далі очищення пам’яті.
        switch (choice) {
            case 1: showStats(text, count); break;
            case 2: showWords(words, count); break;
            case 3: replaceWord(text, words, count); break;
            case 4: compareWords(); break;
            case 5: showChar(text); break;
            case 6: readSentence(text, words, count); break;
            default: printf("Помилка: пункту %d немає в меню.\n", choice);
        }
    }
    freeWords(words, count);
}
