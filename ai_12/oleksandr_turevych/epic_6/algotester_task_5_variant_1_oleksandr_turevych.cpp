/*
 * Епік 6 - Algotester Lab 5, Варіант 1
 * Магічні кулі на дошці 8x8.
 *
 * Автор: Туревич Олександр
 * Група: ШІ-12
 */

#include <iostream>

using namespace std;

int main() {
    unsigned long long a;
    int n;

    cin >> a >> n;

    int board[8][8];

    // Розпаковуємо 64-бітне число у матрицю 8x8
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = a % 2;
            a = a / 2;
        }
    }


    for (int k = 0; k < n; k++) {
        int r, c;
        cin >> r >> c;

        r = r - 1;
        c = c - 1;

        for (int j = 0; j < 8; j++) {
            board[r][j] = 1 - board[r][j];
        }
        for (int i = 0; i < 8; i++) {
            board[i][c] = 1 - board[i][c];
        }

        board[r][c] = 1 - board[r][c];
    }


    unsigned long long b = 0;
    unsigned long long power = 1;

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == 1) {
                b = b + power;
            }
            power = power * 2;
        }
    }

    cout << b << endl;

    return 0;
}
