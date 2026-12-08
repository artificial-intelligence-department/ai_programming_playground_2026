// Лабораторна робота №4. Варіант 20.
// Двонаправлене кільце на основі динамічного масиву.
#include <iostream>
using namespace std;

// ---- операції кільця ----
// Наступний елемент (вправо): після останнього йде перший
int nextIndex(int i, int n)
{
    return (i + 1) % n;
}

// Попередній елемент (вліво): перед першим іде останній
int prevIndex(int i, int n)
{
    return (i - 1 + n) % n;
}

// Друк кільця вліво, починаючи з K-ого елемента (K рахується з 1)
void printLeft(int a[], int n, int k)
{
    int i = k - 1;
    for (int c = 0; c < n; c++)
    {
        cout << a[i] << " ";
        i = prevIndex(i, n);
    }
    cout << endl;
}

// Друк кільця вправо, починаючи з K-ого елемента (K рахується з 1)
void printRight(int a[], int n, int k)
{
    int i = k - 1;
    for (int c = 0; c < n; c++)
    {
        cout << a[i] << " ";
        i = nextIndex(i, n);
    }
    cout << endl;
}

// Додає елемент 0 після кожного елемента з індексом, кратним 5
// (індекси 0, 5, 10, ...). Створює новий масив і звільняє старий.
void insertZeros(int *&a, int &n)
{
    int newLen = n + (n + 4) / 5;
    int *b = new int[newLen];
    int w = 0;
    for (int i = 0; i < n; i++)
    {
        b[w++] = a[i];
        if (i % 5 == 0)
            b[w++] = 0;
    }
    delete[] a;
    a = b;
    n = newLen;
}

int main()
{
    int n, k;

    cout << "Кількість елементів кільця: ";
    if (!(cin >> n) || n < 1)
    {
        cout << "Некоректна кількість елементів." << endl;
        return 1;
    }

    int *a = new int[n];
    cout << "Елементи кільця:" << endl;
    for (int i = 0; i < n; i++)
    {
        if (!(cin >> a[i]))
        {
            cout << "Некоректний елемент." << endl;
            delete[] a;
            return 1;
        }
    }

    cout << "K (1.." << n << "): ";
    if (!(cin >> k) || k < 1 || k > n)
    {
        cout << "Некоректне значення K." << endl;
        delete[] a;
        return 1;
    }

    cout << "Від K-ого елемента вліво: ";
    printLeft(a, n, k);

    insertZeros(a, n);

    cout << "Від K-ого елемента вправо: ";
    printRight(a, n, k);

    delete[] a;
    return 0;
}
