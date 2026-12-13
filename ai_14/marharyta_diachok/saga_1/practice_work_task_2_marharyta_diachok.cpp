/*  
Задача: Practice Work. Завдання: №2. Варіант №1.
Автор: Дячок Маргарита. 
Група: ШІ-14 
*/ 

#include <iostream>
#include <cmath>

using namespace std;

int main() {
const double a = 0.75;
const double b = 1.19;
const double c = -2.5;
const double hx = 0.1;
double y;
for (int i = 0; i <= 20; i++) { /*використано вимогу 10: в коді використаний for цикл. 
    Тут: для проходження по всіх допустимих за умовою значеннях та виконання певних повторюваних обчислень для знаходження y.*/
    double x = i * hx;
    if(x >= 1) cout << "Функція для " << x << " не визначена." << endl; 
    else {
    if(x < 0.5) y = a * x + b * cos(x);
    else if (x >= 0.5 && x < 1) y = b * pow(x, 2) + c * sin(2 * x);
    cout << "При x = " << x << ": " << "y = " << y << "." << endl;
}}


    return 0;
}
