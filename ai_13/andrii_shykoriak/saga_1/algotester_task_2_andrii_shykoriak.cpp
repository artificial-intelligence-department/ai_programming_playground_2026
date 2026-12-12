// Спекотні дні пінгівінів, Андрій Шикоряк, ШІ-13
#include <iostream>

using namespace std;

int main() {
    long long l, w, u, d;

    if (!(cin >> l >> w >> u >> d)) {
        cout << "Помилка: очікувалося чотири цілих числа." << endl;
        return 1;
    }
    if (l < 0 || w < 0 || u < 0 || d < 0) {
        cout << "Помилка: вхідні параметри не можуть бути від'ємними." << endl;
        return 1;
    }

    if (l <= w && l <= u + d) {
        cout << "Three times Sex on the Beach, please!" << endl;
    } else {
        cout << "Forget about the cocktails, man!" << endl;
    }

    return 0;
}
