#include <iostream>
#include <iomanip>
using namespace std;

int main(){
    double a,h;
    //15. Використані оператори виведення та введення даних для запиту й зчитування параметрів трикутника
    cout << "Обчислення площі трикутника." << endl;
    cout << "Введіть початкові дані:" << endl;
    cout << "Підстава (см) > ";
    cin >> a;
    cout << "Висота(см)> ";
    cin >> h;
    //5. Використані умовні оператори та розгалуження для валідації вводу
    if (cin.fail() || a <= 0 || h <= 0) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: основа та висота мають бути додатніми числами!" << endl;
        return 1;
    }
    double S= a*h/2;
    cout << "Площа трикутника " << fixed << setprecision(2) << S << " кв.см." << endl;

    //1. Використана цілочисельна змінна для зберігання кількості шайб за годину
    int kol;
    cout << endl << "Введіть кількість шайб, яку верстат виготовляє за 1 годину (KOL): ";
    cin >> kol;

    if (cin.fail() || kol <= 0) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: кількість шайб має бути додатним числом!" << endl;
        return 1;
    }
    //4. Використані цілочисельні константи для фіксованих параметрів графіка роботи
    const int shiftHours=8;
    const int maintenanceHours=1;
    const int shiftsperDay=2;
    const int daysinMonth=30;
    const int weekends=4;
    int oneShift=kol*(shiftHours - maintenanceHours);
    int oneDay=oneShift*shiftsperDay;
    int oneMonth=oneDay*(daysinMonth - weekends);
    cout << "За 8-годинну зміну: " << oneShift << " шайб" << endl;
    cout << "За робочий день: " << oneDay << " шайб" << endl;
    cout << "За 30-денний місяць: " << oneMonth << " шайб" << endl;
    return 0;
}