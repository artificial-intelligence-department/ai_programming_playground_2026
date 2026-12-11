#include <iostream>

using namespace std;

int main() {
    cout << "Введіть початкові дані:\n";
    cout << "Кількість шайб, яку виготовляє верстат-автомат > ";

    // Критерій 1. в коді використана як мінімум одна цілочисельна зміна
    int KOL; cin >> KOL;
    
    // Критерій 5. в коді використані умовні оператори та розгалуження
    // Ціль застосування: перевірка на ввід
    if (cin.fail() || KOL <= 0) {
        cin.clear();
        cin.ignore(256, '\n');
        cout << "Помилка: некоректний ввід\n";
        return 0;
    }

    // Критерій 4. в коді використана як мінімум одна цілочисельна константа
    // Ціль застосування: легше читання
    const int SHIFT_HOURS_COUNT = 8;
    const int DAYS_IN_MONTH = 30;
    const int REST_DAYS_COUNT = 4;
    const int HOURS_PREVENTION = 1;

    cout << "Кількість шайб верстат-автомат виготовить за:\n";

    int numberPerShift = (SHIFT_HOURS_COUNT - HOURS_PREVENTION) * KOL;
    cout << "\t8-і годинну зміну: " << numberPerShift << '\n';

    int numberPer2Shift = numberPerShift * 2;
    cout << "\tРобочий день при двозмінній роботі: " << numberPer2Shift << '\n';

    int numberPerMonth = (DAYS_IN_MONTH - REST_DAYS_COUNT) * KOL;
    cout << "\t" << DAYS_IN_MONTH << "-ти денний місяць з " << REST_DAYS_COUNT 
        << "-ма днями вихідних: " << numberPerMonth << '\n';    

    return 0;
}