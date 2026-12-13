#include <iostream>
#include <cmath>
using namespace std;

int main() {
    // Вимога 3: в коді використана як мінімум одна дійсна з подвійною точністю змінна
    double m = 0.7;
    double x = 1.77;
    double a = 0.5;
    double b = 1.08;
    double e = 2.72;

    // Вимога 14: в коді використано математичні операції та математичні функції
    double Z = sin(x)/(sqrt(1 + (pow(m, 3) * pow(sin(x), 2)))) - m * x * log(m * x);
    double S = pow(e, -a * x) * sqrt(x + 1) + pow(e, b * x) * sqrt(abs(x - 3));

    cout << "Z = " << Z << endl;
    cout << "S = " << S << endl;
    
    return 0;
}