#include <iostream>
using namespace std;

/*
Завдання 5, Шахова дошка
Група: ШІ-11
Автор: Щербак Орислав
*/

int main() {
    // Критерій 7: в коді використаний двовимірний масив 
    char board[8][8];
    int white = 0;
    int wrong = 0;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            cin >> board[i][j];
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == 'W') {
                white++;
                if ((i + j) % 2 == 1) {
                    wrong++;
                }
            }
        }
    }
    if (white != 32) {
        cout << "NI" << endl;
    } else {
        cout << "TAK" << endl;
        cout << wrong << endl;
    }
    return 0;
}