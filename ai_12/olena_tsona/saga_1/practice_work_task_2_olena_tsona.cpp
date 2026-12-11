#include <iostream>
#include <cmath>
using namespace std;

int main() {
    const double hx = 0.1;
    const double a = 5;
    const double b = 5;

    double x, y;

    // 10. В коді використаний цикл for: кількість кроків відома заздалегідь
    // 1. В коді використана цілочисельна змінна i: лічильник кроків циклу
    for (int i = 0; i <= 10; i++) {

        x = 1.0 + i * hx;

        // 5. В коді використані умовні оператори та розгалуження: формула для y залежить від того, чи |x| < a/b
        if (fabs(x) < (a / b)) {
            y = sin(fabs(a * x + b));
        }
        else {
            y = cos(fabs(a * x - b));
        }

        cout << "x = " << x << endl;
        cout << "y = " << y << endl;
    }
    return 0;
}