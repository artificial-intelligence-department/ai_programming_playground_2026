#include <cmath>
#include <iostream>

using namespace std;

int main() {
    // Критерій 3:в коді використана як мінімум одна дійсний з подвійною точністю змінна
    double a = 0.7;
    double b = 0.05;
    double x = 0.43;

    // Критерій 14: в коді використано математичні операції та математичні функції
    double R = (x * x *(x+1)) / b - pow(sin(x-a), 2);
    double S = sqrt(x*b/a) + abs(pow(cos(x+b), 3));

    cout << "R = " << R << endl;
    cout << "S = " << S << endl;
}