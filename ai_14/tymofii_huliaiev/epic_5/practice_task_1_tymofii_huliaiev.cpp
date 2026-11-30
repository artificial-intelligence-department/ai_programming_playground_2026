#include <iostream>
#include <cstdio>
#include <cstring>
#include <cctype>
#include <string>
using namespace std;

bool isValidText(const char *text)
{
    int len = strlen(text);
    if (len < 2 || text[len - 1] != '.')
    {
        return false;
    }

    bool hasWord = false;
    
    for (int i = 0; i < len - 1; i++)
    {
        unsigned char ch = (unsigned char)text[i];
        if (isalpha(ch) || isdigit(ch))
        {
            hasWord = true;
        }
        else if (ch != ' ')
        {
            return false;
        }
    }

    return hasWord;
}






char **splitWords(const char *text, int &count)
{
    char temp[256];
    strcpy(temp, text);
    int len = strlen(temp);
    if (len > 0 && temp[len - 1] == '.')
    {
        temp[len - 1] = '\0';
    }

    count = 0;
    char *token = strtok(temp, " ");
    while (token != nullptr)
    {
        count++;
        token = strtok(nullptr, " ");
    }

    char **words = new char *[count];

    strcpy(temp, text);
    if (len > 0 && temp[len - 1] == '.')
    {
        temp[len - 1] = '\0';
    }

    int idx = 0;
    token = strtok(temp, " ");
    while (token != nullptr)
    {
        words[idx] = new char[strlen(token) + 1];
        strcpy(words[idx], token);
        idx++;
        token = strtok(nullptr, " ");
    }

    return words;
}






void freeWords(char **&words, int &count)
{
    if (words != nullptr)
    {
        for (int i = 0; i < count; i++)
        {
            delete[] words[i];
        }
        delete[] words;
        words = nullptr;
    }
    count = 0;
}




void countChars(const char *text, int &letters, int &digits, int &spaces)
{
    letters = 0;
    digits = 0;
    spaces = 0;

    for (const char *p = text; *p != '\0'; p++)
    {
        unsigned char ch = (unsigned char)(*p);
        if (isalpha(ch))
        {
            letters++;
        }
        else if (isdigit(ch))
        {
            digits++;
        }
        else if (ch == ' ')
        {
            spaces++;
        }
    }
}











void showStats(const char *text, int wordCount)
{
    int letters = 0;
    int digits = 0;
    int spaces = 0;
    countChars(text, letters, digits, spaces);
    int total = (int)strlen(text);

    printf("Текст:\t\"%s\"\n", text);
    printf("Символів:%6d\n", total);
    printf("Слів:    %6d\n", wordCount);
    printf("Літер:   %6d (%5.1f%%)\n", letters, (letters * 100.0) / total);
    printf("Цифр:    %6d (%5.1f%%)\n", digits, (digits * 100.0) / total);
    printf("Пробілів:%6d (%5.1f%%)\n", spaces, (spaces * 100.0) / total);
}








void showWordTable(char **words, int count)
{
    printf("+----+-----------------+-------+\n");
    printf("| N  | Слово           | Довж. |\n");
    printf("+----+-----------------+-------+\n");

    int minIdx = 0;
    int maxIdx = 0;
    int sumLen = 0;

    for (int i = 0; i < count; i++)
    {
        int len = (int)strlen(words[i]);
        printf("| %2d | %-15s | %5d |\n", i + 1, words[i], len);

        sumLen += len;
        if (len > (int)strlen(words[maxIdx]))
        {
            maxIdx = i;
        }
        if (len < (int)strlen(words[minIdx]))
        {
            minIdx = i;
        }
    }
    printf("+----+-----------------+-------+\n");

    printf("Найдовше:  \"%s\" (%d)\n", words[maxIdx], (int)strlen(words[maxIdx]));
    printf("Найкоротше:\"%s\" (%d)\n", words[minIdx], (int)strlen(words[minIdx]));
    printf("Середня довжина: %.2f\n", (double)sumLen / count);

    char **sorted = new char *[count];
    for (int i = 0; i < count; i++)
    {
        sorted[i] = words[i];
    }

    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (strcmp(sorted[j], sorted[j + 1]) > 0)
            {
                char *temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    printf("\nСлова за абеткою:\n");
    for (int i = 0; i < count; i++)
    {
        printf("%s", sorted[i]);
        if (i < count - 1)
        {
            printf(", ");
        }
    }
    printf("\n");

    char *bestWord = sorted[0];
    int bestCount = 1;
    int curCount = 1;

    for (int i = 1; i < count; i++)
    {
        if (strcmp(sorted[i], sorted[i - 1]) == 0)
        {
            curCount++;
            if (curCount > bestCount)
            {
                bestCount = curCount;
                bestWord = sorted[i];
            }
        }
        else
        {
            curCount = 1;
        }
    }

    printf("Найчастіше слово: \"%s\" (%d рази)\n", bestWord, bestCount);

    delete[] sorted;
}






bool isValidWord(const char *word)
{
    int len = (int)strlen(word);
    if (len == 0)
    {
        return false;
    }

    for (int i = 0; i < len; i++)
    {
        unsigned char ch = (unsigned char)word[i];
        if (!isalpha(ch) && !isdigit(ch))
        {
            return false;
        }
    }
    return true;
}




void replaceWord(char *text, char **&words, int &wordCount)
{
    char target[256];
    char replacement[256];

    printf("Введіть слово для заміни: ");
    scanf("%255s", target);
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }

    printf("Введіть нове слово: ");
    scanf("%255s", replacement);
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }

    if (!isValidWord(target) || !isValidWord(replacement))
    {
        printf("Помилка: слово має містити лише латинські літери та цифри.\n");
        return;
    }

    int replaced = 0;
    int newLen = 1; // крапка в кінці
    for (int i = 0; i < wordCount; i++)
    {
        if (i > 0)
        {
            newLen++; // пробіл між словами
        }

        if (strcmp(words[i], target) == 0)
        {
            replaced++;
            newLen += (int)strlen(replacement);
        }
        else
        {
            newLen += (int)strlen(words[i]);
        }
    }

    if (replaced == 0)
    {
        printf("Слово \"%s\" не знайдено у тексті.\n", target);
        return;
    }

    if (newLen > 255)
    {
        printf("Помилка: після заміни довжина тексту перевищить 255 символів.\n");
        return;
    }

    char newText[256];
    newText[0] = '\0';

    for (int i = 0; i < wordCount; i++)
    {
        if (i > 0)
        {
            strcat(newText, " ");
        }

        if (strcmp(words[i], target) == 0)
        {
            strcat(newText, replacement);
        }
        else
        {
            strcat(newText, words[i]);
        }
    }
    strcat(newText, ".");

    strcpy(text, newText);
    freeWords(words, wordCount);
    words = splitWords(text, wordCount);

    printf("Замінено %d входжень. Оновлений текст:\n\"%s\"\n", replaced, text);
}











