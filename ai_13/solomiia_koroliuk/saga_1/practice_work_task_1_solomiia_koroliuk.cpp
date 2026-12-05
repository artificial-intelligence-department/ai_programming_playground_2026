#include <iostream>
#include <cmath>

using namespace std;

int main(){

    const double pi = 3.14159265358979;

    // Дійсні змінні подвійної точності (double) — зберігають задані x, y, a, b та результат P
    double x = 0.25, y = 1.31, a = 3.5, b = 0.9, P = 0;

    // Математичні операції та математичні функції (pow, sin, tan, cbrt, fabs) — обчислення виразу P за формулою
    double u = a * pow(x, 3) + b * pow(y, 2) - a * b;
    double w = a * pow(x, 3) + b * pow(y, 2) - a;

    P = fabs(pow(sin(u), 3) / cbrt(pow(w, 2) + pi)) + tan(u);

    cout << "x = " << x << ", y = " << y << ", a = " << a << ", b = " << b << endl;
    cout << "u = " << u << endl;
    cout << "P = " << P << endl;

    return 0;
}