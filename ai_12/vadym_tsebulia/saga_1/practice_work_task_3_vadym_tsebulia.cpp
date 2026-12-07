#include <iostream>
#include <cmath>
using namespace std;

struct Money{ // Вимога 16: власна структура даних гривні і копійки окремо
    int hrn;
    int kop;
};

int main(){
    cout << "--- Обчислення 1: перетворення числа в грошовий формат ---" << endl;
    double value;
    do // [Вимога 8: do-while] спершу питаємо число, потім перевіряємо
    {
        cout << "Введіть дробове число > ";
        cin >> value; // [Вимога 15: ввід і вивід]
    } while (value < 0);

    Money m;
    m.hrn = (int)value;
    m.kop = (int)round((value - m.hrn) * 100);
    if (m.kop == 100) { m.hrn++; m.kop = 0; }
    cout << value << " грн. - це " << m.hrn << " грн. " << (m.kop < 10 ? "0" : "") << m.kop << " коп." << endl;

    cout << endl << "--- Обчислення 2: кількість шайб, виготовлених верстатом ---" << endl;
    int kol; // [Вимога 1: int] кількість шайб - ціле число
    cout << "Скільки шайб за 1 годину (KOL) > ";
    cin >> kol;
    while (kol <= 0) // [Вимога 9: while] перевіряємо ще до повторного вводу
    {
        cout << "KOL має бути більше 0 > ";
        cin >> kol;
    }

    int shift = kol * (8 - 1);
    int day = shift * 2;
    int month = day * (30 - 4);
    cout << "За зміну: " << shift << "\nЗа день: " << day << "\nЗа місяць: " << month << endl;
    return 0;
}