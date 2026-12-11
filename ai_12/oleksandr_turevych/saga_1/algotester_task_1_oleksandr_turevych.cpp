#include <iostream>

using namespace std;

// 16. Своя структура даних (struct) використана для зберігання координат і значення заданої клітинки судоку
struct Cell {
    int row;
    int col;
    int value;
};

int main() {
    Cell target;
    cin >> target.row >> target.col >> target.value;

    // 7. Двовимірний масив використаний для зберігання та заповнення таблиці судоку розміром 9 на 9
    int grid[9][9];

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            grid[i][j] = (i * 3 + i / 3 + j) % 9 + 1;
        }
    }

    int currentValue = grid[target.row - 1][target.col - 1];

    if (currentValue != target.value) {
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                if (grid[i][j] == currentValue) {
                    grid[i][j] = target.value;
                } else if (grid[i][j] == target.value) {
                    grid[i][j] = currentValue;
                }
            }
        }
    }

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            cout << grid[i][j];
            if (j < 8) {
                cout << " ";
            }
        }
        cout << endl;
    }

    return 0;
}
