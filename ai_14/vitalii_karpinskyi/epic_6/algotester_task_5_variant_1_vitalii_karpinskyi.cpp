#include <iostream>

using namespace std;

int main() {
    unsigned long long a;
    int n;
    cin >> a;
    cin >> n;

    int board[8][8];
    // Переводимо число у матрицю 8х8 (двійкова система)
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = a % 2;
            a /= 2;
        }
    }
    for (int k = 0; k < n; k++) {
        int r, c;
        cin >> r;
        cin >> c;
        r--;
        c--; // переводимо координати з 1\8 у 0\7

        for (int i = 0; i < 8; i++) {
            board[r][i] = 1 - board[r][i];
        }
        for (int i = 0; i < 8; i++) {
            board[i][c] = 1 - board[i][c];
        }
        board[r][c] = 1 - board[r][c];
    }
    unsigned long long b = 0;
    unsigned long long p = 1;
    // збираємо матрицю назад у десяткове число
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            if (board[r][c] == 1) {
                b += p;
            }
            p *= 2;
        }
    }

    cout << b << endl;
    
    return 0;
}