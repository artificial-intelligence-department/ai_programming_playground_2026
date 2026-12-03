/*
Algotester lab 5
Варіант: 1
Автор: Петро Стецюк
Група: ШІ-12
*/
#include <iostream>

using namespace std;

int main() {
    unsigned long long a;
    int n;
    cin >> a >> n;
    int board[8][8];
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            board[r][c] = a % 2;
            a = a/2;
        }
    }
    for (int i = 0; i < n; i++) {
        int r, c;
        cin >> r >> c;
        r--;
        c--;

        for (int j = 0; j < 8; j++) {
            board[r][j] = 1 - board[r][j];
        }
        for (int i_row = 0; i_row < 8; i_row++) {
            if (i_row != r) 
            {
                board[i_row][c] = 1 - board[i_row][c];
            }
        }
    }
    unsigned long long b = 0;
    unsigned long long power2 = 1; 

    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            if (board[r][c] == 1) {
                b = b + power2;
            }
            power2 = power2 * 2; 
        }
    }
    cout << b;
}