/*
    Lab 6v15, Момоток Артем, ШІ-13
*/
#include <stdio.h>
#include <string.h>

int main(void)
{
    char s[256];           
    char words[128][256];   
    int count[128];        
    int n = 0, i, max = 0;

    printf("Введіть текст (до 255 символів, крапка в кінці):\n");

    if (fgets(s, sizeof(s), stdin) == NULL) {
        printf("Помилка введення\n");
        return 1;
    }

    // Прибираємо Enter, пробіли/табуляції
    s[strcspn(s, "\n")] = '\0';
    int len = (int)strlen(s);
    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t'))
        s[--len] = '\0';

    // Прибираємо крапку 
    if (len > 0 && s[len - 1] == '.')
        s[--len] = '\0';

    // РОзбиваємо на слова та підраховуємо їх кількість
    char *token = strtok(s, " \t");
    while (token != NULL && n < 128) {
        for (i = 0; i < n; i++)
            if (strcmp(words[i], token) == 0)
                break;

        if (i < n) {
            count[i]++;                 
        } else {
            strcpy(words[n], token);    
            count[n] = 1;
            n++;
        }
        token = strtok(NULL, " \t");
    }

    if (n == 0) {
        printf("У рядку немає слів\n");
        return 0;
    }

    for (i = 0; i < n; i++)
        if (count[i] > max)
            max = count[i];

    printf("Найчастіше слово (зустрічається %d раз):\n", max);
    for (i = 0; i < n; i++)
        if (count[i] == max)
            puts(words[i]);

    return 0;
}