/*
Saga 1. Програмний Код №3 Варіант №13
Автор: Кучер Дмитро
Група: ШІ-11
*/

#include <iostream>
#include <cmath>
using namespace std;

int main () {

    double V = 0;

    const double PI = acos(-1.0);

    cout << "\nОбчислення об'єму циліндра.\nВведіть початкові дані:\nРадіус підстави (см) > ";
    double r;
    cin >> r;
    
    cout << "Висота циліндра (см) > ";
    double h;
    cin >> h;

    V = PI * pow(r, 2) * h;

    cout << "Обʼєм " << V << " см.куб.\n\n";

    return 0;
}