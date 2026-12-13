#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

// Критерій: параметри та аргументи функції - передаємо значення a, b, x для обчислення R
double calculateR(float a, double b, double x) {
    // Критерій: математичні операції та математичні функції - використання pow та sin для обчислення виразу
    double term1 = (pow(x, 3) * (x + 1.0)) / pow(b, 2);
    double term2 = pow(sin(x * (x + a)), 2);
    return term1 - term2;
}

double calculateS(float a, double b, double x) {
    double term1 = sqrt((x * b) / a);
    double term2 = pow(cos(pow(x + b, 3)), 2);
    return term1 + term2;
}

int main() {
    // Критерій: дійсна змінна - використано тип float для збереження параметра a
    float a = 0.7f;
    // Критерій: дійсна з подвійною точністю змінна - використано тип double для точності обчислень b та x
    double b = 0.05;
    double x = 0.5;

    double R = calculateR(a, b, x);
    double S = calculateS(a, b, x);

    cout << fixed << setprecision(6);
    cout << "a = " << a << ", b = " << b << ", x = " << x << endl;
    cout << "R = " << R << endl;
    cout << "S = " << S << endl;

    return 0;
}
