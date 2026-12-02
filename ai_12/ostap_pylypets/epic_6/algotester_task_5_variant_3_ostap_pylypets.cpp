/*Algotester 5 v3
Остап Пилииець ШІ-12*/
#include <iostream>
using namespace std;

int main() {
    int n, m, x, y;
    cin >> n >> m >> x >> y;

    int vertical = (x - 1 > n - x) ? x - 1 : n - x;
    int horizontal = (y - 1 > m - y) ? y - 1 : m - y;
    int peakHeight = vertical + horizontal;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int rowDistance = (i < x) ? x - i : i - x;
            int colDistance = (j < y) ? y - j : j - y;

            if (j > 1) {
                cout << ' ';
            }
            cout << peakHeight - rowDistance - colDistance;
        }
        cout << '\n';
    }

    return 0;
}