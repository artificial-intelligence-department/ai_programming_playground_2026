#include <iostream>
#include <cmath>

using namespace std;

int main() {
     // Критерій 3. в коді використана як мінімум одна дійсний з подвійною точністю змінна
    double a = 1.1;
    double b = 0.004;
    double x = 0.2;

    // Критерій 4. в коді використано математичні операції та математичні функції
    double y = pow(sin(a * a), 3) - cbrt(x / b);
    double z = x * x / a + pow(cos(pow(x + b, 3)), 2);

    cout << "a = " << a << "\nb = " << b << "\nx = " << x 
        << "\ny = " << y << "\nz = " << z << '\n';

    return 0;
}