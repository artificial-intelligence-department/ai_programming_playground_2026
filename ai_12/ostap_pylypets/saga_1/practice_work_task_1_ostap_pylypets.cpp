//variant 5
#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main(){
    // Умова 3: дійсна змінна з подвійною точністю — зберігає задані вхідні параметри a, b, t
    double a = -0.5, b = 1.7, t = 0.44;
    // Умова 2: дійсна змінна — коефіцієнт одинарної точності для обчислення аргументу косинуса
    float factor = 2.0f;
    // Умова 4: цілочисельна константа — фіксована кількість знаків після коми при виведенні
    const int precision = 4;
    double eqv_sin_one = a * t + b;
    double sin_value_one = sin(eqv_sin_one);
    // Умова 14: математичні операції та математичні функції — обчислення значень y та s через exp, sin, cos, sqrt, abs
    double y = exp(-b * t) * sin_value_one - sqrt(abs(b * t + a));
    double cos_sec_eqv = cos(factor * t);
    double eqv_sin_two = sin(a * t * t * cos_sec_eqv);
    double s = b * eqv_sin_two - 1;

    cout << fixed << setprecision(precision);
    cout << "y = " << y << endl;
    cout << "s = " << s << endl;
    return 0;
}