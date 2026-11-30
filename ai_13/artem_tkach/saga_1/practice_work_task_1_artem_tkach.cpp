#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

double calcPhi(double x, int m, int c) {
    // математичні операції й функції: tan, sin, fabs
    double under = m * tan(x) + fabs(c * sin(x));
    if (under < 0) {
        return -1;
    }
    double result = sqrt(under);
    return result;
}

double calcXi(double x, double b, int m, int c) {
    double inner = b * x + sin(x);
    double cubeC = pow(c, 3);
    double result = m * cos(inner) + cubeC;
    return result;
}

int main() {
    // int const: m і c за умовою не змінюються
    const int m = 2;
    const int c = 1;
    // double: x і b дробові
    double x = 1.2;
    double b = 0.7;
    double phi = calcPhi(x, m, c);
    double xi = calcXi(x, b, m, c);
    cout << "Розрахункова робота, завдання 1, варіант 15" << endl;
    cout << "Вихідні дані: m = " << m << ", c = " << c << ", x = " << x << ", b = " << b << endl;
    if (phi < 0) {
        cout << "phi не визначено: вираз під коренем від'ємний" << endl;
    } else {
        cout << fixed << setprecision(4);
        cout << "phi = " << phi << endl;
    }
    cout << fixed << setprecision(4);
    cout << "xi = " << xi << endl;
    return 0;
}
