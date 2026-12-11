#include <cmath>
#include <iostream>

using namespace std;

int main() {
    // Цілочисельна змінна — лічильник кількості від'ємних значень функції y
    int negativeCount = 0;

    // Цикл for — для послідовного перебору всіх 48 точок відрізка [0.3; 5] з кроком 0.1
    for (int i = 3; i <= 50; i++) {
        double x = i / 10.0;
        double y = cos(x * x) * exp(-x);

        // Умовний оператор (розгалуження if) — для перевірки, чи набуває функція від'ємного значення
        if (y < 0) {
            negativeCount++;
        }
    }

    cout << "Кількість від'ємних значень функції: " << negativeCount << endl;

    return 0;
}
