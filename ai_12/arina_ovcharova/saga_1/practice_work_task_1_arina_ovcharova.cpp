#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

int main() {
    // Критерій: дійсна змінна з подвійною точністю (double) - для точного обчислення дробових значень формули
    const double x = 1.25;
    const double y = 0.93;

    // Критерій: математичні операції та математичні функції (pow, exp, cos, sin) - для обчислення a, b і p за формулою варіанту
    double top = (1 - y) * pow(x + y, 2) / pow(x + 4, 3);
    double bottom = exp(-(x - 2)) + (pow(x, 3) + 4);
    double a = top / bottom;
    double b = (1 + cos(y - 2)) / (pow(x, 4.0 / 2) + pow(sin(y - 2), 2));
    double p = a / b;

    cout << fixed << setprecision(8);
    cout << "Вихідні дані: x = " << x << ", y = " << y << endl;
    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "p = a / b = " << p << endl;
    return 0;
}
