#include <iostream>

using namespace std;

int main() {
    const int maxSide = 100;
    const int alphabet = 26;
    int rows, cols;
    if (!(cin >> rows >> cols) ||
        rows < 1 || rows > maxSide || cols < 1 || cols > maxSide) {
        return 0;
    }

    char grid[maxSide][maxSide];
    int inRow[maxSide][alphabet]{};
    int inColumn[maxSide][alphabet]{};
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (!(cin >> grid[i][j])) return 1;
            const int letter = grid[i][j] - 'a';
            if (letter < 0 || letter >= alphabet) return 1;
            ++inRow[i][letter];
            ++inColumn[j][letter];
        }
    }

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            const int letter = grid[i][j] - 'a';
            if (inRow[i][letter] == 1 && inColumn[j][letter] == 1) {
                cout << grid[i][j];
            }
        }
    }
    cout << '\n';
}
