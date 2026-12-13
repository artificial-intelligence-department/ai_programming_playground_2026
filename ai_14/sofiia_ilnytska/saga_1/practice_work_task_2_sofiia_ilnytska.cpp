#include <iostream>
#include <cmath>
using namespace std;

int main() {
    double x_start = 0.5;
    double x_end = 3.1;
    double h_x = 0.2;
    double h_a = 0.3;
    double a = 0.1;
    double y = 0;

    // Вимога 10: в коді використаний for цикл 
    for (double x = x_start; x <= x_end + h_x / 2; x += h_x) {
        // Вимога 5: в коді використані умовні оператори та розгалуження
        if (x > 2) {
            y = cos(a * x + 2);
        } else if (x <= 2) {
            y = tan(abs(x - 2 * a));
        }
        cout << "x = " << x << ", a = " << a << ", y = " << y << endl;
        a += h_a;
    }

    return 0;
}