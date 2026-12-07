#include <iostream>

using namespace std;

const int MAX_SIZE = 105;

int main() {
    int n, m;
    cin >> n >> m;

    // Критерій 7: двовимірний масив (зберігає таблицю символів кросворду розміром N x M)
    char grid[MAX_SIZE][MAX_SIZE];

    // Критерій 10: for цикл (використовується для построкового зчитування символів у сітку)
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> grid[i][j];
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            bool isRepeated = false;
            for (int col = 0; col < m; col++) {
                if (col == j) {
                    continue;
                }
                if (grid[i][col] == grid[i][j]) {
                    isRepeated = true;
                }
            }
            for (int row = 0; row < n; row++) {
                if (row == i) continue;
                if (grid[row][j] == grid[i][j]) {
                    isRepeated = true;
                }
            }
            if (!isRepeated) {
                cout << grid[i][j];
            }
        }
    }
    cout << endl;

    return 0;
}