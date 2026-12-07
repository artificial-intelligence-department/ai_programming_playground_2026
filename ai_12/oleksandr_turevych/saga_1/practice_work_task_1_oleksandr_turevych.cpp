#include <iostream>
#include <cmath>

using namespace std;

int main() {
    // 3. Дійсна змінна з подвійною точністю double, використана для точного зберігання початкових даних x, y, z
    double x = 0.25;
    double y = 0.79;
    double z = 0.81;

    // 14. Математичні операції та функції. для обчислення значень P та Q
    double numerator = 1.0 + pow(sin(x + 1.0), 2);
    double denominator = 2.0 + fabs(x - (2.0 * pow(x, 3)) / (1.0 + pow(x, 2) * pow(y, 3)));
    double p = numerator / denominator + pow(x, 4);

    double q = pow(cos(atan(1.0 / z)), 2);

    cout << "P = " << p << endl;
    cout << "Q = " << q << endl;

    return 0;
}
