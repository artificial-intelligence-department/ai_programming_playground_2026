#include <iostream>
using namespace std;

// Критерій 12: рекурсивна функція, сума n членів = n-й член + сума попередніх n-1
int sumOdd(int n) {
    if (n <= 0) return 0;
    return (2 * n - 1) + sumOdd(n - 1);
}

int main() {
    // Критерій 1: цілочисельна змінна, кількість членів ряду n
    int n;
    cout << "Введіть кількість членів ряду n: ";
    cin >> n;

    cout << "Ряд: ";
    // Критерій 10: for цикл, виводимо n членів ряду
    for (int i = 1; i <= n; i++) {
        cout << 2 * i - 1 << " ";
    }
    cout << endl;

    cout << "Сума перших " << n << " членів = " << sumOdd(n) << endl;
    return 0;
}
