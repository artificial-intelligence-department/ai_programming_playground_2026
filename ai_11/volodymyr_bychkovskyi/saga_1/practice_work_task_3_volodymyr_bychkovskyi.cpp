/*
Назва: Завдання 3, Варіант 14
Автор: Бичковський Володимир
Група: ШІ-11
*/

#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

// Параметри та аргументи функції для обчислення площі поверхні циліндра
double calcCylinderArea(double r, double h) {
    const double PI = acos(-1.0);
    return 2.0 * PI * r * (r + h);
}

// Дійсні змінні звичайної точності float як параметри для розрахунку опору
float calcParallelResistance(float r1, float r2) {
    return (r1 * r2) / (r1 + r2);
}

int main() {
    double radius, height;

    cout << "Обчислення площі поверхні циліндра." << endl;
    cout << "Введіть початкові дані:" << endl;

    // Цикл do while для валідації введених розмірів циліндра
    do {
        cout << "Радіус підстави (см) > ";
        cin >> radius;
        cout << "Висота циліндра (см) > ";
        cin >> height;

        if (radius <= 0 || height <= 0) {
            cout << "Помилка: радіус і висота повинні бути більшими за нуль." << endl;
        }
    } while (radius <= 0 || height <= 0);

    // Виведення результату площі з точністю до двох знаків після коми
    cout << fixed << setprecision(2);
    cout << "Площа поверхні циліндра: " << calcCylinderArea(radius, height) << " кв.см." << endl;

    float r1, r2;
    cout << "\nОбчислення опору електричного ланцюга." << endl;

    // Цикл while та оператори continue і break для перевірки коректності опорів
    while (true) {
        cout << "Введіть опір першого резистора (Ом) > ";
        cin >> r1;
        cout << "Введіть опір другого резистора (Ом) > ";
        cin >> r2;

        if (r1 <= 0 || r2 <= 0) {
            cout << "Помилка: опір має бути додатним числом. Спробуйте ще раз." << endl;
            continue;
        }
        break;
    }

    cout << "Загальний опір ланцюга: " << calcParallelResistance(r1, r2) << " Ом" << endl;

    return 0;
}