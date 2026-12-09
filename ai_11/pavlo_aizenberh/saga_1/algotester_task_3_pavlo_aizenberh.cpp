//Перестановка
#include <iostream>
using namespace std;

int main() {
    // Вимога 1: цілочисельні змінні
    int n;
    long long k;

    // Вимога 15: введення даних
    cin >> n >> k;

    // Вимога 5: перевірка можливості побудови перестановки
    if (k % 2 != 0 || k > 1LL * n * n / 2) {
        cout << "NO";
        return 0;
    }

    // Вимоги 6, 17: динамічний одновимірний масив
    int* p = new int[n];

    // Вимога 10: цикл for для заповнення масиву
    for (int i = 0; i < n; i++) {
        p[i] = i + 1;
    }

    int left = 0;
    int right = n - 1;

    // Вимога 9: цикл while для побудови перестановки
    while (left < right) {

        // Вимога 11: break для завершення циклу
        // після досягнення необхідної суми
        if (k == 0)
            break;

        // Вимога 14: математичні операції
        int d = right - left;

        if (2LL * d > k)
            d = k / 2;

        int temp = p[left];
        p[left] = p[left + d];
        p[left + d] = temp;

        k -= 2LL * d;

        if (k == 0)
            break;

        left++;
        right--;
    }

    // Вимога 15: виведення результату
    cout << "YES" << endl;

    for (int i = 0; i < n; i++) {
        cout << p[i] << " ";
    }

    delete[] p;

    return 0;
}