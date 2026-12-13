#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;
int main()
{
    double const m = 2.1 , t = 1.02; // дійсна змінна double: значення m і t з подвійною точністю
    float const c = -1; // дійсна змінна float: коефіцієнт c
    double P , K;
    P = cbrt(m * tan(t) + abs(c * sin(t))); // математичні операції та функції: кубічний корінь, тангенс, модуль, синус
    K = (pow(cos(t) , 2) - m) / cbrt(abs(pow(m , 2) - pow(t , 2)));
    cout << "Вхідні дані:\n" << "m = " << m << endl << "t = " << t << endl << "c = " << c << endl;
    // виведення даних
    cout << "Результат: " << endl;
    cout << "P = " << fixed << setprecision(4) << P << endl;
    cout << "K = " << fixed << setprecision(4)<< K << endl;
    return 0;
}