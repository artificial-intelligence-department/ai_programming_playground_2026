#include <iostream>
using namespace std;
int main()
{
    int n;
    cin >> n;

    long long *a = new long long[n];
    for (int k = 0; k < n; k++)
        cin >> a[k];

    // кожен елемент зсуваємо ліворуч на своє місце
    for (int k = 1; k < n; k++)
    {
        long long key = a[k];
        int p = k - 1;
        for (; p >= 0 && a[p] > key; p--)
            a[p + 1] = a[p];
        a[p + 1] = key;
    }

    // мінімум і максимум на кожному кроці 
    long long answer = 0;
    for (int k = 0; k < n / 2; k++)
        if (a[k] + a[n - 1 - k] > answer)
            answer = a[k] + a[n - 1 - k];

    cout << answer << endl;

    delete[] a;
    a = nullptr;
    return 0;
}