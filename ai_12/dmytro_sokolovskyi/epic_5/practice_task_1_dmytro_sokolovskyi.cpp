/*
    Редактор текстового повідомлення
    Соколовський Дмитро
    ШІ-12
*/
#include <cstdio>
#include <string>
#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;

const int maxLen = 255;

void printMenu()
{
    printf("\n1 - Показати текст і статистику\n");
    printf("2 - Таблиця слів\n");
    printf("3 - Замінити слово\n");
    printf("4 - Порівняти два слова\n");
    printf("5 - Інформація про символ\n");
    printf("6 - Ввести нове речення\n");
    printf("0 - Вийти\n");
    printf("Ваш вибір: ");
}

void countChars(const char *text, int &letters, int &digits, int &spaces)
{
    letters = 0;
    digits = 0;
    spaces = 0;

    for(const char *p = text; *p != '\0'; p++)
    {
        unsigned char c = *p;
        if(isalpha(c))
        {
            letters++;
        }
        else if(isdigit(c))
        {
            digits++;
        }
        else if(c == ' ')
        {
            spaces++;
        }
    }
}
void printLine(int width)
{
    printf("+----+");
    for (int i = 0; i < width + 2; i++)
    {
        printf("-");
    }
    printf("+-------+\n");
}

void clearLine()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

bool isCorrectWord(const char *word)
{
    int len = strlen(word);
    if(len == 0 || len > 31)
    {
        return false;
    }
    for(int i = 0; i < len; i++)
    {
        if(!isalnum((unsigned char)word[i]))
        {
            return false;
        }
    }
    return true;
}

void freeWords(char **&words, int &count)
{
    for (int i = 0; i < count; i++)
    {
        delete[] words[i];
    }
    delete[] words;
    words = NULL;
    count = 0;
}

char **splitWords(const char *text , int &count)
{
    char t[maxLen + 1];

    strcpy(t , text);
    count = 0;
    for (char *p = strtok(t, " ."); p != NULL; p = strtok(NULL , " ."))
    {
        count ++;
    }

    char **words = new char*[count];

    strcpy(t , text);
    int i = 0;
    for (char *p = strtok(t, " ."); p != NULL; p = strtok(NULL , " ."))
    {
        words[i] = new char[strlen(p) + 1];
        strcpy(words[i] , p);
        i++;
    }
    return words;
}

bool isCorrectText(const char *text)
{
    int len = strlen(text);
    if(len == 0 || len > maxLen || text[len - 1] != '.')
    {
        return false;
    }
    bool hasWord = false;
    for(int i = 0; i < len - 1; i++)
    {
        unsigned char c = text[i];
        if(isalnum(c))
        {
            hasWord = true;
        }
        else if(c != ' ')
        {
            return false;
        }
    }
    return hasWord;
}







void showStats(const char *text , int count)
{
    int letters , digits , spaces;
    countChars(text, letters, digits, spaces);
    int len = strlen(text);

    printf("Текст:\t\"%s\"\n", text);
    printf("Символів: %5d\n", len);
    printf("Слів:     %5d\n", count);
    printf("Літер:    %5d (%5.1f%%)\n", letters, 100.0 * letters / len);
    printf("Цифр:     %5d (%5.1f%%)\n", digits, 100.0 * digits / len);
    printf("Пробілів: %5d (%5.1f%%)\n", spaces, 100.0 * spaces / len);
}

