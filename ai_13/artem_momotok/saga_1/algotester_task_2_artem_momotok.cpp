// Коні ходять по шахівниці
#include <iostream>
#include <string>
using namespace std;

int dx[8] = {1, 2, 2, 1, -1, -2, -2, -1};
int dy[8] = {2, 1, -1, -2, -2, -1, 1, 2};

// Вимога: рекурсивна функція. markKnights викликає сама себе для наступного коня зі списку, а умова index == n зупиняє рекурсію.
void markKnights(int index, int n, string fields[], char board[8][8]) {
    if (index == n) {
        return;
    }
    int col = fields[index][0] - 'a';
    int row = fields[index][1] - '1';
    for (int k = 0; k < 8; k++) {
        int newCol = col + dx[k];
        int newRow = row + dy[k];
        if (newCol >= 0 && newCol < 8 && newRow >= 0 && newRow < 8) {
            board[7 - newRow][newCol] = 'K';
        }
    }
    markKnights(index + 1, n, fields, board);
}

int main() {
    int n;
    cin >> n;
    string fields[64];
    for (int i = 0; i < n; i++) {
        cin >> fields[i];
    }

    char board[8][8];
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = '.';
        }
    }

    markKnights(0, n, fields, board);

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            cout << board[i][j];
        }
        cout << endl;
    }
    return 0;
}