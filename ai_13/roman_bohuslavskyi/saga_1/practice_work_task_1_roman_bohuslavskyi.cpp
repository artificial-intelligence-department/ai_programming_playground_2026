#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    // Критерій 3. Значення a, b і x зберігаємо з подвійною точністю.
    const double a = 0.7, b = 0.05, x = 0.43;

    // Критерій 14. Використовуємо степінь, тригонометричні функції, корінь і модуль.
    double R = x * x * (x + 1) / b - pow(sin(x - a), 2);
    double S = sqrt(x * b / a) + fabs(cos(pow(x + b, 3)));

    cout << fixed << setprecision(6);
    cout << "R = " << R << endl;
    cout << "S = " << S << endl;

    return 0;
}
