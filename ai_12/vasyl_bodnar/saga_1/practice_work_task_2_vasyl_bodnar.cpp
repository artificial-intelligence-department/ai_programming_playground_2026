#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

int main() {
    const double h = 1.0;
    const double left = -5.0;
    const double right = 5.0;

    cout << fixed << setprecision(4);
    cout << "    x          y\n";

    int steps = (int)(round((right - left) / h)); // виконаний критері 1: цілочисельна змінна. steps зберігає кількість кроків циклу
    for (int k = 0; k <= steps; ++k) { // виконаний критерій 10: цикл for. Перебирає всі значення x від -5 до 5
        double x = left + k * h;

        cout << setw(6) << x << "   ";

        if(fabs(x) <= 3.0){ // виконаний критерій 5: умовний оператор if. Розгалуження формули залежно від |x|
            if (x == 0.0) {
                cout << "невизначеність(x = 0)\n";
            } else {
                double s = sin(x + 0.4);
                double y = (s * s) / (4.0 * x * x);
                cout << y << "\n";
            }
        } else{
            double x2 = x * x;
            double y = x2 * x2 + 2.0 * x2 * cos(x);
            cout << y << "\n";
        }
    }
    return 0;
}