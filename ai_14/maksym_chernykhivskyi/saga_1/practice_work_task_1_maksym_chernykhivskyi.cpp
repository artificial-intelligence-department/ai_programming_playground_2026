#include <iostream>
#include <cmath>

using namespace std;

// Критерій 16: власна структура даних - групує вхідні значення xyz в один об'єкт
struct Input {
    // Критерій 2: дійсна змінна (float) - зберігає дробові числа одинарної точності
    float x;
    float y;
    float z;
};

// Критерій 13: параметри та аргументи функції - функція отримує вхідні дані і змінну для результату
// Критерій 17: вказівники - через вказівник функція записує значення у змінну
void calcP(const Input in, double *res) {
    // Критерій 3: дійсна змінна з подвійною точністю - для точних обчислень
    // Критерій 14: математичні операції та функції - pow, sin, fabs, atan для обчислення формули
    double numerator = (1 + pow(sin(in.x + 1), 2));
    double inner = in.x - (2 * pow(in.x, 3)) / (1 + pow(in.x, 2) * pow (in.y, 3));
    double denominator = 2 + fabs(inner);
    *res = numerator / denominator + pow(in.x, 4);
}

void calcQ(const Input in, double *res) {
    *res = pow(cos(atan(1 / in.z)), 2);
}

int main() {
    Input in = {0.25f, 0.79f, 0.81f};

    double P, Q;
    calcP(in, &P);
    calcQ(in, &Q);

    cout << "P = " << P << "; Q = " << Q << endl;

    return 0;
}