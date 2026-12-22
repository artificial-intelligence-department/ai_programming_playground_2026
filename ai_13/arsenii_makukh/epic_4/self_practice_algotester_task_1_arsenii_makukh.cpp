/*
Назва: Коні ходять по шахівниці
Автор: Макух Арсеній
Група: ШІ-13
*/

#include <iostream>
#include <string>

using namespace std;

int main() {
    char board[8][8];
    bool occupied[8][8] = {};
    int n;

    if (!(cin >> n) || n < 1 || n > 64) {
        cout << "Помилка введення кількості коней!" << endl;
        return 1;
    }

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = '.';
        }
    }

    int mx[8] = {1, 2, 2, 1, -1, -2, -2, -1};
    int my[8] = {2, 1, -1, -2, -2, -1, 1, 2};

    for (int i = 0; i < n; i++) {
        string position;

        if (!(cin >> position) || position.length() != 2 ||
            position[0] < 'a' || position[0] > 'h' ||
            position[1] < '1' || position[1] > '8') {
            cout << "Помилка введення координат!" << endl;
            return 1;
        }

        int x = position[0] - 'a';
        int y = position[1] - '1';

        if (occupied[y][x]) {
            cout << "На цій клітинці вже стоїть кінь!" << endl;
            return 1;
        }

        occupied[y][x] = true;

        for (int j = 0; j < 8; j++) {
            int newX = x + mx[j];
            int newY = y + my[j];

            if (newX >= 0 && newX < 8 && newY >= 0 && newY < 8) {
                board[newY][newX] = 'K';
            }
        }
    }

    for (int i = 7; i >= 0; i--) {
        for (int j = 0; j < 8; j++) {
            cout << board[i][j];
        }
        cout << endl;
    }

    return 0;
}