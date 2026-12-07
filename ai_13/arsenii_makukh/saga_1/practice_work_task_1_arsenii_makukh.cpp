// variant 5

#include <iostream>
#include <cmath>

using namespace std;

int main() {
    double a = -0.5, b = 1.7, t = 0.44;    // 3. double: змінні подвійної точності для коефіцієнтів і результатів обчислень

    double y = exp(-b * t) * sin(a * t + b) - sqrt(abs(b * t + a));    // 14. математичні операції та функції: exp, sin, sqrt, abs, pow, cos
    double s = b * sin(a * pow(t, 2) * cos(2 * t)) - 1;

    cout << "y = " << y << endl;    // 15. оператори виведення даних
    cout << "s = " << s << endl;

    return 0;
}
