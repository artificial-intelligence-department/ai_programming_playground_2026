/*
Algotester Lab 6. Варіант 1.
Автор: Illia Strazhets
Група: AI-13
Завдання: дано N слів та число K. Вивести букви тих слів, які зустрічаються
в тексті не менше K разів. Великі й малі букви вважаються однаковими.
Букви виводяться малими, кожна один раз, від останньої до першої в алфавіті.
Якщо таких букв немає — вивести "Empty!".

Алгоритм: перевести слова в малі букви й відсортувати — однакові слова
стануть поруч. Пройти групами однакових слів; якщо в групі >= K слів,
позначити букви слова в масиві used[26]. Вивести позначені букви від 'z' до 'a'.
*/
#include <iostream>
#include <string>
#include <cctype>
#include <algorithm>
using namespace std;

const int MAX_N = 100000; // за умовою N <= 10^5

// Глобально: 10^5 рядків завеликі для стеку main()
string words[MAX_N];

int main()
{
    int n = 0, k = 0;
    cin >> n >> k;
    if (cin.fail() || n < 1 || n > MAX_N)
        return 0;

    // Ввід слів і переведення в малі букви
    for (int i = 0; i < n; i++)
    {
        cin >> words[i];
        for (int j = 0; j < (int)words[i].length(); j++)
            words[i][j] = tolower(words[i][j]);
    }

    // Після сортування однакові слова стоять поруч
    sort(words, words + n);

    // used[0] — 'a', ..., used[25] — 'z'
    bool used[26] = {false};

    // Прохід групами: i — початок групи, j — перше слово після неї
    int i = 0;
    while (i < n)
    {
        int j = i;
        while (j < n && words[j] == words[i])
            j++;

        // Слово зустрілось j - i разів: якщо досить — позначаємо його букви
        if (j - i >= k)
        {
            for (int t = 0; t < (int)words[i].length(); t++)
            {
                char c = words[i][t];
                if (c >= 'a' && c <= 'z')
                    used[c - 'a'] = true;
            }
        }

        i = j; // перехід до наступної групи
    }

    // Кількість позначених букв
    int m = 0;
    for (int c = 0; c < 26; c++)
        if (used[c])
            m++;

    if (m == 0)
    {
        cout << "Empty!" << endl;
        return 0;
    }

    // Вивід від 'z' до 'a' через пробіл
    cout << m << endl;
    bool first = true;
    for (int c = 25; c >= 0; c--)
    {
        if (used[c])
        {
            if (!first)
                cout << " ";
            cout << (char)('a' + c);
            first = false;
        }
    }
    cout << endl;

    return 0;
}
