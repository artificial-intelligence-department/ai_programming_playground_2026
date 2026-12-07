/*
Завдання 3
Кузовніков В'ячеслав
Ші - 13
Варіант 8
*/

/*
Завдання 3
Кузовніков В'ячеслав
Ші - 13
Варіант 8
*/

#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

// Своя структура даних (struct) використана для об'єднання радіуса та висоти конуса в єдину сутність
struct Cone {
    float radius;
    float height;
};

double calcConeVolume(Cone c) {
    return (1.0 / 3.0) * M_PI * pow(c.radius, 2) * c.height;
}

int main() {
    // Дійсна змнна
    float r1, r2;
    char repeat;

    // Цикл do while використаний для гарантованого першого виконання програми з можливістю повтору розрахунків
    do {
        cout << "Обчислення опору електричного ланцюга" << endl;
        cout << "при паралельному з'єднанні елементів." << endl;
        cout << "Введіть початкові дані:" << endl;

        // Оператори введення та виведення даних (cin, cout) використані для зчитування опорів з клавіатури та виводу результатів
        cout << "Величина першого опору (Ом) > ";
        cin >> r1;
        if (cin.fail() || r1 <= 0) {
            cout << "Помилка! Опір має бути додатним числом. Спробуйте ще раз." << endl;
            cin.clear();
            cin.ignore(100000, '\n');
            repeat = 'y';
            continue;
        }

        cout << "Величина другого опору (Ом) > ";
        cin >> r2;
        if (cin.fail() || r2 <= 0) {
            cout << "Помилка! Опір має бути додатним числом. Спробуйте ще раз." << endl;
            cin.clear();
            cin.ignore(100000, '\n');
            repeat = 'y';
            continue;
        }

        double totalResistance = (r1 * r2) / (r1 + r2);
        cout << "Опір ланцюга: " << fixed << setprecision(2) << totalResistance << " Ом" << endl;

        Cone myCone;
        cout << "Введіть радіус та висоту конуса через пробіл: ";
        cin >> myCone.radius >> myCone.height;
        if (cin.fail() || myCone.radius <= 0 || myCone.height <= 0) {
            cout << "Помилка! Радіус та висота мають бути додатними числами. Спробуйте ще раз." << endl;
            cin.clear();
            cin.ignore(100000, '\n');
            repeat = 'y';
            continue;
        }

        cout << "Об'єм конуса S = " << calcConeVolume(myCone) << endl;

        cout << "Бажаєте виконати ще один розрахунок? (y/n): ";
        cin >> repeat;
        cin.ignore(100000, '\n');

    } while (repeat == 'y' || repeat == 'Y');

    return 0;
}
