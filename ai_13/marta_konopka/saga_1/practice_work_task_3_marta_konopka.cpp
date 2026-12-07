// Обчислення площі трикутника

#include<iostream>
#include <iomanip>

using namespace std;

int main(){
    
    //Вимога 3: використана дійсна змінна з подвійною точністю для дробових розмірів трикутника і обчислення площі без втрати дробової частини
    double m = 0;
    double h = 0;

    cout << "Обчислення площі трикутника." << endl;
    cout << "Введіть початкові дані:" << endl;
    cout << "Основа (см)> ";
    cin >> m;

    cout << "Висота (см)> ";
    cin >> h;

    double s = m * h / 2.0;

    cout << "Площа трикутника " << fixed << setprecision(2) << s << " кв.см." << endl;
    cout << endl;

 
// Обчислення кількості виготовлених шайб

    //Вимога 4: використана цілочисельна константа для фіксованих параметрів умови
    const int SHIFT_HOURS = 8;
    const int PREVENTIVE_HOURS = 1;
    const int SHIFTS_PER_DAY = 2;
    const int DAYS_IN_MONTH = 30;
    const int WEEKENDS_IN_MONTH = 4;

    int kol = 0;
    cout << "Введіть кількість шайб, яку виготовляє верстат-автомат за 1 годину: ";
    cin >> kol;

    int a = kol * (SHIFT_HOURS - PREVENTIVE_HOURS);
    cout << "Кількість шайб, яку він виготовить за 8-годинну зміну: " << a << endl;

    int b = a * SHIFTS_PER_DAY ;
    cout << "Кількість шайб, яку він виготовить за робочий день при двозмінній роботі: " << b << endl;

    int c = b * (DAYS_IN_MONTH - WEEKENDS_IN_MONTH);
    cout << "Кількість шайб, яку він виготовить за 30-ти денний місяць (в місяці 4 вихідних): " << c << endl;
     
    return 0;
}