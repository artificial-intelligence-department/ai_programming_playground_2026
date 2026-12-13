#include <iostream>
#include <cmath>

using namespace std;

int main() {
    double a = 5.3;
    double y = 1.1;
    double hx = 0.5;
    double x = -3;
    double res;
    // 9. Використано цикл while для перебору всіх вибраних значень х
    while (x < 3.0001) {
        // 5. Використано умовні оператори та розгалуження для різних випадків порівняння
        if ((x * x) + (y * y) <= a * a) {
            if (x == 0) {
                cout << "Функція невизначена у точці х = 0\n";
            } else {
                res = x / (15 * (x * x));
                cout << "Значення у точці x = " << x << ": " << res << "\n";
            }
        } else {
            res = x * x + exp(x);
            cout << "Значення у точці x = " << x << ": " << res << "\n";
        }
        x += hx;
    }

    return 0;
}