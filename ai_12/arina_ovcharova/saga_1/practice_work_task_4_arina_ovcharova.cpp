#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

const int POINTS = 17;

int main() {
    // Критерій: дійсна змінна (float) - x змінюється з кроком 0,5, тож точності float достатньо
    float start = -4.0f, step = 0.5f;

    // Критерій: двовимірний масив - таблиця з 17 рядків і 2 стовпців: x та y
    float table[POINTS][2];

    // Критерій: цикл for - відома кількість повторень (17 точок від -4 до 4)
    for (int i = 0; i < POINTS; i++) {
        float x = start + i * step;
        table[i][0] = x;
        table[i][1] = fabs(x - 2) + fabs(x + 1);
    }

    cout << "Таблиця значень функції y = |x - 2| + |x + 1|" << endl;
    cout << "+--------+--------+" << endl;
    cout << "|      x |      y |" << endl;
    cout << "+--------+--------+" << endl;
    cout << fixed << setprecision(1);
    for (int i = 0; i < POINTS; i++) {
        cout << "| " << setw(6) << table[i][0] << " | " << setw(6) << table[i][1] << " |" << endl;
    }
    cout << "+--------+--------+" << endl;
    return 0;
}
