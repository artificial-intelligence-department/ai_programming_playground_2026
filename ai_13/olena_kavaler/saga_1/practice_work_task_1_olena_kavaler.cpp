
#include <iostream>
#include <cmath>
using namespace std;

int main() {
    // Вимога 3: дійсні змінні з подвійною точністю (double), бо a, b, x дробові і формули потребують точних обчислень
    double a = 0.5;
    double b = 2.9;
    double x = 0.3;
    // Вимога 14: математичні операції та функції (pow, exp, cos, sin, log, fabs), щоб порахувати формули з варіанту
    double U = (pow(a, 3) + exp(-x) * cos(b * x)) / (b * x - exp(-x) * sin(b * x) + 1);
    double F = exp(2 * x) * log(a + x) - pow(b, 3 * x) * log(fabs(x - b));
    cout << "U = " << U << endl;
    cout << "F = " << F << endl;
    return 0;
}