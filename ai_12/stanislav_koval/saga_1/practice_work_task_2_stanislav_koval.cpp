#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

int main() {
    const double a = 2, b = 3, c = 7;
    const double h = 0.31;

    cout << "x\ty\n" << fixed;

    for (double x = 0; x <= 5; x += h) {
        double y;

        // Для кожного проміжку x вибираємо відповідну формулу для y.
        if (x < 2) {
            y = pow(a, b - x) + c;
        } else if (x <= 4) {
            y = pow(b, c - x) + a;
        } else {
            y = pow(c, a - x) + b;
        }

        cout << setprecision(2) << x << '\t';
        cout << setprecision(4) << y << '\n';
    }

    return 0;
}