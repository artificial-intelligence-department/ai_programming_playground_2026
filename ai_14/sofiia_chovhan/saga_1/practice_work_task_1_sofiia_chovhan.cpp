/*Saga 1 Task 1  variant 10
Sofiia Chovhan AI-14 */
#include <iostream>
#include <cmath>
using namespace std;

int main(){
    // використано цілочисельна константа
const int x = 2;
const int y = 3;

double a, ach, azn;
ach = sqrt(abs(x-1)) - sqrt(y);
azn = 1 +( pow(x, 2) /2 ) +(pow(y, 2)/4);
a = ach / azn;
    // використано дійсна змінна
double b;
b = 1.0 / tan(exp(x+3));
cout << "Result for a: " << a << endl;
cout << "Result for b: " << b << endl;

    return 0;
}