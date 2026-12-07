/*
Завдання 1
Кузовніков В'ячеслав
Ші-13
Варіант 24
*/

#include <iostream>
#include <cmath>


using namespace std;

//Рекурсивна функція та параметри/аргументи функції використана для піднесення чисел m і t до квадрату у формулі K без використання pow()
double recursivePower(double base, int exp) {
    if (exp == 0) return 1.0;
    return base * recursivePower(base, exp - 1);
}

int main() {

    // Дійсні змінні з подвійною точністю 
    double m = 2.1, t = 1.02, c = -1.0;

    int power = 2;

    double P = cbrt(m * tan(t) + fabs(c * sin(t)));
    double K = pow(cos(t), 2) - m / cbrt(fabs(recursivePower(m, power) - recursivePower(t, power)));

    cout << "Вхідні дані: m = " << m << ", t = " << t << ", c = " << c << endl;
    cout << "Результат P = " << P << endl;
    cout << "Результат K = " << K << endl;

    return 0;
}