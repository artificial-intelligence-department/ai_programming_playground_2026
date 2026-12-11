// Lab 6, варіант 5. Сергій Юрченко, ШІ-13.
#include <cctype>
#include <cstdio>
#include <cstring>
using namespace std;
int main() {
    char text[256];
    printf("Введіть рядок (до 255 символів, з крапкою):\n");
    if (!fgets(text, sizeof text, stdin)) {
        return 1;
    }

    char *newline = strchr(text, '\n');
    if (newline) {
        *newline = '\0';
    } else {
        int next = getchar(); // Перевіряємо байт після повного буфера.
        if (next != '\n' && next != EOF) {
            puts("Помилка: рядок довший за 255 символів.");
            return 1;
        }
    }

    size_t length = strlen(text);
    if (length == 0 || text[length - 1] != '.') {
        puts("Помилка: рядок має завершуватися крапкою.");
        return 1;
    }
    // Окремі проходи зберігають порядок літер і цифр.
    printf("Результат: ");
    for (const unsigned char *p = reinterpret_cast<const unsigned char *>(text); *p; ++p) {
        if (isalpha(*p)) putchar(*p);
    }
    for (const unsigned char *p = reinterpret_cast<const unsigned char *>(text); *p; ++p) {
        if (isdigit(*p)) putchar(*p);
    }
    putchar('\n');
}
