#include <iostream>

using namespace std;

int main() {
    // 100 — найбільша кількість рядків або стовпців за умовою.
    const int maxSide = 100;
    int flowers[maxSide][maxSide];
    int rowSum[maxSide]{}, columnSum[maxSide]{};

    int rows, columns;
    if (!(cin >> rows >> columns)) {
        return 0;
    }

    // Двовимірний масив зберігає поле, одновимірні — готові суми.
    int row = 0;
    while (row < rows) {
        for (int column = 0; column < columns; ++column) {
            cin >> flowers[row][column];
            rowSum[row] += flowers[row][column];
            columnSum[column] += flowers[row][column];
        }
        ++row;
    }

    int best = 0;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            // Квіти на перетині рядка і стовпця потрапили до обох сум.
            const int collected = rowSum[i] + columnSum[j] - flowers[i][j];
            if (collected > best) {
                best = collected;
            }
        }
    }
    cout << best << '\n';
}
