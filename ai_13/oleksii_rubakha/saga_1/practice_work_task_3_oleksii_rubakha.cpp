#include <iostream>
#include <cmath>
using namespace std;

// Критерій 13: функція з параметром - приймає введене число (аргумент) і виводить його в грошовому форматі
void printMoney(double amount) {
    long long totalKopecks = llround(amount * 100);
    long long hryvnias = totalKopecks / 100;
    long long kopecks = totalKopecks % 100;
    cout << amount << " грн. - це " << hryvnias << " грн. " << kopecks << " коп." << endl;
}

long long producedPieces(long long kol, int workHours) {
    return kol * workHours;
}

int main() {
    const int SHIFT_HOURS = 8;
    const int SERVICE_HOURS = 1;
    const int SHIFTS_PER_DAY = 2;
    const int DAYS_IN_MONTH = 30;
    const int DAYS_OFF = 4;

    cout << "=== Обчислення 1: перетворення числа в грошовий формат ===" << endl;
    double amount;
    cout << "Введіть дробове число > ";
    // Критерій 15: оператори введення (cin) та виведення (cout) - користувач вводить число, програма виводить результат
    cin >> amount;
    if (amount < 0) {
        cout << "Сума не може бути від'ємною." << endl;
    } else {
        printMoney(amount);
    }

    cout << endl << "=== Обчислення 2: продуктивність верстата-автомата ===" << endl;
    long long kol;
    cout << "Введіть кількість шайб за 1 годину (KOL) > ";
    cin >> kol;

    int workHoursPerShift = SHIFT_HOURS - SERVICE_HOURS;
    int workDays = DAYS_IN_MONTH - DAYS_OFF;

    long long perShift = producedPieces(kol, workHoursPerShift);
    long long perDay = perShift * SHIFTS_PER_DAY;
    long long perMonth = perDay * workDays;

    cout << "За зміну (8 год, з профілактикою): " << perShift << " шайб" << endl;
    cout << "За робочий день (дві зміни): " << perDay << " шайб" << endl;
    cout << "За місяць (" << workDays << " робочих днів): " << perMonth << " шайб" << endl;

    return 0;
}