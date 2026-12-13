#include <iostream>
#include <cmath>

using namespace std;

int n, m, k = 0;
// 7. Використав двовимірний масив, щоб зберігати дані у вигляді таблиці з рядків і стовпців
char room[25][25];
int best_steps = 1000000;

void solve(int x, int y, int cnt, int steps) {
    if (steps >= best_steps) return;
    if (cnt == k) {
        best_steps = steps;
        return;
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (room[i][j] == '*') {
                room[i][j] = '.';
                int dist = abs(x - i) + abs(y - j);
                solve(i, j, cnt + 1, steps + dist);
                room[i][j] = '*';
            }
        }
    }
}

int main() {
    cin >> n >> m;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cin >> room[i][j];
            if (room[i][j] == '*') {
                k++;
            }
        }
    }

    if (k == 0) {
        cout << 0;
        return 0;
    }

    solve(0, 0, 0, 0);

    cout << best_steps + k;
    return 0;
}