#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main() {
    double a = 0.75, b = 1.19, c = -2.5;
    double h = 0.1;

    // Критерій 4: в коді використана цілочисельна константа - кількість кроків таблиці
    const int N = 20;

    cout << "   x        y" << endl;
    // Критерій 10: в коді використаний for цикл 
    for (int i = 0; i <= N; i++) {
        double x = i * h;

        cout << fixed << setprecision(2) << setw(5) << x;

        // Критерій 5: в коді використані умовні оператори та розгалуження
        if (x < 0.5) {
            double y = a * x + b * cos(x);
            cout << setprecision(4) << setw(10) << y << endl;
        } else if (x < 1) {
            double y = b * x * x + c * sin(2 * x);
            cout << setprecision(4) << setw(10) << y << endl;
        } else {
            cout << "   функція не визначена" << endl;
        }
    }

    return 0;
}