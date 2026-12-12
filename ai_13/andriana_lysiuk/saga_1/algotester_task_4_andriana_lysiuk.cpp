#include <iostream>

using namespace std;

int main() {
    //вимога 7: двовимірний масив для зберігання стану шахівниці 8x8
    char board[8][8];
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = '.';
        }
    }

    int n;
    cin >> n;

    int dx[8] = {-2, -2, -1, -1,  1,  1,  2,  2};
    int dy[8] = {-1,  1, -2,  2, -2,  2, -1,  1};
    int marked = 0;

    //вимога 8: цикл do while для обробки n коней (за умовою n >= 1)
    do {
        char colChar;
        int rowNum;
        cin >> colChar >> rowNum;

        int r = 8 - rowNum;
        int c = colChar - 'a';

        for (int d = 0; d < 8; d++) {
            int nr = r + dx[d];
            int nc = c + dy[d];
            if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8 && board[nr][nc] == '.') {
                board[nr][nc] = 'K';
                marked++;
            }
        }

        //вимога 11 (break): якщо всі 64 клітинки вже позначені як доступні, решту коней не перевіряємо
        if (marked == 64) {
            break;
        }
    } while (--n > 0);

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            cout << board[i][j];
        }
        cout << endl;
    }

    return 0;
}