void showTab(char **words , int count)
{
    int longest = 0 , shortest = 0 , sum = 0;
    for(int i = 0; i < count; i++)
    {
        int len = strlen(words[i]);
        sum += len;
        if(len > (int)strlen(words[longest]))
        {
            longest = i;
        }
        if(len < (int)strlen(words[shortest]))
        {
            shortest = i;
        }
    }

    int width = strlen(words[longest]);
    if(width < 15)
    {
        width = 15;
    }

    printLine(width);
    printf("| N  | Слово%*s | Довж. |\n", width - 5, "");
    printLine(width);
    for(int i = 0; i < count; i++)
    {
         printf("| %2d | %-*s | %5d |\n", i + 1, width, words[i], (int)strlen(words[i]));
    }
    printLine(width);
    printf("Найдовше слово: %s (%d)\n", words[longest], (int)strlen(words[longest]));
    printf("Найкоротше слово: %s (%d)\n", words[shortest], (int)strlen(words[shortest]));
    printf("Середня довжина: %.2f\n", (double)sum / count);

    char **sorted = new char*[count];
    for(int i = 0; i < count; i++)
    {
        sorted[i] = words[i];
    }
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (strcmp(sorted[j], sorted[j + 1]) > 0)
            {
                char *t = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = t;
            }
        }
    }

    printf("За абеткою:");
    for (int i = 0; i < count; i++)
    {
        printf(" %s", sorted[i]);
    }
    printf("\n");

    int best = 0 , bestCount = 0 , cur = 0;
    for(int i = 0; i < count; i++)
    {
        if(i > 0 && strcmp(sorted[i] , sorted[i - 1]) == 0)
        {
            cur++;
        }
        else
        {
            cur = 1;
        }
        if(cur > bestCount)
        {
            bestCount = cur;
            best = i;
        }
    }
    printf("Найчастіше слово: %s (%d)\n", sorted[best], bestCount);

    delete[] sorted;
}

void replace(char *text , char **&words , int &count)
{
    char from[64] , to[64];
    printf("Замінити слово: ");
    if(scanf("%63s" , from) != 1)
    {
        return;
    }
    clearLine();
    printf("На слово: ");
    if(scanf("%63s" , to) != 1)
    {
        return;
    }
    clearLine();

    if(!isCorrectWord(from) || !isCorrectWord(to))
    {
        printf("Помилка: слово має містити лише латинські літери та цифри (до 31).\n");
        return;
    }
    string oldWord = from , newWord = to;
    string res = text;
    int replaced = 0;
    size_t pos = res.find(oldWord);
    while(pos != string::npos)
    {
        size_t end = pos + oldWord.length();
        bool isStart = (pos == 0 || res[pos - 1] == ' ');
        bool isEnd = (res[end] == ' ' || res[end] == '.');
        if(isStart && isEnd)
        {
            res.replace(pos , oldWord.length() , newWord);
            replaced++;
            pos = res.find(oldWord , pos + newWord.length());

        }
        else
        {
            pos = res.find(oldWord , pos + 1);
        }
    }

    if (res.length() > maxLen)
    {
        printf("Помилка: результат довший за 255 символів.\n");
        return;
    }
    printf("Замін виконано: %d\n", replaced);
    printf("Було:  \"%s\"\n", text);
    strcpy(text, res.c_str());
    printf("Стало: \"%s\"\n", text);
    printf("Нова довжина: %d\n", (int)strlen(text));    
    
    freeWords(words , count);
    words = splitWords(text , count);

}

void compare()
{
    char a[64] , b[64];
    printf("Перше слово: ");
    if (scanf("%63s", a) != 1)
    {
        return;
    }
    clearLine();
    printf("Друге слово: ");
    if (scanf("%63s", b) != 1)
    {
        return;
    }
    clearLine();

    if (!isCorrectWord(a) || !isCorrectWord(b))
    {
        printf("Помилка: слово має містити лише латинські літери та цифри (до 31).\n");
        return;
    }

    int r = strcmp(a , b);
    if(r < 0)
    {
        printf("strcmp: -1 -> перше слово менше\n");
    }
    else if(r > 0)
    {
        printf("strcmp: 1 -> перше слово більше\n");
    }
    else
    {
        printf("strcmp: 0 -> слова однакові\n");
    }
    
    string s1 = a , s2 = b;
    printf("Рівні (==): %s\n", s1 == s2 ? "так" : "ні");
    bool same = (s1.length() == s2.length());
    for(int i = 0; same && i < (int)s1.length(); i++)
    {
        if(tolower((unsigned char)s1[i]) != tolower((unsigned char)s2[i]))
        {
            same = false;
        }
    }
    printf("Рівні без урахування регістру: %s\n", same ? "так" : "ні");
    printf("Довжини: %d і %d\n", (int)s1.length(), (int)s2.length());
    string joined = s1 + " & " + s2;
    printf("Конкатенація: \"%s\" (%d)\n", joined.c_str(), (int)joined.length());
}


