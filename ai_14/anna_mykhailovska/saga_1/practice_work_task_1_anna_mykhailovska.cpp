#include <iostream>
#include <cmath>
using namespace std;

int main() {
    //Критерій 3: змінні double використані для зберігання дробових значень
    double a = 0.5, b = 3.1, x = 1.4;
    double alpha, omega;

    //Критерій 14: математичні функції обчислюють задані вирази
    alpha = sqrt(abs(a * x * x * sin(2 * x) + exp(-2 * x) * (x + b)));

    omega = 1 / pow(cos(x * x * x), 2) - x / cbrt(a * a + b * b);

    cout << "α = " << alpha << endl;
    cout << "ω = " << omega << endl;

    return 0;
}