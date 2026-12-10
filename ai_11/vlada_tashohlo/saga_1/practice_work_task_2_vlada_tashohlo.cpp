#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main() {
    // Дійсна змінна float задає крок таблиці.
    float step = 1.0f;
    const double epsilon = 1e-12;
    const int rows = 11;
    // Двовимірний масив зберігає пари x і y, одновимірний — ознаки визначеності.
    double table[rows][2] = {};
    bool defined[rows] = {};

    // Цикл for з цілочисельним індексом заповнює таблицю.
    for (int i = 0; i < rows; ++i) {
        double x = -5.0 + i * step;
        table[i][0] = x;
        if (abs(x) < epsilon) continue;  // Пропускаємо ділення на нуль.

        // Розгалуження if/else вибирає формулу за модулем x.
        if (abs(x) <= 3.0) {
            table[i][1] = pow(sin(x + 0.4), 2) / (4.0 * x * x);
        } else {
            table[i][1] = pow(x, 4) + 2.0 * x * x * cos(x);
        }
        defined[i] = true;
    }

    cout << "x\ty\n" << fixed << setprecision(6);
    for (int i = 0; i < rows; ++i) {
        cout << table[i][0] << '\t';
        if (defined[i]) cout << table[i][1] << '\n';
        else cout << "undefined\n";
    }
    return 0;
}
