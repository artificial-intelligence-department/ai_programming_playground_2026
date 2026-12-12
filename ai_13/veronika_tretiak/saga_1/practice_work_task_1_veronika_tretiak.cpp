#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main(){

double const X = 1.2;
double const Y = -0.8;
//Пункт №14 - використано математичні операції та математичні функції для обчислення s та z
double s = 1 + X + (pow(X, 2)/2) + (pow(X, 3)/3) + (pow(X, 4)/4);
double z = (sin(X * X * X) + pow(cos(Y), 2));
cout << "s: " << fixed << setprecision(4) << s << endl;
cout << "z: " << fixed << setprecision(4) << z << endl;
return 0;
}