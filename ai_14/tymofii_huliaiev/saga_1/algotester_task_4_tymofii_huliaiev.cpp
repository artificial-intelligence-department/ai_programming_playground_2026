#include <iostream>
#include <string>

using namespace std;

const int MAX_SIZE = 10;

int main() {
    int n;
    string message;
    cin >> n >> message;

    int k = 0;
    // Do while цикл: підбираємо сторону квадрата k, доки k * k не дорівнює довжині листа
    do {
        k++;
    } while (k * k < n);

    // Двовимірний масив: зашифрований лист записуємо в квадрат k x k по рядках
    char square[MAX_SIZE][MAX_SIZE];
    for (int row = 0; row < k; row++) {
        for (int col = 0; col < k; col++) {
            square[row][col] = message[row * k + col];
        }
    }

    string result = "";
    for (int line = 0; line <= 2 * (k - 1); line++) {
        for (int row = 0; row < k; row++) {
            int col = line - row;
            // Оператори break і continue: пропускаємо клітинки поза квадратом і виходимо, коли діагональ скінчилась
            if (col >= k) {
                continue;
            }
            if (col < 0) {
                break;
            }
            result += square[row][col];
        }
    }

    cout << result << endl;
    return 0;
}