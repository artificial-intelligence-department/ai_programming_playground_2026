/*
Епік 6. Algotester task 5, variant 3
Авторка: Софія Ліс
Група: ші-11
*/

#include <iostream>
#include <cmath>
using namespace std;

int main() {

    int n, m, x, y;
    cin >> n >> m;
    cin >> x >> y;

    int dx = x - 1;
    if (n - x > dx) {
        dx = n - x;
    }

    int dy = y - 1;
    if (m - y > dy) {
        dy = m - y;
    }

    int peak = dx + dy;

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            int dist = abs(i - x) + abs(j - y);
            cout << peak - dist;

            if (j < m)
            {
                cout << ' ';
            }
        }
        cout << '\n';
    }

    return 0;
}
