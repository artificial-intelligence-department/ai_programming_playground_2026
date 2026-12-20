/*
Задача:  Коні ходять по шахівниці (Self Practice Task 3)
Виконав:     Лупій Роман
*/

#include <iostream>
#include <string>
using namespace std;

int main() {
    int n;
    cin >> n;

    // Поле 8x8: рядок 0 — горизонталь 1, стовпець 0 — вертикаль a
    char board[8][8];
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = '.';
        }
    }

    // Вісім ходів коня: зміна однієї координати на 2, іншої — на 1
    const int dx[8] = {2, 2, -2, -2, 1, 1, -1, -1};
    const int dy[8] = {1, -1, 1, -1, 2, -2, 2, -2};

    for (int i = 0; i < n; i++) {
        string pos;
        cin >> pos;

        int col = pos[0] - 'a';        // a..h -> 0..7
        int row = pos[1] - '1';        // 1..8 -> 0..7

        for (int k = 0; k < 8; k++) {
            int nextRow = row + dx[k];
            int nextCol = col + dy[k];

            // Позначаємо клітинку лише після перевірки обох меж
            if (nextRow >= 0 && nextRow < 8 && nextCol >= 0 && nextCol < 8) {
                board[nextRow][nextCol] = 'K';
            }
        }
    }

    // Вивід від горизонталі 8 до горизонталі 1
    for (int i = 7; i >= 0; i--) {
        for (int j = 0; j < 8; j++) {
            cout << board[i][j];
        }
        cout << endl;
    }

    return 0;
}