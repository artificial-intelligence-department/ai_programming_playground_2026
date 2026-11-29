/*
Saga 1. Програмний Код №1 Варіант №10
Автор: Кучер Дмитро
Група: ШІ-11
*/

#include <iostream>
#include <cmath>
using namespace std;

double cot(double x) {
    return cos(x) / sin(x);
}

int main () {

    const int x = 7; // вимога №4. використовуємо її, щоб випадково не змінити змінну, яка за умовою є сталою 
    const int y = 9;
    const int z = 11;

    double a = (double) (sqrt(abs(x-1)) - sqrt(y)) / (1 + pow(x, 2)/2 + pow(y, 2)/4);
    double b = (double) (cot(exp(x+3)));

    cout << "\n" << a << "\n" << b << "\n\n";

    return 0;
}