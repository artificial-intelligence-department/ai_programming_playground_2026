#include <iostream>

using namespace std;

int main() {

    int x = 0;
    int y = 0;
    int z = 0;

    cin >> x >> y >> z;

    int board[9][9] = {                    // Критерій 7 - в коді використаний двовимірний масив для таблиці судоку
        {1, 2, 3, 4, 5, 6, 7, 8, 9},
        {7, 8, 9, 1, 2, 3, 4, 5, 6},
        {4, 5, 6, 7, 8, 9, 1, 2, 3},
        {2, 3, 4, 5, 6, 7, 8, 9, 1},
        {8, 9, 1, 2, 3, 4, 5, 6, 7},
        {5, 6, 7, 8, 9, 1, 2, 3, 4},
        {3, 4, 5, 6, 7, 8, 9, 1, 2},
        {9, 1, 2, 3, 4, 5, 6, 7, 8},
        {6, 7, 8, 9, 1, 2, 3, 4, 5}
    };

    int zmina = board[x - 1][y - 1];

    for (int i = 0; i < 9; i++) {

        if (zmina == z) {
            break;
        }

        for (int j = 0; j < 9; j++) {

            if (board[i][j] != zmina && board[i][j] != z) {     // Критерій 11 - break виходить із циклу, якщо число вже стоїть, а continue пропускає клітинки, які не треба міняти
                continue;
            }

            if (board[i][j] == zmina) {
                board[i][j] = z;
            }
            else {
                board[i][j] = zmina;
            }
        }
    }

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            cout << board[i][j];
            if (j < 8) {
                cout << " ";
            }
        }
        cout << endl;
    }

    return 0;
}
