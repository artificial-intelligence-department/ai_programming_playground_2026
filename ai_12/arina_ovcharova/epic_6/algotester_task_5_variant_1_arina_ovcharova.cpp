// Algotester Lab 5, варіант 1 - магічні кулі на дошці 8 x 8
// стан дошки записаний одним 8-байтним числом: молодший байт - перший рядок,
// молодший біт байта - перший стовпець; закляття перемикає весь рядок і стовпець кулі

#include <iostream>

using namespace std;

const int SIZE = 8;

// розпаковую число в двовимірний масив: біт з номером row * 8 + col
void decode(unsigned long long a, bool board[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            int bit = row * SIZE + col;
            board[row][col] = (a >> bit) & 1ULL;
        }
    }
}

// збираю масив назад в одне число
unsigned long long encode(bool board[SIZE][SIZE]) {
    unsigned long long b = 0;
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (board[row][col]) {
                b |= 1ULL << (row * SIZE + col);
            }
        }
    }
    return b;
}

// закляття над кулею (r, c): усі кулі рядка r і стовпця c змінюють стан,
// сама куля (r, c) лежить і в рядку, і в стовпці, але змінюється один раз
void castSpell(bool board[SIZE][SIZE], int r, int c) {
    for (int col = 0; col < SIZE; col++) {
        board[r][col] = !board[r][col];
    }
    for (int row = 0; row < SIZE; row++) {
        if (row != r) {
            board[row][c] = !board[row][c];
        }
    }
}

int main() {
    unsigned long long a;
    int n;
    cin >> a >> n;
    bool board[SIZE][SIZE];
    decode(a, board);
    for (int i = 0; i < n; i++) {
        int r, c;
        cin >> r >> c;
        castSpell(board, r - 1, c - 1);   // у вводі нумерація з 1
    }
    cout << encode(board) << endl;
    return 0;
}
