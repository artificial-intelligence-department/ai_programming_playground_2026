// Завдання 1, варіант 2
#include <iostream>
#include <cmath>
using namespace std;


const double PI = 3.14159265;


double findB(double z)
{
    return 1 + pow(z, 2) / (3 + pow(z, 2) / 5);
}


double findA(double x, double y, double b)
{
    return 2 * cos(x - PI / 6) * b / (0.5 + pow(sin(y), 2));
}


int main()
{
    double x = 1.45;
    double y = -1.22;
    double z = 3.5;


    double b = findB(z);       // [13] передаємо аргумент z
    double a = findA(x, y, b); // [13] передаємо аргументи x, y, b


    cout << "x = " << x << "  y = " << y << "  z = " << z << endl;
    cout << "b = " << b << endl;
    cout << "a = " << a << endl;


    return 0;
}
