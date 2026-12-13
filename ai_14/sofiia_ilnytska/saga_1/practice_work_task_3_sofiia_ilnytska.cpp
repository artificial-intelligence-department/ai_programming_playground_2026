#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    cout << "Підзавдання №1" << endl;
    // Вимога 2: в коді використана як мінімум одна дійсна змінна
    float a, h_a;
    cout << "Обчислення площі трикутника" << endl;
    cout << "Введіть початкові дані:" << endl;
    cout << "Підстава (см) > ";
    if(!(cin >> a) || a <= 0) {
        cout << "Неправильні дані" << endl;
        return 1;
    }
    cout << "Висота(см) > ";
    if(!(cin >> h_a) || h_a <= 0) {
        cout << "Неправильні дані" << endl;
        return 1;
    }

    double S = a * h_a / 2;
    cout << "Площа трикутника: " << fixed << setprecision(2) << S << " кв.см." << endl;
    cout << endl;

    cout << "Підзавдання №2" << endl;
    // Вимога 1: в коді використана як мінімум одна цілочисельна змінна
    int KOL;
    // Вимога 15: в коді використано оператори виведення та введення даних
    cout << "Кількість шайб за годину: ";
    if(!(cin >> KOL) || KOL < 0) {
        cout << "Неправильні дані" << endl;
        return 1;
    }
    long long shift = KOL * (8 - 1);
    long long day = shift * 2;
    long long month = day * (30 - 4);

    cout << "За одну зміну: " << shift << endl;
    cout << "За робочий день: " << day << endl;
    cout << "За місяць: " << month << endl;
    return 0;
}