void compareWords(char **words, int count)
{
    int idx1 = 0;
    int idx2 = 0;

    printf("Введіть номери двох слів (від 1 до %d): ", count);
    if (scanf("%d %d", &idx1, &idx2) != 2)
    {
        printf("Помилка: введіть два цілі числа.\n");
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }
        return;
    }

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }

    if (idx1 < 1 || idx1 > count || idx2 < 1 || idx2 > count)
    {
        printf("Помилка: номери слів мають бути від 1 до %d.\n", count);
        return;
    }

    const char *w1 = words[idx1 - 1];
    const char *w2 = words[idx2 - 1];
    int cmp = strcmp(w1, w2);

    printf("Слово 1: \"%s\" (довжина %d)\n", w1, (int)strlen(w1));
    printf("Слово 2: \"%s\" (довжина %d)\n", w2, (int)strlen(w2));

    if (cmp == 0)
    {
        printf("Слова однакові.\n");
    }
    else if (cmp < 0)
    {
        printf("\"%s\" йде перед \"%s\" за абеткою.\n", w1, w2);
    }
    else
    {
        printf("\"%s\" йде перед \"%s\" за абеткою.\n", w2, w1);
    }
}








void inspectChar(const char *text)
{
    char target;
    printf("Введіть символ: ");
    if (scanf("%c", &target) != 1 || target == '\n')
    {
        printf("Помилка: символ не введено.\n");
        if (target != '\n')
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }
        }
        return;
    }

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }

    unsigned char uch = (unsigned char)target;
    const char *type = "інший символ";
    if (isupper(uch))
    {
        type = "велика латинська літера";
    }
    else if (islower(uch))
    {
        type = "мала латинська літера";
    }
    else if (isdigit(uch))
    {
        type = "цифра";
    }
    else if (target == ' ')
    {
        type = "пробіл";
    }
    else if (target == '.')
    {
        type = "крапка";
    }

    int count = 0;
    for (const char *p = text; *p != '\0'; p++)
    {
        if (*p == target)
        {
            count++;
        }
    }

    printf("Символ: '%c' | ASCII-код: %d | Тип: %s | Зустрічається у тексті: %d разів\n",
           target, (int)uch, type, count);
}








void enterNewSentence(char *text, char **&words, int &wordCount)
{
    string line;
    printf("Введіть нове речення (до 255 символів, крапка в кінці):\n");
    getline(cin, line);

    if (line.length() > 255 || !isValidText(line.c_str()))
    {
        printf("Помилка: некоректне речення. Попередній текст збережено.\n");
        return;
    }

    strcpy(text, line.c_str());
    freeWords(words, wordCount);
    words = splitWords(text, wordCount);
    printf("Нове речення прийнято.\n");
}




int main()
{
    char text[256];

    printf("Введіть текст (до 255 символів, крапка в кінці):\n");
    fgets(text, 256, stdin);

    int len = strlen(text);
    if (len > 0 && text[len - 1] == '\n') 
    {
        text[len - 1] = '\0';
        len--;
    }

    if(!isValidText(text))
    {
        printf("Помилка: текст має складатися з латинських літер, цифр\n");
        printf("і пробілів та завершуватися крапкою.\n");
        return 0;
    }



    int wordCount = 0;
    char **words = splitWords(text, wordCount);

    bool running = true;
    int choice = -1;
    while(running)
    {
        printf("\nМеню:\n");
        printf("1 - Показати текст і статистику\n");
        printf("2 - Таблиця слів\n");
        printf("3 - Замінити слово\n");
        printf("4 - Порівняти два слова\n");
        printf("5 - Інформація про символ\n");
        printf("6 - Ввести нове речення\n");
        printf("0 - Вийти\n");
        printf("Ваш вибір: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Помилка: введіть номер пункту меню.\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }
            continue;
        }
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }

        switch(choice)
        {
            case 1:
                showStats(text, wordCount);
                break;
            case 2:
                showWordTable(words, wordCount);
                break;
            case 3:
                replaceWord(text, words, wordCount);
                break;
            case 4:
                compareWords(words, wordCount);
                break;
            case 5:
                inspectChar(text);
                break;
            case 6:
                enterNewSentence(text, words, wordCount);
                break;
            case 0:
                running = false;
                break;
            default:
                printf("Помилка: пункту %d немає в меню.\n", choice);
                break;
        }








    }







    freeWords(words, wordCount);
    return 0;
}