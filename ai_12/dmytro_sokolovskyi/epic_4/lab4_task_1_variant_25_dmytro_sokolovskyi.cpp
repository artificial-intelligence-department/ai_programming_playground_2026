/*
    lab 4 v25
    Соколовський Дмитро
    ШІ-12
*/
#include <iostream>
using namespace std;

const int N = 100;

void circle(int a[], int n, int k)
{
    int i = k;
    for (int count = 0; count < n; count++)
    {
        cout << a[i] << " ";
        i--;              
        if (i < 0)
            i = n - 1;
    }
    cout << endl;
}

int main()
{
    int a[N];
    int n, k;

    cout << "Введіть кількість елементів: ";
    cin >> n;

    cout << "Введіть елементи кільця: ";
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }

    cout << "Введіть K: ";
    cin >> k;
    circle(a, n, k);

    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
            if (a[j] < a[j + 1])
            {
                int t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
            }
    }

    int m = 0;                 
    for (int i = 0; i < n; i++)
        if (a[i] % 2 == 0)
        {
            a[m] = a[i];
            m++;
        }
    n = m;                     
    cout << "Введіть K: ";
    cin >> k;
    cout << "Кільце після знищення непарних: ";
    circle(a, n, k);

    return 0;
}
