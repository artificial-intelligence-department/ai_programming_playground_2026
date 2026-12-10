#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

int main() {
    // Double зберігає дробові параметри з подвійною точністю.
    const double m = 0.7, x = 1.77, a = 0.5, b = 1.08;
    // Цілочисельна константа задає точність виведення.
    const int precision = 6;

    // sin, sqrt, pow, log і exp реалізують формули.
    double sin_x = sin(x);
    double z = sin_x / sqrt(1.0 + pow(m, 3) * pow(sin_x, 2)) - m * x * log(m * x);
    double s = exp(-a * x) * sqrt(x + 1.0) + exp(b * x) * sqrt(abs(x - 3.0));
    // Оператор << виводить обидва результати.
    cout << fixed << setprecision(precision) << "Z = " << z << '\n' << "S = " << s << '\n';
    return 0;
}
