#include <cstdio>
#include <cstring>
#include <cctype>

int main() {
    char s[256];

    printf("Введіть текст (до 255 символів, що закінчується крапкою):\n");
    if (fgets(s, sizeof(s), stdin) == NULL) {
        return 0;
    }

    // Прибираємо символ нового рядка '\n', який зчитує fgets
    s[strcspn(s, "\n")] = '\0';

    int len = strlen(s);

    // Сортуємо тільки букви за зростанням, залишаючи пробіли та розділові знаки на місцях
    for (int i = 0; i < len - 1; i++) {
        if (!isalpha((unsigned char)s[i])) {
            continue;
        }
        for (int j = i + 1; j < len; j++) {
            if (!isalpha((unsigned char)s[j])) {
                continue;
            }
            if (s[i] > s[j]) {
                char temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }

    printf("Результат:\n%s\n", s);

    return 0;
}