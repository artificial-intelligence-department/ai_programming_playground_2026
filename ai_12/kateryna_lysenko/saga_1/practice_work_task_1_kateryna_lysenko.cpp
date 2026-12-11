#include <iostream>
#include <cmath>
using namespace std;

int main() {
    // 3. Змінні типу double зберігають вихідні дані та результати з подвійною точністю
    double a = 0.5, b = 3.1, x = 1.4;

    // 14. Математичні функції sqrt, fabs, sin, exp, cos, pow, cbrt обчислюють складні вирази за формулою
    double alpha = sqrt(fabs(a * x * x * sin(2 * x) + exp(-2 * x) * (x + b)));
    double omega = 1.0 / pow(cos(x * x * x), 2) - x / cbrt(a * a + b * b);

    cout << "alpha = " << alpha << endl;
    cout << "omega = " << omega << endl;

    return 0;
}