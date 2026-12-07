#include <iostream>
#include <cmath>
using namespace std;
struct Konus{ // в коді використано свою структуру даних, щоб зберігати обрахунки в одному місці
    double S = 0; // в коді використана як мінімум одна дійсна з подвійною точністю змінна для чітких обрахунків
    double V = 0;
    double l = 0;
};

int main(){
    const double pi = 3.14; 
    double R = 10; 
    double r = 6; 
    double h = 8;
    Konus *konus = new Konus; // в коді використано вказівники для зручного доступу до змінних
    konus->l = pow(pow(h,2) + pow((R - r), 2), 0.5); // в коді використано математичні операції та математичні функції для піднесення до степення
    konus->S = pi * (R + r) * konus->l + pi * pow(R,2) + pi * pow(r,2);
    konus->V = (pi/3)*(pow(R, 2) + pow(r, 2) + R*r) * h;
    cout << konus->l << " " << konus->V << " " << konus->S;  
    delete konus;
    return 0;
}