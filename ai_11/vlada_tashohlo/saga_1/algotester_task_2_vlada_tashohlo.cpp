#include <iostream>
#include <string>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    string grid[99];
    for (int i = 0; i < n; ++i) {
        cin >> grid[i];
    }

    // Цілочисельна константа задає максимальну кількість операцій.
    const int maxOperations = 3333;
    int x1[maxOperations], x2[maxOperations];
    int y1[maxOperations], y2[maxOperations], color[maxOperations];
    int count = 0;

    // Цикл for обробляє матрицю смужками по три рядки.
    for (int top = 0; top < n; top += 3) {
        // Спочатку зафарбовуємо стовпці з шаблоном 101 у білий.
        for (int col = 0; col < m; ++col) {
            if (grid[top][col] == '1' &&
                grid[top + 1][col] == '0' &&
                grid[top + 2][col] == '1') {
                x1[count] = top + 1;
                x2[count] = top + 3;
                y1[count] = col + 1;
                y2[count] = col + 1;
                color[count] = 1;
                ++count;
            }
        }

        // Центральний рядок смужки робимо чорним.
        x1[count] = top + 2;
        x2[count] = top + 2;
        y1[count] = 1;
        y2[count] = m;
        color[count] = 0;
        ++count;

        // Для інших стовпців одиниці утворюють один суцільний відрізок.
        for (int col = 0; col < m; ++col) {
            if (grid[top][col] == '1' &&
                grid[top + 1][col] == '0' &&
                grid[top + 2][col] == '1') {
                continue;  // Пропускаємо вже оброблений стовпець.
            }

            int first = -1;
            int last = -1;

            for (int row = 0; row < 3; ++row) {
                if (grid[top + row][col] == '1') {
                    if (first == -1) first = row;
                    last = row;
                }
            }

            if (first != -1) {
                x1[count] = top + first + 1;
                x2[count] = top + last + 1;
                y1[count] = col + 1;
                y2[count] = col + 1;
                color[count] = 1;
                ++count;
            }
        }
    }

    cout << count << '\n';
    for (int i = 0; i < count; ++i) {
        cout << x1[i] << ' ' << x2[i] << ' '
             << y1[i] << ' ' << y2[i] << ' '
             << color[i] << '\n';
    }

    return 0;
}
