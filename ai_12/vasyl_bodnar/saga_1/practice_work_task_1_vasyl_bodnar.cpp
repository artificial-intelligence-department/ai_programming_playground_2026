#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

int main() {
    double a = 3.2; // виконаний критерій 3: дійсна змінна подвійної точності(double). a — довжина, для точних обчислень
    double b = 17.5;
    double x = -4.8;

    double Y = b * b * b * tan(x) * tan(x) - a / (sin(x / a) * sin(x / a)); // виконаний критерій 14: математичні операції та функції (tan, sin, exp, sqrt, cos)
    double Z = a * exp(-sqrt(3.0)) * cos(b * x / a);

    cout << fixed << setprecision(4); // виконаний критерій 15(вивід): оператор виведення cout з форматуванням для виводу результатів з визначеною кількістю цифр після крапки
    cout << "Y = " << Y << endl;
    cout << "Z = " << Z << endl;

    return 0;
}