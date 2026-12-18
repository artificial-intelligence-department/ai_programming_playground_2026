/*
Лабораторна робота №6. Варіант 21.
Автор: Illia Strazhets
Група: AI-13
Завдання: задано рядок (не більше 255 символів), слова в якому відокремлені
одним або кількома пробілами, а в кінці стоїть крапка. Знищити всі парні
слова в реченні (2-ге, 4-те, 6-те, ...) і вивести речення, що залишилось.
*/
#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;

const int MAX_LEN = 256;   // 255 символів тексту + '\0'
const int MAX_WORDS = 128; // у 255 символах щонайбільше 128 слів

// Перевірка, що речення закінчується крапкою (пробіли після неї ігноруються)
bool endsWithDot(const char *buf)
{
    int i = strlen(buf) - 1;
    // Пропускаємо пробіли в кінці рядка
    while (i >= 0 && buf[i] == ' ')
        i--;
    return i >= 0 && buf[i] == '.';
}

// Розбиття рядка на слова функцією strtok; кожне слово копіюється в окремий
// блок купи. Роздільники — пробіл і крапка, тож крапка до слів не потрапляє.
// Повертає кількість знайдених слів.
int splitWords(char *buf, char **words)
{
    int n = 0;
    char *t = strtok(buf, " ."); // перше слово
    while (t != NULL && n < MAX_WORDS)
    {
        words[n] = new char[strlen(t) + 1]; // +1 для '\0'
        strcpy(words[n], t);
        n++;
        t = strtok(NULL, " ."); // NULL — продовжити з місця зупинки
    }
    return n;
}

// Вивід непарних слів (1-ше, 3-тє, 5-те, ...) через пробіл з крапкою в кінці.
// Індекси в масиві починаються з 0, тому непарним словам відповідають 0, 2, 4, ...
void printOddWords(char **words, int n)
{
    for (int i = 0; i < n; i += 2)
    {
        // Пробіл ставимо перед кожним словом, крім першого
        if (i > 0)
            cout << " ";
        cout << words[i];
    }
    cout << "." << endl;
}

// Звільнення пам'яті: спершу кожне слово, потім сам масив покажчиків
void freeWords(char **words, int n)
{
    for (int i = 0; i < n; i++)
        delete[] words[i];
    delete[] words;
}

// Головна функція: ввід речення, перевірка коректності, вивід результату
int main()
{
    char buf[MAX_LEN];

    cout << "Введіть речення (до 255 символів, з крапкою в кінці):" << endl;

    // Читаємо цілий рядок разом із пробілами; NULL — вводу немає
    if (fgets(buf, sizeof(buf), stdin) == NULL)
    {
        cout << "Помилка: рядок не введено." << endl;
        return 1;
    }
    // Прибираємо Enter ('\n'), який fgets залишає в кінці рядка
    buf[strcspn(buf, "\n")] = '\0';

    if (!endsWithDot(buf))
    {
        cout << "Помилка: речення має закінчуватися крапкою." << endl;
        return 1;
    }

    char **words = new char *[MAX_WORDS];
    int n = splitWords(buf, words);

    if (n == 0)
    {
        cout << "Помилка: у реченні немає жодного слова." << endl;
        freeWords(words, n);
        return 1;
    }

    cout << "Речення без парних слів:" << endl;
    printOddWords(words, n);

    freeWords(words, n);
    return 0;
}
