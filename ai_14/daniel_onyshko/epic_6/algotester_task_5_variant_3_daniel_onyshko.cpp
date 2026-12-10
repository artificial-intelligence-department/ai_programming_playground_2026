// Algotester Lab 5v3 (карта гори)
#include <iostream>
using namespace std;

// модуль числа
int absValue(int a)
{
    if (a < 0)
        return -a;
    return a;
}

int main()
{
    int n, m, x, y;
    cin >> n >> m;
    cin >> x >> y;

    // відстань рахуємо по клітинках, які мають спільну сторону
    int maxDist = 0;
    int corners[4][2] = {{1, 1}, {1, m}, {n, 1}, {n, m}};
    for (int i = 0; i < 4; i++)
    {
        int d = absValue(corners[i][0] - x) + absValue(corners[i][1] - y);
        if (d > maxDist)
            maxDist = d;
    }

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            int dist = absValue(i - x) + absValue(j - y);
            cout << maxDist - dist;
            if (j < m)
                cout << " ";
        }
        cout << "\n";
    }

    return 0;
}