void showSymbol(const char *text)
{
    char line[16];
    printf("Введіть символ: ");
    if (fgets(line, sizeof(line), stdin) == NULL)
    {
        return;
    }
    if (strchr(line, '\n') == NULL)
    {
        clearLine();
    }
    else
    {
        line[strlen(line) - 1] = '\0';
    }
    if(strlen(line) != 1)
    {
        printf("Помилка: введіть рівно один символ (латиниця, цифра або знак).\n");
        return; 
    }

    char c = line[0];
    unsigned char code = c;
    printf("Символ: '%c'\n", c);
    printf("Код: %d (hex 0x%02x, oct 0%o, bin ", code, code, code);
    for(int i = 7; i >= 0; i--)
    {
        printf("%d", (code >> i) & 1);
    }
    printf(")\n");

    if(isupper(code))
    {
        printf("Тип: велика літера\n");
    }
    else if(islower(code))
    {
        printf("Тип: мала літера\n");
    }
    else if(isdigit(code))
    {
        printf("Тип: цифра\n");
    }
    else if(isspace(code))
    {
        printf("Тип: пробільний символ\n");
    }
    else
    {
        printf("Тип: інший символ\n");
    }
    if(isalpha(code))
    {
        printf("Інший регістр: '%c'\n", isupper(code) ? tolower(code) : toupper(code));
        printf("Наступний символ: '%c'\n", c + 1);  
    }
    int times = 0 , first = 0;
    for (const char *p = strchr(text, c); p != NULL; p = strchr(p + 1, c))
    {
        if(times == 0)
        {
            first = p - text + 1;
        }
        times++;
    }
    if(times == 0)
    {
        printf("Символ у тексті не зустрічається.\n");
    }
    else
    {
        printf("Входжень у тексті: %d, перше на позиції %d\n", times, first);
    }
}


void newSentence(char *text , char **&words , int &count)
{
    string sentence , word;
    bool finished = false;
    bool tooLong = false;
    printf("Введіть речення (крапка після останнього слова):\n");
    while(!finished && cin >> word)
    {
        if(word[word.length() - 1] == '.')
        {
            finished = true;
        }
        if(sentence.length() + word.length() + 1 > maxLen + 1)
        {
            tooLong = true;
        }
        else if(sentence.length() == 0)
        {
            sentence = word;
        }
        else
        {
            sentence = sentence +  " " + word;
        }
    }
    if(finished)
    {
        clearLine();
    }
    if(!finished || tooLong || sentence.length() > maxLen || !isCorrectText(sentence.c_str()))
    {
        printf("Помилка: некоректне речення, текст не змінено.\n");
        return;
    }

    strcpy(text, sentence.c_str());
    freeWords(words , count);
    words = splitWords(text , count);

    printf("Прочитано слів: %d\n", count);
    printf("Новий текст: \"%s\"\n", text);
    printf("Довжина: %d\n", (int)strlen(text));
}

int main()
{
    char input[512];
    char text[maxLen + 1];

    printf("Введіть текст: ");
    if(fgets(input, sizeof(input), stdin) == NULL)
    {
        return 0;
    }
    input[strcspn(input, "\r\n")] = '\0';

    if(!isCorrectText(input))
    {
        printf("Помилка: текст має складатись з латинських літер, цифр\n");
        printf("і пробілів та завершуватися крапкою.\n");
        return 0;
    }
    strcpy(text , input);

    int count = 0;
    char **words = splitWords(text , count);

    while(true)
    {
        printMenu();
        char choice[32];
        if(scanf("%31s" , choice) != 1)
        {
            break;
        }
        clearLine();

        bool isNumber = true;
        for(int i = 0; choice[i] != '\0'; i++)
        {
            if(!isdigit((unsigned char)choice[i]))
            {
                isNumber = false;
            }
        }
        if(!isNumber)
        {
            printf("Помилка: введіть номер пункту меню.\n");
            continue;
        }
        if(strlen(choice) != 1 || choice[0] > '6')
        {
            printf("Помилка: пункту %s немає в меню.\n" , choice);
            continue;
        }
        if(choice[0] == '0')
        {
            break;
        }
        printf("\n");
        switch(choice[0])
        {
            case '1':
                showStats(text , count);
                break;
            case '2':
                showTab(words , count);
                break;
            case '3':
                replace(text , words , count);
                break;
            case '4':
                compare();
                break;
            case '5':
                showSymbol(text);
                break;
            case '6':
                newSentence(text , words , count);
                break;
        }
    }

    freeWords(words , count);

    return 0;
}