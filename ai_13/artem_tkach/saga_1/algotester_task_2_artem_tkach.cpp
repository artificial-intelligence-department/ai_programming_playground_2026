#include <iostream>
using namespace std;

void countWhite(char board[][9], int& whiteTotal, int& whiteWrong) {
    whiteTotal = 0;
    whiteWrong = 0;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == 'W') {
                whiteTotal++;
                int parity = (i + j) % 2;
                if (parity == 1) {
                    whiteWrong++;
                }
            }
        }
    }
}

int main() {
    // двовимірний масив: дошка 8x8
    char board[8][9];
    for (int i = 0; i < 8; i++) {
        cin >> board[i];
    }
    int whiteTotal = 0;
    int whiteWrong = 0;
    countWhite(board, whiteTotal, whiteWrong);
    if (whiteTotal != 32) {
        cout << "NI" << endl;
    } else {
        cout << "TAK" << endl;
        cout << whiteWrong << endl;
    }
    return 0;
}
