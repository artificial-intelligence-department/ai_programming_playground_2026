// variant 13

#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    double r, h, V;
    const double PI = 3.14159265;

    cout << "Обчислення об'єму циліндра." << endl;
    cout << "Введіть початкові дані:" << endl;

    cout << "Радіус основи (см) > ";
    if (!(cin >> r) || r <= 0) {
        cout << "Некоректний радіус!" << endl;
        return 1;
    }

    cout << "Висота циліндра (см) > ";
    if (!(cin >> h) || h <= 0) {
        cout << "Некоректна висота!" << endl;
        return 1;
    }

    V = PI * pow(r, 2) * h;

    cout << fixed << setprecision(2);
    cout << "Об'єм " << V << " см.куб." << endl;



    double r1, r2, r3, R;

    cout << "\nОбчислення загального опору." << endl;

    cout << "Опір першого резистора (Ом) > ";
    if (!(cin >> r1) || r1 <= 0) {
        cout << "Некоректний опір!" << endl;
        return 1;
    }

    cout << "Опір другого резистора (Ом) > ";
    if (!(cin >> r2) || r2 <= 0) {
        cout << "Некоректний опір!" << endl;
        return 1;
    }

    cout << "Опір третього резистора (Ом) > ";
    if (!(cin >> r3) || r3 <= 0) {
        cout << "Некоректний опір!" << endl;
        return 1;
    }

    R = r1 + r2 + r3;

    cout << "Загальний опір = " << R << " Ом" << endl;

    return 0;
}