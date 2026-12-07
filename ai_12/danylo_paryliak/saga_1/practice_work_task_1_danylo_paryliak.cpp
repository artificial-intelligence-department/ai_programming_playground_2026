#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    double m = 0.7;
    double x = 1.77;
    double a = 0.5;
    double b = 1.08;

    double sin_val = sin(x);
    double mx = m * x;

    double root_z = 1.0 + m * m * m * sin_val * sin_val;

    if (root_z <= 0.0 || mx <= 0.0) {
        cerr << "Помилка: значення виходять за межі ОДЗ для Z.\n";
        return 1;
    }

    // [Критерій 14] Математичні операції та функції: обчислює формулу з використанням sqrt та log.
    double Z = (sin_val / sqrt(root_z)) - mx * log(mx);

    double root_s1 = x + 1.0;
    if (root_s1 < 0.0) {
        cerr << "Помилка: значення виходять за межі ОДЗ для S.\n";
        return 1;
    }

    double S = exp(-a * x) * sqrt(root_s1) +
               exp(b * x) * sqrt(fabs(x - 3.0));

    cout << fixed << setprecision(6);
    cout << "Z = " << Z << '\n';
    cout << "S = " << S << '\n';

    return 0;
}