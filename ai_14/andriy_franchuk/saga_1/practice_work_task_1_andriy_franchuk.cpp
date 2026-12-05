#include <cmath>
#include <iostream>

using namespace std;

int main() {
    // Критерій 3: в коді використана як мінімум одна дійсний з подвійною точністю змінна - для точних обчислень
    double a = 10.2;
    double b = 9.3;
    double c = 0.5;
    double x = 2.4;

    // Критерій 14: в коді використано математичні операції та математичні функції - log, pow, exp, rootn для обчислень
    double K = log(a+pow(x, 3)) + pow(sin(x/b), 2);
    double M = exp(-1*c*x)*((x+cbrt(x+a))/(x-sqrt(fabs(x-b))));

    cout << "K = " << K << endl;
    cout << "M = " << M << endl;
}