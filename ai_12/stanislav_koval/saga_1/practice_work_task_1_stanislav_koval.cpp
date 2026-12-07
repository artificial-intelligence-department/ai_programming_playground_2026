#include <iostream>
#include <cmath>
using namespace std;

int main() {
    const double m = 2.1;
    const double t = 1.02;
    const double c = -1.0;

    // Змінні типу double зберігають дробові значення для обчислення P і K.
    // Обчислюємо тангенс, синус, модуль і кубічний корінь за формулою P.
    double P = cbrt(m * tan(t) + abs(c * sin(t)));
    double K = cos(t) * cos(t) - m / cbrt(abs(m * m - t * t));

    cout << "P = " << P << '\n';
    cout << "K = " << K << '\n';

    return 0;
}