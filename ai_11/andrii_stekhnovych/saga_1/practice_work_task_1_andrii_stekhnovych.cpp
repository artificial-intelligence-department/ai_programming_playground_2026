// Andrii Stekhnovych AI-11 Task 1 Variant 22
#include <iostream>
#include <cmath>
using namespace std;
int main() {
    // Ініціалізовано змінні дійсного типу з подвійною точністю
    double a = 0.5;
    double b = 2.9;
    double x = 0.3;
    // Використано математичні операції та функції для обчислення виразів
    double U = (pow(a, 3) + exp(-x)*cos(b*x))/(b*x-exp(-x)*sin(b*x)+1);
    double F = (exp(2*x)*log(a+x)) - pow(b, 3*x)*log(fabs(x-b));
    // Використано оператори введення та виведення даних
    cout << "U: " << U << endl;
    cout << "V: " << F << endl;
}