#include <iostream>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    // Двовимірний масив зберігає таблицю з нулів та одиниць.
    char grid[100][100];

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> grid[i][j];
        }
    }

    int rowsWithOne = 0;
    int colsWithOne = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '0') {
                // Пропускаємо нуль і перевіряємо наступну клітинку.
                continue;
            }

            rowsWithOne++;
            // Знайшли одиницю, тому решту рядка можна пропустити.
            break;
        }
    }

    for (int j = 0; j < m; j++) {
        for (int i = 0; i < n; i++) {
            if (grid[i][j] == '0') {
                continue;
            }

            colsWithOne++;
            break;
        }
    }

    if (rowsWithOne == n || colsWithOne == m) {
        cout << "YES\n";
    } else {
        cout << "NO\n";
    }

    return 0;
}