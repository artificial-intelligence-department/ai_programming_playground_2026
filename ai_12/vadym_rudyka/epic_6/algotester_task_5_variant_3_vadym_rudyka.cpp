#include <iostream>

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
    int maxDist = dx + dy;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int di = i - x;
            if (di < 0) {
                di = -di;
            }
            
            int dj = j - y;
            if (dj < 0) {
                dj = -dj;
            }

            if (j > 1) {
                cout << ' ';
            }
            cout << maxDist - di - dj;
        }
        cout << "\n";
    }

    return 0;
}