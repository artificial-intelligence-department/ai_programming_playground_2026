#include <iostream>
#include <cstdlib>
#include <iomanip>

using namespace std;

const double PI = 3.14159265358979;

double cylinderSurface(double radius, double height) {
    return 2 * PI * radius * (radius + height);
}

// Дійсна змінна: опір резисторів в омах зберігаємо у float, такої точності достатньо
float parallelResistance(float r1, float r2) {
    return r1 * r2 / (r1 + r2);
}

int main() {
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif
    cout << "=== Обчислення 1: площа поверхні циліндра ===" << endl;
    double radius, height;
    cout << "Обчислення площі поверхні циліндра." << endl;
    cout << "Введіть початкові дані:" << endl;
    cout << "Радіус підстави (см) > ";
    cin >> radius;
    cout << "Висота циліндра (см) > ";
    cin >> height;
    cout << fixed << setprecision(2);
    if (cin.fail() || radius <= 0 || height <= 0) {
        cout << "Помилка: радіус і висота мають бути додатними числами." << endl;
        cin.clear();
        cin.ignore(10000, '\n');
    } else {
        cout << "Площа поверхні циліндра: " << cylinderSurface(radius, height) << " кв.см." << endl;
    }

    cout << endl << "=== Обчислення 2: опір двох паралельно сполучених резисторів ===" << endl;
    float r1, r2;
    cout << "Опір першого резистора (Ом) > ";
    cin >> r1;
    cout << "Опір другого резистора (Ом) > ";
    cin >> r2;
    if (cin.fail() || r1 <= 0 || r2 <= 0) {
        cout << "Помилка: опір має бути додатним числом." << endl;
    } else {
        // Параметри та аргументи функції: передаємо введені опори у функцію розрахунку
        cout << "Опір ланцюга: " << parallelResistance(r1, r2) << " Ом" << endl;
    }
    return 0;
}