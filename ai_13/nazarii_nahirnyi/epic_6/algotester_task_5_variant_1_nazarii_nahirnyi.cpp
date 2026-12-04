#include <iostream>
using namespace std;

int main() {
    unsigned long long board, one = 1;
    int count;
    cin >> board >> count;
    for (int spell = 0; spell < count; spell++) {
        int row, column;
        cin >> row >> column;
        for (int cell = 0; cell < 8; cell++) {
            board ^= one << ((row - 1) * 8 + cell);
            if (cell != row - 1) board ^= one << (cell * 8 + (column - 1));
        }
    }
    cout << board << "\n";
    return 0;
}