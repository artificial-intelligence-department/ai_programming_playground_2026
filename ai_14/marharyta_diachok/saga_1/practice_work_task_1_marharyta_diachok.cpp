/*  
Задача: Practice Work. Завдання: №1. Варіант №12.
Автор: Дячок Маргарита. 
Група: ШІ-14 
*/ 

#include <iostream>
#include <cmath>

using namespace std;

int main() {
const double x = 0.25; 
const double y = 1.31;
const double a = 3.5;
const double b = 0.9;
const double pi = 3.14159;

double ax3 = a * pow(x, 3); /*використано вимогу 14: в коді використано математичні операції та математичні функції.
Тут: використано математичні операції та функції pow, sin, tan, fabs та cbrt для здійснення математичних обчислень*/
double by2 = b * pow(y, 2);
double ab = a * b;
double sinus = sin(ax3 + by2 - ab);
double sinus3 = pow(sinus, 3);
double square = pow(ax3 + by2 - a, 2);
double root = cbrt(square + pi);
double modul = fabs(sinus3 / root);
double tangens = tan(ax3 + by2 - ab);
double P = modul + tangens;

cout << P;

    return 0;
}