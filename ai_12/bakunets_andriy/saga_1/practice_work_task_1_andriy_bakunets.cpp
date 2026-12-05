#include <iostream>
#include <cmath>

using namespace std;

int main() {

    const double a = 10.2;

    const double b = 9.3;

    const double x = 2.4;

    const double c = 0.5;

    double K = 0;            // Критерій 3 - в коді використана як мінімум одна дійсний з подвійною точністю змінна , для точного виводу

    double M = 0;

    K = log(a + pow(x, 3)) + pow(sin(x / b), 2);            // Критерій 14 - в коді використано математичні операції та математичні функції , щоб порахувати 

    M = exp(-c * x) * (x + pow(x + a, 1.0 / 3.0)) / (x - sqrt(fabs(x - b)));

    cout << "K = " << K << endl;

    cout << "M = " << M << endl;

return 0;
}
