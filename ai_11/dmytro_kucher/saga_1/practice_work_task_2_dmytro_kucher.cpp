/*
Saga 1. Програмний Код №2 Варіант №1
Автор: Кучер Дмитро
Група: ШІ-11
*/

#include <iostream>
#include <cmath>
using namespace std;

int main () {

    const float h_x = 0.1;
    const float a = 0.75;
    const float b = 1.19;
    const float c = -2.5;

    double x = 0;
    double y = 0;
    while (x <= 2) {
        if (x < 0.5) y = a*x + b*cos(x);
        else if (x >= 0.5 && x < 1) y = b*pow(x, 2) + c*sin(2*x);
        cout << "\n" << y;
        x += h_x;
    }

    cout << "\n\n";

    return 0;
}