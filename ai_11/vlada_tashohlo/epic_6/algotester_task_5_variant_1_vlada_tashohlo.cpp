
#include <iostream>
using namespace std;

int main() {
    bool board[8][8] = {};

    unsigned long long state;
    cin >> state;

    // Переносимо 64 біти числа у клітинки дошки
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            int bitPosition = row * 8 + col;
            board[row][col] = (state >> bitPosition) & 1ULL;
        }
    }

    int n;
    cin >> n;

    for (int i = 0; i < n; i++) {
        int R, C;
        cin >> R >> C;

        // У програмі індекси масиву починаються з 0
        R--;
        C--;

        // Перемикаємо весь рядок
        for (int col = 0; col < 8; col++) {
            board[R][col] = !board[R][col];
        }

        // Перемикаємо стовпець, крім клітинки на перетині:
        // вона вже перемкнулась під час обробки рядка
        for (int row = 0; row < 8; row++) {
            if (row != R) {
                board[row][C] = !board[row][C];
            }
        }
    }

    // Складаємо клітинки назад у число
    state = 0;

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            int bitPosition = row * 8 + col;

            if (board[row][col]) {
                state |= (1ULL << bitPosition);
            }
        }
    }

    cout << state;
    return 0;
}