#include <iostream>
using namespace std;

int main(){

    unsigned long long a;
    int N;
    cin >> a >> N;

    bool board[8][8];

    for (int i = 0; i < 8; i++) { 
        for (int j = 0; j < 8; j++) {
            board[i][j] = (a % 2 == 1);
            a /= 2;
        }
    }

    for (int k = 0; k < N; k++) {
        int row, col;
        cin >> row >> col;

        for (int j = 0; j < 8; j++) {
            board[row-1][j] = !board[row-1][j];
        }
        for (int i = 0; i < 8; i++) {
            if (i != row-1) {
                board[i][col-1] = !board[i][col-1];
            }
        }
    }

    unsigned long long result = 0;
    unsigned long long pow = 1;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j]) {
                result += pow;
            }
            pow *= 2;
        }
    }
    cout << result << "\n";
    return 0;
}