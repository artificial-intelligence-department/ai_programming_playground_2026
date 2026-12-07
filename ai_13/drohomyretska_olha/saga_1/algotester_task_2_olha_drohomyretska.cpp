#include <iostream>
#include <cstdlib>
using namespace std;

int main() {
    int n;
    cin >> n;

    //Критерій 7 - двовимірний масив позначає доступні для ходу клітинки
    int board[8][8] = {0};

    int count = 0;
    //Критерій 8 - do while опрацьовує кожного коня
    do {
        char letter;
        int number;
        cin >> letter >> number;

        int x = letter - 'a';
        int y = number - 1;

        for (int row = 0; row < 8; row++) {
            for (int col = 0; col < 8; col++) {
               int dx = abs(col - x);
               int dy = abs(row - y);

               if ((dx == 1 && dy == 2) || (dx == 2 && dy == 1)) {
                   board[row][col] = 1;
                }
            }
        }
        count++;
    } while (count < n);
    for (int row = 7; row >= 0; row--) {
        for (int col = 0; col < 8; col++) {
            cout << (board[row][col] == 1 ? 'K' : '.');
        }
        cout << '\n';
    }
    return 0;
}