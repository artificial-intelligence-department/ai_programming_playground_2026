#include <iostream>

int main() {
    unsigned long long a; std::cin >> a;
    int N; std::cin >> N;
    int row, col;

    bool arrB[8][8] = {false};
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            int bit = 8 * i + j;
            arrB[i][j] = (a >> bit) & 1ULL;
        }
    }

    for (int k = 0; k < N; k++) {
        std::cin >> row >> col;
        row--; col--;

        for (int i = 0; i < 8; i++) 
            arrB[i][col] = !arrB[i][col];
        for (int j = 0; j < 8; j++)
            if (j != col) arrB[row][j] = !arrB[row][j];
    }

    unsigned long long result = 0;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (arrB[i][j] == true) {
                result |= (1ULL << (8 * i + j));
            }
        }
    }
    std::cout << result;
    return 0;
}