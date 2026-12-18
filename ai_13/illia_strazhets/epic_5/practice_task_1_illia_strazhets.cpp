/*
Practice Task. Epic 5. «Редактор текстового повідомлення».
Автор: Illia Strazhets
Група: AI-13
Завдання: користувач вводить рядок тексту (до 255 символів, латинські
літери, цифри й пробіли, крапка в кінці). Програма через меню показує
статистику тексту, таблицю слів, замінює слова, порівнює два слова,
виводить інформацію про символ і дозволяє ввести нове речення.

Текст зберігається в char text[256], слова — у динамічному масиві
char **words, частина операцій (пункти 3, 4, 6) — засобами std::string.
*/
#include <cstdio>
#include <cstring>
#include <cctype>
#include <string>
#include <iostream>
using namespace std;

const int MAX_LEN = 255;   // максимальна довжина тексту
const int MAX_WORD = 31;   // максимальна довжина слова в пунктах 3 і 4
const int MAX_WORDS = 128; // у 255 символах щонайбільше 128 слів ("a a a ...")
const int MIN_COL = 15;    // мінімальна ширина стовпця «Слово» в таблиці

// ===================== Допоміжні функції =====================

// Перевіряє, чи символ є латинською літерою (a-z або A-Z)
bool isLatinLetter(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

// Перевіряє, чи символ є цифрою 0-9
bool isDigitChar(char c)
{
    return c >= '0' && c <= '9';
}

// Перевірка коректності тексту: лише латинські літери, цифри й пробіли,
// хоча б одне слово, у кінці — крапка. Текст обходиться вказівником.
bool checkIfCorrect(const char *text)
{
    int len = strlen(text);
    if (len == 0 || len > MAX_LEN || text[len - 1] != '.')
        return false;

    bool hasWord = false;
    const char *end = text + len - 1; // адреса крапки

    for (const char *p = text; p < end; p++)
    {
        if (isLatinLetter(*p) || isDigitChar(*p))
            hasWord = true;
        else if (*p != ' ')
            return false; // недопустимий символ
    }
    return hasWord;
}

// Перевірка слова для пунктів 3 і 4: непорожнє, лише латинські літери й цифри
bool isValidWord(const char *w)
{
    if (*w == '\0')
        return false;
    for (const char *p = w; *p != '\0'; p++)
    {
        if (!isLatinLetter(*p) && !isDigitChar(*p))
            return false;
    }
    return true;
}

// Очищає залишок рядка вводу до Enter включно
void clearInput()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

// Зчитує одне слово (до MAX_WORD символів) після підказки prompt.
// Повертає false, якщо слово не введено або воно задовге.
bool readWord(const char *prompt, char word[])
{
    printf("%s", prompt);
    if (scanf("%31s", word) != 1)
        return false;

    // Якщо одразу після 31 символу йде не пробіл і не Enter — слово задовге
    int next = getchar();
    if (next != '\n' && next != ' ' && next != '\t' && next != EOF)
    {
        clearInput();
        printf("Помилка: слово має містити не більше %d символів.\n", MAX_WORD);
        return false;
    }
    if (next != '\n' && next != EOF)
        clearInput(); // решта рядка не потрібна
    return true;
}

// ===================== Масив слів =====================

// Розбиває текст на слова й повертає динамічний масив рядків.
// Кількість слів записується в count. Крапка до слів не входить.
char **splitWords(const char *text, int &count)
{
    // strtok змінює рядок, а text — const, тому працюємо з копією
    char buf[MAX_LEN + 1];
    strncpy(buf, text, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';

    char **words = new char *[MAX_WORDS];
    count = 0;

    char *t = strtok(buf, " ."); // перше слово
    while (t != nullptr && count < MAX_WORDS)
    {
        words[count] = new char[strlen(t) + 1]; // +1 для '\0'
        strcpy(words[count], t);
        count++;
        t = strtok(nullptr, " ."); // наступне слово
    }
    return words;
}

// Звільняє пам'ять масиву слів: спершу кожне слово, потім масив адрес.
// Параметри — посилання, щоб обнулити їх і в main.
void freeWords(char **&words, int &count)
{
    for (int i = 0; i < count; i++)
        delete[] words[i];
    delete[] words;

    words = nullptr; // щоб випадково не звернутись до звільненої пам'яті
    count = 0;
}

// Замінює поточний текст новим і перебудовує масив слів під нього
void setText(char *text, const string &newText, char **&words, int &count)
{
    strcpy(text, newText.c_str());
    freeWords(words, count);
    words = splitWords(text, count);
}

// ===================== Пункт 1 =====================

// Рахує літери, цифри й пробіли, обходячи текст вказівником.
// Три результати повертаються через параметри-посилання.
void countChars(const char *text, int &letters, int &digits, int &spaces)
{
    letters = 0;
    digits = 0;
    spaces = 0;

    for (const char *p = text; *p != '\0'; p++)
    {
        if (isLatinLetter(*p))
            letters++;
        else if (isDigitChar(*p))
            digits++;
        else if (*p == ' ')
            spaces++;
    }
}

// Пункт 1. Вивід тексту і статистики: символи, слова, літери, цифри, пробіли
void showStats(const char *text, int count)
{
    int letters, digits, spaces;
    countChars(text, letters, digits, spaces);
    int len = strlen(text);

    printf("Текст:\t\"%s\"\n", text);
    printf("Символів: %5d\n", len);
    printf("Слів:     %5d\n", count);
    printf("Літер:    %5d (%5.1f%%)\n", letters, 100.0 * letters / len);
    printf("Цифр:     %5d (%5.1f%%)\n", digits, 100.0 * digits / len);
    printf("Пробілів: %5d (%5.1f%%)\n", spaces, 100.0 * spaces / len);
}

// ===================== Пункт 2 =====================

// Сортування масиву слів за абеткою бульбашкою (порівняння через strcmp).
// Переставляються лише адреси слів, самі слова в пам'яті не рухаються.
void bubbleSort(char **arr, int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (strcmp(arr[j], arr[j + 1]) > 0)
            {
                char *temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Малює горизонтальну межу таблиці; width — ширина стовпця «Слово»
void printBorder(int width)
{
    printf("+----+");
    for (int i = 0; i < width + 2; i++)
        printf("-");
    printf("+-------+\n");
}

// Пункт 2. Таблиця слів, найдовше й найкоротше слово, середня довжина,
// слова за абеткою та найчастіше слово
void showWordTable(char **words, int count)
{
    // Ширина стовпця «Слово»: щонайменше MIN_COL, або довжина найдовшого слова
    int width = MIN_COL;
    for (int i = 0; i < count; i++)
    {
        int len = strlen(words[i]);
        if (len > width)
            width = len;
    }

    // Таблиця: слово ліворуч (%-*s), числа праворуч (%2d, %5d).
    // Заголовок кирилицею друкуємо без %s: printf рахує ширину в байтах.
    printBorder(width);
    printf("| N  | Слово");
    for (int i = 5; i < width + 1; i++)
        printf(" ");
    printf("| Довж. |\n");
    printBorder(width);
    for (int i = 0; i < count; i++)
        printf("| %2d | %-*s | %5d |\n", i + 1, width, words[i], (int)strlen(words[i]));
    printBorder(width);

    // Найдовше, найкоротше (перше з кількох однакових) і середня довжина
    int maxLen = 0, maxIndex = 0;
    int minLen = 0, minIndex = 0;
    int sumLen = 0;
    for (int i = 0; i < count; i++)
    {
        int len = strlen(words[i]);
        if (len > maxLen)
        {
            maxLen = len;
            maxIndex = i;
        }
        if (i == 0 || len < minLen)
        {
            minLen = len;
            minIndex = i;
        }
        sumLen += len;
    }
    double avgLen = static_cast<double>(sumLen) / count;

    // Копія масиву адрес: сортуємо її, щоб порядок у words не змінився
    char **sorted = new char *[count];
    for (int i = 0; i < count; i++)
        sorted[i] = words[i];
    bubbleSort(sorted, count);

    // Найчастіше слово: перебираємо відсортовані слова, тому при нічиї
    // (строге >) залишається перше за абеткою
    int maxRepeatCount = 0, maxRepeatIndex = 0;
    for (int i = 0; i < count; i++)
    {
        int repeatCount = 0;
        for (int j = 0; j < count; j++)
        {
            if (strcmp(sorted[i], sorted[j]) == 0)
                repeatCount++;
        }
        if (repeatCount > maxRepeatCount)
        {
            maxRepeatCount = repeatCount;
            maxRepeatIndex = i;
        }
    }

    printf("Найдовше слово: %s (%d)\n", words[maxIndex], maxLen);
    printf("Найкоротше слово: %s (%d)\n", words[minIndex], minLen);
    printf("Середня довжина: %.2f\n", avgLen);
    printf("За абеткою:");
    for (int i = 0; i < count; i++)
        printf(" %s", sorted[i]);
    printf("\n");
    printf("Найчастіше слово: %s (%d)\n", sorted[maxRepeatIndex], maxRepeatCount);

    delete[] sorted; // лише масив адрес, самі слова звільнить freeWords
}

// ===================== Пункт 3 =====================

// Пункт 3. Заміна цілих слів засобами std::string (find, replace, length).
// Слово замінюється, лише якщо ліворуч від нього початок тексту або пробіл,
// а праворуч — пробіл або крапка. Регістр враховується.
void replaceWord(char *text, char **&words, int &count)
{
    char from[MAX_WORD + 1], to[MAX_WORD + 1];
    if (!readWord("Замінити слово: ", from) || !readWord("На слово: ", to))
        return;

    if (!isValidWord(from) || !isValidWord(to))
    {
        printf("Помилка: слова мають складатися лише з латинських літер і цифр.\n");
        return;
    }

    string s = text;    // текст до заміни
    string result = s;  // текст, у якому робимо заміни
    string f = from;
    string t = to;
    int replaced = 0;

    size_t pos = result.find(f);
    while (pos != string::npos)
    {
        size_t end = pos + f.length();
        bool leftOk = (pos == 0 || result[pos - 1] == ' ');
        bool rightOk = (end == result.length() || result[end] == ' ' || result[end] == '.');

        if (leftOk && rightOk)
        {
            result.replace(pos, f.length(), t);
            replaced++;
            pos = result.find(f, pos + t.length()); // шукаємо після вставленого
        }
        else
        {
            pos = result.find(f, pos + 1); // частина іншого слова — шукаємо далі
        }
    }

    if (result.length() > (size_t)MAX_LEN)
    {
        printf("Помилка: після заміни текст перевищив би %d символів. Текст не змінено.\n", MAX_LEN);
        return;
    }

    printf("Замін виконано: %d\n", replaced);
    printf("Було:  \"%s\"\n", s.c_str());
    printf("Стало: \"%s\"\n", result.c_str());
    printf("Нова довжина: %d\n", (int)result.length());

    if (replaced > 0)
        setText(text, result, words, count); // масив слів відповідає новому тексту
}

// ===================== Пункт 4 =====================

// Повертає копію слова малими літерами (для порівняння без регістру)
string toLowerWord(const string &w)
{
    string res = w;
    for (int i = 0; i < (int)res.length(); i++)
        res[i] = tolower(static_cast<unsigned char>(res[i]));
    return res;
}

// Пункт 4. Порівняння двох слів: strcmp (−1/0/1), == для std::string,
// без урахування регістру; довжини й конкатенація через " & "
void compareWords()
{
    char a[MAX_WORD + 1], b[MAX_WORD + 1];
    if (!readWord("Перше слово: ", a) || !readWord("Друге слово: ", b))
        return;

    if (!isValidWord(a) || !isValidWord(b))
    {
        printf("Помилка: слова мають складатися лише з латинських літер і цифр.\n");
        return;
    }

    // strcmp гарантує лише знак результату, тому зводимо його до -1, 0 або 1
    int r = strcmp(a, b);
    int sign = (r < 0) ? -1 : (r > 0 ? 1 : 0);
    if (sign < 0)
        printf("strcmp: %d -> перше слово менше\n", sign);
    else if (sign > 0)
        printf("strcmp: %d -> перше слово більше\n", sign);
    else
        printf("strcmp: %d -> слова однакові\n", sign);

    string sa = a, sb = b;
    printf("Рівні (==): %s\n", (sa == sb) ? "так" : "ні");
    printf("Рівні без урахування регістру: %s\n",
           (toLowerWord(sa) == toLowerWord(sb)) ? "так" : "ні");
    printf("Довжини: %d і %d\n", (int)sa.length(), (int)sb.length());

    string joined = sa + " & " + sb; // конкатенація оператором +
    printf("Конкатенація: \"%s\" (%d)\n", joined.c_str(), (int)joined.length());
}

// ===================== Пункт 5 =====================

// Друкує 8 бітів символу від старшого до молодшого (побітові операції)
void printBinary(unsigned char c)
{
    for (int i = 7; i >= 0; i--)
        printf("%d", (c >> i) & 1); // зсув праворуч на i і взяття молодшого біта
}

// Пункт 5. Інформація про символ: коди в різних системах, тип, інший регістр,
// наступний символ, кількість входжень у тексті та позиція першого
void charInfo(const char *text)
{
    char c;
    printf("Введіть символ: ");
    if (scanf(" %c", &c) != 1) // пробіл перед %c пропускає залишковий Enter
        return;

    // Після символу має йти Enter: інакше введено більше одного символу
    int next = getchar();
    if (next != '\n' && next != EOF)
    {
        clearInput();
        printf("Помилка: введіть рівно один символ.\n");
        return;
    }

    unsigned char code = static_cast<unsigned char>(c);
    printf("Символ: '%c'\n", c);
    printf("Код: %d (hex 0x%x, oct 0%o, bin ", code, code, code);
    printBinary(code);
    printf(")\n");

    // Тип символу й той самий символ в іншому регістрі (арифметика кодів: ±32)
    if (c >= 'A' && c <= 'Z')
    {
        printf("Тип: велика літера\n");
        printf("Інший регістр: '%c'\n", c + ('a' - 'A'));
    }
    else if (c >= 'a' && c <= 'z')
    {
        printf("Тип: мала літера\n");
        printf("Інший регістр: '%c'\n", c - ('a' - 'A'));
    }
    else if (isDigitChar(c))
        printf("Тип: цифра\n");
    else if (isspace(code))
        printf("Тип: пробільний символ\n");
    else
        printf("Тип: інший символ\n");

    printf("Наступний символ: '%c'\n", c + 1);

    // Кількість входжень — обходом вказівником, перше входження — через strchr
    int occurrences = 0;
    for (const char *p = text; *p != '\0'; p++)
    {
        if (*p == c)
            occurrences++;
    }

    const char *first = strchr(text, c);
    if (first == nullptr)
        printf("Символ у тексті не зустрічається.\n");
    else
        printf("Входжень у тексті: %d, перше на позиції %d\n",
               occurrences, (int)(first - text) + 1); // нумерація з одиниці
}

// ===================== Пункт 6 =====================

// Пункт 6. Нове речення: читаємо по словах оператором cin >> у циклі while,
// доки слово не закінчиться крапкою. Слова з'єднуються через один пробіл.
void newSentence(char *text, char **&words, int &count)
{
    printf("Введіть речення (крапка після останнього слова):\n");
    fflush(stdout); // вивести підказку до того, як cin почне чекати вводу

    string sentence;
    string word;
    int wordsRead = 0;
    bool hasDot = false;

    while (cin >> word)
    {
        if (word == ".") // окрема крапка — дописуємо до попереднього слова
        {
            sentence += ".";
            hasDot = true;
            break;
        }

        if (wordsRead > 0)
            sentence += " ";
        sentence += word;
        wordsRead++;

        if (word[word.length() - 1] == '.') // слово з крапкою — кінець речення
        {
            hasDot = true;
            break;
        }
    }

    if (!hasDot)
    {
        cin.clear(); // ввід скінчився без крапки
        printf("Помилка: речення має завершуватися крапкою. Текст не змінено.\n");
        return;
    }
    clearInput(); // прибрати залишок рядка після слова з крапкою

    if (sentence.length() > (size_t)MAX_LEN || !checkIfCorrect(sentence.c_str()))
    {
        printf("Помилка: речення має складатися з латинських літер, цифр\n");
        printf("і пробілів, завершуватися крапкою й мати до %d символів. Текст не змінено.\n", MAX_LEN);
        return;
    }

    setText(text, sentence, words, count); // новий текст і новий масив слів

    printf("Прочитано слів: %d\n", wordsRead);
    printf("Новий текст: \"%s\"\n", text);
    printf("Довжина: %d\n", (int)strlen(text));
}

// ===================== Головна функція =====================

// Ввід і перевірка тексту, розбиття на слова, меню до вибору «0»,
// звільнення пам'яті перед завершенням
int main()
{
    char text[MAX_LEN + 1];
    int choice = -1;

    printf("Введіть текст (до %d символів, крапка в кінці):\n", MAX_LEN);
    if (fgets(text, sizeof(text), stdin) == nullptr)
    {
        printf("Помилка: текст не введено.\n");
        return 0;
    }

    // Якщо в буфері немає Enter, рядок не вмістився: текст довший за 255
    if (strchr(text, '\n') == nullptr && strlen(text) == (size_t)MAX_LEN)
    {
        printf("Помилка: текст довший за %d символів.\n", MAX_LEN);
        return 0;
    }
    text[strcspn(text, "\n")] = '\0'; // прибрати Enter

    if (!checkIfCorrect(text))
    {
        printf("Помилка: текст має складатися з латинських літер, цифр\n");
        printf("і пробілів та завершуватися крапкою.\n");
        return 0;
    }

    int count = 0;
    char **words = splitWords(text, count);

    do
    {
        printf("\n---------------- Редактор текстового повідомлення ----------------\n");
        printf("1  Показати текст і статистику\n"
               "2  Таблиця слів\n"
               "3  Замінити слово\n"
               "4  Порівняти два слова\n"
               "5  Інформація про символ\n"
               "6  Ввести нове речення\n"
               "0  Вийти\n"
               "Ваш вибір: ");

        int res = scanf("%d", &choice);
        if (res == EOF)
            break; // ввід закінчився — виходимо з меню
        if (res != 1)
        {
            printf("Помилка: введіть номер пункту меню.\n");
            clearInput();
            choice = -1;
            continue;
        }
        clearInput(); // прибрати залишок рядка після числа

        switch (choice)
        {
        case 1:
            showStats(text, count);
            break;
        case 2:
            showWordTable(words, count);
            break;
        case 3:
            replaceWord(text, words, count);
            break;
        case 4:
            compareWords();
            break;
        case 5:
            charInfo(text);
            break;
        case 6:
            newSentence(text, words, count);
            break;
        case 0:
            break;
        default:
            printf("Помилка: пункту %d немає в меню.\n", choice);
        }

    } while (choice != 0);

    freeWords(words, count); // уся динамічна пам'ять звільняється
    return 0;
}
