#include <iostream>
#include <math.h>

using namespace std;

int main() {
    // 1. Обчислення для типу float
    float a = 100.0f, b = 0.001f;
    float c = pow(a - b, 4);             // (a - b)^4
    float d = pow(a, 4);                   // a^4
    float e = 4 * pow(a, 3) * b;         // 4 * a^3 * b
    float f = 6 * pow(a, 2) * pow(b, 2); // 6 * a^2 * b^2
    float g = c - (d - e + f);           // чисельник

    float h = pow(b, 4);                   // b^4
    float k = 4 * a * pow(b, 3);         // 4 * a * b^3
    float m = h - k;                     // знаменник

    float res_float = g / m;

    // 2. Обчислення для типу double
    double a2 = 100.0, b2 = 0.001;
    double c2 = pow(a2 - b2, 4);             // (a - b)^4
    double d2 = pow(a2, 4);                   // a^4
    double e2 = 4 * pow(a2, 3) * b2;         // 4 * a^3 * b
    double f2 = 6 * pow(a2, 2) * pow(b2, 2); // 6 * a^2 * b^2
    double g2 = c2 - (d2 - e2 + f2);         // чисельник

    double h2 = pow(b2, 4);                   // b^4
    double k2 = 4 * a2 * pow(b2, 3);         // 4 * a * b^3
    double m2 = h2 - k2;                     // знаменник

    double res_double = g2 / m2;

    cout << "Результат (float):  " << res_float << endl;
    cout << "Результат (double): " << res_double << endl;

    return 0;
}