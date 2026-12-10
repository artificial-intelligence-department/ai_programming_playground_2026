// Sofiia Lis AI-11 Saga 1, task 1, variant 11
#include <iostream>
#include <cmath>
using namespace std;

// 3. Використала дійсну змінну з подвійною точністю
const double X = 1.25;
const double Y = 0.93;
const double E = 2.71828182845904523536;

int main() {
    double p, a, b;
    // 14. Використала математичні операції та математичні функції
    double anumerator = pow(X + Y, 2) / pow(X + 4, 3);
    double adenominator = pow(E, -(X - 2)) + (pow(X, 3) + 4);
    a = (1 - Y) * anumerator / adenominator;
    double bnumerator = 1 + cos(Y - 2);
    double bdenominator = pow(X, 4/2) + pow(sin(Y - 2), 2);
    b = bnumerator / bdenominator;
    p = a / b;
    // 15. Використала оператор виведення даних
    cout << p;

    return 0;
}