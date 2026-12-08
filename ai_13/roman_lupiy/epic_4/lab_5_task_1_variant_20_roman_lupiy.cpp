// Лабораторна робота №5. Варіант 20.
// Знайти мінімальний з неповторюваних елементів двовимірного масиву.
#include <iostream>
using namespace std;

const int MAXN = 10;             // максимальна кількість рядків і стовпців

// Введення масиву з клавіатури
bool inputArray(int a[][MAXN], int n, int m)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (!(cin >> a[i][j]))
                return false;
    return true;
}

// Друк масиву
void printArray(int a[][MAXN], int n, int m)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
            cout << a[i][j] << "\t";
        cout << endl;
    }
}

// Скільки разів значення value зустрічається в масиві
int countValue(int a[][MAXN], int n, int m, int value)
{
    int cnt = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (a[i][j] == value)
                cnt++;
    return cnt;
}

// Пошук мінімального з неповторюваних (таких, що зустрічаються рівно 1 раз)
// елементів. Повертає false, якщо таких елементів немає.
bool minUnique(int a[][MAXN], int n, int m, int &result)
{
    bool found = false;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (countValue(a, n, m, a[i][j]) == 1)
                if (!found || a[i][j] < result)
                {
                    result = a[i][j];
                    found = true;
                }
    return found;
}

int main()
{
    int a[MAXN][MAXN];
    int n, m, res;

    cout << "Кількість рядків (1.." << MAXN << "): ";
    if (!(cin >> n) || n < 1 || n > MAXN)
    {
        cout << "Некоректна кількість рядків." << endl;
        return 1;
    }
    cout << "Кількість стовпців (1.." << MAXN << "): ";
    if (!(cin >> m) || m < 1 || m > MAXN)
    {
        cout << "Некоректна кількість стовпців." << endl;
        return 1;
    }

    cout << "Введіть елементи масиву (" << n << " x " << m << "):" << endl;
    if (!inputArray(a, n, m))
    {
        cout << "Некоректний елемент масиву." << endl;
        return 1;
    }

    cout << "Масив:" << endl;
    printArray(a, n, m);

    if (minUnique(a, n, m, res))
        cout << "Мінімальний з неповторюваних елементів: " << res << endl;
    else
        cout << "Неповторюваних елементів у масиві немає." << endl;

    return 0;
}