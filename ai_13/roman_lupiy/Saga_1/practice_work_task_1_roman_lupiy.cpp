#include <iostream>
#include <cmath>
using namespace std;

// Критерій 13: параметри та аргументи функції, x і y передаються для обчислення a
double calcA(double x, double y) {
    // Критерій 14: математичні операції та математичні функції, обчислення z і a
    double z = fabs(pow(x, 2) / (y + cbrt(x * x)));
    return y + x / (pow(y, 3) + z);
}

double calcB(double x) {
    return 1 + pow(tan(x / 2), 2);
}

int main() {
    // Критерій 3: дійсна з подвійною точністю змінна, вхідні дані x і y
    double x = 1.23;
    double y = 0.79;

    double a = calcA(x, y);
    double b = calcB(x);

    // Критерій 15: оператори виведення та введення даних, вивід результатів
    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    return 0;
}
