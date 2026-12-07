#include <iostream>
#include <cmath>

using namespace std;

int main() {
    // Критерій 15. в коді використано оператори виведення та введення даних
    cout << "Введіть значення a(>-0.5): ";
    double a; cin >> a;
    if (cin.fail() || a <= -0.5) {
        cin.clear();
        cin.ignore(256, '\n');
        cout << "Помилка: некоректне значення a\n";
        return 0;
    }

    // Критерій 2. в коді використана як мінімум одна дійсна змінна
    float xmax = 4.0;
    float hx = 0.5;
    float ha = 0.2;
    float x = 1.0;

    // Критерій 8. в коді використаний do while цикл
    do {
        cout << "x = " << x << "\t a = " << a << '\n';
        if (x - 1.5 < 0 || x - 2 == 0) {
            cout << "x не належить ОДЗ\n";
        } else {
            double z = (sqrt(x - 1.5) + pow(x, a)) / cbrt(x - 2);
            cout << "z = " << z << '\n';
        }
        cout << '\n';
        a += ha;
        x += hx;
    } while (x <= xmax);

    return 0;
}