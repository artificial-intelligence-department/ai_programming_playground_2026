#include <iostream>
#include <cmath>

using namespace std;

int main() {
    double a = 0.75;
    double b = 1.19;
    double c = -2.5;
    double hx = 0.1;
    double max_x = 2.0;

    // 4. Цілочисельна константа використана для задання кількості кроків обчислень на відрізку [0, 2]
    const int STEPS = max_x/hx;

    // 10. Цикл for використаний для послідовного перебору всіх значень x на відрізку [0, 2] з кроком 0.1
    for (int i = 0; i <= STEPS; i++) {
        double x = i * hx;

        // 5. Умовні оператори та розгалуження використані для вибору відповідної гілки кускової функції y(x)
        if (x < 0.5) {
            double y = a * x + b * cos(x);
            cout << "x = " << x << "\t\ty = " << y << endl;
        } else if (x < 1.0) {
            double y = b * x * x + c * sin(2.0 * x);
            cout << "x = " << x << "\t\ty = " << y << endl;
        } else {
            cout << "x = " << x << "\t\ty = не визначено" << endl;
        }
    }

    return 0;
}
