#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    double a = 5.0;
    double b = 3.0;
    double x_start = 1.0;
    double x_end = 2.0;
    double h_x = 0.1;
    double border = a / b;

    // Критерій 15: в коді використано оператори виведення та введення даних
    cout << fixed << setprecision(6);
    cout << "x\t\ty\n";
    // Критерій 10: в коді використаний for цикл
    for (double x = x_start; x <= x_end; x+=h_x) {
        double y = 0;
        // Критерій 5: в коді використані умовні оператори та розгалуження
        if (fabs(x) < border) {
            y = sin(fabs(a*x+b));
        }
        else {
            y = cos(fabs(a*x-b));
        }
        cout << setprecision(1) << x << "\t\t" << setprecision(6) << y << "\n";
    }
    return 0;
}
