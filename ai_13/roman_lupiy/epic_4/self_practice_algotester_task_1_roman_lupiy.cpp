/*
Задача:  Цікаве листування (Self Practice Task 1)
Виконав: Лупій Роман
*/

#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int n;

    // Обробляємо всі листи до кінця вводу
    while (cin >> n) {
        int k = static_cast<int>(round(sqrt(static_cast<double>(n))));

        // Динамічний квадрат k x k
        char** square = new char*[k];
        for (int i = 0; i < k; i++) {
            square[i] = new char[k];
        }

        // Зашифрований рядок записуємо в квадрат по рядках
        for (int i = 0; i < k; i++) {
            for (int j = 0; j < k; j++) {
                cin >> square[i][j];
            }
        }

        // Розшифровуємо: читаємо діагоналі за зростанням i + j
        for (int d = 0; d < 2 * k - 1; d++) {
            for (int i = 0; i < k; i++) {
                int j = d - i;
                if (j >= 0 && j < k) {
                    cout << square[i][j];
                }
            }
        }
        cout << endl;

        for (int i = 0; i < k; i++) {
            delete[] square[i];
            square[i] = nullptr;
        }
        delete[] square;
        square = nullptr;
    }

    return 0;
}