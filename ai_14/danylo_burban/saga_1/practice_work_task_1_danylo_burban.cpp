#include <iostream>
#include <cmath>
using namespace std;

// [Критерій 16] Власна структура даних: групує вхідні параметри
struct Data {
    // [Критерій 3] Змінні типу double (подвійна точність) — зберігають вхідні значення; const, бо вони не змінюються в програмі
    const double m = 0.7;
    const double x = 1.77;
    const double a = 0.5;
    const double b = 1.08;
};

// [Критерій 13] Параметри функції (x, m) — функція отримує дані ззовні
double calcZ(double x, double m) {
    // [Критерій 14] Математичні операції (+, -, *, /) та функції (sin, sqrt, pow, log) для обчислення Z = sin x / sqrt(1 + m^3 sin^2 x) - m x ln(m*x)
    double Z = sin(x) / sqrt(1 + pow(m, 3) * pow(sin(x), 2))
           - m * x * log(m * x);
    return Z;
}


double calcS(double x, double a, double b) {
    
    double S = exp(-a * x) * sqrt(x + 1) + exp(b * x) * sqrt(fabs(x - 3));
    return S;
}

int main() {
    Data data;
    // [Критерій 15] Оператор виведення cout — показує результати користувачу
    cout << "Z = " << calcZ(data.x, data.m) << endl;
    cout << "S = " << calcS(data.x, data.a, data.b) << endl;

    return 0;
}