#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

// Критерій 4: цілочисельна константа
const int DIGITS = 4;

int main()
{
    // Критерій 3: змінні з подвійною точністю
    double x = 0.25, y = 1.31, a = 3.5, b = 0.9;

    double t1 = a * pow(x, 3) + b * pow(y, 2) - a * b;
    double t2 = a * pow(x, 3) + b * pow(y, 2) - a;

    // Критерій 14: математичні операції та функції
    double P = fabs(pow(sin(t1), 3) / cbrt(pow(t2, 2) + M_PI)) + tan(t1);

    cout << "Завдання 1. Лінійний алгоритм (варіант 12)" << endl;
    cout << "x = " << x << ", y = " << y << ", a = " << a << ", b = " << b << endl;
    cout << fixed << setprecision(DIGITS);
    cout << "ax^3 + by^2 - ab = " << t1 << endl;
    cout << "ax^3 + by^2 - a  = " << t2 << endl;
    cout << "P = " << P << endl;

    return 0;
}
