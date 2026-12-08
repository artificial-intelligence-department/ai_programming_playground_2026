#include <iostream>

using namespace std;

int main() {
    const int side = 8;
    const int offsets[][2] = {
        {2, 1}, {2, -1}, {-2, 1}, {-2, -1},
        {1, 2}, {1, -2}, {-1, 2}, {-1, -2}
    };

    char board[side][side];
    for (int i = 0; i < side; ++i) {
        for (int j = 0; j < side; ++j) {
            board[i][j] = '.';
        }
    }

    int count;
    if (!(cin >> count)) return 0;
    for (int i = 0; i < count; ++i) {
        char file;
        int rank;
        cin >> file >> rank;
        for (const auto& offset : offsets) {
            const int row = rank - 1 + offset[0];
            const int col = file - 'a' + offset[1];
            if (row >= 0 && row < side && col >= 0 && col < side) {
                board[row][col] = 'K';
            }
        }
    }

    for (int row = side - 1; row >= 0; --row) {
        for (int col = 0; col < side; ++col) {
            cout << board[row][col];
        }
        cout << '\n';
    }
}
