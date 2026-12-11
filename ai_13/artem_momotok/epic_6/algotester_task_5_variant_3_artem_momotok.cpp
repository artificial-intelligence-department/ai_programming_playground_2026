/*
    Algotester Lab 5, Variant 3, Момоток Артем, ШІ-13
*/
#include <iostream>
using namespace std;

int main() {
    int n, m, x, y;
    cin >> n >> m;
    cin >> x >> y;

    int a = n - x;
    if (x - 1 > a) a = x - 1;

    int b = m - y;
    if (y - 1 > b) b = y - 1;

    int H = a + b;

    for (int i = 1; i <= n; i++) {
        int di = i - x;
        if (di < 0) di = -di;

        for (int j = 1; j <= m; j++) {
            int dj = j - y;
            if (dj < 0) dj = -dj;

            cout << H - di - dj;
            if (j < m) cout << ' ';
        }
        cout << '\n';
    }
    return 0;
}